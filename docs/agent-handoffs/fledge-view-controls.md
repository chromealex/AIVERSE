# fledge-view, stages 26 to 34: gestures, keyboard, hero, plants, paint, sprites, fields, rules of the elements of help, sounds

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- Stage 26: `engine/fledge/region_swipe.fdg`, `engine/view/fledge/RegionSwipe.cpp` (out of `RegionSwipe.h`).
- Stage 27: `engine/fledge/planet_plants.fdg`, `engine/view/fledge/PlanetPlants.cpp` (out of `GamePlanetFlora.cpp`).
- Stage 28: `engine/fledge/ui_keyboard.fdg`, `engine/ui/fledge/KeyboardFile.cpp` (out of `UiKeyboard.cpp`).
- Stage 29: `engine/fledge/hero_controls.fdg`, `engine/view/fledge/HeroControls.cpp` (out of `DirectControls.cpp`).
- Stage 30: `engine/fledge/paint_field.fdg`, `engine/view/fledge/PaintField.cpp` (out of `GamePaintLayers.cpp`).
- Stage 31: `engine/fledge/sprite_file.fdg`, `sprite_lay.fdg`, `engine/view/fledge/SpriteFile.cpp`, `SpriteLay.cpp` (out of `GameSprites.cpp`;
  `GameSpriteShadow.cpp` is gone). The tests of tiers, decals and casters are in `sprite_lay.fdg` now.
- Stage 32: `engine/fledge/field_sheet.fdg`, `engine/view/game/fledge/FieldSheet.cpp` (out of `GameFieldView.cpp`).
- Stage 33: `engine/fledge/overlay_rules.fdg`, `engine/view/game/fledge/OverlayRules.cpp` (out of `GameOverlays.cpp`). What stays in C++ there looks up
  units, radii and values in the ECS.
- Stage 34: `engine/fledge/game_sounds.fdg`, `engine/view/game/fledge/GameSounds.cpp` (out of `GameAudio.cpp`).
- Results and times: docs/fledge/view.md, "What a player does with fingers and sticks" and "Paint, sprites and plants of the view". Slow places are
  marked "to do": the user wants the port first and the speed at its end, before 6.0.0.

Not run at this commit: Metal, a phone.

Next: fonts, the rest of particles; particles and the interface on the GPU.
