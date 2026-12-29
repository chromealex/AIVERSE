# Fledge, apps: stage 77, rules of materials

- `apps/editor/fledge/material_rules.fdg` holds what the material operations of the editor decide: which keys a material may have and what
  they may say, merging into a saved one, `base` and all that a material builds on, who uses one before it is deleted, which part of a
  model gets it, and the rows of `material_list`.
- `apps/editor/core/MaterialOps.cpp` (1209 lines, now about 1115) keeps the files, reading models, textures, and asks the parts of the engine
  that read a shader graph, a neural material, MACRO relief and light under the skin. `materialKeys()` is gone: nobody called it.

Compared outside of the tree with the C++ from before, two copies of a game side by side: 18,000 random calls of `material_list`, `_get`,
`_set`, `_delete` and `_apply` give the same answers, files, rules and changes, but for 6 calls whose material had the key `subsurface`
twice and both wrong: another one of the two problems is named.

As fast as before, in ms: list 0.35 to 0.33, get 0.09, set 0.49 to 0.40, delete 0.39 to 0.35, apply 3.1 to 3.0.

Not run: the full build with this stage, Windows, macOS.
