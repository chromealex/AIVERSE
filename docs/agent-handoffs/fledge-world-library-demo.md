# Library demo workshop and v8 simulation

Base `d93f15bf88`, implementation `bc2e3894fa`. The integrated progress.py baseline was 31.4% switched and 58.6% written. This stage does not mark the project ready.

## Ownership

- `engine/fledge/game/library_demo.fdg` follows `examples/native/libraries/LibraryDemo.cpp`. Pass the two maps from the three startup consumers to `setup(cfg,fields,arrays)`. It detaches the image, parses settings, computes the route and recipe with graphs and factory, and initializes ability, tutorial and phase progress. The ordered tick completes a previous cast before starting another. A failed workshop update leaves the entire tick untouched.
- `engine/fledge/game/library_workshop.fdg` follows `SystemsConsumer.cpp`, `Workshop.h` and the systems persistence helpers. Reuses stock, stages, drawing_lots and the match RNG. The ticket settles after 200 ticks. Loot uses the simulation draw even when pity guarantees the rare prize.
- For `native_system.encoded` use `clone`, `encode`, `decode` and a custom hash callback `(s,h)=>demo.hash(h,s)`. The maps already contain the merged key set. The tick never copies the immutable rows. The archive uses native_fields and checks canonical order inside reservations, normalized flags, bounded progress and equality of all immutable fields as required by `engine/game/NativeSystem.h`. The standalone `through` handles the two maps only. Version 8 and the entry header belong to the registry.

## Verification

A temporary C++20 probe included the original LibraryDemo.cpp and SystemsConsumer.cpp, linked against the existing engine and Fledge libraries. Only the startup consumer outputs were substituted, supplying scalar `fixed=7` and array `startup=[8]`. An empty configuration and Simulation with seed `0x853c49e6748fea9b`, rate 20 and an empty host ran LibraryDemo::tick then hashEncoded before each sim.step. A fresh Hasher per tick yielded signed words -4390321061268858138, 1273463359934834986, 3160581558191271522 and -7069579781509928113 at ticks 0, 199, 200 and 400. Feeding all 401 words as u64 to another Hasher yielded -5372921363015452366.

`tests/fledge/modules/library_demo_test.fdg` matched this aggregate on Fledge 7e23e18aa9 in the JIT, 3/3 deterministic and 3/3 float. Also checked every draw and reward, tutorial completion, nonzero cast duration, archive round trip, rejection of changed constants, invalid tickets and counters, and failed stock commit rollback. The first run rejected an assignment inside a callback literal. Moving that write to a helper resolved it.

## Remaining integration

Port and verify the actual immutable startup consumers before registering the module for ordinary project loading. No selector, shared generated code or project dispatch changed here. The full startup data, complete headless replay and release performance were not tested.
