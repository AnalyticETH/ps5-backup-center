#include "native_sync/archive.hpp"

#include <set>

#include "core/fs.hpp"
#include "core/util.hpp"
#include "native_sync/model.hpp"
#include "saves/source_selection.hpp"
#include "sync_profiles.hpp"

namespace pbc::native_sync {
namespace {
bool relative(const std::string& value) {
    if (value.empty() || value.front() == '/' || value.back() == '/' || value.find('\\') != std::string::npos || value.find('\0') != std::string::npos) return false;
    for (std::size_t at = 0; at < value.size();) {
        const auto end = value.find('/', at); const auto part = value.substr(at, end == std::string::npos ? end : end - at);
        if (part.empty() || part == "." || part == "..") return false;
        if (end == std::string::npos) break;
        at = end + 1;
    }
    return true;
}
std::string digest(const std::string& value) { Sha256 hash; hash.add(value.data(), value.size()); return hash.hex(); }
bool file_hash(store::Store& storage, const std::string& path, const std::string& expected, std::uint64_t size,
               const std::atomic<bool>& stop, std::string& error) {
    auto reader = storage.open(path, error); if (!reader) return false;
    Sha256 hash; char buffer[65536]; std::uint64_t total = 0;
    for (;;) {
        if (stop) { error = "archive verification stopped"; return false; }
        const long n = reader->read(buffer, sizeof buffer);
        if (n < 0) { error = "archive file read failed"; return false; }
        if (!n) break;
        total += static_cast<std::uint64_t>(n); if (total > size) { error = "archive file size changed"; return false; }
        hash.add(buffer, static_cast<std::size_t>(n));
    }
    if (total != size || hash.hex() != expected) { error = "archive hash or size verification failed"; return false; }
    return true;
}
bool tree(store::Store& storage, const std::string& root, const std::string& prefix, std::set<std::string>& names, unsigned depth, std::string& error) {
    std::vector<fs::Entry> entries;
    if (depth > 10 || !storage.list(fs::join(root, prefix), entries)) { error = "archive directory unreadable"; return false; }
    for (const auto& entry : entries) {
        if (!saves::valid_save_component(entry.name)) { error = "invalid archive entry"; return false; }
        const auto path = prefix.empty() ? entry.name : fs::join(prefix, entry.name);
        if (entry.dir) { if (!tree(storage, root, path, names, depth + 1, error)) return false; }
        else if (!names.insert(path).second) { error = "duplicate archive entry"; return false; }
    }
    return true;
}
bool copy_file(store::Store& storage, const std::string& from, const std::string& to, const std::atomic<bool>& stop, std::string& error) {
    auto source = storage.open(from, error); auto destination = storage.create(to, error);
    if (!source || !destination) return false;
    char buffer[65536];
    for (;;) {
        if (stop) { destination->abort(); error = "archive upload stopped"; return false; }
        const long n = source->read(buffer, sizeof buffer);
        if (n < 0) { destination->abort(); error = "archive upload source unreadable"; return false; }
        if (!n) break;
        if (!destination->write(buffer, static_cast<std::size_t>(n))) { destination->abort(); error = "archive upload failed"; return false; }
    }
    return destination->commit(error);
}
}  // namespace

bool archive_path(const std::string& path, const std::string& root) {
    return root.size() > 1 && root.front() == '/' && relative(root.substr(1)) && path.starts_with(root + "/") && relative(path.substr(root.size() + 1));
}
bool archive_bytes(store::Store& storage, const Json& reference, std::uint64_t& bytes, std::string& error) {
    bytes = 0; std::string text; Json manifest;
    if (!content_hash(reference["archive_sha256"].as_string()) ||
        !storage.read_small(fs::join(reference["path"].as_string(), "manifest.json"), text, 16u << 20) ||
        digest(text) != reference["archive_sha256"].as_string() || !Json::parse(text, manifest) ||
        !manifest["files"].is_array() || !manifest["files"].size()) { error = "archive size inventory unavailable"; return false; }
    for (const auto& file : manifest["files"].items()) {
        const auto size = file["size"].as_number(-1);
        if (!file["size"].is_number() || size < 0 || size > static_cast<double>((1ull << 50) - bytes) || size != static_cast<double>(file["size"].as_int(-1))) {
            error = "archive size inventory invalid or too large"; return false;
        }
        bytes += static_cast<std::uint64_t>(file["size"].as_int());
    }
    return true;
}
bool verify_archive(store::Store& storage, const Json& reference, const std::atomic<bool>& stop, std::string& error) {
    const auto path = reference["path"].as_string();
    std::string text, completion; Json manifest; fs::Entry complete;
    if (!sync_profiles::valid_user(reference["source_user_id"].as_string()) || !opaque_id(reference["console_id"].as_string()) ||
        !content_hash(reference["archive_sha256"].as_string()) || !storage.stat(fs::join(path, "complete"), complete) || complete.dir ||
        !storage.read_small(fs::join(path, "manifest.json"), text, 16u << 20) || digest(text) != reference["archive_sha256"].as_string() || !Json::parse(text, manifest) ||
        !storage.read_small(fs::join(path, "complete"), completion, 256) || completion != digest(manifest.dump()) + "\n") {
        error = "archive manifest or completion verification failed"; return false;
    }
    saves::SaveSource selected;
    if (reference["absent"].as_bool()) {
        if (manifest["format"].as_string() != "pbc-native-absence" || manifest["version"].as_int() != 1 ||
            manifest["user_id"].as_string() != reference["source_user_id"].as_string() || manifest["title_id"].as_string() != reference["title_id"].as_string() ||
            manifest["platform"].as_string() != reference["platform"].as_string() || !manifest["database_rows"].is_array() || manifest["database_rows"].size() != 0) {
            error = "absence archive does not prove the selected receiving save was absent"; return false;
        }
    } else if (manifest["format"].as_string() != "pbck" || manifest["version"].as_number(-1) != 2 || !saves::select_save_source(manifest, reference["source_user_id"].as_string(), reference["title_id"].as_string(), selected, error) ||
               selected.platform != (reference["platform"].as_string() == "PS4" ? "ps4" : "ps5")) return false;
    if (!manifest["files"].is_array() || !manifest["files"].size()) { error = "archive file inventory empty"; return false; }
    std::set<std::string> expected{"manifest.json", "complete"};
    for (const auto& file : manifest["files"].items()) {
        const std::string name = reference["absent"].as_bool() ? file["path"].as_string() : "data/" + file["path"].as_string();
        if ((!reference["absent"].as_bool() && file["stored"].as_string() != name) || !relative(name) || !expected.insert(name).second || !content_hash(file["sha256"].as_string()) || !file["size"].is_number() || file["size"].as_number(-1) < 0 || file["size"].as_number() > static_cast<double>(1ull << 50) ||
            file["size"].as_number() != static_cast<double>(file["size"].as_int()) ||
            !file_hash(storage, fs::join(path, name), file["sha256"].as_string(), static_cast<std::uint64_t>(file["size"].as_int()), stop, error)) {
            if (error.empty()) error = "invalid archive file inventory";
            return false;
        }
    }
    if (!reference["absent"].as_bool()) {
        unsigned images = 0;
        for (const auto& path : expected) if (path.starts_with(selected.images + "/") && std::string(fs::basename(path)).starts_with("sdimg_") &&
            !std::string(fs::basename(path)).starts_with("sdimg_sce_bu_")) {
            ++images;
            const auto name = std::string(fs::basename(path));
            if (selected.platform == "ps4" && !expected.count(fs::join(std::string(fs::dirname(path)), name.substr(6) + ".bin"))) { error = "PS4 archive sealed key missing"; return false; }
        }
        if (!images || !content_hash(reference["fingerprint"].as_string()) || reference["fingerprint_version"].as_number(-1) != fingerprint_version) { error = "archive has no complete selected save images"; return false; }
    }
    std::set<std::string> actual;
    if (!tree(storage, path, "", actual, 0, error) || actual != expected) { if (error.empty()) error = "archive contains missing or unexpected files"; return false; }
    return true;
}
bool copy_archive(store::Store& storage, const Json& source, const std::string& destination,
                  const std::atomic<bool>& stop, Json& result, std::string& error) {
    if (!verify_archive(storage, source, stop, error)) return false;
    const auto parent = std::string(fs::dirname(destination));
    std::vector<fs::Entry> siblings;
    if (!storage.mkdirs(parent) || !storage.list(parent, siblings)) { error = "depot archive parent unavailable"; return false; }
    for (const auto& sibling : siblings) if (sibling.name == fs::basename(destination)) { error = "depot archive already exists; immutable history preserved"; return false; }
    std::string text; Json manifest;
    if (!storage.read_small(fs::join(source["path"].as_string(), "manifest.json"), text, 16u << 20) || digest(text) != source["archive_sha256"].as_string() || !Json::parse(text, manifest)) return false;
    std::uint64_t bytes = 0;
    for (const auto& file : manifest["files"].items()) {
        const auto size = file["size"].as_int(-1);
        if (size < 0 || static_cast<std::uint64_t>(size) > (1ull << 50) - bytes) { error = "archive size limit exceeded"; return false; }
        bytes += static_cast<std::uint64_t>(size);
    }
    fs::Space space;
    if (!storage.space(parent, space) || space.free < bytes + (1ull << 30)) { error = "insufficient or unknown depot archive space"; return false; }
    if (!storage.mkdirs(destination)) return false;
    std::set<std::string> names;
    if (!tree(storage, source["path"].as_string(), "", names, 0, error)) return false;
    names.erase("complete");
    for (const auto& name : names) {
        if (!storage.mkdirs(std::string(fs::dirname(fs::join(destination, name)))) ||
            !copy_file(storage, fs::join(source["path"].as_string(), name), fs::join(destination, name), stop, error)) return false;
    }
    if (!copy_file(storage, fs::join(source["path"].as_string(), "complete"), fs::join(destination, "complete"), stop, error)) { error = "depot archive completion marker failed"; return false; }
    result = source; result.set("path", destination);
    return verify_archive(storage, result, stop, error);
}

}  // namespace pbc::native_sync
