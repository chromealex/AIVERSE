# Standalone library application example

Base `0bfcd91803`, registration `5643652c9c`, implementation `8bfbf32292`. Latest shared progress.py reading before integration was 31.4% switched and 58.6% written.

## Scope

`examples/native/libraries/AppConsumer.cpp` has no call in LibraryDemo.cpp. The standalone host can call `game/library_app.run(out,err)?` with two text sinks. Both strings include their final line feed. The sample uses the new host policies in `engine/fledge/app_screens.fdg`. Binding, Screens, Theme and Lifecycle in `libraries/include/nemilib/app` cover changed-key snapshots, bounded actions, modal routing, translated markup, safe areas, scale, RCSS and lifecycle tickets. These stay outside simulation and snapshot registration. The C++ header packages and example sources remain available to native consumers.

## Verification

A C++20 probe included the original AppConsumer.cpp and called libraryAppConsumerExample. A separate staged Fledge main forwarded the sample output to print with its one trailing newline removed and diagnostics unchanged to fdg_cli_eprint. Capturing the two subprocess pipes independently produced identical bytes in fixed and float, including final line feeds. Stdout contained the 555-byte RML document. Stderr contained 28 bytes for the build request.

A native loop over all eight phases and ten events supplied the transition matrix. `tests/fledge/modules/library_app_test.fdg` checks the matrix, stale tickets, typed changes, detached values and action queues, modal replacement, duplicate rows, escaping, insets, invalid colors, nonfinite scales and both streams. The staged JIT module passed 7/7 in fixed and 7/7 with `--feature float`, including two imported tests.

Initial Fledge checks rejected a nested match expression and direct equality on variants with payloads. Explicit variant matching passed. Linking tests/libraries/app_tests.cpp alone lacked the content planner's topological sort. Reusing the existing headless link dependencies fixed that and the binary reported success. The catalog check validated 165 entries.

## Next step

Retain the native screens adapter for RmlUi until a host consumes the new module. The output comparison is textual. No graphical host, full library wrappers, application performance run or end-to-end rendering check was run in this stage. No runtime package selection or AUTO fingerprint changed.
