# Confirm sign-out with unsaved edits

PR 278, issue 250. Windows asks before sign-out and closes the Studio host on session end.

Implementation paths: apps/studio-native/win/Main.cpp.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/278 at 6c27a28ad. The author used a Windows 11 Release build and simulated query, cancel, discard and end-session messages. A real Windows sign-out was not exercised.

The sign-out policy uses the existing confirmClose dialog. The user may still force an operating-system shutdown.
