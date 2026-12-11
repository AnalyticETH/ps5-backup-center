#include <atomic>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>

#include "gfx.hpp"
#include "window_kit.hpp"
#include "i18n.hpp"
#include "model.hpp"

// Inspect the TV view's captured confirmations without starting networking.
#define private public
#include "ui.hpp"
#undef private

#include <cstdlib>
#include <iostream>

using pbc::Json;
namespace {
std::vector<std::function<void()>> actions;
std::vector<std::pair<std::string, Json>> requests;
std::string message;
void check(bool ok, const char* why) { if (!ok) { std::cerr << why << '\n'; std::exit(1); } }
Json parse(const char* text) { Json value; check(Json::parse(text, value), "TV fixture JSON"); return value; }
}
namespace app {
const char* tr(const char* text) { return text; }
void Model::stop() {}
void Covers::stop() {}
void Model::command(std::string, std::string path, std::string body,
                    std::function<void(const std::string&, const std::string&)>) {
    Json value; if (!body.empty()) check(Json::parse(body, value), "TV request JSON");
    requests.emplace_back(std::move(path), std::move(value));
}
void Ui::open_actions(std::string, std::vector<std::pair<std::string, std::function<void()>>> items) {
    actions.clear(); for (auto& item : items) actions.push_back(std::move(item.second));
}
void Ui::toast(std::string text) { message = std::move(text); }
}
int main() {
    app::Model model({}); app::Covers covers({}, nullptr, 0); app::Ui ui(model, covers, {}, "fixture");
    ui.native_sync_plan_ = parse(R"({"revision":"reviewed-v1","generation":3,"rows":[{"key":"profile-00000001:PS5:PPSA00001","user_id":"00000001","title_id":"PPSA00001","platform":"PS5","action":"pull","local":{"fingerprint":"before"},"depot":{"fingerprint":"incoming"}}]})");
    ui.native_sync_window_ = "reviewed-window";
    ui.native_sync_row(); check(actions.size() == 2, "incoming TV row requires confirmation");
    auto confirm = actions[0];
    ui.native_sync_plan_.set("revision", "unreviewed-v2"); ui.native_sync_plan_.set("generation", 4); ui.native_sync_window_ = "new-window";
    confirm();
    check(requests.size() == 1 && requests.back().first == "/api/v2/sync/native/start", "TV only submits the confirmed native operation");
    const auto& reviewed = requests.back().second;
    check(reviewed["revision"].as_string() == "reviewed-v1" && reviewed["generation"].as_int() == 3 && reviewed["window_id"].as_string() == "reviewed-window", "TV refresh cannot substitute an unreviewed revision or new window");
    requests.clear(); ui.native_sync_window_.clear(); ui.native_sync_row();
    check(requests.empty() && !message.empty(), "TV cannot submit an incoming row without its own explicit window");
    Json row = ui.native_sync_plan_["rows"][0]; row.set("action", "blocked"); row.set("blocker", "initial_difference_review");
    Json rows = Json::array(); rows.push(row); ui.native_sync_plan_.set("rows", rows);
    ui.native_sync_row(); check(actions.size() == 4, "source and complete-set choices are title-specific");
    confirm = actions[1]; ui.native_sync_plan_.set("generation", 5); confirm();
    check(requests.back().first == "/api/v2/sync/native/prefs", "TV saves a reviewed choice rather than restoring directly");
    const auto decision = requests.back().second["decisions"][row["key"].as_string()];
    check(decision["generation"].as_int() == 4 && decision["local_fingerprint"].as_string() == "before" && decision["reviewed_replacement"].as_bool(), "TV source review stays bound to its original generation and fingerprints");
    requests.clear(); row.set("blocker", "receiving_repair_review"); row.set("repair_required", true);
    row.set("local", parse(R"({"fingerprint":"same-content","ownership_verified":false,"database_verified":true})")); row.set("depot", parse(R"({"fingerprint":"same-content"})"));
    rows = Json::array(); rows.push(row); ui.native_sync_plan_.set("rows", rows); ui.native_sync_plan_.set("generation", 6);
    ui.native_sync_row(); check(actions.size() == 2 && requests.empty(), "TV repair offers only explicit depot confirmation and cancel");
    confirm = actions[0];
    auto changed = row; changed.set("local", parse(R"({"fingerprint":"changed-content"})")); changed.set("depot", parse(R"({"fingerprint":"changed-content"})"));
    rows = Json::array(); rows.push(changed); ui.native_sync_plan_.set("rows", rows); ui.native_sync_plan_.set("generation", 7);
    confirm();
    check(requests.size() == 1 && requests.back().first == "/api/v2/sync/native/prefs", "repair confirmation records a choice before any live write");
    const auto repair = requests.back().second["decisions"][row["key"].as_string()];
    check(repair["repair"].as_bool() && repair["source"].as_string() == "depot" && repair["generation"].as_int() == 6 &&
          repair["local_fingerprint"].as_string() == "same-content" && repair["depot_fingerprint"].as_string() == "same-content", "TV repair cannot substitute newer fingerprints or generation after review");
    requests.clear(); row.set("action", "pull"); rows = Json::array(); rows.push(row); ui.native_sync_plan_.set("rows", rows);
    ui.native_sync_row(); check(requests.empty(), "reviewed repair still cannot start without the TV's own incoming window");
    ui.native_sync_window_ = "repair-window"; ui.native_sync_row();
    check(actions.size() == 2 && ui.popup_note_.find("Repair local save ownership and registration") != std::string::npos, "TV apply confirmation identifies the live repair");
    actions[0](); check(requests.back().first == "/api/v2/sync/native/start" && requests.back().second["window_id"].as_string() == "repair-window", "repair starts through the ordinary reviewed incoming request");
    requests.clear(); actions.clear(); row.set("action", "blocked"); row.set("blocker", "receiving_identity_unreadable"); row.set("message", "identity unreadable");
    rows = Json::array(); rows.push(row); ui.native_sync_plan_.set("rows", rows); ui.native_sync_row();
    check(requests.empty() && actions.empty() && message == "identity unreadable", "unknown identity cannot offer a TV repair action");
    requests.clear(); ui.native_sync_window_ = "owned-window"; ui.native_sync_close();
    check(requests.size() == 1 && requests[0].second["action"].as_string() == "close" && requests[0].second["window_id"].as_string() == "owned-window", "leaving the TV flow revokes only its recorded window");
    ui.native_sync_close(); check(requests.size() == 1, "TV without an owned window cannot close another client's window");
    std::cout << "native TV reviewed-plan, repair and incoming-window tests passed\n";
}
