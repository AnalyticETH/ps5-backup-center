#include "native_sync/controller.hpp"

#include <set>
#include <cerrno>
#include <sys/stat.h>

#include "core/fs.hpp"
#include "core/util.hpp"
#include "native_sync/model.hpp"
#include "saves/restore_transaction.hpp"

namespace pbc::native_sync {
namespace {
bool actionable(const std::string& action) { return action == "pull" || action == "publish" || action == "confirm_baseline"; }
Json find_row(const Json& plan, const std::string& key) {
    Json result; unsigned found = 0;
    for (const auto& row : plan["rows"].items()) if (row["key"].as_string() == key) { result = row; ++found; }
    return found == 1 ? result : Json();
}
}  // namespace

Controller::Controller(std::string state_dir, std::string console, ControllerHooks hooks)
    : dir_(fs::join(state_dir, "native-sync")), console_(std::move(console)), hooks_(std::move(hooks)) {}

std::int64_t Controller::now() const { return hooks_.now ? hooks_.now() : now_unix(); }
std::chrono::steady_clock::time_point Controller::monotonic() const { return hooks_.monotonic ? hooks_.monotonic() : std::chrono::steady_clock::now(); }
std::int64_t Controller::scheduler_time() const { return std::chrono::duration_cast<std::chrono::seconds>(monotonic().time_since_epoch()).count(); }

bool Controller::persist(std::string& error) {
    state_.set("version", 1); state_.set("config", config_); state_.set("runtime", runtime_.save());
    return saves::restore_write_journal(fs::join(dir_, "state.json"), state_, error);
}

bool Controller::start(std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    struct stat st{};
    const std::string path = fs::join(dir_, "state.json");
    if (::lstat(fs::host(path).c_str(), &st) == 0) {
        if (!saves::restore_read_journal(path, state_, error) || state_["version"].as_int() != 1 || !state_["config"].is_object()) return false;
        config_ = state_["config"];
    } else if (errno != ENOENT) { error = "native-sync state unreadable"; return false; }
    runtime_.load(state_["runtime"]); state_.set("state", "starting"); state_.set("sync_ready", false);
    state_.set("console_id", console_);
    state_.set("command_running", false); state_.set("pending_command", Json());
    if (!persist(error)) return false;
    stop_ = false; worker_ = std::thread([this] { loop(); }); return true;
}

void Controller::stop() {
    stop_ = true; cv_.notify_all(); if (worker_.joinable()) worker_.join();
}
bool Controller::enabled() const { std::lock_guard<std::mutex> lock(mutex_); return config_["enabled"].as_bool(); }
bool Controller::protects_archive(const std::string& remote) const { std::lock_guard<std::mutex> lock(mutex_); return !remote.empty() && config_["remote_id"].as_string() == remote; }
bool Controller::window_valid(const std::string& id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    const auto at = monotonic();
    return !stop_ && !window_id_.empty() && (id.empty() || id == window_id_) && at < window_end_ && at - window_seen_ < std::chrono::seconds(15);
}

Json Controller::request(const std::string& method, const std::string& operation, const Json& body, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (method == "GET") {
        if (operation == "status") {
            Json status = state_; status.set("config", Json()); status.set("runtime", runtime_.save());
            status.set("window_id", window_id_); status.set("window_open", !window_id_.empty() && monotonic() < window_end_ && monotonic() - window_seen_ < std::chrono::seconds(15));
            status.set("sync_ready", state_["sync_ready"].as_bool() && status["window_open"].as_bool());
            status.set("recovery", hooks_.recovery_status ? hooks_.recovery_status() : Json()); status.set("enabled", config_["enabled"].as_bool());
            return status;
        }
        if (operation == "prefs") { Json value = config_; value.set("validated", hooks_.validations()); return value; }
        if (operation == "profiles") {
            Json value = Json::object(); value.set("profiles", depot_["profiles"]); value.set("inventories", depot_["inventories"]); value.set("new_profile_id", random_id(16));
            value.set("proposals", propose_profiles(depot_["inventories"])); value.set("generation", depot_["generation"]); return value;
        }
        if (operation == "plan") { if (body["refresh"].as_bool()) { refresh_requested_ = true; cv_.notify_all(); } return plan_; }
    }
    if (method != "POST") { error = "unsupported native-sync operation"; return Json(); }
    if (operation == "window") {
        if (body["action"].as_string() == "close") {
            if (!body["window_id"].as_string().empty() && body["window_id"].as_string() != window_id_) { error = "sync window changed"; return Json(); }
            window_id_.clear(); state_.set("sync_ready", false); refresh_requested_ = true; cv_.notify_all(); return Json::object();
        }
        if (body["action"].as_string() == "heartbeat") {
            const auto at = monotonic();
            if (window_id_.empty() || body["window_id"].as_string() != window_id_ || at >= window_end_ || at - window_seen_ >= std::chrono::seconds(15)) { error = "sync window expired; enter Sync before playing again"; return Json(); }
            window_seen_ = at; return Json::object();
        }
        if (body["action"].as_string() != "enter" || !body["acknowledge_offline_uncertainty"].as_bool() || !config_["enabled"].as_bool()) {
            error = "enter Sync before playing and acknowledge offline uncertainty"; return Json();
        }
        if (state_["command_running"].as_bool()) { error = "wait for the current operation to stop before opening another window"; return Json(); }
        if (window_id_.empty() || monotonic() >= window_end_ || monotonic() - window_seen_ >= std::chrono::seconds(15)) { window_id_ = random_id(16); window_end_ = monotonic() + std::chrono::minutes(15); }
        window_seen_ = monotonic();
        state_.set("last_reconciliation", 0);
        refresh_requested_ = true; state_.set("sync_ready", false); cv_.notify_all();
        Json result = Json::object(); result.set("window_id", window_id_); result.set("expires_in_seconds", 900);
        result.set("warning", "Checking the NAS. The other PS5 may have unpublished changes."); return result;
    }
    if (operation == "prefs" && body.has("enabled") && !body["enabled"].as_bool()) {
        ++config_epoch_; command_ = Json(); state_.set("pending_command", Json());
        config_.set("enabled", false); window_id_.clear(); state_.set("sync_ready", false);
        if (!persist(error)) return Json();
        return config_;
    }
    if (operation == "prefs" && body.size() == 1 && body["enabled"].as_bool() && !config_["remote_id"].as_string().empty()) {
        config_.set("enabled", true); runtime_.request_check();
        if (!persist(error)) return Json();
        cv_.notify_all(); return config_;
    }
    if (!state_["active_transaction"].is_null()) { error = "native sync has an interrupted transaction to reconcile"; return Json(); }
    if (state_["command_running"].as_bool() || !command_.is_null()) { error = "native sync is busy"; return Json(); }
    if (operation != "prefs" && operation != "profiles" && operation != "start") { error = "unsupported native-sync operation"; return Json(); }
    if (operation == "prefs" && (body.has("validated") || body.has("validation_reports"))) { error = "validation evidence cannot be set as a preference"; return Json(); }
    if (operation == "prefs" && body.has("replacement_permissions")) {
        if (!body["replacement_permissions"].is_object()) { error = "replacement permissions must name individual saves"; return Json(); }
        const auto validated = hooks_.validations();
        for (const auto& [key, permission] : body["replacement_permissions"].members()) if (permission.as_bool()) {
            const auto row = find_row(plan_, key);
            const auto proof = validated[row["profile_id"].as_string()][row["platform"].as_string()];
            if (!proof["recovery"].as_bool() || !proof["gameplay"].as_bool() || !proof["full_set_titles"][row["title_id"].as_string()].as_bool()) {
                error = "this profile/title needs validated full-set replacement and recovery first"; return Json();
            }
        }
    }
    if (operation == "start") {
        if (!config_["enabled"].as_bool() || body["revision"].as_string() != plan_["revision"].as_string() ||
            body["generation"].as_int(-1) != plan_["generation"].as_int(-2) || !body["keys"].is_array() || !body["keys"].size()) {
            error = "review a current native save plan first"; return Json();
        }
        std::set<std::string> keys;
        for (const auto& key : body["keys"].items()) {
            const Json row = find_row(plan_, key.as_string());
            if (!keys.insert(key.as_string()).second || !actionable(row["action"].as_string())) { error = "native row is blocked or ambiguous"; return Json(); }
            if (row["action"].as_string() == "pull" && (body["window_id"].as_string() != window_id_ ||
                window_id_.empty() || monotonic() >= window_end_ || monotonic() - window_seen_ >= std::chrono::seconds(15))) { error = "an active incoming-sync window is required"; return Json(); }
        }
    }
    command_ = Json::object(); command_.set("operation", operation); command_.set("body", body); command_.set("plan", plan_); command_.set("config_epoch", config_epoch_);
    state_.set("pending_command", command_); state_.set("sync_ready", false);
    if (!persist(error)) { command_ = Json(); return Json(); }
    cv_.notify_all(); Json result = Json::object(); result.set("accepted", true); return result;
}

void Controller::failure(const std::string& error, bool network) {
    bool notify = false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        notify = state_["error"].as_string() != error;
        state_.set("state", network ? "offline" : "blocked"); state_.set("error", error); state_.set("sync_ready", false);
        state_.set("message", network ? "Sync unavailable. Local play is allowed; changes remain pending." : "Review blocked saves before syncing. Both versions remain preserved.");
        if (network) runtime_.network_failed(scheduler_time()); else runtime_.checked(scheduler_time(), true);
        std::string persist_error; if (!persist(persist_error)) state_.set("persistence_error", persist_error);
    }
    if (notify && hooks_.notify) hooks_.notify("Save sync needs attention", error);
}

