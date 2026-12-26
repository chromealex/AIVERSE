#!/usr/bin/env bash
# package.sh OUT: makes the npm package from a built folder of build.sh. Publishing it is the owner's step: cd OUT/package && npm publish --access public
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
out=$(cd "${1:?Pass the folder made by build.sh}" && pwd)
version=$(grep -oE 'version: "[0-9.]+"' "$out/aiverse.js" | head -1 | grep -oE '[0-9.]+')
mkdir -p "$out/package"
cp "$out/aiverse.js" "$out/THIRD_PARTY_NOTICES.txt" "$here/../../LICENSE" "$out/package/"
cp "$here/../../skills/workflow/aiverse-artifact/SKILL.md" "$out/package/README.md"
cat > "$out/package/package.json" <<JSON
{
  "name": "${AIVERSE_NPM_NAME:-aiverse-play}",
  "version": "$version",
  "description": "The AIVERSE game engine for one web page: 3D picture, physics, sound and input behind AIVERSE.play({...})",
  "main": "aiverse.js",
  "files": ["aiverse.js", "THIRD_PARTY_NOTICES.txt", "LICENSE", "README.md"],
  "license": "MIT",
  "repository": "github:chromealex/aiverse",
  "keywords": ["game", "engine", "3d", "webgl", "physics", "wasm"]
}
JSON
(cd "$out/package" && npm pack --dry-run)
