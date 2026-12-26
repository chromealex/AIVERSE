# NEREID spectral sea: the spectrum in steps, 2026-12-25

Branch `claude/nereid-wave-spectrum-slices` from `5.2.0` at a5415abc. Guide: `docs/nereid/spectral-sea.md`.

**Why.** On a planet the wind follows the latitude. Crossing into another belt changed the wind of the sea, and the start spectrum of all
five bands was worked out anew within one frame: 0.14 s without an answer in the GENESIS viewer (WebAssembly), more on slow machines.

**What.** `engine/render/NereidSeaSpectrum.h` works the same spectrum out in steps, one a frame. The old sea stands until the new one is whole:
then place, spectrum and scales change together, as they did.

- The numbers are the same: 0 difference in the float values of the start spectrum in 6 winds at 128 and 256 points, against the code before.
  The large waves for the CPU differ by 5e-16 at most. A test holds some of the old numbers.
- Three times less work: points no band gives a wave to only move the random numbers on, and what goes by the ring of a wave is worked out once a ring.
- 256 points take 19 steps, 128 points take 8.
- Another planet, radius, level, gravity, seed or a sea turned to or from its own wind starts at once with no old waves shown, as before.
- `NereidSea::instant` (stills) works it out whole.
- A wind that changes all the time does not restart the work: the sea that is on the way is finished first.

**Traps.** `SeaWaves::prepare()` still settles by itself for a host that does not call `settle()`; when both are called one step a frame is done.

**Measured** on a shared Linux x86-64 machine, whole spectrum of 256 points: native 107 ms before and about 30 ms now; WebAssembly in Node
about 126 ms before and about 40 ms now, the longest step 4 to 8 ms. 128 points: 22 ms and 6 ms.

**Not run.** GPU tests (`nereid_sea_renderer`, `nereid_sea_gles`), Metal, phones, Windows. The shaders and the calls to the device are unchanged except for the
frame in which the start spectrum is sent.

**Open.** The GENESIS viewer gets this with its next engine pin.
