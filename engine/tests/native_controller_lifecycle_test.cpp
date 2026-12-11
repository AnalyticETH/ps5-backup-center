#define main native_sync_fixture_main
#include "native_sync_test.cpp"
#undef main

#include <semaphore>
#include "saves/restore_transaction.hpp"

namespace {
struct Lifecycle {
    std::shared_ptr<MemoryStore> backend = std::make_shared<MemoryStore>();
    Json seeded = metadata();
    std::atomic<std::int64_t> clock{100}, wall{10000}, restored_at{0};
    std::atomic<int> game_state{0}, content{0}, inspections{0}, configured{0}, reconciled{0}, restores{0};
    std::atomic<bool> fail_publish{false}, block_inspection{false}, block_probe{false};
    std::atomic<bool> changed_share{false};
    std::atomic<bool> changed_private{false};
    std::binary_semaphore inspection_entered{0}, inspection_resume{0}, probe_entered{0}, probe_resume{0};
    std::function<void(int)> inspecting;
    std::function<bool(const std::function<bool()>&)> reconciling;
    std::unique_ptr<Controller> controller;
    std::string directory, root;

    Lifecycle(std::string name, std::string remote_hash = a, int generations = 1)
        : directory("/lifecycle-" + name), root("/" + name) {
        remote(seeded, remote_hash); common(seeded, a);
        seed(root, generations);
    }
    void seed(const std::string& path, int generations) {
        std::string error; Depot depot(*backend, path);
        check(depot.initialize(error), "lifecycle seed read");
        for (int i = 0; i < generations; ++i)
            check(depot.acquire(token1, c1, depot.snapshot()["generation"].as_int(), error) && depot.commit(seeded, error) && depot.release(error), "lifecycle seed generation");
    }
    std::string fingerprint() const { return content == 0 ? a : content == 1 ? b : c; }
    Json status() { std::string error; return controller->request("GET", "status", Json(), error); }
    Json prefs() { std::string error; return controller->request("GET", "prefs", Json(), error); }
    Json plan() { std::string error; return controller->request("GET", "plan", Json(), error); }
    Json post(const std::string& operation, const Json& body) {
        std::string error; auto result = controller->request("POST", operation, body, error);
        if (!error.empty()) std::cerr << error << '\n';
        check(error.empty(), "lifecycle request accepted"); return result;
    }
    void refresh() { std::string error; auto body = Json::object(); body.set("refresh", true); controller->request("GET", "plan", body, error); check(error.empty(), "lifecycle refresh accepted"); }
    ControllerHooks hooks() {
        ControllerHooks hooks;
        hooks.now = [&] { return wall.load(); };
        hooks.monotonic = [&] { return std::chrono::steady_clock::time_point(std::chrono::seconds(clock.load())); };
        hooks.game = [&] {
            if (block_probe.exchange(false)) { probe_entered.release(); probe_resume.acquire(); }
            Json result = Json::object(); result.set("state", game_state == 0 ? "idle" : game_state == 1 ? "running" : "unknown");
            result.set("title_id", game_state == 1 ? "PPSA00099" : ""); return result;
        };
        hooks.scanned = [] { return true; };
        hooks.inventory = [&] { return seeded["inventories"][c1]; };
        hooks.validations = [] { return preferences()["validated"]; }; hooks.recovery_status = [] { return Json::object(); };
        hooks.destination_identity = [&](const Json& value) { return value["remote_id"].as_string() + (changed_share ? "/new-share" : ""); };
        hooks.configure = [&](Json& value, std::string&) {
            ++configured; value.set("private_root", "/private/" + value["remote_id"].as_string() + (changed_private ? "/new-private" : ""));
            if (value["depot_root"].as_string().empty()) value.set("depot_root", changed_share ? "/changed-share/native-save-sync" : value["remote_id"].as_string() == "smb-new" ? "/new-depot" : root);
            value.set("destination_identity", value["remote_id"].as_string() + (changed_share ? "/new-share" : "")); return true;
        };
        hooks.storage = [storage = backend](const Json&, std::string&) -> std::unique_ptr<pbc::store::Store> { return std::make_unique<SharedStore>(storage); };
        hooks.inspect = [&](const Json&, Json& result, const std::atomic<bool>&, std::string&) {
            const int call = ++inspections;
            if (inspecting) inspecting(call);
            if (block_inspection.exchange(false)) { inspection_entered.release(); inspection_resume.acquire(); }
            result = local(fingerprint()); return true;
        };
        hooks.operations = [&](const Json&, const std::function<bool()>& window, const std::atomic<bool>&) {
            TransferOps ops; ops.idle = [&] { return game_state == 0; }; ops.window = window;
            ops.inspect = [&](Json& result, std::string&) { result = local(fingerprint()); return true; };
            ops.archive = [&](const Json&, const std::string&, const std::string&, Json& result, std::string&) { result = archive(fingerprint()); result.set("recovery_complete", true); return true; };
            ops.verify_archive = [](const Json&, std::string&) { return true; };
            ops.publish_archive = [&](const Json& source, const std::string&, Json& result, std::string& error) {
                if (fail_publish.exchange(false)) { error = "simulated publication failure"; return false; }
                result = source; return true;
            };
            ops.preflight = [](const Json&, const Json&, std::string&) { return true; };
            ops.restore = [&](const Json&, const Json& source, const Json&, const std::string&, std::string&) { ++restores; restored_at = clock.load(); content = source["fingerprint"].as_string() == b ? 1 : 2; return true; };
            ops.recover_verification_failure = [](const Json&, const std::string&, std::string&) { return false; }; return ops;
        };
        hooks.reconcile = [&](const Json& config, const Json& active, const std::function<bool()>& authority, std::string& error) {
            ++reconciled;
            if (reconciling && !reconciling(authority)) { error = "recovery waits for a fresh idle window"; return false; }
            Depot depot(*backend, config["depot_root"].as_string());
            return depot.initialize(error) && depot.adopt_reconciled(active["owner_token"].as_string(), c1, error) && depot.release(error);
        };
        return hooks;
    }
    void start(bool publish = false, bool follow = false) {
        std::string error; controller = std::make_unique<Controller>(directory, c1, hooks()); check(controller->start(error), "lifecycle controller starts");
        Json config = Json::object(); config.set("enabled", true); config.set("remote_id", "smb-old"); config.set("depot_root", root);
        config.set("publish_enabled", publish); config.set("follow_all", follow); post("prefs", config);
        eventually([&] { return configured > 0 && status()["game"]["state"].as_string() == "idle" && status()["runtime"]["settle_until"].as_int() > 0; });
    }
    void settle() { clock = status()["runtime"]["settle_until"].as_int() + 1; refresh(); }
    std::string window() {
        auto body = Json::object(); body.set("action", "enter"); body.set("acknowledge_offline_uncertainty", true);
        return post("window", body)["window_id"].as_string();
    }
    Json selection(const std::string& id) {
        const auto reviewed = plan(); auto body = Json::object(), keys = Json::array(); keys.push(key);
        body.set("revision", reviewed["revision"]); body.set("generation", reviewed["generation"]); body.set("keys", keys); body.set("window_id", id); return body;
    }
    void session() {
        game_state = 1; ++clock;
        eventually([&] { return status()["game"]["state"].as_string() == "running"; });
        check(!controller->window_valid(), "independent observation revokes authority while the worker is blocked");
        game_state = 0; ++clock;
        eventually([&] { return status()["game"]["state"].as_string() == "idle" && status()["runtime"]["settle_until"].as_int() == clock.load() + 60; });
    }
};

void blocked_inspection_session() {
    Lifecycle test("blocked-inspection", b); test.start(); test.settle();
    eventually([&] { return test.status()["last_generation"].as_int() == 1; });
    const auto old_window = test.window(); eventually([&] { return test.plan()["rows"][0]["action"].as_string() == "pull"; });
    const auto stale = test.selection(old_window);
    test.block_inspection = true; test.refresh();
    check(test.inspection_entered.try_acquire_for(std::chrono::seconds(5)), "worker is blocked in inspection");
    test.session();
    std::string error; test.controller->request("POST", "start", stale, error); check(!error.empty(), "old pre-play authority is rejected after a blocked-worker game session");
    test.inspection_resume.release(); eventually([&] { return test.status()["runtime"]["startup_check"].as_bool(); });
    test.clock = test.status()["runtime"]["settle_until"].as_int() - 1;
    const int before = test.inspections; test.refresh(); std::this_thread::sleep_for(std::chrono::milliseconds(250));
    check(test.inspections == before && test.restores == 0, "pending refresh and restore wait for the new settling deadline");
    test.settle(); const auto fresh_window = test.window(); eventually([&] { return test.plan()["rows"][0]["action"].as_string() == "pull"; });
    test.post("start", test.selection(fresh_window));
    eventually([&] { return test.restores == 1 && test.status()["active_transaction"].is_null(); });
    check(test.restored_at >= test.status()["runtime"]["settle_until"].as_int(), "restore occurs only after fresh settling and a fresh explicit window");
    test.controller->stop();
}

void accepted_command_reconciliation() {
    Lifecycle test("queued-settings"); test.content = 1; test.fail_publish = true;
    std::binary_semaphore entered(0), resume(0), reconcile_entered(0), reconcile_resume(0);
    test.inspecting = [&](int call) { if (call == 2) { entered.release(); resume.acquire(); } };
    test.reconciling = [&](const std::function<bool()>&) { reconcile_entered.release(); reconcile_resume.acquire(); return true; };
    test.start(true, true); test.settle();
    check(entered.try_acquire_for(std::chrono::seconds(5)), "automatic publish waits before acquiring ownership");
    auto body = Json::object(); body.set("publish_enabled", false); const auto accepted = test.post("prefs", body);
    check(accepted["accepted"].as_bool(), "setting accepted during background publishing");
    resume.release(); check(reconcile_entered.try_acquire_for(std::chrono::seconds(5)), "failed publication reconciles before queued settings");
    check(test.status()["pending_command"]["operation"].as_string() == "prefs" && !test.status()["command_running"].as_bool(), "queued setting remains visible and pending throughout reconciliation");
    Json disk; std::string error;
    check(pbc::saves::restore_read_journal(test.directory + "/native-sync/state.json", disk, error) && disk["pending_command"]["body"].has("publish_enabled") && !disk["pending_command"]["body"]["publish_enabled"].as_bool(true), "accepted setting remains durable throughout reconciliation");
    reconcile_resume.release();
    eventually([&] { return test.configured == 2 && !test.prefs()["publish_enabled"].as_bool() && test.status()["pending_command"].is_null(); });
    check(test.status()["last_command_result"].as_string() == "completed", "queued command reports its actual completion");
    test.controller->stop();
}

void interrupted_reconciliation() {
    Lifecycle test("blocked-reconciliation"); test.content = 1; test.fail_publish = true;
    std::binary_semaphore entered(0), resume(0); std::atomic<bool> authority_after_session{true};
    test.reconciling = [&](const std::function<bool()>& authority) {
        if (test.reconciled == 1) { entered.release(); resume.acquire(); authority_after_session = authority(); return authority_after_session.load(); }
        return authority();
    };
    test.start(true, true); test.settle();
    check(entered.try_acquire_for(std::chrono::seconds(5)), "interrupted transaction begins reconciliation");
    test.session(); resume.release();
    eventually([&] { return !authority_after_session.load(); });
    check(!test.status()["active_transaction"].is_null(), "session invalidation cannot mark interrupted reconciliation complete");
    test.clock = test.status()["runtime"]["settle_until"].as_int() - 1; std::this_thread::sleep_for(std::chrono::milliseconds(250));
    check(test.reconciled == 1, "reconciliation waits for a fresh post-close settling period");
    test.settle(); test.window(); test.refresh();
    eventually([&] { return test.reconciled >= 2 && test.status()["active_transaction"].is_null(); });
    test.controller->stop();
}

void destination_isolation() {
    Lifecycle test("old-depot", a, 4); test.start(false, true); test.settle();
    eventually([&] { return test.status()["last_generation"].as_int() == 4 && test.status()["archives"][key]["verified"].as_bool(); });
    auto decisions = Json::object(), choice = Json::object(); choice.set("source", "local"); decisions.set(key, choice);
    auto body = Json::object(); body.set("decisions", decisions); test.post("prefs", body);
    eventually([&] { return test.status()["pending_command"].is_null(); });
    test.window(); body = Json::object(); body.set("remote_id", "smb-new"); test.post("prefs", body);
    eventually([&] { return test.prefs()["remote_id"].as_string() == "smb-new" && test.status()["nas_checked_at"].as_int() > 0; });
    check(test.status()["last_generation"].as_int() == 1 && test.status()["archives"].is_null() && test.prefs()["decisions"].is_null(), "new depot starts with its own generation floor, archive cache and decisions");
    check(!test.controller->window_valid(), "destination switch revokes the old window");
    body.set("remote_id", "smb-old"); test.post("prefs", body);
    eventually([&] { return test.prefs()["remote_id"].as_string() == "smb-old" && test.status()["last_generation"].as_int() == 4; });
    check(test.status()["archives"][key]["verified"].as_bool() && test.prefs()["decisions"][key]["source"].as_string() == "local", "returning to a depot restores only its own cached state");
    check(test.backend->remove(test.root + "/generations/generation-0000000004.json"), "simulate rollback at the original destination");
    test.refresh(); eventually([&] { return test.status()["error"].as_string().find("generations disappeared") != std::string::npos; });
    test.controller->stop(); std::string error;
    test.controller = std::make_unique<Controller>(test.directory, c1, test.hooks()); check(test.controller->start(error), "destination state survives restart");
    eventually([&] { return test.status()["runtime"]["settle_until"].as_int() > test.clock.load(); });
    test.settle(); eventually([&] { return test.status()["error"].as_string().find("generations disappeared") != std::string::npos; });
    check(test.status()["last_generation"].as_int() == 4, "same-depot rollback protection remains durable across switches and restart"); test.controller->stop();
}

void stalled_game_observation() {
    Lifecycle test("stalled-probe"); test.start(); test.settle();
    eventually([&] { return test.status()["last_generation"].as_int() == 1; });
    const auto id = test.window(); test.block_probe = true;
    check(test.probe_entered.try_acquire_for(std::chrono::seconds(3)), "game observer is blocked independently of the worker");
    std::this_thread::sleep_for(std::chrono::milliseconds(2100));
    check(!test.controller->window_valid(id), "stale game observation fails closed without waiting for the blocked probe");
    test.probe_resume.release(); eventually([&] { return test.status()["runtime"]["settle_until"].as_int() > test.clock.load(); });
    check(!test.controller->window_valid(id), "resuming game observation never revives pre-gap authority"); test.controller->stop();
}

void reconciliation_clock_rollback() {
    Lifecycle test("reconciliation-clock"); test.content = 1; test.fail_publish = true;
    test.reconciling = [&](const std::function<bool()>&) { return test.reconciled > 1; };
    test.start(true, true); test.settle(); eventually([&] { return test.reconciled == 1 && !test.status()["active_transaction"].is_null(); });
    const auto attempted_at = test.clock.load(); test.wall = 10; test.clock = attempted_at + 29; test.refresh();
    std::this_thread::sleep_for(std::chrono::milliseconds(250)); check(test.reconciled == 1, "reconciliation respects its 30-second monotonic retry delay");
    test.clock = attempted_at + 31; test.refresh();
    eventually([&] { return test.reconciled == 2 && test.status()["active_transaction"].is_null(); });
    check(test.status()["last_reconciliation"].as_int() == 10, "wall time is display evidence and cannot stall reconciliation"); test.controller->stop();
}

void queued_command_restart() {
    Lifecycle test("queued-restart"); std::string error;
    Depot depot(*test.backend, test.root); check(depot.initialize(error) && depot.acquire(token1, c1, 1, error), "seed interrupted ownership for restart");
    auto state = Json::object(), config = Json::object(), active = Json::object(), pending = Json::object(), body = Json::object();
    config.set("enabled", true); config.set("remote_id", "smb-old"); config.set("depot_root", test.root); config.set("private_root", "/private/smb-old"); config.set("publish_enabled", true);
    active.set("state", "metadata"); active.set("owner_token", token1); active.set("console_id", c1);
    body.set("publish_enabled", false); pending.set("id", "accepted-settings"); pending.set("operation", "prefs"); pending.set("body", body); pending.set("config_epoch", 99);
    state.set("version", 1); state.set("config", config); state.set("active_transaction", active); state.set("pending_command", pending); state.set("last_reconciliation", 9999999);
    check(pbc::saves::restore_write_journal(test.directory + "/native-sync/state.json", state, error), "persist accepted settings alongside interrupted ownership");
    test.controller = std::make_unique<Controller>(test.directory, c1, test.hooks()); check(test.controller->start(error), "load pending settings and interrupted ownership");
    eventually([&] { return test.status()["runtime"]["settle_until"].as_int() > 0; });
    check(test.configured == 0 && !test.status()["pending_command"].is_null(), "restart retains settings behind reconciliation and fresh settling");
    test.settle(); eventually([&] { return test.reconciled == 1 && test.configured == 1 && test.status()["pending_command"].is_null(); });
    check(!test.prefs()["publish_enabled"].as_bool() && test.status()["last_command_result"].as_string() == "completed", "resumed non-live settings execute once after reconciliation"); test.controller->stop();
}

void destination_entry_reconfiguration() {
    Lifecycle test("changed-entry", a, 4); test.start(); test.settle(); eventually([&] { return test.status()["last_generation"].as_int() == 4; });
    test.changed_share = true; auto body = Json::object(); body.set("remote_id", "smb-old"); test.post("prefs", body);
    eventually([&] { return test.prefs()["depot_root"].as_string() == "/changed-share/native-save-sync" && test.status()["nas_checked_at"].as_int() > 0; });
    check(test.status()["last_generation"].as_int() == 1 && test.status()["error"].as_string().empty(), "changing a share under the same remote ID derives its new default and isolated generation floor");
    body.set("depot_root", "/changed-share/custom"); test.post("prefs", body);
    eventually([&] { return test.prefs()["depot_root"].as_string() == "/changed-share/custom" && test.status()["pending_command"].is_null(); });
    body = Json::object(); body.set("remote_id", "smb-old"); test.post("prefs", body);
    eventually([&] { return test.status()["pending_command"].is_null(); });
    check(test.prefs()["depot_root"].as_string() == "/changed-share/custom", "unchanged physical destination preserves an explicitly chosen custom depot root"); test.controller->stop();
}

void private_archive_move_preserves_depot_floor() {
    Lifecycle test("private-move", a, 4); test.start(false, true); test.settle();
    eventually([&] { return test.status()["last_generation"].as_int() == 4 && test.status()["archives"][key]["verified"].as_bool(); });
    check(test.backend->remove(test.root + "/generations/generation-0000000004.json"), "simulate shared-depot rollback before private archive move");
    test.refresh(); eventually([&] { return test.status()["error"].as_string().find("generations disappeared") != std::string::npos; });
    test.changed_private = true; auto body = Json::object(); body.set("remote_id", "smb-old"); test.post("prefs", body);
    eventually([&] { return test.prefs()["private_root"].as_string().ends_with("/new-private") && test.status()["pending_command"].is_null(); });
    test.refresh(); eventually([&] { return test.status()["error"].as_string().find("generations disappeared") != std::string::npos; });
    check(test.status()["last_generation"].as_int() == 4 && test.status()["archives"].is_null(), "private archive cache resets independently of unchanged shared-depot rollback protection");
    test.controller->stop(); std::string error;
    test.controller = std::make_unique<Controller>(test.directory, c1, test.hooks()); check(test.controller->start(error), "restart after moving the private archive root");
    eventually([&] { return test.status()["runtime"]["settle_until"].as_int() > test.clock.load(); });
    test.settle(); eventually([&] { return test.status()["error"].as_string().find("generations disappeared") != std::string::npos; });
    check(test.status()["last_generation"].as_int() == 4, "shared-depot floor remains durable independently of private archive roots"); test.controller->stop();
}
}  // namespace

int main(int argc, char** argv) {
    check(argc == 2, "lifecycle fixture root required"); pbc::fs::set_host_root(argv[1]); check(pbc::fs::mkdirs(pbc::fs::host("/")), "lifecycle fixture directory");
    blocked_inspection_session(); accepted_command_reconciliation(); interrupted_reconciliation(); destination_isolation(); stalled_game_observation(); reconciliation_clock_rollback(); queued_command_restart(); destination_entry_reconfiguration(); private_archive_move_preserves_depot_floor();
    std::cout << "native controller lifecycle regression tests passed\n";
}
