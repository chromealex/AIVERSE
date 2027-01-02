# The editor and MARKUP in Fledge: takeover (after stage 134, 2026-12-29)

For whoever goes on with this area. Nothing of it is anywhere but on GitHub: `claude/project-thread-85kgdi` (shared branch of the port) and
`claude/project-thread-cysi54` (the unfinished stage 135, one commit on top of the shared branch).

## Area

`apps/editor` and MARKUP. Also the files of `apps/studio-native` that handle assets: `StudioAssetTransfers.cpp`, `StudioAssetReferences.h`,
`StudioAssetUsage.h`, `StudioMoveJournal.h`, `StudioMaterialPublicationJournal.h`. Not here: `tools/` (game clients), other shells of Studio and services, and
the operations Mocap, Video, Splat, PhotoFoliage, NeuralMaterial, Prisma, HumanCreator, Physis with their previews (a stream of their own).

## Done

Stages 1 to 134, each with a handoff `docs/agent-handoffs/fledge-apps-*.md`; the state by files is in `docs/fledge/apps.md`, what is ready and only waits for its
callers in its section "Ready, waits for its callers". `python3 tools/fledge/progress.py` at stage 134: 31.4 % of all lines moved, 53.8 % written, shaders 93.2 %.

## Half done: stage 135, references between assets

Commit "Editor in Fledge: references between assets, not compared yet" on `claude/project-thread-cysi54`:

- `apps/editor/fledge/asset_references.fdg`, all of `StudioAssetReferences.h`: what materials, types, maps and models name; the window of an asset; checks before
  assets move; new links in models and materials (`repaired`); `canonical`. It compiles and passes the lint. **It has no test of its own and was not compared.**
- `asset_repairs.fdg` and `resource_edits.fdg` have a few functions public for it; `material_journal.fdg` uses it in place of its own copy.
  Their own tests pass; the comparison of materials was not run again after that change.

To finish: a program like `tests/fledge/compare/editor/journals/oldp.cpp` with random projects (glTF, GLB, OBJ with MTL, DAE, materials in files, maps in folders,
links, broken files) that calls `studioCollectProjectAssetReferences`, `studioPlanGltfRepairs`, `studioCanonicalGltfRepair`, `studioCheckMapAssetPaths`,
`studioCheckGltfRelocations`, `studioMoveReferenceImpact`, `studioDependencyTraversalJson`. Expect other texts of errors only where a path of the machine was in them,
and "GLB stream chunk" for "GLB dependency chunk". Then a test, a row in `docs/fledge/apps.md`, the manifest `docs/features/fledge-apps.json`, a handoff.
`StudioAssetUsage.h` still needs its walk over the text files (`studioProjectTextFiles`, `studioNamedContent`, `studioAssetMentions`; the rules are Fledge already,
the scan of recovery is `text_scan.fdg`).

## Left, in order

1. Two additions to Fledge, `chromealex/fledge`: PR 139 (`fs.lock`, `fs.unlock`) and PR 146 (`fs.set_mode`, on top of 139). Both wait for their CI: of 139 the
   finished jobs are green and five were still queued or running, 146 had not begun. The owner lets the port merge its own PRs when the CI is green: 139 first.
   Then raise `engine/fledge/generated/VERSION` with all packages in the `fledge.lock` files, and replace `Disk` of `project_journal.fdg` (functions that callers
   give) by direct calls of `fs`.
2. `StudioAssetTransfers.cpp` (3216 lines): the rules of moves are in `asset_moves.fdg`, the journal in `move_journal.fdg`.
3. `apps/editor/core/MapCollabFiles`, `MapCollabJournal`; then `MapCollabSession` over `engine/fledge/collab_*.fdg`.
4. Replays of `SpectraGraphOps`.
5. Answers of the other operations in the editor without a window (`headless.fdg`; an unknown question goes to `Host.other`), by how many need them: ground,
   geometry, game wizard, Motion Director, materials, textures (`texture_graphs.fdg` and `texture_journal.fdg` are there), planets, campaign, branding, XR, worlds,
   sound, water, TerraWeave, caves, time. `tests/fledge/compare/editor/headless/soft129.txt` is the list.
6. `WorldInspect`, `FileAssoc`, known projects, new and old projects (create, migrate).
7. Playing from the editor (`host.play`, `raid_run`, the match at the end of `MapDoc::validate`): waits for the setup of a match in Fledge.
8. `MapDoc.cpp` last: more than a hundred files of C++ use its fields.
9. Speed, at the end of the port and before 6.0.0: the table "Slower than the code before" in `docs/fledge/apps.md`.

## Rules of the owner

- In the end no C++ and no Lua; 6.0.0 only after the full move, so no links that will be thrown away: Fledge calls Fledge. A link to C++ only where the branch
  would not build without it. A module may land unconnected if a comparison holds it.
- Look first what `std` and `packages/` of Fledge have; no copies of algorithms in the engine; what is missing goes into the package by a PR.
- Nothing is dropped because nobody uses it. RmlUi stays, ImGui goes, miniaudio and Opus move in 6.1.0.
- A handoff for each stage, in the same push. A report to the owner names the percent moved. Never set the tag 6.0.0.

## How to work

- Compiler: build Fledge at the commit of `engine/fledge/generated/VERSION`, `export FLEDGE=<binary>`. After a merge: `python3 tools/fledge/generate.py`. Land with
  `tools/fledge/land.sh` (merge, generate, check of syntax, push); generated files are not solved by hand.
- A module: `$FLEDGE fmt|check|lint|test apps/editor/fledge/x.fdg`. Modules of `engine/fledge` are links in `apps/editor/fledge`; do not write through them with
  tools that replace files (`sed -i`).
- Comparing with the C++: `tests/fledge/compare/editor/README.md`.
- Operations: groups of `ops.fdg`; `apps/editor/core/FledgeOps.cpp` is their host in C++, `headless.fdg` and `*_host.fdg` in Fledge.

## Traps

- Names of structs are unique in a library, and no type may be exported by two libraries. Exported structs have their largest fields first.
- `let` of a module holds numbers or texts; no tuples; a parameter may not have the name of a used module; `xs[a..b]` copies; no escapes such as `\x01`; `str?!` is no type.
- Results of an exported call die at the next one: copy them at once. Do not include `nemi_fdg.h` in public headers.
- Numbers of JSON keep their text: `ops.whole_of` reads them as the C++ `getInt`. `data.indented(x, 2)` is `dump(2)`, `data.write` is `dump(-1)`.
- `fs.copy` obeys the umask; permissions need `set_mode`.
- After the raise to daf7494932 the locks had hashes of older packages until 02a6e025a8: run `fledge fetch --locked` once.
- Red before the port and not of this area: `fledge_shaders_gles`, two tests of Studio (asset generation contract, `BuildingGenerationTests.cpp`), the audit of
  skills (`VirtualTextureSampling.h`), the gate of `cloud-build.json`.

Not run for these stages: a full build, CTest, Studio, WebAssembly, Windows, macOS, iOS, Android.
