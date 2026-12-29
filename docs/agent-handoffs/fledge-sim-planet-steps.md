# Fledge: banks, footings, frames, wires, weather for plants and dead trees on planets

Area sim of the move to Fledge, 2026-12-29.

## Done

- `planet_steps.fdg` with `engine/fledge/PlanetSteps.h`: how far a bank moves, which buildings lose their footing, whether clay and loose ground stand as
  they should, which way is up for a character, the nearest wires, what weather leaves for plants, which dead trees may go.
- The eight headers of `nemilib/world` that had this in C++ only gather what Fledge asks for.
- Before it: 28 files of this area refuse what is not a number again, as the C++ did (`real.in_range`, `real.at_most`). Compared with the C++ for every state and
  setting that can be copied as bytes, one number after another made not a number.

## Checked

- Old and new C++ side by side, six groups of scenes on planets: 300 of each for two seeds in fixed point and in float, 2000 for two more seeds in fixed point,
  equal bit for bit. `tests/fledge/planet_steps.cpp` keeps digests of the old code.
- Times of old and new: 4 nodes 1.18 and 1.49 us, 1000 nodes 374 and 424 us for wires; a character that stands 0.56 and 0.56 to 0.79 us. Wires are slower: in the
  list of slow places of `docs/fledge/sim.md`.

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly. The digests of the test were taken, the installed test itself was not yet built.

## Next

- The parts of PHYSIS and of forests of planets that still call no Fledge.
