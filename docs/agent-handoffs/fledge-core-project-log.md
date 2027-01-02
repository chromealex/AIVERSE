# Project Lua callback logging

Based on `d60f76851d` with the project callback mode from `262bd7f5ba`. Registrations `c4c84f37a2` and `ef00cda829`, implementation `df777c6a4a`. Last shared progress measurement was 31.4% switched and 59.1% written.

## Integration

For a callback created with `twin_tick.prepare_project`, call `game/project_log.attach(h,g)` before invoking the callback and `detach(h)` afterwards. Before match setup, `bind(h,s,clock)` accepts the script store and a tick source. The project loader owns that integration.

- `engine/fledge/game/twin_sandbox.fdg` shares formatting with the existing twin interpreter. Project callbacks publish an unframed message through `engine/fledge/game/project_log.fdg`. The usual native twins retain their module prefix and final LF.
- `engine/game/Script.cpp::sbPrint` uses tabs, preserves embedded zero bytes and prints boolean values. `engine/game/ScriptApi.cpp::gLog` separates arguments with spaces, stops strings at their first NUL and prints the type name for booleans. Both keep user-supplied trailing newlines and use the shared fixed-point formatter.
- `engine/fledge/game/rule_scripts.fdg` now follows `ScriptEngine.cpp::logLine` and evicts the oldest entry before a push when the existing count exceeds 500. The listener still receives every entry, including repeats. Script output remains outside saves and checksums. No whole-file Ready claim for the script engine.

## Verification

The native fixture `tests/fledge/compare/old_sums/project_log.cpp` used the libraries and flags of nemi_livepatch_object_tests with the fixture in place of its test main. It loads a user function through GameCore, invokes it via ScriptEngine::allowNamed and samples onLog at tick 3. Fledge used the project-body parser, callback interpreter and script listener. FNV-1a with a byte 255 separating each message was 8654068041089431914 for six messages and 11675773748067563438 after 3,006 messages. Both retained 501 entries. The median for five batches of 100 callback invocations was 30.325 ms for the unoptimized C++ x86_64 test build and 0.514 ms for arm64 Fledge run. These environments do not establish relative Release performance.

Interpreter checks under `tests/fledge/modules` passed. `project_log_test.fdg` ran 2/2 in each of fixed and float, including quiet output and live tick labels. In fixed, `headless_script_log_test.fdg` ran 2/2, `twin_sandbox_test.fdg` 4/4 and `script_flush_test.fdg` 4/4. The sandbox test initially failed to compile because an older test staging directory lacked pack_access.fdg. Refreshing staged module links fixed the setup. No shared library generation or full build was run here.
