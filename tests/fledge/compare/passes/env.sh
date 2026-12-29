# Where the comparisons work. Set WORK to a folder with about 3 GB; everything else follows from it.
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO=$(cd "$HERE" && git rev-parse --show-toplevel)
: "${WORK:?set WORK to an empty folder for the old engine, its libraries and the programs}"
OLD=${OLD:-$WORK/old}
OLD_COMMIT=${OLD_COMMIT:-2ba4f1a358} # the last one whose generated files fit and whose Renderer3D*, Model.h and ModelDraw.h are as they were
FLEDGE=${FLEDGE:-fledge}
BUILD=${BUILD:-$WORK/build} # only for the older scripts: a CMake build of the engine with its libnemi_*.a
export HERE REPO WORK OLD BUILD FLEDGE
mkdir -p "$WORK"
