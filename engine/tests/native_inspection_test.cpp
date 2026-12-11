#include "../src/native_sync_engine.cpp"

#include <cstdlib>
#include <iostream>

namespace {
struct Fixture {
    bool ps4 = false;
    std::uint64_t account = 0;
    std::string title;
} fixture;
pbc::Engine* engine_roots[1] = {};
pbc::store::FtpConfig connected_config;
unsigned connections = 0;
bool connection_fails = false;
std::function<void()> during_connection;
void check(bool ok, const char* why) { if (!ok) { std::cerr << why << '\n'; std::exit(1); } }
void write(const std::string& path, const std::string& value) {
    check(pbc::fs::write_atomic(pbc::fs::host(path), value), "inspection fixture write failed");
}
}  // namespace

namespace pbc {
// Inspection uses the real Engine without starting its threads or remote services.
Engine::Engine(std::string directory, std::string application) : dir_(std::move(directory)), app_dir_(std::move(application)) {}
namespace titles { std::string name(const std::string&) { return {}; } }
namespace store {
std::unique_ptr<Store> smb(const FtpConfig& config, std::string& error) {
    ++connections; connected_config = config;
    auto concurrent_edit = std::move(during_connection);
    if (concurrent_edit) concurrent_edit();
    if (connection_fails) { error = "fixture transport unavailable"; return nullptr; }
    return local();
}
}  // namespace store
namespace saves {
Json inspect_images(const std::vector<std::string>& paths, std::string&, const std::atomic<bool>*, const backup::ProgressFn&) {
    Json images = Json::array();
    for (const auto& path : paths) {
        Json image = Json::object(); image.set("name", std::string(fs::basename(path))); image.set("fingerprint", restore_file_hash(path));
        image.set("platform", fixture.ps4 ? "PS4" : "PS5"); image.set("title_id", fixture.title);
        image.set("save_format", fixture.ps4 ? "obs" : "ppr"); image.set("app_version", "01.00");
        image.set("owner_fields_known", true); image.set("owner_parameters_valid", true); image.set("owner_user_id", 1);
        char account[17]; std::snprintf(account, sizeof account, "%016llx", static_cast<unsigned long long>(fixture.account));
        image.set("owner_account_id", account); images.push(image);
    }
    return images;
}
}  // namespace saves
}  // namespace pbc

extern "C" int gc_probe_running_title(char out[16]) { out[0] = 0; return 0; }

