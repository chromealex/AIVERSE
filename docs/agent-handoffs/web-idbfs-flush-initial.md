# Serialize browser save flushes

PR 286, issue 260. Overlapping IndexedDB flush requests schedule a single follow-up flush.

Implementation paths: apps/client/ClientFx.cpp, engine/platform/web/PlatformWeb.cpp, platform/web/smoke.mjs.

Combined native and platform verification is pending.
