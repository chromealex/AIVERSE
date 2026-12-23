#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT. The build must be configured with -DAIVERSE_ENABLE_PHYSICS=ON.
set -euo pipefail
ninja -C "$1" aiverse_contact_sound
export DEMO_LIBS="libaiverse_contact_sound.a engine/physics/libaiverse_physics.a engine/physics/box3d/src/libbox3d.a"
exec bash "$(dirname "$0")/../shared/build.sh" contact-sound "$@"
