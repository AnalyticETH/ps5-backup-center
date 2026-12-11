#pragma once

#include "core/json.hpp"

namespace pbc::tasks {

inline bool restore_requires_reconciliation(const Json& request) {
    return !request["check_only"].as_bool();
}

inline bool interrupted_restore(const Json& request, std::int64_t started, const std::string& state) {
    return restore_requires_reconciliation(request) && started != 0 && state != "done";
}

}  // namespace pbc::tasks
