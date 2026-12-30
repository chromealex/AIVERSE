#!/usr/bin/env bash
# Focused host checks for the Android runtime (Mac). Build artifacts stay on the designated volume.
set -euo pipefail
source tools/env/build_volume.sh
volume=$(aiverse_build_volume)
test -d "$volume/AIVERSE-builds" && test -w "$volume" || exit 1
out="$volume/AIVERSE-builds/android-startup-522/host"
mkdir -p "$out/tmp"
export TMPDIR="$out/tmp"
for name in android_input_watchdog gl_program_build_pool android_surface_recovery android_startup_trace android_gpu_exit; do
    clang++ -std=c++20 -O1 -DNDEBUG -I. -fmodules-cache-path="$out/modules" "tests/$name.cpp" -o "$out/$name"
    (cd "$out" && "./$name")
    echo "$name PASS"
done
lua tests/android_startup.lua
