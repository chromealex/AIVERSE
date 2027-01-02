# Standalone BW project registration

Registration d254c1b28d, implementation ef65973d4c, base a3b96dceb2.
See fledge-apps-bw-routes.md for the performance fix cec99de342, original
reference build and old Bishop save limitation.

The project form documented in games/bunker-wars/native/bw-ai/CMakeLists.txt
adds that directory as bw-ai. Its native module has empty setup. Linking
registers the policy even without a nativeModules entry. If present, bw_ai
contributes a versioned archive. AUTO now recognizes the exact declaration
alone and checks all 14 native factory files, including the nested directory.
It stages both Fledge bindings and their decision sources from the engine.
The project directory stays the input to the factory and data checks.
Keep the C++ path for extra native sources, changed registrations, generic
kits lacking the BW controller and hot reload.

tests/tools/fledge_headless_installer_copies.py initially expected a
normalized path for the decision files. The dependency list keeps the
parent segment. After correcting that expectation all five configurations
passed, including BW with both numeric modes, explicit and implicit native
directories, preserved timestamp replacements and competing registrations.

Built an arm64 deterministic Release headless-only AUTO project from the
Twin Valleys fixture with a single-line native registration. The BW finish
CTest passed. tests/tools/fledge_headless_bw.py --seconds 240 --legacy-bishop
matched checkpoints, winner, players, replay body, save bytes and numeric
seat archives for four profiles. Repeated the easy case with an explicit
bw_ai registration and empty config. Both binaries completed 2451 ticks
with checksum 3109f6e769f2b8cd, including cross-load and replay.

Float selection was tested, full float matches for this registration
remain to be measured. Preserve the original C++ reader for legacy checks.
