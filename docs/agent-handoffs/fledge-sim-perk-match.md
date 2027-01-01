# Perks in a running match

Base 89e47e5f4a. Registration 732c7392f0. Implementation f5a960ad69.
Shared measurement 31.4% switched, 59.3% written.

## What moved

Compared engine/mechanics/Perks.h with engine/fledge/perks.fdg and
game/perks.fdg. The existing policy already computes level costs,
stat scaling and health, deck and perk constraints, initial grants,
selection, offers including rerolls and bot choices. The typed owner
already packed definitions and progress, applied offer events and
provided direct XP and perk grants. This stage fills in the public
queries over those same rules and the remaining match operations.

- game/progression_setup.fdg admits a seeded player after validating the
  deck, copies all deck slots and perk lists, and returns the ordered
  PlayerAdded and InitialPerk events. Rejection leaves player and RNG
  state intact. admit exposes the deck diagnostic to match setup, with
  an empty event list for a refused join. The boolean add_player call
  preserves the existing success test for either kind of rejection.
- game/progression_loading.fdg exposes definition errors. Match setup and
  game/library_progression.fdg use the same seeded owner and admission.
  game/rule_heroes.fdg clears perks in place through game/perks.fdg.
- Typed queries cover progress, kill XP, availability, slot membership,
  squad size, counts and effect stages. The public selection call now
  rejects negative indices before reading the offered item. The higher
  level match command had already guarded this case. Offer cancellation
  wraps its revision at 32 bits and ID conversions preserve the high bit.

## Checks

Linked only the individual native tests, Json.cpp and Fixed.cpp with
the existing Fledge archive. tests/libraries/perks_tests.cpp passed
in fixed and float, including deck, progression, settings, pickups,
summons and saves. tests/fledge/compare/old_sums/perk_match.cpp gave
7360903013565931917 in each mode. The comparison covers 32 seeds, the
events for joining, granting XP, opening, rerolling and choosing twice,
queries, and all bytes of five kind-104 records per seed. The native
header already calls the shared policy. This comparison checks the
surrounding gameplay API and its persistent effects.

Pinned 7e23e18aa9 interpreter ran tests/fledge/modules/perk_match_test.fdg
3/3 and library_progression_test.fdg 2/2 per mode. Both reproduced the
expected behavior, including the native digest for the matches and
the existing library fixture hashes. game/rule_heroes.fdg checked in
both modes. The first type check rejected a nested optional result.
Successful admission always emits PlayerAdded, so an empty result
now denotes refusal without another wrapper.

## Integration

Perks.h is Ready for callers to move. Keep it for native clients of
PerksData.h, PerksPersistence.h and the library tests. Refresh generated
sources at integration for the shared effect stage helper in perks.fdg.
No export signature changed. No complete headless rebuild or performance
measurement was done in this stage.
