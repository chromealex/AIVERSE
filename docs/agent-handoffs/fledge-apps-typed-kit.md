# Typed Income without a local compiler

Base 89e47e5f4a, plan 3497adc8f7, implementation 959e1d3682.

The original createTypedIncomeModule entry owns its ECS state and refuses Lua replacement even when the shipped file is present. A generic kit would instead activate the LivePatch owner. Create a trusted source kit with headless_kit.py create, --catalog-project pointing to the project and the usual architecture and mode. The producer selects game/income_typed.fdg only after the same complete factory check as source AUTO. The verifier checks the registration, optional twin, installer and full engine inventory without running Fledge. No private directory is part of the identity.

Mac arm64 Release, deterministic. Created a real kit, unset the compiler and checkout variables and built the C-only runner with AUTO and the explicit kit. Kit verification, project inputs and typed CTest passed 3/3. Against the 257968fad3 typed reference from fledge-apps-typed-income.md, logs, saves, sidecars and cross replay/resume agreed at e3bc4c0d6b1da5e9. Eight pairs at seed 7 over 11000 ticks gave d47cecc1ef89e6c0, median loop 17 to 8 ms and p95 2 to 1 microseconds.

The four paired catalog fixtures passed with a test compiler including typed projects both with and without a twin, changed entry with unchanged timestamp, missing pin and mismatched slices. These are selection tests, not runtime measurements on Intel. Next cover project-local registration of an engine AI installer. Progress 31.4% switched and 59.4% written.
