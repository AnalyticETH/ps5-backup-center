#include "native_sync/runtime.hpp"
#include "native_sync/controller.hpp"
#include "native_sync/archive.hpp"
#include "core/fs.hpp"
#include "core/util.hpp"

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <semaphore>
#include <thread>

using pbc::Json;
using namespace pbc::native_sync;
namespace {
void check(bool ok, const char* why) { if (!ok) { std::cerr << why << '\n'; std::exit(1); } }
std::string digest(const std::string& value) { pbc::Sha256 hash; hash.add(value.data(), value.size()); return hash.hex(); }
void scheduling() {
    Runtime runtime; runtime.load(Json());
    runtime.observe("unknown", "", 100); check(!runtime.due(1000, true), "unknown startup state never starts save work");
    runtime.observe("idle", "", 1001); check(!runtime.due(1060, true) && runtime.due(1061, true), "startup catch-up waits for a settled idle observation");
    runtime.checked(1061, false); check(!runtime.due(1360, true) && runtime.due(1361, true), "unchanged idle checks wait five minutes");
    runtime.observe("unknown", "", 1362); runtime.observe("idle", "", 1363);
    check(!runtime.due(1422, true) && runtime.due(1423, true), "uncertain game probes require a fresh full settling period");
    runtime.observe("running", "PPSA00001", 1400); runtime.observe("unknown", "", 1410);
    check(!runtime.due(1600, true), "lost game probe does not mean game closed");
    runtime.observe("idle", "", 1601); check(!runtime.due(1660, true) && runtime.due(1661, true), "settling starts only after confirmed game close");
    const Json pending = runtime.save();
    Runtime restarted; restarted.load(pending); restarted.observe("idle", "", 2000);
    check(restarted.save()["pending_uploads"].as_bool() && restarted.due(2060, true), "shutdown preserves pending work for startup catch-up");
    check(!restarted.due(2060, false), "account scan must complete before catch-up");
    auto old_timers = pending; old_timers.set("retry_at", 900000); old_timers.set("settle_until", 900000);
    Runtime rebooted; rebooted.load(old_timers); rebooted.observe("idle", "", 10);
    check(rebooted.due(70, true), "timers from another boot cannot postpone pending work indefinitely");
    const int delays[] = {30, 60, 120, 300, 300};
    std::int64_t now = 3000;
    for (const int delay : delays) {
        restarted.network_failed(now);
        check(!restarted.due(now + delay - 1, true) && restarted.due(now + delay, true), "network backoff is 30/60/120/300 seconds and capped");
        now += delay;
    }
}
template<class F> void eventually(F check_state) {
    for (int i = 0; i < 400; ++i) { if (check_state()) return; std::this_thread::sleep_for(std::chrono::milliseconds(10)); }
    check(false, "controller action did not settle");
}
void controller() {
    std::atomic<std::int64_t> clock{100}; std::atomic<int> probes{0};
    ControllerHooks hooks;
    hooks.now = [&] { return clock.load(); };
    hooks.monotonic = [&] { return std::chrono::steady_clock::time_point(std::chrono::seconds(clock.load())); };
    hooks.game = [&] { ++probes; Json game = Json::object(); game.set("state", "idle"); return game; };
    Controller* controller = nullptr;
    hooks.scanned = [&] { if (controller) controller->enabled(); return false; };
    hooks.inventory = [] { return Json::object(); }; hooks.validations = [] { return Json::object(); }; hooks.recovery_status = [] { return Json::object(); };
    hooks.configure = [](Json& config, std::string&) { config.set("private_root", "/share/private"); config.set("depot_root", "/share/native"); return true; };
    hooks.storage = [](const Json&, std::string& error) -> std::unique_ptr<pbc::store::Store> { error = "SMB unavailable"; return nullptr; };
    hooks.inspect = [](const Json&, Json&, const std::atomic<bool>&, std::string&) { return false; };
    hooks.operations = [](const Json&, const std::function<bool()>&, const std::atomic<bool>&) { return TransferOps{}; };
    hooks.reconcile = [](const Json&, const Json&, const std::function<bool()>&, std::string&) { return false; };
    std::string error;
    Controller current("/controller", "test-console-001", hooks); controller = &current;
    check(current.start(error), "controller starts from durable state");
    std::this_thread::sleep_for(std::chrono::milliseconds(30)); check(probes == 0, "disabled feature performs no platform game probes");
    Json body = Json::object(); body.set("validated", true);
    current.request("POST", "prefs", body, error); check(!error.empty(), "preferences cannot forge ownership validation evidence"); error.clear();
    body = Json::object(); body.set("enabled", true); body.set("remote_id", "existing-smb-destination");
    current.request("POST", "prefs", body, error); check(error.empty(), "configure command accepted");
    eventually([&] { std::string e; return current.enabled() && !current.request("GET", "status", Json(), e)["command_running"].as_bool(); });
    body = Json::object(); body.set("action", "enter");
    current.request("POST", "window", body, error); check(!error.empty(), "offline uncertainty acknowledgement is required"); error.clear();
    body.set("acknowledge_offline_uncertainty", true);
    const auto entered = current.request("POST", "window", body, error);
    const auto token = entered["window_id"].as_string(); check(error.empty() && !token.empty() && current.window_valid(token), "explicit action opens one incoming authority window");
    body = Json::object(); body.set("action", "heartbeat"); body.set("window_id", token);
    for (int at = 110; at < 1000; at += 10) { clock = at; current.request("POST", "window", body, error); check(error.empty(), "visible client keeps its own window alive"); }
    clock = 1001; check(!current.window_valid(token), "fixed window deadline expires even with a visible client");
    check(!current.request("GET", "status", Json(), error)["sync_ready"].as_bool(), "expired windows cannot report readiness while the worker is busy");
    current.request("POST", "window", body, error); check(!error.empty(), "heartbeat cannot reopen expired write authority"); error.clear();
    current.stop();
    Controller restarted("/controller", "test-console-001", hooks); controller = &restarted;
    check(restarted.start(error), "controller reloads durable pending work");
    check(!restarted.window_valid(token), "restart never reuses an old incoming window");
    const auto status = restarted.request("GET", "status", Json(), error);
    check(status["runtime"]["pending_uploads"].as_bool(), "pending backup/publish work survives controller restart");
    restarted.stop();
}
void archives() {
    auto storage = pbc::store::local(); std::atomic<bool> stop{false}; std::string error;
    const std::string image = "save/ps5/00000001/PPSA00001/images/sdimg_slot", payload = "synthetic encrypted-image bytes";
    const auto write = [&](const std::string& path, const std::string& data) { check(pbc::fs::write_atomic(pbc::fs::host(path), data), "archive fixture write"); };
    write("/archives/source/data/" + image, payload);
    Json manifest = Json::object(), item = Json::object(), components = Json::array(), component = Json::object(), meta = Json::object(), files = Json::array(), file = Json::object();
    manifest.set("format", "pbck"); manifest.set("version", 2); item.set("title_id", "PPSA00001"); manifest.set("item", item);
    meta.set("user_id", "00000001"); meta.set("format", "ps5-savedata"); component.set("part", "save"); component.set("meta", meta); components.push(component); manifest.set("components", components);
    file.set("path", image); file.set("stored", "data/" + image); file.set("sha256", digest(payload)); file.set("size", static_cast<std::uint64_t>(payload.size())); files.push(file); manifest.set("files", files);
    auto publish_manifest = [&] { write("/archives/source/manifest.json", manifest.dump()); write("/archives/source/complete", digest(manifest.dump()) + "\n"); };
    publish_manifest();
    Json reference = Json::object(); reference.set("path", "/archives/source"); reference.set("console_id", "test-console-001"); reference.set("source_user_id", "00000001"); reference.set("title_id", "PPSA00001"); reference.set("platform", "PS5");
    reference.set("fingerprint_version", 1); reference.set("fingerprint", std::string(64, 'a')); reference.set("archive_sha256", digest(manifest.dump()));
    std::uint64_t bytes = 0;
    check(archive_bytes(*storage, reference, bytes, error) && bytes == payload.size(), "download space is calculated from the integrity-bound manifest before copying");
    check(verify_archive(*storage, reference, stop, error), "complete archive byte integrity is independently verifiable");
    Json copied;
    check(copy_archive(*storage, reference, "/archives/copied", stop, copied, error) && verify_archive(*storage, copied, stop, error), "depot copy preserves manifest and completion hashes");
    check(!copy_archive(*storage, reference, "/archives/copied", stop, copied, error), "copy refuses an existing completed archive");
    write("/archives/source/data/" + image, "corruption");
    check(!verify_archive(*storage, reference, stop, error), "corrupt archive fails before any platform restore");
    write("/archives/source/data/" + image, payload); write("/archives/source/complete", "complete\n");
    check(!verify_archive(*storage, reference, stop, error), "invalid completion marker is not a verified archive");
    file.set("size", 1e100); files = Json::array(); files.push(file); manifest.set("files", files); publish_manifest(); reference.set("archive_sha256", digest(manifest.dump()));
    check(!archive_bytes(*storage, reference, bytes, error), "unbounded archive sizes cannot start an incoming download");
    check(!verify_archive(*storage, reference, stop, error), "malformed enormous file sizes fail without numeric overflow");
}
void pause_during_configuration() {
    std::binary_semaphore entered(0), resume(0); std::atomic<unsigned> calls{0};
    ControllerHooks hooks;
    hooks.game = [] { Json value = Json::object(); value.set("state", "idle"); return value; };
    hooks.scanned = [] { return false; }; hooks.validations = [] { return Json::object(); }; hooks.recovery_status = [] { return Json::object(); };
    hooks.configure = [&](Json& config, std::string&) {
        if (calls++ == 0) { entered.release(); resume.acquire(); }
        config.set("private_root", "/private"); config.set("depot_root", "/depot"); return true;
    };
    std::string error; Controller controller("/pause-controller", "test-console-001", hooks);
    check(controller.start(error), "pause fixture controller starts");
    Json body = Json::object(); body.set("enabled", true); body.set("remote_id", "synthetic-smb");
    controller.request("POST", "prefs", body, error);
    check(entered.try_acquire_for(std::chrono::seconds(3)), "configuration begins outside the API mutex");
    Json pause = Json::object(); pause.set("enabled", false); controller.request("POST", "prefs", pause, error); resume.release();
    eventually([&] { std::string e; return !controller.request("GET", "status", Json(), e)["command_running"].as_bool(); });
    check(!controller.enabled(), "an in-flight setup cannot re-enable syncing after an explicit pause");
    controller.request("POST", "prefs", body, error);
    eventually([&] { return controller.enabled(); });
    controller.request("POST", "prefs", pause, error); check(!controller.enabled(), "configured workflow can be paused");
    body = Json::object(); body.set("enabled", true); controller.request("POST", "prefs", body, error);
    check(controller.enabled(), "resuming preserves the configured destination without creating incoming authority");
    check(!controller.window_valid(), "resume never reopens an incoming window"); controller.stop();
}
}  // namespace
int main(int argc, char** argv) {
    check(argc == 2, "host fixture root required"); pbc::fs::set_host_root(argv[1]); check(pbc::fs::mkdirs(pbc::fs::host("/")), "host fixture directory"); scheduling(); controller(); archives(); pause_during_configuration();
    std::cout << "native sync window, scheduling and archive integrity tests passed\n";
}
