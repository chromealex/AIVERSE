# Paired Gather distribution

Base 0bfcd91803, plan 9190cf0ad4, implementation 1fd740d88a. Last shared measurement was 31.4% switched and 58.6% written.

A generic source distribution may also contain `apps/headless/fledge/distribution/<platform>-<arch>-<mode>-community` and an adjacent `<platform>-<arch>-<mode>-community.sha256` for the raw Gather manifest. The trust boundary remains the engine source distribution. A checksum does not authenticate its producer. No download or project directory search occurs.

The community block in `CMakeLists.txt` and the small fixture in `tests/tools/fledge_headless_targets` call the same selection code. `apps/headless/fledge/Community.cmake` reuses the selected distribution from Default.cmake. An explicit community kit still wins. An explicit game kit never opts into sibling discovery. With no valid community selection the ordinary native fallback remains available. The C-only game build has no community target. Existing platform checks, Linux opt-in, protection and hot reload exclusions remain intact.

## Checks

Earlier local game and community kits failed verification due to obsolete manifest structure and changed inputs. Created a fresh generic kit and a fresh `--app community` kit at this base, macOS arm64 deterministic. Ran the following on the designated build volume.

- `python3 -B tests/tools/fledge_headless_kit_auto.py "$COMMUNITY" --community --arch arm64 --mode deterministic` passed the explicit selection matrix.
- `python3 -B tests/tools/fledge_community_distribution.py "$GAME" "$COMMUNITY" --arch arm64 --mode deterministic --compile` passed. The new CTest runs the selection and tamper checks without recompiling. One cache covered missing, malformed, wrong and linked pins, a linked kit, explicit overrides, OFF and protected builds. The actual build check rejected a changed manifest with restored timestamp and a changed program. The selected Release target built from C and passed the local job and replay suite.
- `python3 -B tests/tools/fledge_community_host.py "$PAIRED_HOST" "$NATIVE_HOST" --numeric-mode deterministic` passed against the existing arm64 C++ CommunityLlmHost.cpp build, including cross-playback and refusal checks. No external provider was used.

Next verify packaging both kits in a release ZIP. No changes here to release tools. Linux, Intel, float and whole-project tests were not run for this stage. Native fallback sources are still needed when the pair is unavailable or disabled.
