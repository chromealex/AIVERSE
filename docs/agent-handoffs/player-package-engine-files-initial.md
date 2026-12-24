# Racing, first person and voxel games run outside the engine folder

Branch `fix/actor-client-package-paths`, base `main` at d041688cf1.

## Problem

Actor and voxel projects worked on the desktop only inside an engine folder and with `--project`.

- Exported game: `main.cpp` reads `game.json` to pick the host, but `run()` sets the content root later. The file is not found, so the strategy client starts and shows `rules: no types defined`. If the host were picked, it would load a sample from the templates folder, because that is the default without `--project`.
- Player in a Studio package: the hosts call `current_path(engineRoot)` and read `engine/assets/...` from there. A release build has an empty source path, so `current_path("")` throws and the player exits with code 1.
- Studio hosts the actor client in its own process, where nothing sets the current directory. The texts are missing and the panel shows the keys.
- Strategy projects start in the packaged player, but `--project` becomes the content root and hides `content/engine`, so the HUD documents are not found.

## Change

- `platform::resolveContentRoot()` is the code that `run()` had on Windows, Linux and macOS. `main.cpp` calls it before it reads `game.json`.
- Without `--project` the actor and voxel hosts use the content root.
- The hosts name project files by full path. `readContentFile` also looks up such a path in the mounted pack.
- The hosts read `engine/fonts/ui.ttf`, `engine/lang` and `engine/actor_audio.json`, and do not change the current directory.
- `useEngineAssets` takes the path of the player. Order: the engine folder, `content/engine` next to the player, `Resources/content/engine` of a macOS bundle.

A relative `--session-token-file` is now relative to the directory of the caller, not to the engine folder.

## Evidence

Windows 11 x64, MSVC Release:

- `aiversebuild --target windows` for `racing` without the fix: the strategy menu opens with `rules: no types defined`. With the fix the race starts.
- The same export of `voxel_sandbox` with the fix: the world and the HUD are drawn, the picture looks the same as with `--project`. It was not exported without the fix.
- The same export of `skirmish` with the fix: the menu opens and a match runs with the HUD.
- The three exported games also ran with the source path in the exe replaced by a folder that does not exist.
- Player in a Studio package without the engine folder, with the fix: `fps_arena`, `racing`, `voxel_sandbox`, `skirmish` start with texts and HUD. The development build runs the same projects, also with a relative `--project`.
- `studio_game_surface` fails without the fix and passes with it.
- Packaged Studio, Play in the Game panel: `fps_arena`, `racing`, `skirmish` pass and show the texts. This run was made before the content root commit.

Linux x64 gcc: `aiverse_client` builds, `aiverse_hosted_view_tests` passes with the new checks: https://github.com/VirtualMaestro/AIVERSE/actions/runs/51599903653

## Not run

macOS, protected builds, the full test suite with this change, the Mac quick gate.

## Next step

Review; squash into main. On macOS: export a racing project and start it, and use Standalone player from the packaged Studio. Exports for Android, iOS and web do not contain the actor and voxel hosts and still open the strategy client without a warning from aiversebuild.
