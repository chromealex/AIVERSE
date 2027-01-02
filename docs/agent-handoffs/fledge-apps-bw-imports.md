# Stage project AI decision modules

Implementation 5906b042a1.

Native BW uses the decisions of games/bunker-wars/fledge through the C bridge. A native/project_ai.fdg binding now stages adjacent project Fledge modules directly. Keep engine real.fdg, skip bridge entries, reject conflicting names. CMake tracks sources. The module runner supplies the same decisions to bw_ai suites.

Python checks passed 3/3 policy staging and 4/4 module runner. A staged interpreter check from a relative binding path passed all three bw run tests in fixed and float. No native build yet. Next connect world and command callbacks. Before landing 31.3% switched, 56.0% written.
