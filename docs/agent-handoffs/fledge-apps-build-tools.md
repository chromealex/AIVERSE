# fledge-apps, stage 37: programs that a build needs

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-map-tiles.md, target `6.0.0`.

The search for CMake, Ninja, Python, Emscripten, a JDK, the Android SDK, Xcode and compilers is `tools/nemibuild/fledge/toolchains.fdg`
(`BuildTools.h`), with files, variables and programs of Fledge's `fs` and `process`. It is a new library, `nemi_build_fdg`, because the
compiler refuses `process` in code for WebAssembly, and Studio on the web contains the library of the editor. `Toolchains.h` has the
same functions as before. `Toolchains.cpp` keeps the C++ that ToolchainInstall.cpp still needs, the variables of the process, and
`fs::canonical` for a linked `java`, which `fs` does not have.

Old and new code on 1500 made-up computers (Linux, macOS and Windows as `host`, with programs that answer) and on this one: 0 differences
in documents, tables, folders and variables. The search takes 21 ms here, before 28 ms; without programs 0.27 s for 300 computers, before
0.44 s. Different on purpose: a file that cannot be run has no version (it was "1:" of the shell's complaint), programs start without a
shell, and texts are UTF-8 on Windows too, where the system's encoding got into JSON before.

Not run: a real Windows or Mac, an installation, MSVC with the new DLL (added to tools/release/package_engine.py).

Next step: ToolchainInstall.cpp. It needs programs that write straight to the terminal and `fs` that follows links: a PR to Fledge.
