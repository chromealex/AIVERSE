# museum-range-weapons (draft for AIVERSE-PACKAGES)

Draft manifest for the catalog package that carries the third-party weapon models of the museum
shooting range (hall 6). The payload is **not** in the engine repository (docs/packages.md: heavy
content goes to the catalog). Until the package is published, the files sit in
`demos/museum/assets-incoming/` (gitignored) and `scene.json` refers to them as
`../assets-incoming/<file>`.

| File | Model | Author | Licence |
|---|---|---|---|
| `fps_pistol_animations.glb` (115 MB, 4k) | "FPS pistol animations": arms + Springfield Armory XD Mod.2 Sub-Compact; clips `Armature\|FPS_Pistol_Idle`, `_Walk`, `_Fire`, `_Reload_easy`, `_Reload_full` | Cransh; arms "FP Arms" by bumstrum; pistol by raimeiyonke | CC BY 4.0 |
| `t77_handgun.glb` (44 MB, 4k) | "T77 Handgun" (skinned, clip `Firing`) | 4d_Bob | CC BY 4.0 |
| `akm.glb` (80 MB, 2k) | "AKM" (22 meshes, two copies in the file; the range shows one) | suspensy | CC BY 4.0 |

Sources:
- https://sketchfab.com/3d-models/fps-pistol-animations-0d7a343dcb6f401197a73c91aee93f6d
- https://sketchfab.com/3d-models/t77-handgun-7e6a5ffc9deb4994a4092ccdba85c965
- https://sketchfab.com/3d-models/akm-8a83e9522dab46c09ba45986eeb34aeb

Attribution (CC BY 4.0 requires it wherever the models are shown) is in the manifest's
`attribution` list and on the range's credits sign (tools/renderbench/museum_rooms/range.py).

To publish: copy the three files into `files/` of `models/museum-range-weapons/` in a fork of
AIVERSE-PACKAGES, add a real engine frame as `preview.jpg`, run `python3 tools/catalog.py check`
there (the files exceed 100 MB in total: use `tools/catalog.py upload`), open a pull request.

Planned (not done): an AKM 4k build from the author's HQ pack (`akm_high/`: FBX/OBJ + 8k
BaseColor/Metallic/Roughness/AO/Normal_DirectX PNGs). Offline step on the Mac: keep the akm.glb
geometry, downsample the textures to 4k, pack occlusion/roughness/metallic into one ORM map, flip
the green channel of the DirectX normals, write a glTF next to the GLB, cache it on KINGSTON.
