# Quaternion parity on Apple arm64

Implementation 02d1d3e4f4.

Base e6a55d4238. The earlier unqualified floating reference failed locally.
tests/fledge/compare/old_sums/quaternions.cpp reproduces the 20,000
inputs and all operations with engine/core/FixedQuaternion.h. Build with
C++20, -I., -ffp-contract=off, -fno-fast-math and NEMI_NUMERIC_FLOAT=0
or 1. Link engine/core/Fixed.cpp and engine/core/FixedMath.cpp. Omitting
them failed to link the fixed operations.

Fixed still ends at 11568479206638192706. On this Mac an optimized C++
build combined sine and cosine into __sincos_stret and ended at
3656251994676111364. Both -O0 and -O2 -fno-builtin-sin -fno-builtin-cos
kept separate calls, as the Fledge release executable does. The latter
matches all four checkpoints, ending at 10649940998246973171. Verified
the imported symbols with nm. Do not assume identical floating sums for
combined and separate math calls. Other targets keep their prior reference.

Fledge test passed 5/5 both with and without --feature float. Also built
a release program to evaluate _all and verified its four sums. This
changes only tests. Next isolate the outstanding road_view failure.
