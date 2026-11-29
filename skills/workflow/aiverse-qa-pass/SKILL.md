---
name: aiverse-qa-pass
description: QA a built version of an AIVERSE game - patch notes as a test plan, version cut, data preflight, release build, one read-only tester per instrument (editor MCP, device, config), merged report with evidence, every failure routed back as one job.
---

# QA pass on a built version

The agent that wrote a change does not certify it. A separate tester plays the build and checks every
change entry against the running game. This recipe is the orchestrator's half and the tester brief.

## 1. Notes, then the cut

1. Range: `git describe --tags --abbrev=0`, then `git log --oneline <prev>..HEAD`. No previous tag: ask
   which commit was last handed over.
2. Every player-reachable change needs a notes entry with an id, **Where** (route from the main menu),
   **Expect** (what the screen or report shows) and **Touches** (other areas to re-check). Commits that are
   only tests, tools or docs need none. Fix vague entries before QA; "improved the shop" comes back NOT CHECKED.
3. Cut in one commit: bump `version` and `build` (`set_manifest`, or `game.json`), close the unreleased notes
   section under `<version> - build <n> - <date>`, open a new empty one, tag `v<version>`.

## 2. Preflight on data (cheap, before any build)

`rules_lint`, `map_validate` on every map, `ui_validate`, every `scenario_run` the project keeps, one
`match_run` per map. A red preflight is a job back to the author, not a QA finding.

## 3. Build

`skills/workflow/aiverse-release-build`: `toolchain_check` -> `build_estimate` -> `build_start {target,
config: Release}` -> `build_status`. Record version, build number, commit and platform per build. A platform
that compiled is not a platform that works.

## 4. Scope

| Build | Change entries | Smoke list |
|---|---|---|
| first handover, release candidate | all | all rows |
| intermediate | all | rows named by an entry's Touches |
| re-test after a fix | the fixed entries and their Touches | rows those touch |

## 5. One tester per instrument

| Tester | Holds (only driver) | Good for |
|---|---|---|
| editor | the open project through MCP: `play_start`, `play_command`, `ui_preview`, `view_screenshot`, `scenario_run` | entries, menus, settings, gameplay, phone profiles (`device_list`, `device_set {safeArea: true}`) |
| device-N | one emulator or device (`adb install`, `adb shell input tap`, `adb exec-out screencap -p`, `adb logcat`) | install, first launch, consent, ads, offline, Back, leaving and returning, update over the previous build, touch |
| config | nothing running | configured values a row asks for: sandbox flags, plugin ids, link targets |

Split by what an entry needs, not evenly. If the scope sits behind a tutorial or level, hand the tester a
save past it. The brief carries version, tag, commit, range, instrument, build path, entry ids and rows,
the starting save, the report path and the prohibitions below.

**Tester rules.** Every verdict is earned on the running game: a screenshot, a frame strip, a match or
scenario report, a log line. A value in `rules.json` is not evidence. Copy saves before the first launch.
Reach each entry by its Where, judge it by its Expect, then push on it: repeat, restart and check it
persisted, Back mid-way, leave and return, empty and maximum values, offline when it touches the network.
Open every capture before the next press. An editor result is not a device result.
Never: edit the game (no `rules_set`, `rules_merge`, `game_file_write`, map or UI edits, `set_manifest`,
`build_start`), real-money purchases, sign-ins, typed codes, tapping an ad through. A bug is reported, not fixed.
Rows marked for a human are left to the human; a row that seems not to apply is asked, never ruled N/A.

Per entry: `[id] PASS | FAIL | BLOCKED | WAITING ON HUMAN | HUMAN | NOT CHECKED`, instrument and route,
evidence paths, what the screen showed. Each FAIL is reproducible by a stranger: build, steps, expected,
actual, reproduced N of M, severity. Reachable changes in the range with no entry: UNDOCUMENTED.

## 6. Merge and audit the testers

One report per version: the build line, one table of every entry and row with status per platform and
evidence path, then bugs, UNDOCUMENTED, WAITING ON HUMAN. Counts add up to the scope; an entry without a
verdict is NOT CHECKED. Open the evidence behind every FAIL and a sample of PASSes; a PASS whose capture
does not show the thing becomes NOT CHECKED.

## 7. Route

Each FAIL becomes one job with the bug as its brief; each UNDOCUMENTED change goes back for a notes entry.
A fix is a new version. A release candidate is not ready while any FAIL is open, any mandatory row is NOT
CHECKED or any human row is unanswered - name them by id.

Related: `skills/verification/aiverse-visual-qa`, `skills/verification/aiverse-play-scenarios`,
`skills/verification/aiverse-feature-critic`. Runtime library: none. Workflow over the engine MCP play,
capture and build tools.
