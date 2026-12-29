# Fledge port, area sim: the shapes of the modeling library

Date: 2026-12-29. Branch: `claude/project-thread-5t7520`, stages go into `claude/project-thread-85kgdi`.

## Done

- `shape_asked.fdg`, `curve_asked.fdg`: all kinds of geometry and curves of a model document, from the document to the mesh, with their checks and messages.
- `mesh_change.fdg`: all modifiers and the cuts of two meshes, except `remesh`, which needs the volumes of `VolumeCsg.cpp`.
- `mesh_brush.fdg`, `joint_reach.fdg`, `paint_bake.fdg`, `element_mesh.fdg`, `fur_coat.fdg`: brushes, ways of joints, baking of details, boxes, skeletons and foliage, fur.
- `view_draw.fdg`, `view_match.fdg`: a picture as a model: silhouettes, views, likeness.
- `answer.fdg` reads numbers, vectors and words of a document with the messages that the C++ had.
- `Advanced.cpp`, `Boolean.cpp` and `Curves.cpp` of `libraries/modeling` are gone. `FledgeMesh.h` there holds the way to Fledge: a document (`Asked`), a mesh (`take`).

Second part, the same day:

- `volume_field.fdg` (fields and their surface, also the modifier `remesh`), `volume_asked.fdg` (fields of a document), `cable_shape.fdg`, `outline_shape.fdg` (letters, logos,
  outlines with a bevel) and `model_shape.fdg`, which makes the whole "geometry" of a document with its modifiers in one call. Files that a document names are asked of C++ by
  `Shelf` (`FledgeMesh.h`), eight bytes at a time, as arrays cannot cross in callbacks.
- `VolumeCsg.cpp`, `Cable.cpp`, `engine/cables/Cables.cpp` are gone; `Outline.cpp` only finds fonts and files. `SdfField.h` names what `engine/render/fledge/VolumeField.h` has.

Third part, the same day:

- `document_tools.fdg` answers everything that takes a document and gives one (`done`): `document_edit.fdg` (values, edits, catalog, presets), `document_parts.fdg` (parts,
  patterns, generators), `document_joints.fdg` (joints and their keys), mirror and sculpt strokes. `model_space.fdg` has turns and matrices as models use them. In C++ it is
  one call, `done("name", {values})` of `FledgeMesh.h`.
- `Parts.cpp` and `Generators.cpp` are gone. The build itself (`Document.cpp`) asks for a plain document with `done("ready", ...)`.
- `places.text` takes up to 9 places.

Fourth part, the same day:

- `model_build.fdg` builds a whole model from a plain document: nodes, meshes, skins, materials (`model_paint.fdg`: pictures, bakes, fur), clips, levels and the report. The
  model goes to C++ through `ModelTaker` (`engine/render/fledge/ModelTaker.h`), which the readers of model files (`ModelFiles.cpp`) use too. Files, fonts and caches stay on the
  side of C++ (`Building` in `Document.cpp`).
- `model_scene.fdg` holds a finished model with its pose for questions about it, `model_inspect.fdg` is the inspector. In C++ a question is one call,
  `SceneRows(model, pose).seen("name", {values})` (`SceneRows.h`).
- `TextureBake.cpp`, `MeshOps.cpp` and `FurBuild.h` are gone, `Document.cpp` and `Inspector.cpp` only pass things on. `applyTextureBakes` is no longer a function of C++: only the
  build called it.

Fifth part, the same day:

- `scene_tools.fdg` answers all questions about a built model: `model_measure.fdg` (sizes, parts that float, bodies of physics), `model_motion.fdg` (physics of joints, the room
  that a joint has), `model_break.fdg` (pieces, destruction assets), `model_place.fdg` (rays, snapping, placing, drags, strokes on the picture), `model_recipes.fdg` (weights,
  clips from waves, copies).
- In C++ `SceneTools.cpp` builds the model and asks, `Viewport.cpp` keeps the camera, as `render::Camera` is C++. `Describe.cpp`, `Collision.cpp`, `Fracture.cpp`, `Destruction.cpp`,
  `Edges.cpp`, `Recipes.cpp` and `Joints.cpp` are gone. `parseJoints`, `jointMatrix` and `basisRotation` have no C++ name any more, only these files called them:
  `document_joints.joints_of`, `document_joints.matrix`, `model_space.upright`.

Sixth part, the same day:

- `glb_model.fdg` writes a model as a `.glb` file (`Export.cpp` lists the model for it), `model_pack.fdg` makes packages of models: the description, the catalog, the manifest, the
  readme, the sheet and the pictures of models (`AssetPack.cpp` keeps the order of the work). `model_moments.fdg` gives a model at a moment and makes a clip of a graph.
- PNG and JPEG files are still written by `stb_image_write` in `Export.cpp` and `AssetPack.cpp`: `use image` of Fledge brings a C library that `generate.py` refuses for WebAssembly.
  When Fledge has a writer of its own these two calls go.
- `Script.cpp` stays: it is the bridge from Lua, in which authors write scripts of models, to `document_tools.fdg`.

## Checked

- `exported`, `packs` and `moments` in `tests/fledge/model_shapes.cpp`: 600 GLB files with random names, pictures, materials and shapes, 4000 package descriptions (about 1500 good
  ones), 60 pictures of models, 12 whole packages with 1 to 38 models and 400 samples and clips are the same byte by byte, errors included.

- `questions` in `tests/fledge/model_shapes.cpp`: 6344 answers to random and spoiled questions of 14 kinds are the same bit by bit, errors included. The test keeps the first 2000
  turns. The tests `modeling_physics`, `joints`, `edges`, `sculpt`, `viewport`, `parts`, `generators`, `script` and `examples` pass.

- `builds` in `tests/fledge/model_shapes.cpp`: 4000 whole documents, good and spoiled (about 1150 models, 189 kinds of errors, 24000 answers with caches, GLB files, pictures and the
  inspector), are the same bit by bit except one texel of one baked picture, see "Differences" in `docs/fledge/sim.md`.

- `edits` in `tests/fledge/model_shapes.cpp`: 31000 answers for good and spoiled documents and 900 generated ones are the same bit by bit, errors included.

- `tests/fledge/model_shapes.cpp`, built against the old C++ and the new: 33615 digests are the same bit by bit, among them 3000 random and spoiled descriptions with up to three
  changes each. The test in the tree keeps the first 500. Only a prefix differs: "unknown geometry kind" and "unknown modifier" now begin with "modeling: " like all others.
- 1500 random volumes, cables, letters, drawings and outlines, partly spoiled, 250 of them made even again: the same bit by bit. One thing differs: the size of an outline without
  any triangle is 0, before it was -2e30. The test keeps the first 600.
- Linux, linked by hand with the libraries of the build: the tests `modeling_mesh_ops`, `generators`, `texture_bake`, `fur`, `parts`, `viewport`, `volume_fields`, `curves`,
  `edges`, `sculpt`, `examples`, `physics`, `joints`, `surface` and `image_text`, and `cables_geometry` pass.
- Times: `docs/fledge/sim.md`.

## Not run

`modeling_script`, `modeling_authoring`, `modeling_pack`, `modeling_image_text_mcp` and the tests through the modeling program (they need the editor library), GPU tests, Metal,
WebAssembly, MSVC, macOS, iOS, Android.

## Next

Of `libraries/modeling` nothing but the writers of pictures above. The CPU animation of `engine/render` (`AnimationGraph`, `Animation`, ...) is Fledge already, its C++ only calls.
