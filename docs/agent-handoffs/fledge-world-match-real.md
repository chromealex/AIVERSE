# Native match transfer in both numeric modes

Implementation c955c9acfd.

Base `c9caa848c3`. The float build failed in `engine/game/fledge/MatchSession.cpp` when a non-template branch tried to cast FloatReal to Fixed. Navigation in `engine/game/fledge/MatchCrossing.cpp` also specialized the adapters for Fixed even when the path queue and search stored FloatReal.

The existing session now transfers the 64 bits of Real in either direction with `std::bit_cast`. This preserves the sign bit of negative zero. Checksums still use the existing numeric normalization. Both directions of the navigation adapters use Real for paths, searches, marks, doors and stops. No new boundary was added.

`tests/fledge/match_numbers.cpp` exercises the signed word and vector API with fractional, negative and large coordinates and a value with only its high bit set. Link with the native headless target's libraries in each numeric mode. For the existing deterministic build the test linked fresh objects of both changed sources.

The separate float configuration built the native `nemi_headless` target with Debug, `-O0 -g0` and four jobs on macOS. The new native test exited 0 in deterministic and float modes. The feature gate reported zero errors and the diff check passed. Before integration `python3 tools/fledge/progress.py` reports 31.3% moved and 55.4% written.

Next use the two native libraries for the `tools/fledge/compare_match/old_match.cpp` oracle on heat and liquids.
