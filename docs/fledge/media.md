# Fledge in the engine: media

Code: `audio`, `voice`, `video`, `net`, `grpc`, `platform`, `xr`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Short effects from layers, notes of generated music, WAV files, loops without a seam | `engine/fledge/sound.fdg` | C++ of `engine/audio/Synth.cpp`, `gen/NoteRender.cpp`, `gen/NoteRenderMath.h` |
| Words to effects and music, in English and Russian | `engine/fledge/sound_words.fdg`, `music.fdg` | C++ of `gen/SoundDescribe.cpp`, `gen/DescribeWords.cpp`, `gen/MusicCompose.cpp` |
| Microphone: rumble, noise, is somebody speaking, even loudness | `engine/fledge/voice_sound.fdg` | C++ of `engine/voice/VoiceDsp.cpp` |
| Voice through the network: packets, the buffer against uneven arrival, who hears whom | `engine/fledge/voice_net.fdg` | C++ of `engine/voice/VoiceFormat.cpp`, `JitterBuffer.cpp`, `VoiceRelay.cpp` |
| Movies in MP4 and MOV files: tables of samples, reading and writing | `engine/fledge/movie_file.fdg` | C++ of `engine/video/Mp4.cpp`, but for files and memory |
| Records of the codecs: H.264, HEVC and AAC settings, start codes and lengths | `engine/fledge/video_codec.fdg` | C++ of `engine/video/CodecConfig.cpp` |
| Messages over UDP: numbers, answers, what goes again and when, the newest snapshot | `engine/fledge/net_link.fdg` | C++ of `engine/net/Reliable.cpp`, `LatestChannel.h` |
| WebSocket and HTTP/1.1: handshake, frames, heads, bodies in chunks, addresses | `engine/fledge/net_web.fdg` | C++ of `engine/net/WebSocket.cpp`, `PlainHttp.cpp`, but for sockets and time limits |
| Messages of a match: layouts, limits, what is refused | `engine/fledge/net_message.fdg` | `engine/net/Protocol.cpp`, `BattleProtocol.cpp` |
| The encrypted way to a battle server: open parts of packets, numbers seen before, tickets | `engine/fledge/net_secure.fdg` | C++ of `engine/net/SecureUdp.cpp`, `MatchTicket.cpp`, but for sessions, sockets and locks |
| A bad network for tests and hosts in the local network | `engine/fledge/net_air.fdg`, `net_lan.fdg` | C++ of `engine/net/SimNet.cpp`, `Loopback.cpp`, `LanDiscovery.cpp`, but for queues and sockets |
| Sounds of blows, scraping and rolling: vibrations of a shape, materials, the force, the resonators | `engine/fledge/contact_modes.fdg`, `contact_sound.fdg` | `engine/audio/contact/ModalShape.cpp` and C++ of `ContactSound.cpp`, but for JSON |
| Speech from text: numbers, stress and sounds in Russian and English, melody, letters of the IPA, shapes of the mouth, the voice | `engine/fledge/speech_words.fdg`, `speech_plan.fdg`, `speech_ipa.fdg`, `speech_voice.fdg` | `engine/audio/speech/SpeechText.cpp`, `SpeechIpa.cpp`, `SpeechRender.cpp` |
| Objects that a server shows to its clients: layout of the fields, who sees what, snapshots, what is shown between them, the clock | `engine/fledge/replica_layout.fdg`, `replica_server.fdg`, `replica_client.fdg` | C++ of `engine/net/replica/ReplicaServer.cpp`, `ReplicaClient.cpp`, `ReplicaSchema.cpp`, but for messages, input frames and callbacks |
| Reports of desyncs, traces of checksums and their comparison; the pace of a match with rollback and the offsets after a correction | `engine/fledge/desync.fdg`, `net_pace.fdg` | C++ of `engine/net/lockstep/Desync.cpp`, `TimeTravel.cpp`, `engine/net/Rollback.cpp`, `Smoothing.h`, but for what runs a simulation |
| Ways of sound through a level: around corners, through openings and walls, the room of the ear | `engine/fledge/sound_space.fdg` | `engine/audio/propagation/SoundSpace.cpp` |
| The mixer: places in space, limits of voices, resampling and filters, music with layers, reverb, ducking, limiter | `engine/fledge/mixer.fdg` | `engine/audio/AudioMixer.cpp`, `AudioReverb.cpp`, but for clips, feeds, decoders and the queue |
| What a player feels: effects, rules for events, the mix, what goes to pads and phones, events of vehicles, contacts and earthquakes; the files about it | `engine/fledge/haptics.fdg`, `haptics_file.fdg` | C++ of `engine/platform/HapticsData.h`, `HapticSources.h`, `haptics/HapticsCommon.cpp`, but for the devices |

