# Editor imports of the shared match checksum

Implementation 5e516e2571.

The editor links actor gear to the same fnv_sum as the game. Its diagnostic
path now needs digest, pools and ecs_world. Expose all three from the engine
as relative links alongside the existing editor imports. Reviewed the byte
feed and section recording in engine/core/Hash.h. Neither implementation,
the length prefix nor any expected checksum changed.

python3 tests/fledge/editor_game_imports.py failed on game/digest.fdg before
the links and now resolves 56 modules. On macOS with 7e23e18aa9 the editor
package passed actor_rules fixed and float (34 each), map_host (71),
map_issues (71), road_host (69) and tile_host (66). The initial module
sweep logged six FDG0005 failures before the repair.
Next check the editor package from a fresh checkout with links enabled.
Progress is 31.3% switched and 58.3% written.