bool Controller::refresh(const Json& config, std::string& error) {
    auto storage = hooks_.storage(config, error); if (!storage) return false;
    Depot depot(*storage, config["depot_root"].as_string()); if (!depot.initialize(error)) return false;
    { std::lock_guard<std::mutex> lock(mutex_); if (depot.snapshot()["generation"].as_int() < state_["last_generation"].as_int()) { error = "native depot generations disappeared; review recovery before publishing"; return false; } }
    const Json inventory = hooks_.inventory();
    if (!inventory["complete"].as_bool()) { error = "local profile inventory is incomplete"; return false; }
    if (depot.snapshot()["inventories"][console_].dump() != inventory.dump()) {
        const std::string token = random_id(16);
        {
            std::lock_guard<std::mutex> lock(mutex_);
            Json active = Json::object(); active.set("state", "metadata"); active.set("owner_token", token); active.set("console_id", console_);
            state_.set("active_transaction", active); if (!persist(error)) return false;
        }
        if (!depot.acquire(token, console_, depot.snapshot()["generation"].as_int(), error)) return false;
        Json value = depot.snapshot(), inventories = value["inventories"];
        inventories.set(console_, inventory); value.set("inventories", inventories);
        if (!depot.commit(value, error) || !depot.release(error)) return false;
        { std::lock_guard<std::mutex> lock(mutex_); state_.set("active_transaction", Json()); if (!persist(error)) return false; }
    }
    Json local; if (!hooks_.inspect(config, local, stop_, error)) return false;
    Json prefs = config; prefs.set("validated", hooks_.validations()); prefs.set("recovery", hooks_.recovery_status());
    const Json plan = make_plan(console_, depot.snapshot(), local, prefs, config["decisions"], window_valid());
    bool ready = plan["rows"].size() > 0 || depot.snapshot()["profiles"].size() > 0, pending = false, conflicts = false;
    for (const auto& row : plan["rows"].items()) {
        const auto action = row["action"].as_string();
        ready = ready && action == "none";
        pending = pending || action == "publish" || row["pending_action"].as_string() == "publish";
        conflicts = conflicts || row["blocker"].as_string() == "both_changed" || row["blocker"].as_string() == "initial_difference_review";
    }
    bool announce = false, announce_conflict = false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        announce = ready && !state_["sync_ready"].as_bool() && !window_id_.empty();
        announce_conflict = conflicts && state_["state"].as_string() != "conflict";
        depot_ = depot.snapshot(); plan_ = plan; runtime_.checked(scheduler_time(), pending);
        state_.set("last_generation", depot_["generation"]); state_.set("plan_revision", plan_["revision"]);
        state_.set("state", conflicts ? "conflict" : ready ? "checked" : "pending"); state_.set("error", ""); state_.set("nas_checked_at", now());
        state_.set("message", conflicts ? "Both versions are preserved. Choose a source." : ready ? "NAS checked; other PS5 may have unpublished changes" : "Pending saves or setup requirements");
        state_.set("sync_ready", ready && !window_id_.empty() && monotonic() < window_end_ && monotonic() - window_seen_ < std::chrono::seconds(15));
        state_.set("offline_uncertainty", "NAS checked; other PS5 may have unpublished changes");
        if (!persist(error)) return false;
    }
    if (announce && hooks_.notify) hooks_.notify("Sync ready", "NAS checked; other PS5 may have unpublished changes");
    if (announce_conflict && hooks_.notify) hooks_.notify("Save sync conflict", "Both versions are preserved. Choose a source before syncing this title.");
    return true;
}