## Measurements and differences

- Effects take 0.92 times as long as the C++, notes 1.02 times, a frame of the microphone 0.8 times (Linux, x64).
- Some loops need two changes of the compiler to become vector code: pull requests 78 and 79 of chromealex/fledge. Until the engine is
  generated with them, sealing a packet of 1200 bytes takes 1.7 times as long as Monocypher; with them 0.9 times. Times of links and movies
  below were taken with 79.
- The samples are the same to the bit with the same C library. `sin`, `pow` and `exp` come from that of the platform, as before.
- The random shapes of an effect take their numbers from left to right. In the C++ the order was that of the compiler: clang (Mac, web,
  Android, iOS) went from left to right, gcc and so Linux from right to left. On Linux some described effects have new details now.
- `GPU-TWIN: exempt` and `SIMD: exempt` for words and music plans: matching of words and some hundred notes, once for each sound.
- A loop of no length wrote outside its memory in the C++ (`foldLoop`); now it gives nothing.
- `GPU-TWIN: exempt` for effects: each sample depends on the one before. Notes and noise keep their twins (`GpuNoteRender.h`, `GpuDenoise.h`).
- `SIMD: exempt` for effects and the steps of the microphone: each sample depends on the one before. The C++ had no vector code for the
  notes either; their loop over partials calls the `sin` of the C library, whose results a vector version would change.
- Opus stays the C library of `third_party/opus`: other programs have to read the same bits.
- Movies: a table of 500 000 samples is read in 0.75 times the time of the C++ (16 ms) and written in 0.75 times (17 ms); one sample more
  costs 48 ns (C++ 40). A picture of 200 KB gets its lengths in 0.04 ms (C++ 0.08).
- Damaged movies: a 64-bit number cut in half is 0 now; the C++ took its upper half. Settings of a picture with more than 16 bits, with
  colour codes from 2^31 on, or with a window beyond 32 bits are refused. A list that cannot be read is empty, not half full.
- `GPU-TWIN: exempt` and `SIMD: exempt` for movies and codec records: tables read once for each file, one number after the other.
- Files, memory and the system codecs stay C++ (`Mp4.cpp`, `engine/video/apple`, `android`, `web`, `windows`): they call the platform.
- HTTP: a status, a length or the size of a chunk is a number of digits. The C++ also took signs and line ends before it, so only broken
  answers read differently.
- Addresses: a port is a number from 1 to 65535. The C++ cut larger ones to 16 bits. An IPv6 address without brackets has no port.
- `GPU-TWIN: exempt` and `SIMD: exempt` for the network: some hundred bytes for each packet, one after the other.
- Reliable messages: a tick with a message of 60 bytes takes 0.35 µs (C++ 0.28), with 20 000 bytes 5.5 µs (C++ 16).
- Messages of a match: ticks without commands are written in 0.07 µs (C++ 0.10) and read in 0.05 µs (0.01), 500 commands (60 KB) in 28 µs
  (56) and 46 µs (33). Writing and reading together take less time than in the C++. A refused message leaves the struct as it was; the C++
  left half of it there.
- Sockets, the clock and random numbers of the system stay C++ (`Socket.cpp`, `Udp.cpp`, `Crypto.cpp`): they call the platform.
- Packets and tickets are locked by `sealing.fdg` and `blake.fdg` of the area core. Keys pass through Fledge only in memory of the host, which
  wipes it.
