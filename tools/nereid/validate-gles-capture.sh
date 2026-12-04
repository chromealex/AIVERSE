#!/usr/bin/env bash
# Real Linux EGL/GLES validation. No mock driver and no automatic GPU approval.
# Use LIBGL_ALWAYS_SOFTWARE=1 for Mesa CI; unset it on an actual GLES host.
set -Eeuo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
BUILD="${AIVERSE_NEREID_GLES_BUILD_DIR:-build/nereid-gles-capture}"
if [[ "$BUILD" != /* ]]; then BUILD="$ROOT/$BUILD"; fi
JOBS="${AIVERSE_NEREID_GLES_JOBS:-3}"
[[ "$JOBS" =~ ^[1-9][0-9]*$ ]] || { echo "invalid build jobs" >&2; exit 2; }
LOG="$BUILD/acceptance"
mkdir -p "$LOG"
: > "$LOG/summary.txt"
export EGL_PLATFORM="${EGL_PLATFORM:-surfaceless}"
{
    git rev-parse HEAD
    git status --short
    printf 'EGL_PLATFORM=%s\nLIBGL_ALWAYS_SOFTWARE=%s\n' "$EGL_PLATFORM" "${LIBGL_ALWAYS_SOFTWARE:-unset}"
    uname -a
    cmake --version
    c++ --version
} > "$LOG/context.txt"

run_stage() {
    local name="$1" rc
    shift
    echo "=== $name ==="
    set +e
    "$@" 2>&1 | tee "$LOG/$name.log"
    rc=${PIPESTATUS[0]}
    set -e
    printf '%s exit=%d\n' "$name" "$rc" | tee -a "$LOG/summary.txt"
    return "$rc"
}

run_stage python-self-test python3 tests/render/verify_nereid_ocean_lod.py --self-test
run_stage governor-visual-self-test python3 tests/render/verify_nereid_governor_transition.py --self-test
run_stage configure cmake -S . -B "$BUILD" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release -DAIVERSE_BUILD_TESTS=ON \
    -DAIVERSE_GLES_CAPTURE_GPU_TESTS=ON -DAIVERSE_BUILD_RENDERBENCH=ON \
    -DAIVERSE_BUILD_EDITOR=OFF -DAIVERSE_BUILD_TOOLS=OFF \
    -DAIVERSE_BUILD_HEADLESS=OFF -DAIVERSE_BUILD_SERVER=OFF
# Build and run each gate independently, preserving failures rather than
# suppressing the RHI result when a later full renderer compilation fails.
failed=0
for spec in \
    'aiverse_scene_capture_cache_policy_test:scene_capture_cache_policy' \
    'aiverse_nereid_ripple_index_test:nereid_ripple_index' \
    'aiverse_nereid_ripple_atlas_test:nereid_ripple_atlas' \
    'aiverse_nereid_ripple_scheduler_test:nereid_ripple_scheduler' \
    'aiverse_nereid_ripple_feedback_test:nereid_ripple_feedback' \
    'aiverse_nereid_water_governor_test:nereid_water_governor' \
    'aiverse_nereid_gles_ripple_gpu_cull_test:nereid_gles_ripple_gpu_cull' \
    'aiverse_nereid_gles_ripple_selection_test:nereid_gles_ripple_selection' \
    'aiverse_ecs_nereid_review_fixes_test:ecs_nereid_review_fixes_test' \
    'aiverse_gles_capture_transfer_test:gles_capture_transfer' \
    'aiverse_nereid_gles_refraction_reuse_test:nereid_gles_refraction_reuse' \
    'aiverse_nereid_gles_wake_budget_test:nereid_gles_wake_budget' \
    'aiverse_nereid_gles_refraction_reuse_test:nereid_gles_wake_budget_image' \
    'aiverse_nereid_gles_foam_lod_test:nereid_gles_foam_lod' \
    'aiverse_nereid_gles_refraction_reuse_test:nereid_gles_foam_lod_image' \
    'aiverse_nereid_gles_ripple_lod_test:nereid_gles_ripple_lod' \
    'aiverse_nereid_gles_refraction_reuse_test:nereid_gles_ripple_lod_image' \
    'aiverse_ecs_nereid_renderer_contract_test:ecs_nereid_renderer_contract_test' \
    'aiverse_gles_capture_lens_prisma_test:gles_capture_lens_prisma'; do
    target="${spec%%:*}"
    name="${spec#*:}"
    if run_stage "build-$name" cmake --build "$BUILD" --parallel "$JOBS" --target "$target"; then
        if ! run_stage "ctest-$name" ctest --test-dir "$BUILD" --output-on-failure --no-tests=error -V -R "^$name$"; then
            failed=1
        fi
    else
        failed=1
    fi
done
# Compile the actual renderbench telemetry path, even if an earlier test failed.
if run_stage build-renderbench cmake --build "$BUILD" --parallel "$JOBS" --target aiverse_renderbench; then
    # Unlike the direct EGL CTest fixtures, renderbench uses the native X11
    # window/event loop. Mesa EGL must use X11 for this one subprocess.
    if [[ -z "${DISPLAY:-}" ]]; then
        if ! command -v xvfb-run >/dev/null; then
            echo "renderbench visual gate requires Xvfb (or a real DISPLAY)" >&2; failed=1
        elif ! run_stage governor-transition-capture xvfb-run -a env EGL_PLATFORM=x11 AIVERSE_GL=gles AIVERSE_GFX=gl python3 tests/render/verify_nereid_governor_transition.py "$BUILD/aiverse_renderbench" "$LOG/governor-transition" --mode fade; then failed=1; fi
    elif ! run_stage governor-transition-capture env EGL_PLATFORM=x11 AIVERSE_GL=gles AIVERSE_GFX=gl python3 tests/render/verify_nereid_governor_transition.py "$BUILD/aiverse_renderbench" "$LOG/governor-transition" --mode fade; then failed=1; fi
else
    failed=1
fi
if ! run_stage skill-catalog python3 tools/skills/catalog.py check; then failed=1; fi
if (( failed )); then
    echo "FAIL native GLES capture validation; inspect $LOG" >&2
    exit 1
fi
echo "PASS native GLES capture validation; physical GPU profiling remains separate"
