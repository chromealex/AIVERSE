# Fledge in the engine: media

Code: `audio`, `voice`, `video`, `net`, `platform`, `xr`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Short effects from layers, notes of generated music, WAV files, loops without a seam | `engine/fledge/sound.fdg` | C++ of `engine/audio/Synth.cpp`, `gen/NoteRender.cpp`, `gen/NoteRenderMath.h` |
| Words to effects and music, in English and Russian | `engine/fledge/sound_words.fdg`, `music.fdg` | C++ of `gen/SoundDescribe.cpp`, `gen/DescribeWords.cpp`, `gen/MusicCompose.cpp` |
| Microphone: rumble, noise, is somebody speaking, even loudness | `engine/fledge/voice_sound.fdg` | C++ of `engine/voice/VoiceDsp.cpp` |
| Voice through the network: packets, the buffer against uneven arrival, who hears whom | `engine/fledge/voice_net.fdg` | C++ of `engine/voice/VoiceFormat.cpp`, `JitterBuffer.cpp`, `VoiceRelay.cpp` |
| Movies in MP4 and MOV files: tables of samples, reading and writing | `engine/fledge/movie_file.fdg` | C++ of `engine/video/Mp4.cpp`, but for files and memory |
| Records of the codecs: H.264, HEVC and AAC settings, start codes and lengths | `engine/fledge/video_codec.fdg` | C++ of `engine/video/CodecConfig.cpp` |

## Measurements and differences

- Effects take about 1.2 times as long as the C++, notes 1.1 times, a frame of the microphone 0.9 times (Linux, x64).
- The samples are the same to the bit with the same C library. `sin`, `pow` and `exp` come from that of the platform, as before.
- The random shapes of an effect take their numbers from left to right. In the C++ the order was that of the compiler: clang (Mac, web,
  Android, iOS) went from left to right, gcc and so Linux from right to left. On Linux some described effects have new details now.
- `GPU-TWIN: exempt` and `SIMD: exempt` for words and music plans: matching of words and some hundred notes, once for each sound.
- A loop of no length wrote outside its memory in the C++ (`foldLoop`); now it gives nothing.
- `GPU-TWIN: exempt` for effects: each sample depends on the one before. Notes and noise keep their twins (`GpuNoteRender.h`, `GpuDenoise.h`).
- `SIMD: exempt` for effects and the steps of the microphone: each sample depends on the one before. The C++ had no vector code for the
  notes either; their loop over partials calls the `sin` of the C library, whose results a vector version would change.
- Opus stays the C library of `third_party/opus`: other programs have to read the same bits.
- Movies: a table of 500 000 samples is read in 1.8 times the time of the C++ (40 ms) and written in 1.8 times (50 ms); one sample more
  costs 0.16 µs. A picture of 200 KB gets its lengths in about 0.13 ms.
- Damaged movies: a 64-bit number cut in half is 0 now; the C++ took its upper half. Settings of a picture with more than 16 bits, with
  colour codes from 2^31 on, or with a window beyond 32 bits are refused. A list that cannot be read is empty, not half full.
- `GPU-TWIN: exempt` and `SIMD: exempt` for movies and codec records: tables read once for each file, one number after the other.
- Files, memory and the system codecs stay C++ (`Mp4.cpp`, `engine/video/apple`, `android`, `web`, `windows`): they call the platform.