- The encrypted way takes the same time as the C++ (0.98 to 1.07) with the locks of Monocypher, as packets are locked where they are now. The simulated network 1.1 times.
- Small calls that come often use `SmallMemory` of `Call.h`, which frees memory at the end of the thread and not after each call (50 ns less).
- Chance is `random.Pcg` and numbers in bytes are `encoding` of Fledge. `random.below` draws 64 bits, the engine 32, so the network for tests
  has its own five lines: seeds keep their losses.
- Addresses are read by `url` of Fledge. An address with a user, spaces or a broken `%` is refused, host names become small letters, and what
  follows a `#` is not sent. The C++ took all of these as they were.
- `websocket` and `http` of Fledge are not used: they need a thread for each connection and OpenSSL. The engine asks its sockets once a frame.
- Sounds of contact: the analysis of a shape takes 1.1 times as long as the C++, blows and friction 1.5 times. The sums are added in another
  order, so the samples differ by less than 1/20 000 of the peak.
- A cube, a ball, a capsule and a cylinder have pairs of vibrations of the same frequency, and any mix of such a pair is a right answer. The
  mix comes from the rounding, in the C++ too. It is another one now, and the peak or the friction of these bodies can be louder or
  quieter (0 to 3 % for a blow on a ball, up to 80 % for the very quiet friction of a small capsule).
- `GPU-TWIN: exempt` for contact: every sample of a resonator needs the one before; an analysis runs once for each shape when it is loaded.
- Reading "contact" of audio.json stays C++ (`ContactSound.cpp`) until JSON is Fledge, and so does `PhysicsSound.cpp`, which asks the physics.
- Speech: the same sounds, times and samples to the bit with the same C library. A line takes 0.8 times as long to plan as in the C++, the
  table of the voice 0.96 times, the samples 1.01 times.
- Speech: a value in brackets such as `[rate 1.2]` is a decimal number; `inf`, `nan` and hexadecimal numbers are passed over now.
- `SIMD: exempt` for speech: the harmonics call the `sin` of the C library, whose results a vector version would change, as before. The GPU
  twin (`GpuSpeechRender.h`) is the fast way.
- Objects: snapshots are the same to the bit. A broadcast of 20 000 objects to 64 clients takes 0.6 times as long as in the C++ (0.67 ms), the
  smaller cases 0.85 to 1.05 times; a client reads in 0.3 to 0.95 times. A client without news takes 0.25 µs (C++ 0.21).
- Objects: values that are set wait in the server and go into its numbers together. Reliable messages of one broadcast can go in another order
  from object to object; for one object the order is the same.
- `GPU-TWIN: exempt` for objects: bits of some hundred objects for each client, one after the other. `SIMD: exempt` for the same reason.
- Nothing of this area was taken away because nobody calls it. `engine/spatial/SparseCellBuckets.h` has no user now; it stays.
- Reports of desyncs: writing takes 0.7 times as long as in the C++, comparing 0.65 times, reading 1.5 times. The offset of one object after a
  correction costs 24 ns (C++ 6). `GPU-TWIN: exempt` and `SIMD: exempt`: small files, one number after the other.
- Ways of sound and the mixer give the same samples to the bit with the same C library. The search of a level takes 0.8 times as long as in the
  C++. A block of the mixer takes 0.6 to 0.97 times, but voices for headphones 1.1 times with gcc (0.85 times against clang).
- The limiter had a soft edge behind it. Its gain never lets a sample come near that edge, so the edge is gone; the samples are the same.
- `GPU-TWIN: exempt` for the mixer: some dozens of voices for each block of 5 ms; for ways of sound: a queue with one small front, and the
  sound thread needs the answer at once.
- Decoders of music files (miniaudio), devices and the queue between the threads stay C and C++.
- Haptics: the same numbers and texts as in the C++ for 2 000 random cases. A frame costs 63 ns with nothing to play (C++ 26) and 190 ns with
  effects (C++ 117 to 164), a vehicle 60 ns (C++ 22 to 29): it is the price of the call from C++, which goes away with the C++ around it. Reading the
  block of a game takes 22 µs (C++ 16), once at the start. If a file has a field twice, the last one counts; before it was the first.
  `GPU-TWIN: exempt` and `SIMD: exempt`: at most 16 effects.
