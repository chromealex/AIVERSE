set -e
bash tools/fledge/object.sh "${TMPDIR:-/tmp}/bs_fdg.o"
c++ -std=c++20 -Wall -Wextra -Werror -I. tests/build/build-size/settings.cpp engine/data/Json.cpp engine/core/Fixed.cpp "${TMPDIR:-/tmp}/bs_fdg.o" -o "${TMPDIR:-/tmp}/bs_settings"
"${TMPDIR:-/tmp}/bs_settings"
for defs in "" "-DNEMI_STRIP_FOREIGN_SHADERS=1"; do
  c++ -std=c++20 -Wall -Wextra -Werror -I. $defs tests/build/build-size/msl_gate.cpp -o "${TMPDIR:-/tmp}/bs_msl_gate"
  "${TMPDIR:-/tmp}/bs_msl_gate"
done
python3 tests/build/build-size/msl_skipped_directives.py
