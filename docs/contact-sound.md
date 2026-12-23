# Contact sound: impact, scraping and rolling from the properties of objects

An object sounds like what it is made of. The engine computes the sound of a blow, of scraping and of rolling from the
material, the shape, the place of the contact and the speed. There are no recordings and nothing is trained.

Code: `engine/audio/contact/`: `ModalShape.h` (vibrations of a shape), `ContactSound.h` (materials, blow, friction),
`PhysicsSound.h` (a PHYSIS scene that is heard by itself). Skill: `skills/world/aiverse-contact-sound/SKILL.md`.
Demo: `demos/contact-sound`.

## Three ways to use it

**A sound of the bank.** In `audio.json` the key `contact` stands where `file` or `synth` would. The bank computes it when it
loads, one variation per speed:

```json
"pipe_drop": {"contact": {"material": "steel", "shape": {"cylinder": [0.03, 0.8], "wall": 0.002}, "speed": [0.5, 5], "variations": 4}},
"crate_slide": {"loop": true, "contact": {"material": "wood", "shape": {"box": [0.6, 0.5, 0.6], "wall": 0.02}, "against": "stone", "motion": "scrape", "speed": 1.2}}
```

| key | meaning |
|---|---|
| `material` | a name (below), or `{"base": "wood", "loss": 0.03}` with any of `density` kg/m3, `young` Pa, `poisson`, `loss`, `grain` m, `rough` 0..1, `friction` |
| `shape` | `{"box": [x, y, z]}`, `{"sphere": radius}`, `{"capsule": [radius, height]}`, `{"cylinder": [radius, height]}`, metres; `wall` makes it hollow |
| `against`, `againstShape` | the other body (`concrete`); without a shape it is a floor and gives no sound of its own |
| `motion` | `impact` (default), `scrape`, `roll`; the last two are seamless loops |
| `speed` | m/s (2), or `[slow, fast]` |
| `variations` | 1..8 (3 for a range of speeds) |
| `at` | point of the blow, -1..1 of the half size; default: somewhere on the lower side |
| `force` | N, for `scrape` and `roll`; default: the weight |
| `held` | 0 free .. 1 gripped: rings shorter |
| `seconds`, `seed` | longest length (2), another set of places |

**A physics scene.** Give bodies a `sound` in the scene file ([physics.md](physics.md)) and pass the scene after every step:

```cpp
#include "engine/audio/contact/PhysicsSound.h"        // CMake: AIVERSE::contact_sound, needs AIVERSE_ENABLE_PHYSICS

audio::contact::PhysicsSound sound(audioEngine);
sound.bind(*scene, sceneJson);                         // "sound": "steel" or {"material": "wood", "wall": 0.02}
sound.bind(*scene, body, *findMaterial("glass"));      // or one by one; the body needs BodyDesc::hitEvents
// every tick
scene->step();
sound.update(*scene);
```

The loudest blows of a tick are played where they happen, bodies that slide or roll are heard as long as they move. The same
blow is computed once and kept. The physics is only read: motion is the same with and without sound (tested bit for bit).
`Scene::hits()` and `Scene::touches()` are available to other systems too.

**Direct calls.** `Body::make`, `impact`, `toClip`, `Friction` in `ContactSound.h`.

## MCP and Studio

| Operation | What it does |
|---|---|
| `audio_contact_materials` | the materials and their numbers |
| `audio_contact_preview` | computes a sound, returns mass, tones with their length, loudness and a WAV; saves nothing |
| `audio_contact_sound` | writes the sound into `audio.json` of the open game; the engine checks the bank first |

Studio: panel **Sound Generator**, tab **Contact**.

## Materials

`steel`, `aluminium`, `brass`, `glass`, `ceramic`, `stone`, `concrete`, `brick`, `wood`, `plywood`, `plastic`, `rubber`, `ice`, `bone`,
`cardboard`, `soil`. Values are typical ones for the class, not for one product.

## How it works

1. **Vibrations.** The shape is filled with up to 420 bricks and its lowest 32 free vibrations are solved once per shape
   (finite elements, 20 to 280 ms on one core of a cloud machine). Size, stiffness and density then only scale the result, so a new
   material or a larger copy costs nothing. Sheets and hollow bodies get 32 more tones that stand for the dense upper range.
2. **The blow.** Hertz' theory gives how long the bodies touch: hard, light and fast is short and bright, soft or slow is long
   and dull. Every vibration is excited as strongly as it moves at the point of contact.
3. **Ringing down.** Losses of the material plus the sound given off. An object that lies on others is damped.
4. **The click.** A body that stops suddenly pushes the air: this is what is heard of small solid objects.
5. **Friction.** The profile of the rougher surface is dragged through the contact at the sliding speed. Rolling averages the fine
   grain out.

Pressure is computed in pascals one metre away. Real contacts span about 100 dB; `toClip` folds that into the volume range
of a game mix.

## Checked

CTest `contact_sound`: a free steel bar within 3 % of beam theory, a free square plate within 3 % of Leissa's value, a ball on Lamb's
value, pitch halves when the size doubles, faster is louder and brighter, rubber is duller than steel, wood rings shorter, a push
at a node does not excite the mode, scalar and SIMD give the same bits, wrong bank entries are refused with a reason, a scene with
sound moves exactly like the one without. CTest `contact_sound_demo`: eight bars that differ in length only give a major scale
within 0.35 semitone. `tests/audio/contact_sound_mcp.py`: the three operations.

## Limits

- Hollow bodies are approximated: the walls vibrate, the air inside does not resonate. A bottle has no "note" of its volume.
- A dynamic triangle mesh sounds like the box around it unless `bind` gets a shape.
- No squeal of brakes or a violin string (stick and slip), no breaking: pieces of a broken object sound as separate bodies.
- Very fast blows (tens of metres per second) come out louder than a real one: the material neither yields nor breaks in Hertz' theory. Loudness is limited by the mixer.
- Rooms and walls between the source and the ear: [sound-propagation.md](sound-propagation.md).
- Presentation only: nothing is saved in a replay or a save game.