bool Controller::archive_pending(const Json& config, const Json& plan, std::string& error) {
    auto operations = hooks_.operations(config, [] { return false; }, stop_);
    for (const auto& row : plan["rows"].items()) {
        if (!row["local"].is_object() || row["local"]["inspection"].as_string() != "ok" || !opaque_id(row["profile_id"].as_string()) ||
            !(config["follow_all"].as_bool() || config["followed_saves"][row["key"].as_string()].as_bool())) continue;
        Json previous;
        { std::lock_guard<std::mutex> lock(mutex_); previous = state_["archives"][row["key"].as_string()]; }
        if (previous["fingerprint"].as_string() == row["local"]["fingerprint"].as_string() && previous["verified"].as_bool() && content_hash(previous["archive_sha256"].as_string())) continue;
        error.clear(); Json archive;
        if (!operations.idle() || !operations.archive(row, "source", random_id(16), archive, error) || !operations.verify_archive(archive, error)) {
            if (error.empty()) error = "private save archive failed";
            return false;
        }
        {
            std::lock_guard<std::mutex> lock(mutex_); auto archives = state_["archives"]; if (!archives.is_object()) archives = Json::object();
            archives.set(row["key"].as_string(), archive); state_.set("archives", archives); if (!persist(error)) return false;
        }
        if (hooks_.notify) hooks_.notify("Private save backup complete", row["title_id"].as_string());
    }
    return true;
}

