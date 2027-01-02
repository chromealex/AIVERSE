# Nemi Fledge port on 6.0.0

Merge 64c411d4b7 retains release dc60b7a993 and port 595c9c81b0.
Generated bindings and shaders c2c395539c and 89c37c5db9. Follow-up
changes through a933f70242 include the optional interpreted script host.
Release version remains 5.2.2. No release or main integration is intended.

The 13 conflicts included three replaced C++ files. The 64-bit-only
Vulkan backend already covers the 32-bit handle restriction. The UI
renderer and shader reuse the Android splash with straight alpha.
Editor build settings default to arm64-v8a, armeabi-v7a and x86_64.
Menu retries and compact actor layout use Fledge. The startup adapter
still uses the existing Lua menu bridge pending its replacement.

Checks on macOS with compiler 7e23e18aa9:

- nemi_client and standalone nemi_headless built. All 108 deterministic
  checksums matched the native baseline. The selected 32 CTests passed.
  The interpreter build passed its separate CTest. See the restore,
  interpreter and Income selection handoffs for timings and limitations.
- Android host startup checks, game_menus, surface recovery, trace and
  actor screen passed. No device or NDK run. UI paint passed 4/4.
  Build settings and window passed in JIT and interpreter, and the ABI
  filter test passed. shaders.py --check passed.
- Initial landing preflight exposed a shader-only bitcast in CPU
  packed_rows. Using encoding.f32_bits passed 11/11 in each runtime.
  The 16 platform syntax failures passed targeted reruns with matching
  definitions, MinGW and Zig. The 157 historical view comparison
  programs require deleted sources. land.sh verifies their exact
  published tree against 595c9c81b0 on import. They were not executed.
- check_feature.py accepted fledge-apps structurally. The --ready gate
  for main still lists 18 incomplete entries. The port is in progress.
  The full cross-platform suite and old presentation oracles are open.
- Progress uses the last pre-port 6.0.0 commit, even after publication.
  tests/tools/fledge_progress_baseline.py passed. The baseline counts
  981936 lines and 0% moved against itself. The merged tree has 31.4%
  moved and 59.9% written.

Land through GENERATED=1 tools/fledge/land.sh 6.0.0. Next extend the
interpreter beyond the two parity fixtures to live project callbacks
and restore, then remove the legacy script runtime and native fallback
once all supported projects pass parity and speed checks.
