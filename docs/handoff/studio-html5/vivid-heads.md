# Character Creator · optional VIVID Heads

The existing human_creator panel discovers project content under VividHeads.
Follow docs/vivid-creator.md to generate the library. Validate the resulting
ZIP with python3.12 -B tests/vivid/head_library.py VividHeads.zip.
Run exerciseHeads from apps/studio-web/tests/vividHeads.tsx on a native
Studio dev host and a disposable project. The harness saves portraits to
human-looks. Use a fresh project or archive the previous QA outputs first.

Check both groups, the bare and hair variants, clay and the 50/50 blend.
Neutral portraits use the full camera, neutral rig and idle disabled.
Ensure artist edits survive changing hair and that missing packs show
installation guidance. Existing imported-model presets remain available.
Do not assign arbitrary imported meshes a VividHead identity. Source assets
are local. The optional archive is independent of the Medical SDK plugin.

Limitations include no skeleton, body, facial animation or cross-group morphs.
Hair uses cards and may overlap the face at extreme settings. Keep source
asset GUIDs for saved looks. No website deployment or plugin update here.
