---
name: aiverse-artifact
description: Write a 3D game on the AIVERSE engine that plays right in the chat as an artifact. Use when someone asks for a game, a toy or a small 3D world on AIVERSE ("make a game on AIVERSE", "сделай игру на AIVERSE", "игра в артефакте"), in Claude or in Codex.
---

# A game on AIVERSE in one page

Two files make a game: `index.html` with the rules you write, and `aiverse.js`, the whole engine (2.6 MB in one script, from npm).
The engine draws the 3D scene, simulates bodies, makes the sounds and the music from your words and reads the keys, the mouse and the fingers.
**Never draw the game yourself**: no canvas code, no three.js, no WebGL. Never edit `aiverse.js`, never read it into the chat.

## Steps

1. Decide in one line: who the player is, what they do every second, how they win and lose. Ask nothing that you can choose yourself.
2. Write `index.html` from the template. It loads the engine from npm (next section says what to do where that is not possible).
3. Check it: open the page in a browser if you have one and look at `AIVERSE.errors` and a screenshot. In a headless browser on a
   software GPU the first screen takes up to a minute (`document.body.dataset.open` becomes `"true"`; `dataset.ready` when all plants have grown).
4. Publish `index.html` as an artifact (with `aiverse.js` next to it if you serve the file yourself) and give the link with one line on how to play.

## Where aiverse.js comes from

The npm package `aiverse-play`: `<script src="https://cdn.jsdelivr.net/npm/aiverse-play@5.1.0/aiverse.js"></script>`. Keep the version in the address.

A page that may not load from a CDN takes the file itself: serve it next to the page and load it by `<script src="aiverse.js"></script>`. The first that works:

- `npm pack aiverse-play@5.1.0` and take `package/aiverse.js` from the archive.
- The project folder or the repository already holds it: `/mnt/project-files/aiverse-artifact/aiverse.js`.
- Another AIVERSE game artifact that you can open: publish your page first, then copy `aiverse.js` from it with the artifact tool
  `copy_file` (list the artifacts and look for `aiverse.js` in the files of one).
- Build it: `apps/artifact/build.sh` in github.com/chromealex/aiverse, see its README (needs Emscripten and a full build of the web libraries of the engine).

None works: say that the engine file is missing and ask for it. Do not replace the engine with another library.

## Template

```html
<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><title>Coin run</title>
<meta name="claude:search" content="One or two sentences: what the game is and what the player does.">
<meta name="viewport" content="width=device-width,initial-scale=1"></head><body>
<script src="https://cdn.jsdelivr.net/npm/aiverse-play@5.1.0/aiverse.js"></script>
<script>
AIVERSE.play({
  title: "Coin run", help: "Collect ten coins.\n\nWASD: run. Space: jump.",
  actions: { jump: { keys: ["Space"], touch: "Jump" } },
  ground: { type: "grass" }, sky: { sun: 35 },
  sounds: { coin: "retro coin pickup" }, music: "happy adventure, 110 bpm, 8 bars",
  start(g) {                        // runs again on every new game: set all state here
    this.score = 0;
    this.hero = g.spawn({ shape: "robot", color: "#ff8a3d", at: [0, 0, 0], body: "walker", speed: 6, jump: 1.8, tag: "hero" });
    g.camera({ follow: this.hero, distance: 11, pitch: 25 });
    for (let i = 0; i < 10; ++i) {
      const coin = g.spawn({ shape: "cylinder", size: [.7, .12, .7], rot: [90, 0, 0], color: "#ffd23f", glow: .3, spin: 120,
        at: [g.random(-12, 12), .8, g.random(-12, 12)], body: "sensor", bodySize: [1, 1.6, 1],
        onTouch: who => { if (who?.tag !== "hero") return; coin.remove(); g.sound("coin"); g.effect("sparkle", coin.place);
          if (++this.score === 10) g.over({ title: "All ten!", text: `Time: ${g.time.toFixed(1)} s` }); } });
    }
  },
  tick(g) {                         // 60 times a second, whatever the frame rate is; g.dt = 1/60
    this.hero.walk(g.input.x, g.input.z, { jump: g.input.held("jump") });
    g.hud("score", `Coins ${this.score} / 10`);
  },
});
</script></body></html>
```

