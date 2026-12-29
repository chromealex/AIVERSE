# Read by the other scripts. PACKAGE: packages/box3d of a checkout of chromealex/fledge; FLEDGE: its compiler; WORK: where everything is built
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd); ROOT=$(cd "$HERE/../../.." && pwd)
: "${PACKAGE:?folder packages/box3d of chromealex/fledge}"; : "${FLEDGE:=fledge}"; WORK=${WORK:-$ROOT/build/box3d-compare}
PACKAGE=$(cd "$PACKAGE" && pwd); B=$ROOT/third_party/box3d; mkdir -p "$WORK/pkg" "$WORK/t"; export HERE ROOT PACKAGE FLEDGE WORK B; cd "$WORK"
