# Retire the embedded Lua library

Implementation b706d46954 on d60f76851d. Removed engine/game/lua/triggers.lua and engine/game/lua/embed.cmake after the default dispatch moved to game/triggers.fdg. No project script was removed.

tests/tools/fledge_trigger_dispatch.py passed before and after removal. Compared old Lua, migrated mixed host and standalone Release for 4100 ticks on seeds 1–3, including checkpoints and save bytes. Both mixed hosts also matched eight override calls and one direct call. Rebuilt nemi_headless and passed fledge_headless_cli 1/1. This removes unused inputs with no runtime change. Prior Release timing for the dispatch switch was 56.81 to 56.54 ms in the mixed host.

Next, run project hooks directly in standalone headless. Progress before landing was 31.4% switched and 59.1% written.
