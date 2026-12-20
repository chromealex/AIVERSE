# AIVERSE 5.2.0 · interactive mechanics lab

Start from 3a6fcad1607661c1fc0476952de7a6cc9f80df3a. Gameplay Q3, Q4, F3 and A4. Each group supplies native C++ exhibits. One host owns Simulation, input, accessible presentation, WebGPU and tests. The browser only supplies the shell and activated widgets. Test in Fixed and Float on Mac, build WASM, run the browser checks and review actual frames. Keep the 11 mechanics in progress. No publication from a feature tree.

## Define the shared AIVERSE exhibit interface for 5.2.0 · 9a3a70acb39d269315dfa81b15b250ff42f1c576

Updated docs/gameplay/mechanics-5.2.md and eleven docs/features manifests. demos/mechanics520/Lab.h passed a Mac arm64 C++20 standalone header check. Next implement InputFlow, Simulation and the WebGPU surface.

## Run eleven interactive ECS mechanics in one AIVERSE WebGPU application · 269acaff98c4a8ff5e0d250937c4ca58ce60f9a4

Integrated C++ scenes and stage histories from feature/aiv520_time_lab 54efff8e63516d4038d659a5f3454a8690fcff42, feature/aiv520_physics_lab c82e58be1a74a5062dcfd0bce7c5acd223f6fc40 and feature/aiv520_rules_lab b1bc3142253afc063ce2686566f8ddff858c1d06. All eleven C++ scene sources match those branches after line-ending normalization. Preserved previous evidence in each manifest. Reused the existing demos/transmute/shader_pack.py from main unchanged.

CMakeLists.txt, demos/mechanics520, tests/libraries/mechanics520_lab_tests.cpp, docs/gameplay/mechanics-5.2.md, docs/features and group handoffs. Mac Debug CTest mechanics520_lab passed in deterministic and float modes, covering 11 exhibits × four InputFlow channels with command audit, reset and navigation. The preliminary build passed RU/EN and action checks in Chrome. The first rules snapshots lacked command access declarations, fixed before native integration. Final build passed the portable asset scan and both WGSL modules passed Naga and engine pair validation. Re-run the clean checkout with all direct links, inspect actual captures and record the results before delivery.