Units: metres, seconds, degrees, kilograms. `y` is up. The ground is at `y = 0` and is flat within `size` metres; hills begin behind it.
At camera `yaw: 0` the camera looks to `-z`, `x` goes to the right. A thing with `rot [0, 0, 0]` looks to `+z`.
A misspelt key stops the game with a message that lists the right ones: read it, do not guess.

## play({...})

| key | meaning |
|---|---|
| `title`, `help`, `touchHelp` (for phones: no keys in it), `lang`, `texts: {play, again}` | first screen; write in the language of the person, `<html lang>` too (`ru` and `en` have their own buttons) |
| `actions` | `{name: ["KeyF"]}` or `{name: {keys: ["KeyF", "Mouse0"], touch: "Fire"}}`; `touch: false` hides the phone button |
| `ground` | `{type: "grass"\|"sand"\|"snow"\|"dirt"\|"stone"\|"floor"\|"none", size: 40, hills: 1, color, preset: "lawn"\|"pasture"\|"meadow"\|"steppe"\|"wetland", tall: metres of grass, wind}`; `"none"` has no floor at all: spawn your own |
| `sky` | `{sun: height in degrees, side: degrees, night: true, horizon, top, sunColor, power, ambient, fog: 0..1}`; later `g.sky({...})` |
| `camera` | see `g.camera` |
| `gravity` | 20 by default (snappy jumps), 9.8 is Earth |
| `shadows` | half size of the shadowed square, 26 m |
| `sounds`, `music`, `musicVolume` | `{name: "words"}`, `"words"` |
| `stick: false` | no stick on phones |
| `autostart: true` | no first screen (sound then waits for a click) |
| `start(g)`, `tick(g)`, `frame(g, dt)` | your code; other functions in the object are yours, reached by `this` |

WASD, arrows and the phone stick are always `g.input.x`, `g.input.z`. Keys are `KeyA`…`KeyZ`, `Digit0`…`Digit9`, `Space`, `Enter`, `Escape`,
`Tab`, `Backspace`, `ShiftLeft`, `ControlLeft`, `AltLeft` and the right ones, `ArrowUp`…; `Mouse0` left, `Mouse1` right, `Mouse2` middle.

## g.spawn({...}) returns a thing

Look: `shape` (`box` rounded, `cube`, `ball`, `cylinder`, `cone`, `ring`, `crystal`, `wedge`, `capsule`, `robot`, `none`), `size` (number or `[x, y, z]`),
`edge` (rounding of a box), `color` (any CSS colour), `glow` 0..2, `gloss` 0..1, `alpha`, `scale`, `at`, `rot`, `light: {color, radius, power}`,
`spin` (degrees a second, for the eye), `bob` (metres).
Several parts make one thing: `parts: [{shape, size, at, rot, color, glow, alpha, gloss, edge, swing, phase, hinge}]`, places from the origin of the thing;
`swing` degrees makes a leg or an arm swing while a walker walks, `phase: .5` for the other side. Build heroes, cars and foes from 5 to 15 parts.
Nature: `plant: "oak"` with `height`, `seed` (oak, birch, silver-birch, maple, linden, chestnut, plane, poplar, pine, spruce, blue-spruce, palm, umbrella-acacia,
fever-tree, shrub, thorn-bush), `rock: "rounded"|"boulder"|"slab"|"shard"` with `height`. They are as heavy as a real forest: at most 3 kinds of plants and 50 of them.

`body`:
- `static` walls and floors; `kinematic` platforms and doors that you move by `at()` in `tick`; `dynamic` falls and is pushed (`mass`, `friction`, `bounce`, `drag`, `spinDrag`, `gravity`, `fast: true` for a quick small one);
- `sensor` touches and stops nothing: pickups, finish lines; `bodySize` makes it larger than the picture;
- `walker` a person or a beast: `speed`, `runSpeed`, `jump` (metres), `tall`, `wide`, `acceleration`, `airControl`, `strength`. Its `at` is under its feet; everything else is placed by its centre;
- `shot` flies by `velocity` and hits by ray, never passes through walls: `owner` (not hit by it), `life` seconds, `gravity: 0..1`, `onHit(thing or null, {x, y, z, speed})`, `onFade()`. It removes itself;
- without `body` it is only a picture.

Also `tag`, `data: {...}`, `onTouch(other or null for the ground, {x, y, z, speed})`, `onLeave(other)`.

## A thing

