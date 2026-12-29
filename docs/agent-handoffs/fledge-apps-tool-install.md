# fledge-apps, stage 38: installing programs that a build needs

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-build-tools.md, target `6.0.0`.

What `nemibuild --install-toolchain` does is `tools/nemibuild/fledge/tool_install.fdg` (`installTools` of `BuildTools.h`): loading, unpacking,
CMake and Ninja, emsdk, a JDK, Gradle, the Android SDK. `ToolchainInstall.cpp` only starts command lines, because `process` of Fledge keeps
what a program writes until its end, and an installation has to show it as it comes. A `process` that passes it on, and `fs` that follows
links, would remove the C++ that is left; both need a PR to Fledge and a newer compiler for the engine.

Old and new code with stand-ins for curl, git, pip, sdkmanager and Homebrew that fail at random: 156 installations, 0 differences in what is
said, in files with their rights and in variables. Slow loading shows the same steps. A real installation of CMake 3.30.5 and Ninja 1.12.1 from
GitHub works. Different on purpose: rights of files come from `chmod`; one space less in "после установки всё ещё не хватает".

Not run: a real Windows or Mac, real emsdk, JDK, Gradle and Android SDK, MSVC.

Next step: the report of a pack, then layers of `MapDoc`.
