# MARKUP Stage 2C — Android clipboard and scene provenance

Branch: feature/aiverse-markup. Base stage HEAD 82ace83c3c83e8b81c9e611af27c067d3ce797d5.
Android implementation: 24a4b9cc2b3beaa0ae5e1e4db943ad99ba91e19f, 137c70b4a2b21eccf59fc84b739e093bff18539a, b0f7d2ca2bfd48885a263de5a48c3e4637b46d73, f39c06332b0261f70d3467756518848a368e83d9, 5d45f96a8598859cc4474358285567ff002e5ac4, 578020ff9fe2ce5415d40f41ef60a8806eec3924.
Scene context: e784f820b44174b5221f4650e33f16bdbd514892, c5c7ede53036831e66123df976f5e259b6b75e92, 15aae8185e5f6dbae1c95f524d820b7f3b4ccca4, acff6e160139d6c81e58227cfdb20a4f88064e9b, 05063411da13471ed6ff106c43813088f72da8c6.
Fixture d2bb97fa81af155891f29c8cc91e9a2472342ec3. Manifest 522ef3d6566cecf7e0ea722238ffb5cbb19307cf; docs 52e58a8231d548bd79b5e17046b8c12c3804fefc.

Changed: engine/platform/Platform.h, android/PlatformAndroid.cpp, platform/android/template/app/src/debug/{AndroidManifest.xml,java/com/aiverse/platform/MarkupClipboardProvider.java}, engine/markup/MarkupSession.h, apps/client/{GameClient.h,GameClient.cpp,MarkupDebugHost.h,main.cpp}, tests/markup/markup_session.cpp, docs/{markup.md,features/aiverse-markup.json}.

Android provider: Gradle debug source set, nonexported, temporary read-only content URI, UUID PNG in app cache, no broad storage permission, best-effort retention cap. JNI loads class using Activity class loader, guards local refs and exceptions. No implicit upload. Actual clipboard URI grant, paste target compatibility, native ABI build and Release exclusion require device and APK checks.

Scene: one requested paused render records camera and bounded projected ECS scene-object origins with generational packed IDs, type indices and view positions. Scene snapshot accepted only for matching captured GPU serial. Text and bundle include per-region bounding-box candidate lists; deliberately not GPU depth/ID picking or exact intersection. No persistent document mapping, components, full material ownership, or world-space planetary origin claims. No ECS mutation or continuous scan. Caps documented.

Tests NOT RUN. Added regression source for generation, candidate filtering, invalid points and mismatched frame serial. Changes through GitHub contents API; no build, no CTest, no physical Android test or merge. Earlier fixture also remains unregistered in CTest. No PASS claimed. No main merge.

Next: exact per-pixel GPU ECS ID/depth ownership or a separately validated geometry picking path, component/asset metadata and real build SHA. Generalize capture arbitration and local authority adapters (other standalone hosts, Studio). Add native package acceptance, Android debug/release APK inspection and actual external image paste test, update skill/catalog and devlog as appropriate. Maintain universal design, debug-only behavior and no automatic agent execution.