Read `x y z`, `vx vy vz`, `speed`, `yaw`, `ahead {x, z}`, `grounded`, `standsOn`, `alive`, `place` (`{x, y, z}`; a removed thing remembers its last one), `tag`, `data`.
Do `at(x, y, z)` (moves smoothly, carries riders), `teleport`, `velocity`, `push(x, y, z)` (adds speed in m/s), `rotate`, `turn` (degrees a second), `face(yaw)`, `lookAt(place)`,
`walk(x, z, {jump, run})` every tick for a walker, `walkTo(place, {jump, run})`, `aim(yaw)` (look one way, walk another), `scale`, `show(false)`, `color(c, part)`, `glow`, `flash()`, `light(power)`, `spin`,
`distance(place)`, `remove()`. A place is a thing, `{x, y, z}` or `[x, y, z]`.

## g

- Things: `all(tag)`, `count(tag)`, `near(tag, place, radius)`.
- Input: `input.x`, `input.z` (turned with the camera), `input.right`, `input.ahead` (plain, for cars), `input.held|pressed|released(action)`, `touch`.
- Camera: `camera({follow, distance, yaw, pitch, height, lag, fov, min, max, turn, behind, first, snap})` or `{at: [x, y, z]}` to look at a place. `behind: true` turns after the hero (cars),
  `first: true` sees by the eyes at `height`, the mouse is caught by a click; `turn: false` keeps the player from turning it. `shake(.5)`.
- Aiming: `eye`, `look`, `cameraYaw`, `pointer(y)` the place under the mouse at height `y`, `pick(ignore)` what is under the mouse or the cross, `ray(from, way, ignore)` → `{thing, x, y, z, normal, distance}` or `null` (`way` has the length of the ray).
- Effects: `effect(name, place, {scale, color})` with explosion, spark, sparkle, puff, confetti, splash, fire, smoke, trail, magic, snow; the last five go on until `.stop()`, `.move(place)` leads them.
- Sound: `sound(name, {at, volume, pitch, loop})` → `.set(volume, pitch)`, `.stop()`; `music(name)`.
  Words that sounds know: jump, coin, gem, powerup, laser, shot, explosion, hit, punch, sword, whoosh, footstep, door, glass, wood, metal, splash, water, fire, wind, rain, thunder, engine, siren, bell, click, heal, magic, teleport, growl, bird, victory, fail, plus big, small, deep, high, short, long, retro, distant.
  Words of music: calm, happy, epic, battle, chase, dark, mysterious, exploration, space, horror, sad, chiptune, lofi, orchestral, electronic, piano, `120 bpm`, `8 bars`.
- Text: `hud(id, text, "top left"|"top center"|"top right"|"bottom left"…|"center")` (`"center"` for a cross-hair), `note(text, seconds)`.
- Time: `time`, `ticks`, `dt`, `after(seconds, f)` and `every(seconds, f)` (each returns a function that cancels it), `random(a, b)`, `choose(list)`. Do not use `setTimeout`, `Date` or `Math.random` for the rules.
- Course: `over({title, text, delay})` ends the game and offers another, `screen({title, text, button, onButton})` a page between levels, `pause(on)`, `restart()`, `playing`, `save(key, value)`, `load(key, default)`.

## What makes it good

- Something to do within three seconds, a clear end, and a sound, an effect or `flash()` for every hit and pickup.
- Growing difficulty through `g.time`. Foes: `for (const f of g.all("foe")) f.walkTo(this.hero)`.
- Phones: every action has a `touch` label of one short word, `touchHelp` tells about the stick and the finger.
- Real depth: put things on several heights, plants and rocks around the edge, `fog` a little, one light that glows.
- Remove what flew away: `if (t.y < -10) t.remove()`. At most 300 moving bodies.
- `hud`, `help` and titles in plain words, in the language of the person.

Full samples in github.com/chromealex/aiverse: `apps/artifact/games/grove.html` (third person, foes, platforms), `tower.html` (aiming by the mouse, falling blocks), `night.html` (first person, night, waves).

## Codex and other agents

There is no artifact there, but the same page works anywhere. Put it in a folder, serve it (`python3 -m http.server 8000`) and open
`http://localhost:8000/` in the browser of the app; for others, publish the folder on any static host. Copy this file to the skills folder of the agent or point `AGENTS.md` at it.
