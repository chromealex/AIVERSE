# artifact-player: a game on AIVERSE in one page

Branch `claude/project-thread-0erha0` for `5.2.0`. Ask: a person asks Claude for a game on AIVERSE and sees it in the artifact.

- Player `apps/artifact/`, skill `skills/workflow/aiverse-artifact/SKILL.md`, shared demo link step moved to `demos/shared/link.sh`
  (soft-ground demo rebuilt with it: links).
- `node apps/artifact/check.cjs URL FRAMES`: grove, tower, night, phone; report in `docs/evidence/artifact-player-check.json`.
- The grove also started and was played in a local copy of the artifact frame with its content rules, no errors.
- Not checked: a real GPU, Safari, Firefox, real phones, the sound by ear, the Codex browser.
- The first version loaded long and died on an iPhone in the Claude app. Then: one variant of a plant, no closest detail and small pictures on a phone,
  thinner grass, 96 MB of memory at the start and 512 MB at most, a trace of the start in localStorage (a broken start is named and the next one is lighter).
  Not confirmed on the phone yet.
- First screen of the first version on a 4-core software GPU: 38 to 74 s.

Next: the owner chose an npm package: `apps/artifact/package.sh` makes it, the owner publishes it, then the skill gets its address first;
a site demo; roadmap item done after acceptance.