namespace {
struct InspectAccess {
    using type = bool (pbc::Engine::*)(const pbc::Json&, pbc::Json&, const std::atomic<bool>&, std::string&);
    friend type access(InspectAccess);
};
template<class Tag, typename Tag::type Method> struct Access { friend typename Tag::type access(Tag) { return Method; } };
template struct Access<InspectAccess, &pbc::Engine::native_sync_inspect>;
struct RemotesAccess {
    using type = std::vector<pbc::store::Remote> pbc::store::Remotes::*;
    friend type access(RemotesAccess);
};
template struct Access<RemotesAccess, &pbc::store::Remotes::list_>;

using pbc::Json;
void destination_tests() {
    pbc::store::Remotes remotes("/unused-fixture-remotes.json");
    auto& registered = remotes.*access(RemotesAccess{});
    pbc::store::Remote selected; selected.id = "remote-fixture"; selected.type = "smb";
    selected.ftp.host = "NAS.Example"; selected.ftp.port = 0; selected.ftp.root = "/Share/private";
    selected.ftp.user = "backup"; selected.ftp.password = "fixture-original";
    registered = {selected};
    Json config = Json::object(); config.set("remote_id", selected.id); config.set("destination_identity", pbc::destination_identity(selected));
    config.set("private_root", selected.folder()); config.set("depot_root", "/Share/native-save-sync");
    bool window_open = true;
    const auto window = pbc::destination_window(remotes, config, [&] { return window_open; });
    std::string error;
    check(window() && pbc::native_storage(remotes, config, error) && connected_config.account == selected.id &&
        connected_config.host == selected.ftp.host, "native storage opens the validated remote with its stable account ID");
    registered[0].ftp.user = "rotated-user"; registered[0].ftp.password = "fixture-rotated"; registered[0].ftp.domain = "rotated-domain";
    registered[0].name = "Renamed destination";
    check(window() && pbc::native_storage(remotes, config, error) && connected_config.user == "rotated-user" &&
        connected_config.password == "fixture-rotated" && connected_config.domain == "rotated-domain", "credential rotation and cosmetic changes preserve destination identity");
    registered[0] = selected; registered[0].ftp.host = "nas.example"; registered[0].ftp.port = 445;
    check(window() && pbc::native_storage(remotes, config, error), "host case and default SMB port retain the same destination");
    registered[0] = selected; registered[0].ftp.root = selected.folder();
    check(window() && pbc::native_storage(remotes, config, error), "choosing the same private archive folder does not change its identity");
    for (const std::string change : {"host", "port", "share", "private", "protocol", "anonymous", "password", "missing"}) {
        registered = {selected};
        if (change == "host") registered[0].ftp.host = "other.example";
        if (change == "port") registered[0].ftp.port = 1445;
        if (change == "share") registered[0].ftp.root = "/Other/private";
        if (change == "private") registered[0].ftp.root = "/Share/other-private";
        if (change == "protocol") registered[0].type = "ftp";
        if (change == "anonymous") registered[0].ftp.user = "anonymous";
        if (change == "password") registered[0].ftp.password.clear();
        if (change == "missing") registered.clear();
        const unsigned before = connections;
        check(!window() && !pbc::native_storage(remotes, config, error) && connections == before && !error.empty(), "changed or unreadable destinations close live authority before any transport opens");
    }
    registered = {selected}; auto unbound = config; unbound.set("destination_identity", "");
    const unsigned before = connections;
    check(!pbc::native_storage(remotes, unbound, error) && connections == before, "an unbound saved configuration cannot authorize a destination");
    window_open = false; check(!window(), "destination binding cannot reopen a closed incoming window"); window_open = true;
    during_connection = [&] { registered[0].ftp.host = "replacement.example"; registered[0].ftp.root = "/Other/private"; };
    auto storage = pbc::native_storage(remotes, config, error);
    check(storage && connected_config.host == selected.ftp.host && connected_config.root == selected.ftp.root &&
        connected_config.account == selected.id && !window(), "an edit during connect cannot redirect a captured remote and immediately revokes live authority");
    const unsigned captured = connections;
    check(!pbc::native_storage(remotes, config, error) && connections == captured, "subsequent callbacks reject the edited remote instead of reopening by ID");
    registered = {selected}; connection_fails = true;
    check(!pbc::native_storage(remotes, config, error) && error == "fixture transport unavailable", "transport errors propagate without reopening another endpoint");
    connection_fails = false;
}

Json plan(const Json& observed, bool baseline, bool remote) {
    const std::string console = "console-test-001", person = "profile-test-001", other = "console-test-002";
    auto depot = pbc::native_sync::initial_depot(), inventories = Json::object();
    auto inventory = Json::object(); inventory.set("complete", true); inventory.set("accounts", pbc::accounts::to_json(pbc::accounts::list()));
    inventories.set(console, inventory); inventories.set(other, inventory); depot.set("inventories", inventories);
    auto profiles = Json::array(), profile = Json::object(), members = Json::array();
    for (const auto& endpoint : {console, other}) {
        auto member = Json::object(); member.set("console_id", endpoint); member.set("user_id", "00000001"); members.push(member);
    }
    profile.set("id", person); profile.set("confirmed", true); profile.set("members", members); profiles.push(profile); depot.set("profiles", profiles);
    std::string error; check(pbc::native_sync::validate_profiles(profiles, inventories, error), "valid explicit fixture mapping required");
    const auto save = observed["saves"][0];
    const auto key = pbc::native_sync::save_key(person, fixture.ps4 ? "PS4" : "PS5", fixture.title);
    if (remote) {
        auto saves = Json::object(), incoming = save; incoming.set("profile_id", person); incoming.set("database_verified", true);
        saves.set(key, incoming); depot.set("saves", saves);
    }
    if (baseline) {
        auto baselines = Json::object(), own = Json::object(), value = Json::object();
        value.set("fingerprint", save["fingerprint"]); value.set("fingerprint_version", 1); own.set(key, value); baselines.set(console, own); depot.set("baselines", baselines);
    }
    return pbc::native_sync::make_plan(console, depot, observed, Json::object(), Json::object(), true)["rows"][0];
}

void run_case(const std::string& host_root, bool ps4, bool zero, const std::string& scenario) {
    fixture = {ps4, zero ? 0u : 0x1234u, ps4 ? "CUSA00001" : "PPSA00001"};
    pbc::fs::set_host_root(host_root);
    write("/user/home/00000001/username.dat", "Synthetic user");
    write("/user/home/00000001/pbc-test-account-id", zero ? "0x0000000000000000" : "0x0000000000001234");
    const auto family = std::string(ps4 ? "savedata" : "savedata_prospero");
    const auto directory = "/user/home/00000001/" + family + "/" + fixture.title;
    write(directory + "/sdimg_first", "first progress"); write(directory + "/sdimg_second", "second progress");
    if (ps4) { write(directory + "/first.bin", "first sealed key"); write(directory + "/second.bin", "second sealed key"); }
    const auto database = "/system_data/" + family + "/00000001/db/user/savedata.db";
    check(pbc::fs::mkdirs(pbc::fs::host(std::string(pbc::fs::dirname(database)))), "database fixture directory failed");
    sqlite3* db = nullptr; check(sqlite3_open(pbc::fs::host(database).c_str(), &db) == SQLITE_OK, "database fixture open failed");
    const char* schema =
        "CREATE TABLE savedata(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,title_id NOT NULL,dir_name NOT NULL,main_title NOT NULL,"
        "sub_title,detail,tmp_dir_name,is_broken,user_param,blocks,free_blocks,size_kib,mtime NOT NULL,fake_broken,account_id,user_id,"
        "faked_owner,cloud_icon_url,cloud_revision,game_title_id NOT NULL,system_blocks);"
        "CREATE INDEX savedata_index ON savedata(title_id,dir_name,user_param,size_kib,mtime,game_title_id)";
    check(sqlite3_exec(db, schema, nullptr, nullptr, nullptr) == SQLITE_OK, "canonical database fixture schema failed");
    std::vector<std::string> registered{"'first'"};
    if (scenario == "complete" || scenario == "extra") registered.push_back("'second'");
    if (scenario == "wrong" || scenario == "extra") registered.push_back("'ghost'");
    if (scenario == "duplicate") registered.push_back("'first'");
    if (scenario == "integer") registered.push_back("42");
    if (scenario == "real") registered.push_back("42.5");
    if (scenario == "blob") registered.push_back("X'7365636f6e64'");
    if (scenario == "nul") registered.push_back("CAST(X'7365636f6e6400' AS TEXT)");
    if (scenario == "empty") registered.clear();
    for (const auto& slot : registered) {
        const auto sql = "INSERT INTO savedata(title_id,dir_name,main_title,mtime,account_id,user_id,game_title_id) VALUES('" + fixture.title + "'," + slot +
            ",'Fixture','2026-12-10T12:00:00.00Z'," + std::to_string(fixture.account) + ",1,'" + fixture.title + "')";
        check(sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK, "database fixture registration failed");
    }
    check(sqlite3_close(db) == SQLITE_OK, "database fixture close failed");
    // No engine services start; keep the fixture reachable for process-lifetime leak checks.
    if (!engine_roots[0]) engine_roots[0] = new pbc::Engine("/state");
    auto* engine = engine_roots[0];
    Json observed; std::string error; const std::atomic<bool> stop{false};
    check((engine->*access(InspectAccess{}))(Json::object(), observed, stop, error), "production native inspection failed");
    check(observed["saves"].size() == 1 && observed["complete_users"].size() == 1, "incomplete registration retains a complete image observation");
    const auto save = observed["saves"][0]; const bool healthy = scenario == "complete";
    check(save["inspection"].as_string() == "ok" && save["ownership_verified"].as_bool() && save["slots"].size() == 2 &&
        pbc::native_sync::content_hash(save["fingerprint"].as_string()), "private backup content remains inspectable even when registration needs repair");
    check(save["database_verified"].as_bool() == healthy, "database verification requires exact unique text slots for all images");
    for (const bool baseline : {false, true}) {
        const auto row = plan(observed, baseline, true);
        check(healthy ? row["action"].as_string() == (baseline ? "none" : "confirm_baseline") :
            row["action"].as_string() == "blocked" && row["blocker"].as_string() == "receiving_repair_review", "equal content cannot hide missing or uncertain registration");
    }
    const auto source = plan(observed, false, false);
    check(healthy ? source["action"].as_string() == "publish" : source["blocker"].as_string() == "source_ownership_or_database_unverified",
        "unverified registration permits private backup but cannot publish as a healthy source");
}
}  // namespace

int main(int argc, char** argv) {
    check(argc == 2, "inspection fixture host root required"); unsigned cases = 0;
    destination_tests();
    for (const bool ps4 : {false, true}) for (const bool zero : {false, true})
        for (const std::string scenario : {"complete", "missing", "wrong", "duplicate", "extra", "empty", "integer", "real", "blob", "nul"}) {
            run_case(std::string(argv[1]) + "/case-" + std::to_string(cases++), ps4, zero, scenario);
        }
    std::cout << "production native inspection and destination binding tests passed (" << cases << " registration cases)\n";
}
