# fledge-clients, stage 54: programs of the services of a game

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `nemi_meta_service` and `nemi_meta_validate` are `tools/programs/fledge/meta_programs.fdg`. They use `Service` of `engine/fledge/meta_service.fdg`, which
  keeps the state in memory; reading a part of `live` that is not there no longer makes it.
- Programs of `nemi_tools_fdg` can read their input line by line (`line` in `nemi_tool`). What they say goes out at once.
- `nemi_add_meta_service(target MODULES ...)` makes the same program with `--parts`; `nemi_meta_parts` in `engine/meta/CMakeLists.txt` finds what the parts need.
- Loot is drawn with the generator of `random`, which the system seeds at each start, no more with the random device for each request.

Results (Linux container, x64), old against new: 9,600 random requests in 120 games, the same bytes. A service with economy and social answers
"unsupported" to clans.

Stays C++ until its callers move (`engine/net/city`, `engine/net/online`, examples, tests): `engine/meta/{Service,Client,Backend}`. They hold state and callbacks of
the host; the rules are Fledge.

NOT RUN: `tests/skills/isolation.py` as a whole, macOS, Windows.

Next: the next part of the list of free parts.
