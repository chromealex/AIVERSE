#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT
exec bash "$(dirname "$0")/../shared/build.sh" mechanic-composer "$@"
