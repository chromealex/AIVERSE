#!/usr/bin/env bash
# Focused native Metal acceptance. Use an existing dedicated build tree or
# configure a new one under the designated external build volume.
set -Eeuo pipefail
die(){ printf 'NEREID Metal: %s\n' "$1" >&2; exit 2; }
[[ "$(uname -s)" == Darwin ]] || die "requires a native macOS host"
[[ -n "${BUILD_VOLUME:-}" && -d "$BUILD_VOLUME" && -w "$BUILD_VOLUME" ]] || die "set BUILD_VOLUME to the writable mounted build volume"
# Refuse an ordinary directory on the system disk posing as the build volume.
VOLUME_REAL="$(cd "$BUILD_VOLUME" && pwd -P)"
mount | grep -F " on $VOLUME_REAL (" >/dev/null || die "BUILD_VOLUME is not a mounted volume"
[[ -n "${BUILD_ROOT:-}" ]] || die "set BUILD_ROOT under BUILD_VOLUME"
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd -P)"
cd "$ROOT"
BUILD="${AIVERSE_NEREID_BUILD_DIR:-$BUILD_ROOT/nereid-governor-metal}"
case "$BUILD/" in /*/../*|/*/./*) die "use a normalized build directory";; esac
case "$BUILD/" in "$VOLUME_REAL/"*) ;; *) die "build directory must be under BUILD_VOLUME";; esac
# Resolve the nearest existing parent before creating a directory.
parent="$BUILD"
while [[ ! -e "$parent" ]]; do parent="$(dirname "$parent")"; done
parent="$(cd "$parent" && pwd -P)"
case "$parent/" in "$VOLUME_REAL/"*) ;; *) die "build directory resolves outside BUILD_VOLUME";; esac
mkdir -p "$BUILD"
BUILD="$(cd "$BUILD" && pwd -P)"
case "$BUILD/" in "$VOLUME_REAL/"*) ;; *) die "build directory resolves outside BUILD_VOLUME";; esac
JOBS="${AIVERSE_NEREID_JOBS:-4}"
[[ "$JOBS" =~ ^[1-9][0-9]*$ ]] || die "invalid job count"
LOG="$BUILD/nereid-metal-acceptance"
mkdir -p "$LOG"
git rev-parse HEAD > "$LOG/commit.txt"
git status --porcelain > "$LOG/worktree-status.txt"
: > "$LOG/summary.txt"
run_stage(){
    local label="$1" rc
    shift
    set +e
    "$@" 2>&1 | tee "$LOG/$label.log"
    rc=${PIPESTATUS[0]}
    set -e
    printf '%s exit=%d\n' "$label" "$rc" | tee -a "$LOG/summary.txt"
    return "$rc"
}
run_stage configure cmake -S . -B "$BUILD" -DCMAKE_BUILD_TYPE=Release \
    -DAIVERSE_BUILD_TESTS=ON -DAIVERSE_BUILD_RENDERBENCH=ON \
    -DAIVERSE_BUILD_EDITOR=OFF -DAIVERSE_BUILD_TOOLS=OFF \
    -DAIVERSE_BUILD_HEADLESS=OFF -DAIVERSE_BUILD_SERVER=OFF
run_stage build cmake --build "$BUILD" --config Release --parallel "$JOBS" --target aiverse_renderbench
run_stage native-metal ctest --test-dir "$BUILD" -C Release --output-on-failure --no-tests=error -R '^nereid_governor_metal_dual$'
printf 'PASS NEREID native Metal dual acceptance. Merged-tree Mac quick gate remains separate.\n'
