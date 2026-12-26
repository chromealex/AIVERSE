# artifact-player: a game on AIVERSE in one page

Branch `claude/project-thread-0erha0` for `5.2.0`. Ask: a person asks Claude for a game on AIVERSE and sees it in the artifact.

- Player `apps/artifact/`, skill `skills/workflow/aiverse-artifact/SKILL.md`, shared demo link step moved to `demos/shared/link.sh`
  (soft-ground demo rebuilt with it: links).
- `node apps/artifact/check.cjs URL FRAMES`: grove, tower, night, phone; report in `docs/evidence/artifact-player-check-site.json`.
- The grove also started and was played in a local copy of the artifact frame with its content rules, no errors.
- Not checked: a real GPU, Safari, Firefox, real phones, the sound by ear, the Codex browser.
- The first version loaded long and died on an iPhone in the Claude app. Then: one variant of a plant, no closest detail and small pictures on a phone,
  thinner grass, 96 MB of memory at the start and 512 MB at most, a trace of the start in localStorage (a broken start is named and the next one is lighter).
  Not confirmed on the phone yet.
- First screen of the first version on a 4-core software GPU: 38 to 74 s.
- The owner then said the first load on a Mac is still long. Measured on that Mac with the shaders of another demo: eight big programs one after another
  2.4 s, side by side 1.3 s. Now the shaders of the player are built in the background side by side, the sounds and the second shape of a tree are made
  behind the first screen, slow loading frames no longer change the picture quality (that built every shader again), and a software GPU starts with the
  light picture. In the cloud the grove went from about 70 s to 26 s; its work without any drawing from 8.2 s to 5.8 s, most of it leaves and trees.
  The new start is not measured on a real GPU yet.
- The owner: better, but it hangs at 100%. The bar was full from the first frame, before any plant or shader was counted. Now it shows real work, the first
  screen opens when there is a picture and the other plants grow behind it (an early press waits for them), and leaves are painted at 128 pixels
  everywhere. Without drawing: first screen 2.6 s and all loaded 4.3 s (was 5.8 s for both); on the software GPU 15 s and 27 s.

The owner accepted the start ("good now" on a Mac, "will do" when asked about the iPhone). The engine file is on npm since 2026-12-23: `aiverse-play` 5.1.0, the same bytes as the build of
28f992303 (made by `apps/artifact/package.sh`, published by the owner). The skill loads it from the jsDelivr address; its template was played with the package file.

The site page is `demos/artifact-player` (samples in two languages, engine bytes of the npm package); its build is the archive the release publishes with `--demo-root`.

Next: a new package version with 5.2.0 and its number in the skill and in the demo README.
