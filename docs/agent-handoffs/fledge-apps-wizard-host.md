# Wizard in mixed GameCore, experiment only

Plan 23ecf3dbe4, experimental implementation and tests c2b1d3e1fc on codex/nemi-dec29-wizard-profile. Keep the editor default and legacy kit in place. The mixed host did not pass the speed gate. Release afabf173d7 remains 31.4% switched and 59.8% written.

The previous mixed host refused wizardData before starting the base map. The experiment reads only the two allowed JSON documents, stores them with project sources, and attaches the Wizard rules after any direct registrations. Bonus state travels with ScriptData. Tutorial uses the command hook. The view prefers the embedded document. No simulation VM is opened for the tested Wizard games.

Mac arm64 Release, deterministic

- Built nemi_headless, nemi_tests, nemi_script_data_test and nemi_fledge_view_scripts_tests. CTest script_data, native_system and fledge_view_scripts passed. The new native test exercises Wizard alone and alongside extraction, command rejection, next, skip, off, player isolation, HP and gold, save continuation, malformed input, separators in JSON and no require scanning. The full nemi_tests suite was not run.
- tests/tools/fledge_wizard_direct.py RUNNER --compare REFERENCE checked seed 7, identical save bytes and checkpoints, three restore methods, load and replay. Base and tutorial finished 60 ticks at 6831befefdd569fd and b2c44e9e32e5d091. At 4800 ticks the sums were f4663b199432cfbd and 20dcfeada99665bf.
- Eleven alternating elapsed time pairs per scene, no workers. The original 257968fad3 C++/Lua host took 31.07 and 35.01 ms vs mixed JSON at 1696.55 and 1806.56 ms. The previous mixed host with Lua took 1660.36 and 1817.36 ms vs mixed JSON at 1700.03 and 1807.21 ms. The base scene lost 2.4% even against mixed Lua. Under the same test the existing standalone Fledge runner took 12.77 and 13.47 ms vs original 31.33 and 35.28 ms.

Next measure how often GameCore exports the world and reconstructs the session and rule configuration. Prefer a persistent Fledge match for the client and native extensions. Recheck both maps before changing the default or deleting the Lua kit. No float, full client or other platform validation here.
