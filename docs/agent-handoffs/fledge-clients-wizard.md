# fledge-clients, stage 16: games of the wizard

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/ui/fledge/{wizard,wizard_rows,texts}.fdg`: levels, upgrades, daily reward, result of a match, hints, and what the screens show of them. `menus.fdg`
  has the parts `wizard`, `wizard.home`, `wizard.result` and the actions `wizard.*`.
- `engine/fledge/scripts/state.fdg` and new functions of `view.fdg` and `game.fdg`: what the hints and the tutorial panel ask.
- `tools/wizard/kit`: screens without scripts, `scripts/view/wizard/{hints,tutorial_view}.fdg`; `ui/wizard_meta.lua` is gone.
- The wizard (`apps/editor`) writes view scripts as `.fdg`, the hints as `scripts/wizard/hints.json` and no `ui/main.lua`.
- Mended: the button that doubles a reward stayed after it had; two clicks before the ad had answered gave the reward twice.

Results (Linux container, x64):

- 7500 clicks and events by chance (three seeds, 2500 each): the same as the old Lua with the two faults mended there. Old kits with Lua work on the new engine.
- The hints and the tutorial ask for the same as the old Lua in each frame. Times are in `docs/fledge/clients.md`.
- `fledge_game_menus`, `fledge_view_scripts` and `nemi_fledge_wizard_tests` pass in the full build, and `nemi_client` links.
- The wizard makes a project that can be played: `nemi_tests game_wizard`, 54 checks.

Still Lua in the kit: `tutorial.lua`, `meta_bonus.lua` (simulation scripts, they move with ScriptApi).

NOT RUN: touch devices, WebAssembly, MSVC and MinGW, macOS, iOS, Android, the wizard in Studio by hand, `nemi_tests` as a whole.
