# Select the BW controller with AUTO

Implementation 8674d208c7.

Compared engine/game/native/Build.cmake, the BW registrar and the two
Fledge project files. Use the Fledge host for the verified deterministic
combination of the installed shroomwars content and the repository BW
native directory, with both policy and installer present. The selection
does not extend to other native trees or to debug hot reload.

The 15 CMake configurations passed in a reused build directory, including
changing content, switching numeric mode, enabling hot reload, substituting
Pulse and returning to the generic build. On macOS arm64, reconfigured the
BW fixture through NEMI_NATIVE_DIR with AUTO, rebuilt nemi_headless and
ran the full fixture suite. All 6 tests passed in 25.83 seconds, including
the four full matches and the eight genre opening and finish checks.
The native engine and client still have their original project sources.

Next switch the eight verified genre examples with the same project
and override safeguards.
