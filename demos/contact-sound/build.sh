#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT. The build must be configured with -DNEMI_ENABLE_PHYSICS=ON.
set -euo pipefail
ninja -C "$1" nemi_contact_sound
export DEMO_LIBS="libnemi_contact_sound.a engine/physics/libnemi_physics.a engine/physics/box3d/src/libbox3d.a"
exec bash "$(dirname "$0")/../shared/build.sh" contact-sound "$@"
