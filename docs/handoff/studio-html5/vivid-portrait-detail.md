# VIVID · Portrait detail

Use the existing VividActors archive in project content. No new plugin or model pack is required. In Character Creator select full body, Iris and waves. Show the actor, then switch to the face camera under neutral lighting. Check eyebrow continuity, iris edges and the top of the hair. Repeat with Ama and curls, then Luca and short hair.

For an older textured actor, match its source and choose «Обновить материалы портрета». This replaces portrait preset values, retains other values, material roles and the face. Undo before saving if you want the earlier settings. Check hair detail near 0 and 0.9. Legacy root maps use 0. Packed attribute atlases ignore the new value.

The native Studio probe in apps/studio-web/tests/vividHeads.tsx measures from the show click to observed runtimeReady. It separately records PNG availability after save, reopen, camera, lighting and a deliberate settling interval. Identical selections can already be ready. Repeat in a new process with the same project and record disk contention and shader cache state. Keep process startup and GPU cache invalidation separate.

Compare docs/devlog/media/2026-12-04-vivid-portrait-detail with docs/evidence/vivid-portrait-detail-host.txt. The geometry still needs finer hair cards around the crown and temples. Profile first-use pipeline creation separately before setting a latency budget.
