# Wait for Studio workers before shutdown

PR 279, issue 251. Windows waits for background work before releasing the Studio session.

Implementation paths: apps/studio-native/win/Main.cpp.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/279 at 1c6a7f609. The author reports seven clean exits with a delayed worker on the final head. Early WebView2 startup failures also occurred before this fix.