bool Controller::run_rows(const Json& config, const Json& reviewed, const Json& keys, const Json& decisions, const std::string& window, std::string& error) {
    std::int64_t expected = reviewed["generation"].as_int(-1);
    const auto authority = [this, window] { return !window.empty() && window_valid(window); };
    for (const auto& selected : keys.items()) {
        if (stop_ || !enabled()) { error = "native sync stopped; pending work retained"; return false; }
        auto storage = hooks_.storage(config, error); if (!storage) return false;
        Depot depot(*storage, config["depot_root"].as_string()); if (!depot.initialize(error)) return false;
        Json current; if (!hooks_.inspect(config, current, stop_, error)) return false;
        Json prefs = config; prefs.set("validated", hooks_.validations()); prefs.set("recovery", hooks_.recovery_status());
        const auto fresh = make_plan(console_, depot.snapshot(), current, prefs, decisions, authority());
        if (depot.snapshot()["generation"].as_int() != expected || find_row(reviewed, selected.as_string()).dump() != find_row(fresh, selected.as_string()).dump()) {
            error = "selected save changed; review a fresh plan"; return false;
        }
        TransferOps operations = hooks_.operations(config, authority, stop_);
        const auto idle_operation = operations.idle;
        operations.idle = [this, idle_operation] { return enabled() && idle_operation && idle_operation(); };
        const auto archive_operation = operations.archive;
        const auto verify_operation = operations.verify_archive;
        operations.archive = [this, archive_operation, verify_operation](const Json& row, const std::string& role, const std::string& token, Json& result, std::string& err) {
            if (role == "source") {
                Json previous;
                { std::lock_guard<std::mutex> lock(mutex_); previous = state_["archives"][row["key"].as_string()]; }
                if (previous["fingerprint"].as_string() == row["local"]["fingerprint"].as_string() && verify_operation(previous, err)) { result = previous; return true; }
                err.clear();
            }
            return archive_operation(row, role, token, result, err);
        };
        operations.journal = [this](const Json& journal, std::string& err) {
            std::lock_guard<std::mutex> lock(mutex_); state_.set("active_transaction", journal);
            if (!saves::restore_write_journal(fs::join(dir_, "transfers/" + journal["owner_token"].as_string() + ".json"), journal, err)) return false;
            return persist(err);
        };
        Json result;
        if (!execute_row(depot, console_, random_id(16), fresh, selected.as_string(), prefs, decisions, operations, result, error)) return false;
        ++expected;
        if (hooks_.cleanup) {
            std::string cleanup_error;
            if (!hooks_.cleanup(config, result, cleanup_error)) { std::lock_guard<std::mutex> lock(mutex_); state_.set("workspace_cleanup_error", cleanup_error); }
        }
        { std::lock_guard<std::mutex> lock(mutex_); state_.set("active_transaction", Json()); state_.set("last_completed", result); if (!persist(error)) return false; }
        if (hooks_.notify) hooks_.notify(result["row"]["action"].as_string() == "publish" ? "Save upload complete" : "Save sync completed", result["row"]["title_id"].as_string());
    }
    return refresh(config, error);
}

