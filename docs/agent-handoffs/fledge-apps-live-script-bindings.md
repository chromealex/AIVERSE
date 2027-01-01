# Project helpers in interpreted match scripts

Plan bdb472b85c. Implementation 8b54ed41d7. Progress 31.4% switched and 59.8% written.

The earlier interpreter allowed custom bindings through the standalone compile API. Actual match programs used open_live without a module ID. The module-specific entry now selects helpers in the same interpreter for parity and gameplay. A trusted source build supplies one C or C++ provider. This is separate from the C++ NativeModule simulation ABI. No native payload travels with saves or recordings.

Mac arm64 Release checks

- Used NEMI_FLEDGE_INTERPRETER=ON with the Pulse v1 project. Built the plain deterministic runner, the deterministic C++ provider and the float C provider. Ran tests/tools/fledge_interpreted_bindings.py for each provider with --plain and with --float for C. Checked 300 ticks against compiled Pulse, an intentional doubled value, the saved counters, restore and replay without the original script file, a rejected negative argument and Income isolation.
- Missing helpers initially produced a desync at tick 20. The interpreter now validates assembled initial edits through the owner before playback. The unextended deterministic host refused both a save and replay with exit 2. The save reports an invalid native configuration and replay identifies bonus.
- C++ lifecycle probe passed against plain, C and C++ libraries, including thread limits and the five reserved host names. Dynamic symbols exposed open_module and hid the provider. Configuration rejected disabled interpreter, missing, relative, symlink, non-source, list and generator expression inputs. Incremental build rejected a file swapped to a symlink.
- CTest passed Pulse and interpreted commands, live and twins. The original live interpreter and the updated plain and extended interpreters each took 22 ms median with p95 1 us for unchanged Pulse. Seed 5, one worker, 36 alternating pairs over 20000 ticks, checksum 9bd4a0a5382ec42d. Mean step medians were 0.290725 to 0.289775 us and plain to extended 0.288700 to 0.288125 us. The earlier 2400 tick sample gave 0.31208 to 0.31417 us with both loops at 3 ms. This measures idle registration overhead. It does not bound the cost of user code.

Only single-architecture source builds were tested. Matching trusted functions must be available to receivers. Next migrate Wizard JSON to shared GameCore sessions.
