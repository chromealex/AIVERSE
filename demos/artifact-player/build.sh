#!/usr/bin/env bash
# build.sh PACKAGE OUT: the page with the sample games around the engine file of the npm package.
# PACKAGE: the unpacked package aiverse-play (npm pack aiverse-play), or a folder made by apps/artifact/build.sh.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
package=$(cd "${1:?Pass the folder with aiverse.js}" && pwd)
mkdir -p "${2:?Pass the output directory}"
cp "$package/aiverse.js" "$package/THIRD_PARTY_NOTICES.txt" "$here/index.html" "$here"/../../apps/artifact/games/*.html "$2/"
