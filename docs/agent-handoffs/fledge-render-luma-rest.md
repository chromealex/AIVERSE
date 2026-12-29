# fledge-render — the small rest of LUMA

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-casters.md.

- `luma_kernels.fdg`: which programs a card gets, all `create*` functions of `LumaWeave*.h` and the table of `LumaScreen.cpp`.
- `cast_seen.fdg` (`LumaCpuAlphaDrawCapture.h`), `cast_strata.fdg` (`LumaStrataCasterSource.h`), `lamp_sources.fdg` (`LumaWeaveLegacyBridge.h`).
- `ao_pages.fdg`: `retainModelAlphaCoverage`, `LumaWeaveHybridAoAlphaRegistry.h`, `LumaWeaveHybridAoAutoAlphaAtlas.h`.
- `cast_roster.fdg`: `in_order` is public. `distance_tree.fdg`: `card_may_measure`.
- Most headers `Luma*.h` are in "Ready, waits for its callers" now. No C functions were made.

Compared with the old headers by scratch programs, GCC and Clang, no difference: 4000 random cards with 79 programs each, 8000 random scenes
(draws, sealed pictures with rays, lamps), 4000 random games with covers and pages (numbers in docs/fledge/render.md).
`fledge test` passed for all six files.
Not compared by a run: `cast_strata.fdg`.

Not ready: `LumaCastRows.*`, `LumaGpuAlphaPacket.h`, `LumaGpuReliefPacket.h`, `LumaGpuTerrainRelief*.h`, `LumaTerrainReliefWire.h` (words of `cast_rows.fdg`
are there, the packets around them are not), and the headers with texts of shaders: `LumaWeaveHybrid{MaterialQuery,NativeQuery}.h`,
`LumaWeaveHybridAoNativeOpaqueValidation.h`.

Next: materials of the ground (`TerrainControl*.h`) with these packets, then `GeometryScene`.

RUN: cloud Linux x64, the comparisons and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
