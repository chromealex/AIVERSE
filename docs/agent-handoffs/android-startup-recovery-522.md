# Android startup recovery in 5.2.2

Base 0523ffcff0. Tested e2d223338d. Keep the existing input watchdog and GL program pool. The six synchronous initStep calls report elapsed time. The shared UI image retains one texture until both owners release it. Screen recovery and EGL recovery have separate retry limits. See docs/android-startup.md for event fields and consent limits.

The 5.2.2 build cannot run Fledge. This maintenance port uses the existing Android activity JNI bridge, native platform and rendering owners, the client Lua binding and the existing meta.lua screen manager. No gameplay or input mapping changes.

- PASS bash tests/android_startup_checks.sh, five C++ checks and Lua transition failures including supersession. See docs/evidence/android-startup-522-e2d22333.json.
- PASS Android NDK 27 Release arm64 API 26 object compilation for seven changed translation units using CMake compile commands. Java template compiled against API 35 with bootstrap and deprecation warnings. Catalog check passed.
- Port conflicts in client boot, splash and UI resolved against the synchronous loader and existing texture storage. The optional FPS CMake switch was unused. The catalog CLI rejected --check and passed with the check subcommand.
- Earlier offline Android 15 GLES QA of the source fix observed two texture reuses, recovery of a failed open callback, three retries then fallback for an absent document and previous-launch reporting after force stop. Those observations predate this port. No speedup claim.
- NOT RUN on this revision — full link, APK, device, remote analytics, other ABIs and Mac quick. Next run a clean install and interrupt between entry and intro on a consented test build, then verify the matching launch and exit reason on restart. Main integration and release gates remain separate.

Local feature validation passed. Strict --ready and audit_compliance.py --base origin/5.2.2 reported only two inherited roadmap mismatches. Base 0523ffcff0 already marks mac-fixes-520 and mobile-web-project-hosts done with five and three not_run entries respectively. Resolve those records with their owners before main integration.
