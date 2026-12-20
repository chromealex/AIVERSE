# Workshop command localization · 5.2.0

## Delivery plan

Base `3c3272df409baab18add0cabddad1b748dc05a0f`. The client displayed English card names in both the HUD grid and the targeting hint even after switching to Russian. The game language tables did not include command labels.

Use the existing extractor, language catalog and HUD. Give command labels their own key namespace. Check explicit references, untranslated fallback and a shared identifier with an ability. Translate every Workshop card, type, player and map name. Exercise the English and Russian HUDs with the same mouse and touch event sequences. Keep command definitions, indices, default arguments and game state unchanged.
