# Multiple generated headless project modules

Base 795f5f4596 on 6.0.0. Plan 20999291b7. Implementation d3fb87c772. Progress 31.4% switched, 59.8% written.

## What changed

Running native_module.py new --fledge for a second ID moves the existing complete installer into the project fledge folder and emits one dispatcher. The dispatcher sorts its imports. The registry continues to use nativeModules order, with new registrations appended. Installer digests detect accidental source edits. They do not authenticate the producer. Keep the per-ID sources and the dispatch file together. Existing single-module projects retain their format.

Build dependencies, AUTO checks and the source kit include the component files even when the dispatcher is unchanged. Generated installers and the AI policy can share a project. C/C++ extensions remain available. No Lua files or native registry are needed for the generated project.

## Native comparison

Linked the original 257968fad3 headless host with its Pulse fixture and a second copy renamed Relay with a threefold increment. Both use amount 1.5 and mushroom. Pulse runs every seven ticks and Relay every thirteen. The standalone Fledge generator supplied the same two modules. Deterministic Release on Apple arm64 used the pinned compiler, AUTO, seed 5, one worker and 1200 ticks.

- Original and compiled save files were identical, 4170 bytes and final checksum 70c8bdb0db7def9d. Checked both counters on each run, 172 and 279 increments of 98304 respectively. The two interpreter edits are persisted in the larger save, checksum 66ac49d0ce7b183c. The executable reported both IDs and no divergence across 1200 ticks with --fledge-twin-parity --require-twins.
- Medians of 40 rotating measured runs after warm-up including startup and save were 19.15 ms C++, 10.09 ms compiled Fledge and 11.19 ms with both interpreter scripts. No float, Linux or large-project performance claim.
- All six selected CTests passed, including project twins, AUTO hooks, module generation, project interpreter, interpreted commands and twins. The interpreter passed five single-module tests and the paired live edit, fresh restore and partial static rollback. The 16 native module tests and three source kit tests passed. The kit tests use the compiler double. An early generator test ran before the staging helper was present. A second run exposed an empty fixture directory in a snapshot and passed after the fixture was corrected.
- The generator rejects a foreign destination, unexpected module files and hand edits. The build rejects missing, linked, altered and extra parts. The stale kit test changes a valid module without changing the dispatcher.

Next address project-specific callbacks beyond numeric counters. Check the real remaining native factories and their headless capabilities before removing a mixed-host path.
