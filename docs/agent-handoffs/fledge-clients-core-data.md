# fledge-clients, stage 55: rest of engine/meta and engine/data

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

The user's rule of 2026-12-29: no bridges to C++ that will not stay. So these modules have no exports; the old C++ goes with its last caller.

- `engine/fledge/meta_client.fdg`: a player's requests to the services of a game, with the outbox. For `engine/meta/{Client,Backend}.cpp`.
- `engine/fledge/section_reader.fdg`: strict checks of a section of a map. For `engine/data/SectionReader.h` (callers: soft ground, heat).
- `engine/fledge/project_keys.fdg`: names of keys before 5.0. For `engine/data/ProjectKeys.h`. `city_build.fdg` and `match_config.fdg` use it now.
- `tools/nemibuild/fledge/asset_licenses.fdg`: the check of `asset-licenses.json`. `nemibuild` calls it, and the program `nemi_asset_license_audit` of
  the tests is it (`tools/programs/fledge`). `engine/data/AssetLicenses.h` stays for the operation `asset_license_check` of the editor.
- `engine/meta/Service` and `engine/data/{Sha256,Base64,Checksums,PngWriter}.h` are only calls of Fledge already.
- `engine/assets/ui/lib/meta.lua` only gives `engine/ui/fledge/menus.fdg` to the Lua of games and goes with that Lua.

Results (Linux container, x64), old against new: 450 random projects with licences, the same bytes; 30,000 random documents for the other three
modules, the same answers. `tests/asset_license_import.py` passes with the new program (without the converters).

NOT RUN: `nemibuild` with a Release build as a whole, macOS, Windows.

Next: the next part of the core in the list of free parts.
