# android-32bit: handoff

Owner: platforms. Target 5.2.1, branch `claude/project-thread-q2bfw1` from `origin/5.2.1`.

Why: an APK with `arm64-v8a` only is refused by phones that run a 32-bit Android on a 64-bit processor (Samsung Galaxy A13):
`INSTALL_FAILED_NO_MATCHING_ABIS`.

What changed:
- `aiversebuild`: an APK or AAB without `packaging.targets.android.abis` carries `arm64-v8a`, `armeabi-v7a` and `x86_64`, in
  Release and Debug (owner, 2026-12-28: one APK for every phone). A project's own list still wins. Studio's switch leaves
  `x86_64` out.
- Vulkan: 32-bit image handles are integers, so `nativeVulkanImage` (used by DLSS only) is not compiled there.
- The Android compile fixes of main's 6efe19ca6b (`Renderer3D.h`, `Renderer3DRayTracing.cpp`,
  `TerraWeaveGrownTreeModel.h`): without them 5.2.0 did not compile with NDK 27 for any ABI.

Compatibility: the APK grows by the other two native libraries. `["arm64-v8a"]` restores the old size. An AAB is split by Google Play.
32-bit NEON is not used by `engine/core/simd`: those phones run the scalar reference, with the same results.

Executed (Linux cloud, NDK 27.0.12077973, Release, every engine module, Vulkan on): `libmain.so` for armeabi-v7a links, all of
its 1288 build steps; `tests/build/build-size/run.sh` PASS; studio-web `buildSize.test.mjs` 2 of 2.
CI 52366481130 on e59d8dc8e8: the Release APK of the sample game carries all three ABIs (88.8 MB; libmain.so 29.8 MB arm64-v8a,
22.3 MB armeabi-v7a, 32.7 MB x86_64), passes `zipalign -P 16` and ran on the x86_64 emulator.
Galaxy A05s, Android 15, the same APK with another package id, `adb install --abi armeabi-v7a`: primaryCpuAbi armeabi-v7a, GLES driver
AArch32, a match against the bot for 3:50, no crash in logcat, 141 MB PSS without growth.
NOT RUN: a phone whose Android is 32-bit only, an install from the AAB, frame rate in 32-bit mode, native Studio.

5.2.1 also takes from main the iOS 27 launch fix (df5fb5d815) and the sea's question budget (44a109f84d); the owner agreed on 2026-12-28.

Release checks on 0332c2fa52: package dry run 52378636482 passed on every platform. CI 52378641413 passed except Plugins (Android SDKs),
FAILED twice on missing RuStore SDK files. Gradle remembers a missing file for 24 hours and CI restores that memory; main 5f577fb218 asks
the server again and is taken into 5.2.1. The job has to pass on 5.2.1 with that fix before the tag.

Release run 52531685852 of v5.2.1 (6bd3c8d27f): the owner decided on 2026-12-29 to publish without the macOS and iOS packages, because the
build disk of the own Mac hardly answered. Both jobs were cancelled; Windows, Linux, Android and web were published.
CI 52493447115 on 6bd3c8d27f: every hosted job passed, Plugins (Android SDKs) included; its Mac jobs were cancelled (they passed on
0332c2fa52, and only documents and a CI script changed since).
