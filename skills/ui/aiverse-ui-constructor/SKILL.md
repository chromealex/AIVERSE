---
name: aiverse-ui-constructor
description: Guide an AIVERSE UI constructor session. Ask for the visual style when missing, generate ten numbered sprite kits for comparison, then save the user's preferred design. Use for exploring game UI styles, frames, button sets, controls and resource icon palettes.
---

# Choose a game UI style

Use this workflow for visual exploration before assembling a screen. Reuse an existing review when the user replies with a number. Keep the conversation in the user's language.

## 1. Establish the style

Use a style already supplied for this request. Otherwise ask one question and wait for an answer before generating anything. For example, “Какой стиль нужен для интерфейса — Modern, Flat, рисованное фэнтези, научная фантастика, пиксельный, неон или свой вариант?”

Map the answer to one of these generator modes.

- `illustrated` samples artwork from all 100 designs. `fantasy` uses designs 1–50 and `sci-fi` uses 51–100. Each review samples ten different frame groups.
- `auto` varies geometry, materials and ornament by seed.
- `modern`, `flat`, `pixel`, `candy`, `relic` and `neon` keep the selected shape language and explore ten accent palettes. Explain that these are color alternatives.

For a custom brief, match it to the closest mode and explain the interpretation briefly. Preserve an optional color with `--accent '#36dace'`. It stays fixed in auto and painted modes. In fixed styles it anchors the first swatch. If the user requires both fixed geometry and a locked accent, clarify which parameter may vary.

## 2. Generate ten previews

Use Python 3 and the native host CLI. Resolve `$SKILL_DIR` to the folder containing this file, wherever the skill is installed. Locate the built CLI on PATH or in the configured AIVERSE build tree. With a configured tools checkout, build it if missing using `cmake --build "$BUILD_ROOT" --target aiverse_ui_sprites`. Never substitute fabricated previews for an unavailable baker.

Set `$REVIEW` to a new review folder on the designated build volume, outside the game and source checkout. Keep its location private. Run the helper with the chosen style, as shown below.

```sh
python3 "$SKILL_DIR/scripts/compare.py" generate --cli "$BUILD_ROOT/aiverse_ui_sprites" --style modern --out "$REVIEW"
```

A fresh review gets a random batch seed. To reproduce it, pass `--seed` with the batch seed from `choices.json` and repeat the original style and accent options in a new folder. Each candidate gets a separate folder numbered 01 through 10, an expanded 1× PNG atlas, RCSS, metadata and `recipe.json`.

Check that generation completed with ten unique previews. Inspect the offline `index.html` and share the self-contained page or a capture using a safe project-relative deliverable link. Do not expose local machine paths. Ask which number from 1 to 10 the user prefers and wait. Do not modify the game or choose a favorite on the user's behalf.

## 3. Record the choice

Use the numbered position in this review, independent of the illustrated design ID or seed. For example, for choice 3 use the following command.

```sh
python3 "$SKILL_DIR/scripts/compare.py" choose --out "$REVIEW" --number 3
```

Verify `selection.json` contains the selected number, original recipe and matching PNG digest. Preserve the review. Return the selected kit and reuse the recipe for follow-up controls, sizes and colors. If a project export was requested, pass the recipe to `ui_sprites_preview`, confirm the result matches the selection and use `ui_sprites_create` with a fresh name. Do not overwrite any existing pack.

The native API is in `tools/art2d/UiSprites.h`. See `docs/ui-scripting.md` for component recipes. No runtime library. This is a workflow over the existing host CLI and MCP tools.
