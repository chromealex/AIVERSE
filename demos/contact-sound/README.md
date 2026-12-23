# Contact sound: objects that sound like what they are made of

Bars, sheets, balls and crates of six materials fall on a stone floor. PHYSIS moves them, `audio::contact::PhysicsSound`
(docs/contact-sound.md) computes every blow, scrape and roll, and `AudioEngine` plays them where they happen. There is no
recording in the demo. The eight bars of the row differ in length only and give a major scale.

`Workshop.h` / `Workshop.cpp` hold the scene without a device, `View.cpp` draws it with the engine's renderer. Logic test: CTest
`contact_sound_demo`. Frames of a scripted run: `aiverse_contact_sound_demo_native PREFIX 6=1 wait:12 shot:six 0=1 4=1 wait:20
shot:scale` (widgets: 0 material, 1 shape, 2 height, 3 drop, 4 play, 5 clear, 6 six objects).

Build with PHYSIS in the web build (`-DAIVERSE_ENABLE_PHYSICS=ON`): `bash demos/contact-sound/build.sh "$WEB_BUILD" "$OUT"`. Check and
publish: `demos/shared/README.md`.
