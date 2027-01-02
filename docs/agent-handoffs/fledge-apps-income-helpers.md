# Local Income helpers and wrapped callbacks

Base 427493c334. Registration f0854a634e, implementation 6a5b7a4a23.
The old engine/fledge/tools/income_catalog.fdg checker accepted the
edited direct tick but failed the helper at token one and rejected
the wrapper for trailing input. Confirmed in a separate locked stage
after correcting the test loop variable that shadowed the compiler path.

Keep the direct grammar for the original cases. Inspect the inert
module tree for the other cases, including all earlier ticks, their
lexical bindings and parameter, loop and local limits. Allow function
definitions and aliases only. Reject load-time calls, scalar initializers
and additional hooks before invoking the module binder. The new
runtime factory support in db48aaab8f is separate from build-time
selection. Unsupported inputs still need the native host.

## Checks

On arm64 macOS the pinned interpreter and fledge_headless_copies.py
with --compare-income selected the local helper and wrapped callback.
The C++ Income reference and standalone runner reported identical
42-tick results and stderr. Additional initialization, a second hook
and 202 locals selected native. The earlier factory replacements and
16 project copies still passed. For the offline project append
`local previous=tick function tick(s) previous(s) end` to the original
Income twin and use the catalog kit commands in docs/fledge/apps.md.

The integrated deterministic Release build passed 32/32 selected
CTests. A fresh kit for the wrapper built without a compiler checkout
on the consumer and passed 21/21 CTests. Matched all 108 official
match rows against 257968fad3. The 18 local factory examples matched
C++ Income in both binaries for exit, JSON and stderr. For Strategy
the 240-tick record, save, load and replay passed. C++ and Fledge
interoperability matched 300 ticks, 22 commands, 15 checkpoints and
297f5c122bf2d30c. The previous native Strategy runner was identified
by its createStrategyDemo symbol.

The combined 71 twin modules passed 657/657 fixed and float after
the factory change. Targeted module_tests.py passed zone_sequence,
strategy_auto, strategy_demo, strategy_session, native_cooldowns,
script_cooldowns, native_commands, twin_hook_factory and twin_hook_choice.

Using the native Income reference described in fledge-apps-income-copy.md,
seed 37 and 11,000 ticks with --lua-twin-parity --require-twins, eight
rotating pairs after warmup took 68.809 ms native to 44.457 ms standalone
and 69.618 to 44.693 ms for the offline comparison, median process time.
For a first-tick state increment after the saved callback, times were
16.615 to 5.420 and 16.651 to 5.470 ms. Normal headless_speed.py
--seconds 550 --repeats 8 gave 17 to 8 ms for the simulation loop.

Progress 31.4% switched, 59.2% written. ZoneGraph.h added 30 ready
lines. GameCore and Internal remain in use. Next compare the remaining
file-level declarative bindings and reject unsupported runtime effects
without running project initialization in the build.
