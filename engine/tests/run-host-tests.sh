#!/bin/sh
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
build_dir=$(mktemp -d "${TMPDIR:-/tmp}/pbc-sync-tests.XXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT HUP INT TERM

sanitizers=""
if [ "${SANITIZE:-0}" = 1 ]; then
    sanitizers="-fsanitize=address,undefined -fno-omit-frame-pointer"
fi
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -g $sanitizers \
    -I"$root/engine/src" \
    "$root/engine/tests/sync_profiles_test.cpp" \
    "$root/engine/src/sync_profiles.cpp" \
    "$root/engine/src/core/json.cpp" \
    -o "$build_dir/sync_profiles_test"
"$build_dir/sync_profiles_test"
