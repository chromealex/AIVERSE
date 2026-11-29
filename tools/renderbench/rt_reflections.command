#!/bin/bash
# Ray-traced reflections (PRISMA rayTracedReflections) on a Mac (Metal) or Linux (Vulkan): builds
# aiverse_renderbench on KINGSTON (macOS) and captures a scene in every reflection mode.
#   tools/renderbench/rt_reflections.command                    built-in scene (metal floor, objects,
#                                                               an emissive panel behind the camera)
#   tools/renderbench/rt_reflections.command <scene.json>       any renderbench scene
#   tools/renderbench/rt_reflections.command <scene.json> full  one mode: off|ssr|hybrid|full
#   RT_PREVIEW=30 tools/renderbench/rt_reflections.command <scene.json> hybrid   live window for 30 s
#   RT_JSON='{"maxRoughness":0.7,"shadowRays":true}' ...       extra rayTracedReflections parameters
#   RT_PROFILE=full ...                                         renderbench profile (museum scenes use full)
# Modes rewrite only the scene's PRISMA effects (renderbench --rt-reflections): off = no SSR/RT,
# ssr = screenSpaceReflections (surface G-buffer), hybrid = SSR + rayTracedReflections hybrid,
# full = rayTracedReflections full. Captures + reports go to $OUT/captures (printed at the end);
# grid.png puts off / ssr / hybrid / full side by side when Python Pillow is available.
# Linux: run under a display (xvfb-run -a ...), Vulkan with VK_KHR_ray_query (lavapipe works).
set -u
SRC="$(cd "$(dirname "$0")/../.." && pwd)"
SCENE_IN="${1:-}"
MODES="${2:-all}"
[ "$MODES" = all ] && MODES="off ssr hybrid full"

if [ "$(uname)" = Darwin ]; then
  K=""
  for v in "/Volumes/KINGSTON" "/Volumes/KINGSTON 1"; do
    if [ -d "$v" ] && [ -w "$v" ]; then K="$v"; break; fi
  done
  if [ -z "$K" ]; then echo "KINGSTON is not mounted or not writable - stopping (no internal-disk fallback)."; exit 1; fi
  OUT="$K/AIVERSE-builds/rt-reflections"
else
  OUT="${RT_OUT:-$SRC/build/rt-reflections}"
  export AIVERSE_GFX="${AIVERSE_GFX:-vulkan}"
fi
BUILD="${RT_BUILD:-$OUT/renderbench-release}"   # RT_BUILD: reuse an existing build tree
CAP="$OUT/captures"
mkdir -p "$OUT/tmp" "$CAP"
export TMPDIR="$OUT/tmp"
echo "=== $(date) source $(git -C "$SRC" rev-parse --short HEAD) modes: $MODES"

GEN=(); command -v ninja >/dev/null 2>&1 && GEN=(-G Ninja)
if [ ! -f "$BUILD/CMakeCache.txt" ]; then
  cmake -S "$SRC" -B "$BUILD" "${GEN[@]}" -DCMAKE_BUILD_TYPE=Release -DAIVERSE_BUILD_RENDERBENCH=ON \
    -DAIVERSE_BUILD_TESTS=ON || exit 1
fi
cmake --build "$BUILD" --config Release --target aiverse_renderbench aiverse_rt_reflections_params_test || exit 1
BENCH="$BUILD/aiverse_renderbench"; [ -x "$BENCH" ] || BENCH="$BUILD/Release/aiverse_renderbench"
PARAMS="$BUILD/aiverse_rt_reflections_params_test"; [ -x "$PARAMS" ] || PARAMS="$BUILD/Release/aiverse_rt_reflections_params_test"
"$PARAMS" 2>&1 | tail -1 || true

if [ -z "$SCENE_IN" ]; then   # built-in scene (procedural glTF, no external assets)
  python3 "$SRC/tools/renderbench/rt_reflections_scene.py" "$OUT/scene" off >/dev/null || exit 1
  SCENE_IN="$OUT/scene/scene-off.json"
fi

status=0
for mode in $MODES; do
  ARGS=(--scene "$SCENE_IN" --camera "${RT_CAMERA:-0}" --rt-reflections "$mode")
  [ -n "${RT_PROFILE:-}" ] && ARGS+=(--profile "$RT_PROFILE")
  [ -n "${RT_JSON:-}" ] && ARGS+=(--rt-reflections-json "$RT_JSON")
  if [ -n "${RT_PREVIEW:-}" ]; then
    AIVERSE_BENCH_QUICK=1 "$BENCH" "${ARGS[@]}" --preview-seconds "$RT_PREVIEW" --warmup 5 --samples 1 \
      --output "$CAP/rt-reflections-$mode.json" || status=1
  else
    AIVERSE_BENCH_QUICK=1 "$BENCH" "${ARGS[@]}" --warmup 12 --samples 3 \
      --output "$CAP/rt-reflections-$mode.json" --capture "$CAP/rt-reflections-$mode.ppm" || status=1
    if command -v sips >/dev/null 2>&1 && [ -f "$CAP/rt-reflections-$mode.ppm" ]; then
      sips -s format png "$CAP/rt-reflections-$mode.ppm" --out "$CAP/rt-reflections-$mode.png" >/dev/null 2>&1 || true
    fi
  fi
  python3 - "$CAP/rt-reflections-$mode.json" "$mode" <<'PY' || status=1
import json, sys
r = json.load(open(sys.argv[1])); mode = sys.argv[2]
rt = r.get("rtReflections", {}); sc = r.get("rayTracing", {})
print(f"{mode:6s} complete: {r.get('complete')} {r.get('error') or ''}| traced: {rt.get('traced')} hybrid: {rt.get('hybrid')}"
      f" temporal: {rt.get('temporal')} image: {rt.get('width')}x{rt.get('height')} instances: {rt.get('instances')}"
      f" reason: '{rt.get('reason', '')}' | TLAS instances: {sc.get('instances')} BLAS: {sc.get('blasCached')}")
ok = bool(r.get("complete")) and (mode in ("off", "ssr") or bool(rt.get("traced")))
sys.exit(0 if ok else 1)
PY
done
python3 - "$CAP" <<'PY' 2>/dev/null || true
import os, sys
from PIL import Image
cap = sys.argv[1]
ims = [Image.open(os.path.join(cap, f"rt-reflections-{m}.ppm")) for m in ("off", "ssr", "hybrid", "full")
       if os.path.exists(os.path.join(cap, f"rt-reflections-{m}.ppm"))]
if len(ims) == 4:
    w, h = ims[0].size
    grid = Image.new("RGB", (w * 2, h * 2))
    for i, im in enumerate(ims): grid.paste(im, ((i % 2) * w, (i // 2) * h))
    grid.save(os.path.join(cap, "rt-reflections-grid.png")); print("grid:", os.path.join(cap, "rt-reflections-grid.png"))
PY
echo "captures: $CAP"
exit $status
