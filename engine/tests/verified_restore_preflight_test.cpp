#include "saves/verified_restore.hpp"
#include "saves/garlic_core.h"
#include "saves/inspect.hpp"
#include "saves/restore_database.hpp"
#include "saves/restore_transaction.hpp"
#include "core/fs.hpp"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include "sqlite3.h"

using pbc::Json;
namespace {
constexpr std::uint64_t account_id = 0x1234567890abcdef;
struct Fixture {
    std::string failure, title, mounted, live, user;
    unsigned finishes = 0;
    bool window = true;
} fixture;
std::atomic<bool> stopped{false};
void check(bool ok, const char* why) { if (!ok) { std::cerr << why << '\n'; std::exit(1); } }
void write(const std::string& path, const std::string& text) { check(pbc::fs::write_atomic(pbc::fs::host(path), text), "preflight fixture write"); }
std::string read_host(const std::string& path) { std::string text; check(pbc::fs::read(path, text), "preflight fixture read"); return text; }
void sql(const std::string& path, const std::string& query) {
    sqlite3* db = nullptr;
    check(sqlite3_open(path.c_str(), &db) == SQLITE_OK, "open preflight SQLite fixture");
    check(sqlite3_exec(db, query.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK, "execute preflight SQLite fixture statement");
    check(sqlite3_close(db) == SQLITE_OK, "close preflight SQLite fixture");
}
void run_case(const std::string& failure, bool ps4, unsigned number) {
    fixture = {}; fixture.failure = failure; fixture.title = ps4 ? "CUSA00001" : "PPSA00001";
    char user[9]; std::snprintf(user, sizeof user, "%08x", number); fixture.user = user; stopped = false;
    const auto root = std::string("/preflight/") + user;
    const auto images = "/user/home/" + fixture.user + (ps4 ? "/savedata/" : "/savedata_prospero/") + fixture.title;
    const auto metadata = "/user/home/" + fixture.user + (ps4 ? "/savedata_meta/user/" : "/savedata_prospero_meta/user/") + fixture.title;
    const auto database = std::string("/system_data/") + (ps4 ? "savedata/" : "savedata_prospero/") + user + "/db/user/savedata.db";
    fixture.live = images + "/sdimg_slot";
    write("/user/home/" + fixture.user + "/username.dat", "Preflight test profile");
    write("/user/home/" + fixture.user + "/pbc-test-account-id", "0x1234567890abcdef");
    write(fixture.live, "receiving save"); write(metadata + "/slot_icon0.png", "receiving icon");
    write(root + "/source/sdimg_slot", "incoming save");
    if (ps4) { write(images + "/slot.bin", "receiving key"); write(root + "/source/slot.bin", "incoming key"); }
    check(pbc::fs::mkdirs(pbc::fs::host(std::string(pbc::fs::dirname(database)))) && pbc::fs::mkdirs(pbc::fs::host(root + "/state")), "create preflight fixture directories");
    const auto owner = std::to_string(account_id), raw_user = std::to_string(number);
    sql(pbc::fs::host(database), "CREATE TABLE savedata(id INTEGER PRIMARY KEY,title_id TEXT,dir_name TEXT,account_id INTEGER,user_id INTEGER);"
        "INSERT INTO savedata VALUES(1,'" + fixture.title + "','slot'," + owner + "," + raw_user + ");"
        "INSERT INTO savedata VALUES(2,'UNRELATED','other',9,9);");
    if (failure == "extra_images") write(images + "/sdimg_extra", "receiving extra image");
    if (failure == "extra_database") sql(pbc::fs::host(database), "INSERT INTO savedata VALUES(3,'" + fixture.title + "','extra'," + owner + "," + raw_user + ")");
    if (failure == "schema_trigger") sql(pbc::fs::host(database), "CREATE TRIGGER side_effect AFTER INSERT ON savedata BEGIN DELETE FROM savedata WHERE title_id='UNRELATED'; END");
    if (failure == "schema_foreign_key") sql(pbc::fs::host(database), "CREATE TABLE dependent(id INTEGER REFERENCES SAVEDATA(id) ON DELETE CASCADE); INSERT INTO dependent VALUES(1)");
    std::string error;
    const auto old_images = pbc::saves::restore_tree_signature(images, error), old_metadata = pbc::saves::restore_tree_signature(metadata, error);
    const auto old_database = pbc::saves::restore_file_hash(database);
    check(!old_images.empty() && !old_metadata.empty() && !old_database.empty(), "record untouched receiving save state");
    pbc::saves::RestoreSaveRequest request;
    request.images_dir = root + "/source"; request.user_id = user; request.title_id = fixture.title;
    request.state_dir = root + "/state"; request.transaction_id = "check"; request.check_only = true;
    request.window_valid = [] { return fixture.window; };
    if (failure == "stale_snapshot") request.expected_receiving_state = std::string(64, 'f');
    const auto result = pbc::saves::verified_restore_save(request, nullptr, stopped);
    if (failure.empty()) {
        check(result.ok && fixture.finishes == 1 && result.report["checked"].as_int() == 1, "check-only executes complete private preparation before success");
    } else {
        if (result.ok) std::cerr << "unexpected preflight success: " << failure << '\n';
        check(!result.ok, "check-only rejects incompatible prepared content, ownership, database or receiving state");
        if (failure == "missing_template") check(result.code == "destination_game_setup_required", "missing PS4 template is reported during check-only");
        if (failure == "extra_images" || failure == "extra_database") check(result.code == "extra_slots", "receiving-only images and database slots both block check-only");
        if (failure == "schema_trigger" || failure == "schema_foreign_key" || failure == "stale_snapshot") check(fixture.finishes == 0, "unsupported schema or stale receiving snapshot fails before private import");
        else check(fixture.finishes == 1, "check-only reaches private preparation to validate platform and database failures");
    }
    const auto current_images = pbc::saves::restore_tree_signature(images, error);
    if (failure == "receiving_change") check(read_host(pbc::fs::host(fixture.live)) == "played later", "preflight preserves intervening receiving work");
    else check(current_images == old_images, "check-only never installs or displaces receiving images and keys");
    check(pbc::saves::restore_tree_signature(metadata, error) == old_metadata && pbc::saves::restore_file_hash(database) == old_database, "check-only leaves receiving metadata and SQLite bytes unchanged");
    check(!pbc::fs::exists(pbc::fs::host(root + "/state/restore-prepared/check")) &&
          !pbc::fs::exists(pbc::fs::host(root + "/state/restore-transactions/check")), "all check-only exits clean private preparation and avoid live-write journals");
}
}  // namespace

extern "C" int gc_probe_running_title(char out[16]) { out[0] = 0; return 0; }
extern "C" int gc_unmount() { fixture.mounted.clear(); return 0; }
extern "C" int gc_mount_save(const char*, gc_mount_info*, char*, size_t) { check(false, "check-only must not mount installed receiving files"); return -1; }
extern "C" int gc_import_encrypted(const char* image, const char*, int ps4, const char*, gc_import_info* out, char*, size_t) {
    fixture.mounted = image; *out = {};
    std::snprintf(out->title_id, sizeof out->title_id, "%s", fixture.title.c_str());
    const auto name = std::string(pbc::fs::basename(image)); std::snprintf(out->dir_name, sizeof out->dir_name, "%s", name.substr(6).c_str());
    out->user_account_known = out->match = 1; out->user_account_id = account_id; out->ps4 = ps4;
    return 0;
}
extern "C" int gc_import_finish(const char* user, const gc_finish_options* options, gc_finish_info* out, char*, size_t) {
    ++fixture.finishes; *out = {};
    check(options && options->stage_root && options->strict_owner && std::string(options->stage_root).find("/restore-prepared/check/install") != std::string::npos, "platform finish is confined to a strict private staging root");
    out->account_id = account_id; out->db_ok = 1;
    if (fixture.failure == "missing_template" || fixture.failure == "finish_owner") { out->owner_result = 1; return 0; }
    if (fixture.failure == "finish_account") out->account_id = account_id + 1;
    if (fixture.failure == "finish_database") out->db_ok = 0;
    const std::string stage = options->stage_root;
    check(pbc::fs::write_atomic(stage + "/images/sdimg_slot", fixture.failure == "prepared_content" ? "altered content" : read_host(fixture.mounted)), "prepare private encrypted image fixture");
    check(pbc::fs::write_atomic(stage + "/meta/slot_icon0.png", "prepared icon"), "prepare private icon fixture");
    if (fixture.title.starts_with("CUSA")) check(pbc::fs::write_atomic(stage + "/images/slot.bin", "incoming key"), "prepare private sealed key fixture");
    const auto raw_user = std::to_string(std::strtoul(user, nullptr, 16));
    const auto owner = std::to_string(account_id + (fixture.failure == "database_owner" ? 1 : 0));
    sql(stage + "/db/savedata.db", "DELETE FROM savedata WHERE title_id='" + fixture.title + "' AND dir_name='slot'");
    const std::string insert = "INSERT INTO savedata(title_id,dir_name,account_id,user_id) VALUES('" + fixture.title + "','slot'," + owner + "," + raw_user + ")";
    if (fixture.failure != "database_missing") sql(stage + "/db/savedata.db", insert);
    if (fixture.failure == "database_duplicate") sql(stage + "/db/savedata.db", insert);
    if (fixture.failure == "receiving_change") write(fixture.live, "played later");
    if (fixture.failure == "window_closed") fixture.window = false;
    if (fixture.failure == "stopped") stopped = true;
    return 0;
}

namespace pbc::saves {
Json inspect_images(const std::vector<std::string>& paths, std::string&, const std::atomic<bool>*, const backup::ProgressFn&) {
    Json images = Json::array();
    for (const auto& path : paths) { Json image = Json::object(); image.set("name", std::string(fs::basename(path))); image.set("fingerprint", restore_file_hash(path)); images.push(image); }
    return images;
}
Json aggregate_version(const Json& images) { Json version = Json::object(); version.set("fingerprint", images[0]["fingerprint"]); return version; }
std::vector<std::string> fetch_images(store::Store&, const std::string&, const std::string&, const std::string&, const std::string&,
                                     const backup::ProgressFn&, const std::atomic<bool>&, std::string& error, bool, const std::string&) {
    error = "fixture supplies images directly"; return {};
}
}  // namespace pbc::saves

int main(int argc, char** argv) {
    check(argc == 2, "preflight host fixture root missing"); pbc::fs::set_host_root(argv[1]);
    unsigned number = 1;
    run_case("", false, number++); run_case("", true, number++); run_case("missing_template", true, number++);
    for (const std::string failure : {"finish_owner", "finish_account", "finish_database", "database_owner", "database_missing", "database_duplicate", "prepared_content", "extra_images", "extra_database", "schema_trigger", "schema_foreign_key", "stale_snapshot", "receiving_change", "window_closed", "stopped"}) run_case(failure, false, number++);
    std::cout << "verified restore complete check-only preparation tests passed\n";
}
