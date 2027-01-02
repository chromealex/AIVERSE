# Pulse edits in the embedded Fledge interpreter

Parent 830e71f6d4, registration 81e8f2d37e, implementation 25209adbf3.
The latest progress.py count was 31.4% switched and 59.8% written.
These test scripts do not change production accounting.

## API and ownership

tests/livepatch/twins/pulse.twin.fdg and pulse_v2.twin.fdg expose
`fn tick(now,period,amount,pulse:long) -> long`. The two bodies follow
generated/PulseModule.cpp and generated/v2/PulseModule.cpp including
tick zero. The game retains NativeState, the validated configuration
and raw Q16 values. tests/livepatch/fledge_pulse.c borrows those values
and commits the single returned integer only on success. Its private
context uses no host capabilities, limits each call to 4096 steps and
1 MiB and forces the interpreter. It checks fledge_is_jit after loading.

The C++ test supplies the tick slot of a real NativeModule. It runs the
Mushrooms duel beside the native factory and the old Lua twin. It also
checks failed and successful fledge_reload, unsigned tick UINT32_MAX,
bad periods and a step budget failure with no state change. Keep the
old scripts while the comparison, LivePatch and generator still use them.
No production loader, shared CMake or headless changes. The next step
is to select this interpreter for shipped edits, including persistent
source identity and rollback across code changes, before retiring Lua.

## Reproduce

Use the engine pin 7e23e18aa9 with include/fledge.h and
target/release/libfledge.a and a matching C++ Makefiles build with
NEMI_FLEDGE_HEADLESS=OFF and NEMI_TEMPLATES_DIR. Run once per mode.

```sh
FLEDGE_EMBED_JIT=1 python3 -B tests/tools/fledge_pulse_embed.py "$CPP_BUILD" "$PIN"
```

Direct static linking failed on duplicate tn_* symbols shared with
libnemi_fledge. The runner links the C host and libfledge.a into a
private test library exposing pulse_* and fledge_* only. Using the
toolchain compiler's internal path directly missed the SDK, so the
runner uses the configured CC/CXX or the system drivers. Tested macOS
arm64 Release. The linker warned about repeated engine libraries and
reduced alignment of the common data section. Linux remains untested.

All three simulations agreed on stateChecksum at every tick over 300
ticks per revision, including save, restore and resimulation of tick 149
in the Fledge simulation. Both final states were checked in both modes.

| Mode | v1 | v2 |
| --- | ---: | ---: |
| Fixed | 3311785699276584409 | 15724830678814420960 |
| Float | 6477164127622647863 | 14502167981035685438 |

## Timing

Median microseconds over three Release runs for 10,000 active tick
callbacks on a separate copy of the same state at tick zero. Compilation,
loading, simulation stepping and checksum comparisons are outside the
timed interval.

| Revision | Native C++ | Lua | Fledge interpreter | Final raw pulse |
| --- | ---: | ---: | ---: | ---: |
| v1 | 262 | 3239 | 1314 | 983040000 |
| v2 | 256 | 3222 | 1357 | 1966080000 |

Fledge was faster than the old scripted path and slower than the
compiled native module. No claim about overall game frame time.
