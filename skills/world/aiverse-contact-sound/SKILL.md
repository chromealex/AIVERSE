---
name: aiverse-contact-sound
description: Give objects the sound of what they are made of in AIVERSE, computed from material, shape, place and speed of the contact - impacts, scraping, rolling, a whole PHYSIS scene that is heard by itself. Use instead of recordings for drops, hits, footfalls on objects, sliding crates, rolling balls.
---

# Contact sound

Reference: `docs/contact-sound.md`. Code: `engine/audio/contact/ContactSound.h`, `PhysicsSound.h` (CMake `AIVERSE::contact_sound`, needs `AIVERSE_ENABLE_PHYSICS`).

1. One sound for an event of the game: call `audio_contact_preview {"material": "glass", "shape": {"cylinder": [0.035, 0.1], "wall": 0.002}, "speed": [0.5, 4]}`, listen, compare `modes` and `decibels`, then `audio_contact_sound` with a `name`. It stores `"contact"` in `audio.json`, no files.
2. Give the real size in metres. A wrong size is the usual reason for a wrong pitch: the pitch falls with the size, for a bar with the square of its length. Use `wall` for everything hollow: barrels, crates, cups, pipes.
3. Tune with physical values, not with filters: `{"base": "wood", "loss": 0.04}` rings shorter, a lower `young` sounds deeper and softer, `held` is a grip or a full crate.
4. A physics scene: put `"sound": "steel"` (or `{"material": "wood", "wall": 0.02}`) on bodies, create `PhysicsSound`, `bind` once, `update` after every `Scene::step()`. Do not also play a bank sound for the same blow.
5. Many bodies: keep `impactsPerTick` and `streams` small, the loudest win. Check `stats().computed` against `cached`.
6. Check: CTest `contact_sound`, `contact_sound_demo`; record the mix for the result a player hears (`aiverse-audio`).

Rules: presentation only, never let the sound change the simulation. Resonators run through `resonatorBank` (SIMD, bit-exact with the scalar reference). Do not add a second impact synthesiser; explosions, voices and ambience belong to `aiverse-audio` and `aiverse-speech`.
