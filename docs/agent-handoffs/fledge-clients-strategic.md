# Strategic campaign world and battle host

Implementation 7c252a4747.

Base `1d8cb83910`. Before landing, 31.3% switched and 56.9% written.

Checked `engine/game/Strategic.cpp` and `Strategic.h` against `campaign.fdg` and `campaign_treaties.fdg`. Neither headless entry point offers a strategic CLI. The standalone Fledge API now supports the same campaign operations as the C++ host.

- `game/strategic.fdg` creates a world with faction, province and army components. Factions and provinces stay in seat and document order. The sequence of army entities survives dense pool removals. Orders run on a temporary packet and commit only after a successful answer. Campaign state, battles, province and army views, treasury queries, movement, recruitment, end turn, machine turns, diplomatic orders, treaty views and passage use the existing campaign rules.
- Read the same campaign change fields for initial creation and successful orders by factoring out `campaign._take_changing`. No wire layout or export signature changed. JSON restoration includes terrain and battle history. Checksum uses the strategic initial hash value and `Json::dump(0)` layout including newlines.
- `game/strategic_match.fdg` runs the battle through `match_setup` and `match_run` with score victory, the seed mixed with turn and province, a 20 Hz clock and two ticks of input delay. Each second, idle fighters attack the nearest opponent. A suspended order resumes with both lists of surviving units. The C++ consumer remains until integration.

## Checks

The interpreter passed 3/3 fixed and 3/3 float in `tests/fledge/modules/strategic_test.fdg` with filter `strategic `. Compared recruitment, income and machine turns with `tests/tests_mech.inc` and the treaty round, movement fence, human exclusion and exact 53-bit-plus seed with `tests/strategic_ai_diplomacy_test.cpp`. Checked matching checksums after restoration, including after battle. A one-second match exercised terrain substitution, attack commands and entity retirement. An initial test expected two archers to beat one spear after timeout. Their strength is 960 versus 1000, so the attacker victory fixture now uses three archers.

No native build, direct native checksum comparison, generated output update or 120-second ten-versus-four trial ran during the quiet period. Next regenerate campaign exports and compare the full native scenario and the standalone host under both numeric formats.