void Controller::loop() {
    bool reminded = false;
    while (!stop_) {
        bool probe = false;
        { std::lock_guard<std::mutex> lock(mutex_); probe = config_["enabled"].as_bool(); }
        // Engine callbacks may take its mutex; never call them while holding ours.
        const bool scanned = probe && hooks_.scanned();
        const Json game = probe ? hooks_.game() : Json(); Json config, command, active; bool due = false, settled = false, reconcile_due = false;
        {
            std::unique_lock<std::mutex> lock(mutex_);
            const auto before = runtime_.save().dump();
            runtime_.observe(game["state"].as_string(), game["title_id"].as_string(), scheduler_time());
            if (game["state"].as_string() != "idle" || (!window_id_.empty() && (monotonic() >= window_end_ || monotonic() - window_seen_ >= std::chrono::seconds(15)))) { window_id_.clear(); state_.set("sync_ready", false); }
            if (before != runtime_.save().dump()) { std::string e; if (!persist(e)) { state_.set("error", e); config_.set("enabled", false); } }
            config = config_; active = state_["active_transaction"];
            if (!command_.is_null()) { command = command_; command_ = Json(); state_.set("command_running", true); std::string e; if (!persist(e)) { state_.set("error", e); command = Json(); } }
            settled = runtime_.settled(scheduler_time());
            reconcile_due = now() >= state_["last_reconciliation"].as_int() + 30;
            due = config["enabled"].as_bool() && settled && scanned && (refresh_requested_ || runtime_.due(scheduler_time(), true));
            refresh_requested_ = false;
        }
        if (config["enabled"].as_bool() && scanned && !reminded) {
            reminded = true; if (hooks_.notify) hooks_.notify("Save sync", "Open Backup Center or the paired web page and select Sync before playing.");
        }
        std::string error;
        if (!active.is_null() && config["enabled"].as_bool() && reconcile_due) {
            { std::lock_guard<std::mutex> lock(mutex_); state_.set("last_reconciliation", now()); }
            const auto authority = [this] { return window_valid(); };
            if (hooks_.reconcile && hooks_.reconcile(config, active, authority, error)) {
                std::lock_guard<std::mutex> lock(mutex_); state_.set("active_transaction", Json()); persist(error); refresh_requested_ = true;
            } else {
                if (error.empty()) error = "Interrupted sync requires an idle sync window or recovery review";
                failure(error, false);
            }
        } else if (!active.is_null()) {
            // Durable ownership is reconciled before any new mutation.
        } else if (!command.is_null()) {
            const auto op = command["operation"].as_string(); const Json body = command["body"];
            if (op == "prefs") {
                Json updated = config;
                for (const auto& [key, value] : body.members()) {
                    if (key == "enabled" || key == "remote_id" || key == "depot_root" || key == "publish_enabled" || key == "follow_all" || key == "followed_saves" || key == "decisions" || key == "replacement_permissions") updated.set(key, value);
                }
                if (hooks_.configure(updated, error)) {
                    std::lock_guard<std::mutex> lock(mutex_);
                    if (command["config_epoch"].as_int() != static_cast<std::int64_t>(config_epoch_)) error = "native sync configuration was cancelled";
                    else {
                        if (!config_["enabled"].as_bool()) runtime_.load(runtime_.save()); else runtime_.request_check();
                        if (config_["remote_id"].as_string() != updated["remote_id"].as_string() || config_["depot_root"].as_string() != updated["depot_root"].as_string()) window_id_.clear();
                        config_ = updated; refresh_requested_ = true; persist(error);
                    }
                }
            } else if (op == "profiles") {
                auto storage = hooks_.storage(config, error);
                if (storage) {
                    Depot depot(*storage, config["depot_root"].as_string());
                    if (depot.initialize(error) && body["generation"].as_int(-1) == depot.snapshot()["generation"].as_int() && validate_profiles(body["profiles"], depot.snapshot()["inventories"], error)) {
                        bool changed_existing = false;
                        for (const auto& old : depot.snapshot()["profiles"].items()) {
                            bool same = false; for (const auto& next : body["profiles"].items()) if (next.dump() == old.dump()) same = true;
                            if (!same) changed_existing = true;
                        }
                        if (changed_existing) error = "changing an existing profile mapping requires separate reviewed migration";
                        else {
                            const auto token = random_id(16); Json transaction = Json::object(); transaction.set("state", "metadata"); transaction.set("owner_token", token); transaction.set("console_id", console_);
                            { std::lock_guard<std::mutex> lock(mutex_); state_.set("active_transaction", transaction); persist(error); }
                            if (error.empty() && depot.acquire(token, console_, depot.snapshot()["generation"].as_int(), error)) {
                                auto value = depot.snapshot(); value.set("profiles", body["profiles"]);
                                if (depot.commit(value, error) && depot.release(error)) { std::lock_guard<std::mutex> lock(mutex_); state_.set("active_transaction", Json()); persist(error); refresh_requested_ = true; }
                            }
                        }
                    } else if (error.empty()) error = "profile inventory changed; review mappings again";
                }
            } else if (op == "start") {
                if (game["state"].as_string() != "idle" || !settled) error = "wait for a confirmed idle console and the 60-second settling period";
                else run_rows(config, command["plan"], body["keys"], config["decisions"], body["window_id"].as_string(), error);
            }
        } else if (due) {
            if (refresh(config, error)) {
                Json preview; { std::lock_guard<std::mutex> lock(mutex_); preview = plan_; }
                if (!archive_pending(config, preview, error)) { failure(error, true); continue; }
                Json keys = Json::array();
                for (const auto& row : preview["rows"].items()) if (config["publish_enabled"].as_bool() && (row["action"].as_string() == "publish" || row["action"].as_string() == "confirm_baseline") &&
                    (config["follow_all"].as_bool() || config["followed_saves"][row["key"].as_string()].as_bool())) keys.push(row["key"]);
                if (keys.size()) run_rows(config, preview, keys, config["decisions"], "", error);
            }
        }
        if (!error.empty()) failure(error, error.find("SMB") != std::string::npos || error.find("unavailable") != std::string::npos || error.find("connexion") != std::string::npos);
        {
            std::unique_lock<std::mutex> lock(mutex_);
            if (state_["command_running"].as_bool() || !state_["pending_command"].is_null()) {
                state_.set("command_running", false); state_.set("pending_command", Json());
                std::string e; if (!persist(e)) state_.set("persistence_error", e);
            }
            cv_.wait_for(lock, std::chrono::seconds(1), [&] { return stop_.load() || !command_.is_null() || refresh_requested_; });
        }
    }
}

}  // namespace pbc::native_sync
