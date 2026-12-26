#!/usr/bin/env bash
# Dedicated Mac gate; never fall back to internal storage.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
. "$root/tools/env/build_volume.sh"
drive="$(nemi_build_volume || true)"
if [[ -z "$drive" || ! -d "$drive" || ! -w "$drive" ]] || ! mount | grep -F " on $drive (" >/dev/null; then
    echo "ERROR: build volume (BUILD_VOLUME) not mounted/writable; no build attempted" >&2
    exit 2
fi
sha="$(git -C "$root" rev-parse HEAD)"
build="$drive/AIVERSE-builds/caverns-stage59/$sha"
mkdir -p "$build/tmp" "$build/modules"
export TMPDIR="$build/tmp"
export CLANG_MODULE_CACHE_PATH="$build/modules"
git -C "$root" status --short | tee "$build/working-tree.txt"
printf '%s\n' "$sha" > "$build/provenance.txt"
cmake -S "$root" -B "$build" -DCMAKE_BUILD_TYPE=Debug \
    -DNEMI_ENABLE_PHYSICS=ON -DNEMI_BUILD_TESTS=ON \
    -DNEMI_BUILD_EDITOR=OFF -DNEMI_BUILD_STUDIO_HTML5=OFF \
    -DNEMI_FETCH_TEMPLATES=OFF -DNEMI_BUILD_CAVERNS_PLANET_DEMO=ON \
    -DNEMI_CAVERNS_PLANET_DEMO_SMOKE=ON 2>&1 | tee "$build/configure.log"
ctest --test-dir "$build" -N > "$build/inventory.txt"
for scenario in chamber portal swim moving_restore portal_restore swim_restore; do
    grep -q "terraweave_caverns_demo_$scenario" "$build/inventory.txt"
done
bash "$root/run-tests.sh" --build-dir "$build" --filter caverns --jobs "${NEMI_CAVERNS_JOBS:-4}"
