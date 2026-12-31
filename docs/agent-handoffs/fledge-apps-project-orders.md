# Project script commands from a real replay

Base 7c25bff45f. Registration 5a78557b04. Test f19a11fc9f.
Latest shared progress reading was 31.4% switched and 59.1% written.

```sh
python3 -B tests/tools/fledge_project_orders.py "$NATIVE" "$FLEDGE_RUNNER" --repeat 11
```

Use deterministic desktop builds. Run the same command with the native binary
in both positions to validate the input and expected state independently.

`engine/game/ScriptApi.cpp` accepts only built-in names for game.command.
The test records triggerlab with the native CLI, obtains the actual peasant
handles from its startup log and replaces the bot commands in that RTRP v3
recording with kCmdScript inputs. It keeps the actual content identity, paths,
timing, mode and build ID. Native `--desync-report --with-state` provides
the authoritative sums at ticks 20, 40 and 60. The test checks the expected
script trace inside each snapshot before accepting those sums. It then
compares the second runner at each checkpoint and plays the sealed recording
through ordinary `--replay` on both hosts. Timings include process startup
and playback, with one warmup and alternating order.

* Eleven commands exercise sorted IDs versus authored argument order,
  on_command and a named callback, integer, enum and boolean validation,
  a fractional Q16 point and an owned unit. The selection includes duplicate
  and foreign units in reverse order. A false result avoids payment, an
  accepted order spends 200 of 500 gold, and the named command spends 20.
  The tick before cooldown expiry is blocked. Payment on the boundary leaves
  too little for the final command.
* Four commands exercise ScriptEngine.cpp's commandBudget of 1000. At tick 3
  player one's long loop is interrupted and their second command is skipped.
  Player two still runs that tick. Player one can run again at tick 4.

Native Release against itself passed both cases, including all replay checks.
The existing Fledge build matched the first case at all three checkpoints
(`46661ca969597b0b`, `008d89c6cf8e6ffe`, `f9a3f17695268262`).
Median playback in 11 pairs under concurrent load was 47.69 ms native and
19.14 ms standalone. The budget case failed on that Fledge build at tick 20.
Native expected `orders:in1in2out23in1out16` and produced `cbd4595604fc1b13`,
`71d03b73af5aa057`, `1964a6eba608f73b`. Fledge executed the full loop and
the next command, yielding `orders:in1out112502500in1out11in2out23in1out16`.
Run the entire test again when per-player command limits are integrated.
