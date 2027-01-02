#!/usr/bin/env bash
# Focused host checks for the Android runtime (Mac). Build artifacts stay on the designated volume.
set -euo pipefail
source tools/env/build_volume.sh
volume=$(nemi_build_volume)
test -d "$volume/AIVERSE-builds" && test -w "$volume" || exit 1
out="$volume/AIVERSE-builds/android-startup-522/host"
mkdir -p "$out/tmp"
export TMPDIR="$out/tmp"
for name in android_surface_recovery android_startup_trace android_gpu_exit; do
    clang++ -std=c++20 -O1 -DNDEBUG -I. -fmodules-cache-path="$out/modules" "tests/$name.cpp" -o "$out/$name"
    (cd "$out" && "./$name")
    echo "$name PASS"
done
# The GL queue now lives in Fledge. The watchdog and Lua adapter use
# engine code as well, so exercise the actual linked targets.
(cd engine/gfx/gl/fledge && "${FLEDGE:-fledge}" test opengl/build_queue.fdg)
bin=${NEMI_ANDROID_HOST_BIN:-}
if [[ -z "$bin" ]]; then
    bin="$out/cmake"
    cmake -S . -B "$bin" -DNEMI_BUILD_TESTS=ON
    cmake --build "$bin" --target nemi_android_input_watchdog nemi_fledge_game_menus_tests --parallel "${NEMI_JOBS:-2}"
fi
"$bin/nemi_android_input_watchdog"
echo "android_input_watchdog PASS"
"$bin/nemi_fledge_game_menus_tests" --android-startup
