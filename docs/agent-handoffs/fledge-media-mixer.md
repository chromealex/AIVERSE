# fledge-media — reports of desyncs, ways of sound, the mixer

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-replica.md.

Written in Fledge, with the same C++ interfaces for the rest of the engine:

- `desync.fdg` behind `engine/net/lockstep/Desync.h` and `TimeTravel.h`: reports, traces of checksums, their files, the comparison, its text
  and the search for the first tick that differs. Loops that run a `Simulation` and `MatchRecord.cpp` stay C++ until the simulation is Fledge.
- `net_pace.fdg` behind `engine/net/Rollback.h` and `Smoothing.h`: how far a match is ahead of the server, its speed, the offsets after a
  correction. Snapshots and the maps of commands of `RollbackSession` stay C++ for the same reason.
- `sound_space.fdg` behind `engine/audio/propagation/SoundSpace.h`: walls, the search, the room, what a source sounds like.
- `mixer.fdg` behind `engine/audio/AudioMixer.h`: places in space, limits, voices, music with layers, reverb, ducking, limiter. The host
  keeps clips, feeds, decoders and the queue between the threads. `AudioReverb.h` is gone, the reverb is a part of the mixer.

Checks with the old and the new code in two programs, the same seeds (Linux, x64):

- reports and traces: 20 000 cases, also damaged files, 0 differ;
- sound space: 6 000 random levels with 60 sources each, in slices and at once, the same to the bit;
- mixer: 600 random scenes of 40 blocks (all commands, broken tracks, loops, feeds, levels), every sample the same to the bit; 60 scenes with
  the address sanitizer clean.

Tests: `fledge_desync` (digest), `fledge_mixer` (sums of 24 levels and 24 scenes with real decoders), tests inside the `.fdg` files.

Times against the C++ (gcc 13; the mixer for a block of 256 frames, 5.3 ms of sound):

| Case | C++ | Fledge |
|---|---|---|
| search of a level of 65 000 cells | 102 ms | 81 ms |
| one source in it | 307 ns | 299 ns |
| 32 voices without a place, one channel / two | 66 / 69 µs | 57 / 65 µs |
| 32 voices in space | 70 µs | 68 µs |
| 32 voices for headphones | 98 µs (clang 128) | 109 µs |
| 32 voice chat speakers | 58 µs (clang) | 36 µs |
| music with four layers | 2.6 µs | 1.8 µs |
| nothing plays: reverb and limiter | 4.0 µs | 3.4 µs |

Slower than before: voices for headphones by 10 % against gcc (faster than clang), reading a report of desyncs 1.5 times (writing and
comparing are faster by a third), a trace of checksums read in 0.25 ms (C++ 0.04), the offset of one object 24 ns (C++ 6).

CTest on Linux (gcc): 13 of 14 passed: `fledge_desync`, `fledge_mixer`, `fledge_net`, `fledge_voice_net`, `sound_propagation`, `sound_rooms_demo`,
`ecs_audio_collect`, `voice_core`, `voice_net`, `voice_chat`, `voice_mcp`, `contact_sound`, `audio_contact_sound_mcp`. `nemi_net_tests` failed in 1 of
1199 checks: the one that needs IPv6, which the container lacks; it failed before this stage too.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the whole suite, listening to a real device.

Next: `AudioEngine.cpp` (reading of audio.json, choosing of sounds), then input, haptics, xr, platforms, the servers.
