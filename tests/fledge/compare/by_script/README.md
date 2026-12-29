# Cases as a script

A C++ program makes cases by chance, does them with the old code and writes `NAME.script` (what was done) and `NAME.old` (what came out). A Fledge program reads the
script, does the same with the new modules and writes `NAME.new`. `cases.py` compares them case by case and tells the first differences.

    FLEDGE=<compiler> tests/fledge/compare/by_script/run.sh stage ways 100
    FLEDGE=<compiler> tests/fledge/compare/by_script/run.sh rigid scenes 1000 7     # cases, seed

Run `python3 tools/fledge/generate.py` first: the old side links the generated C. It compiles the old C++ it needs by itself (some minutes the first time, `WORK` is where the objects stay). At
most two runs at a time with 1000 cases of `rigid`: they need much memory.

| Area | Programs | What |
| --- | --- | --- |
| `stage` | `graph`, `search`, `control`, `rig`, `play`, `sidecar` (`lab.fdg`), `director` (`lab2.fdg`), `stage` (`lab3.fdg`), `ways` (`lab4.fdg`) | `engine/animation`, CPU animation of `engine/render` |
| `rigid` | `scenes`, `files`, `forces` | `engine/physics` and `engine/destruction/DestructionDebris.h` over Box3D. Needs the modules `rigid_*.fdg` and a compiler with the package `box3d`: docs/agent-handoffs/fledge-motion-codex.md |

All twelve were run from here on 29 December 2026 (60 to 150 cases each): no case differed. A new area needs its list of old sources in `run.sh`.
