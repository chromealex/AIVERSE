# Wait for Studio workers before shutdown

PR 279, issue 251. Windows waits for background work before releasing the Studio session.

Implementation paths: apps/studio-native/win/Main.cpp.

Combined native and platform verification is pending.
