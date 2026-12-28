# fledge-media — stage 7: sounds of blows and friction

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-net-message.md.

- `engine/fledge/contact_modes.fdg`: vibrations of a shape by finite elements. Vectors lie side by side, so that the inner loops are
  `y[at+i] += w*x[from+i]`: the form that the C compiler turns into SIMD.
- `engine/fledge/contact_sound.fdg`: materials, bodies, the force of a blow, resonators, scraping and rolling, clips. The resonators of a body
  are rows of one array at constant distances: with separate arrays the compiler gave up on SIMD (four times the time).
- `engine/fledge/Contact.cpp`: the functions of `engine/audio/contact/ModalShape.h` and `ContactSound.h`, and the cache of analyses.
- Gone: `ModalShape.cpp`, and all of `ContactSound.cpp` but for JSON.

Results (Linux container, x64), old and new code in one program:

- A version with the sums in the order of the C++: 39 shapes and 39 pairs of bodies with a blow each have the same bits.
- The version here: 399 shapes, none told differently, same frequencies, motions within 1.2e-5 (sums over equal frequencies; round bodies get
  another mix of such vibrations and so another loudness, see docs/fledge/media.md). On top of the
  analysis with the old order 339 pairs of bodies with a blow, a clip, six blocks of friction and a loop: samples within 3e-5 of the peak.
- Time: analysis 1.1 times the C++, sounds 1.5 times.
- CTest: all `fledge_` tests (without `fledge_shaders_gles`, not built) and `contact_sound` pass. `fledge_contact` holds numbers of the C++; address and undefined
  sanitizers are clean on it.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the whole suite.

Next: the secure transport (`SecureUdp.cpp`, `MatchTicket.cpp`), the simulated network, then rollback; speech and the mixer in audio.
