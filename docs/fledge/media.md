# Fledge in the engine: media

Validate [network prefab catalogs and playback](../agent-handoffs/fledge-media-replica-prefab.md) against ReplicaPrefab.h and carry playback through a reliable ECS field.

Check [ECS replica ownership](../agent-handoffs/fledge-media-ecs-replica.md) on the shared server, including generation reuse, transfers, revocations and private payloads. Compare the reliable channel with the original C++ server and cache.

Unify project JSON loading across headless, map hashes and project text readers. Preserve include order, original file bytes, detached inheritance and edited sections on split. See [checks](../agent-handoffs/fledge-media-json-compose.md).

Verify seeded integer Dijkstra, checked graph searches and reverse flow budgets against the original native loops. See [checks](../agent-handoffs/fledge-media-graph-search.md).

Verify graph region cache ownership, bounded rebuilds, hierarchy fallback and incomplete route costs against the native graph search. See [checks](../agent-handoffs/fledge-media-graph-regions.md).

Measure dense shard queries and preserve exact neighbour order in both numeric modes. See [checks](../agent-handoffs/fledge-media-shard-density.md).

Compare packet loss, reordering and recoveries against one authoritative server over 70 ticks. See [checks](../agent-handoffs/fledge-media-shard-cluster.md).

Run the distributed ECS server on the shared journal and packet layer with restart tests. See [checks](../agent-handoffs/fledge-media-shard-server.md).

Bind shard rules to ECS pools and compare tick queries, emitted effects and child IDs to WorldShard.cpp. See [checks](../agent-handoffs/fledge-media-shard-step.md).

Move WorldShard tick message and component archives to Fledge with native byte comparisons. See [checks](../agent-handoffs/fledge-media-shard-codec.md).
Run the crowd rules through a real shard tick and compare each serialized walker, purse and emitted effect with the C++ world. See [checks](../agent-handoffs/fledge-media-shard-trial.md).

Exercise shard journal leases, crash recovery and C++ compatibility using the shared world WAL. See [checks](../agent-handoffs/fledge-media-shard-journal.md).

Run the city authority with timed admissions, account sweeps, durable state and live reports. See [checks](../agent-handoffs/fledge-media-city-serve.md).

Connect runBots to the mirror and check both reports against the original client. See [checks](../agent-handoffs/fledge-media-bots-view.md).

Apply CityNet snapshots to a local ECS match with prediction, events and account state. See [checks](../agent-handoffs/fledge-media-city-mirror.md).
Run remote city bots through real CityNet clients and compare their packets with runBots on the same clock. See [checks](../agent-handoffs/fledge-media-city-bots.md).

Check the final CityNet account lifecycle across server restart, seat changes and offline sale. See [checks](../agent-handoffs/fledge-media-city-accounts.md).

Compare every direct-control direction with the native input helper and verify unbroken city movement through tick 80. See [checks](../agent-handoffs/fledge-media-city-direction.md).

Compare driven vehicles, incident filtering and projectile delivery in city sessions. See [checks](../agent-handoffs/fledge-media-city-traffic.md).

Compare library demo progression startup against the native consumer. See [checks](../agent-handoffs/fledge-media-library-progression.md).

Compare library demo vehicles startup against the native consumer. See [checks](../agent-handoffs/fledge-media-library-vehicles.md).

Measure city snapshot decoding without an intermediate array against the native client. See [checks](../agent-handoffs/fledge-media-city-snapshot-speed.md).

Compare meta accounts and repeat client loopback timings across numeric modes. See [checks](../agent-handoffs/fledge-media-city-meta.md).

Connect the city authority to account store callbacks and verify meta persistence. See [checks](../agent-handoffs/fledge-media-city-meta.md).

Compare client admission and snapshot updates against the city network implementation. See [checks](../agent-handoffs/fledge-media-city-client.md).

Compare city events and snapshots from the server with native transport output. See [checks](../agent-handoffs/fledge-media-city-broadcast.md).

Compare city server polling and authoritative steps with the native match. See [checks](../agent-handoffs/fledge-media-city-server.md).

Compare city server startup and local account storage against CityNet.cpp. See [checks](../agent-handoffs/fledge-media-city-project.md).

Port client input prediction and reconciliation against the C++ replica tests. See [checks](../agent-handoffs/fledge-media-replica-predictor.md).

Exercise the standalone client against the replica authority and compare state, counters and the original packet digest. See [checks](../agent-handoffs/fledge-media-replica-guest.md).

Check replica schema and server transport against ReplicaServer and ReplicaSchema with local connections. See [checks](../agent-handoffs/fledge-media-replica-authority.md).

Run the native 100-client authority scenario against the same sparse world in Fledge and compare traffic and command retention. See [checks](../agent-handoffs/fledge-media-authority-stress.md).

Serialize captured actor snapshots with the live record codec and count nonempty deltas before transport limits. Compare with Session.cpp. See [checks](../agent-handoffs/fledge-media-actor-snapshot-records.md).

Share [desync reports](../agent-handoffs/fledge-media-desync-shared.md) across the native lockstep and Fledge runners. Compare detailed snapshots and diff exit codes.

[Streamed authority worlds](../agent-handoffs/fledge-media-authority-stream.md)
must verify all listed assets before journal creation and recovery, bind
the journal to the rules and map and prepare restored collision and
navigation before the first peer or tick.

Wire [portable authority CLI options](../agent-handoffs/fledge-media-authority-cli.md)
to the journal. Recover before opening listeners, wait for the owner lock
and flush the final checkpoint. Match
the restored standalone entity layout and hash the recovered ledger.

The [authority world journal](../agent-handoffs/fledge-media-authority-journal.md)
allows a returning replica to join or a snapshot to be published only at a
durable tick. Tests cover checkpoints, recovery, rejected inputs and
continuation through the same checkpoint in C++ and Fledge.

Restore the [persistent authority connection](../agent-handoffs/fledge-media-authority-failover.md)
after losing a world owner. Verify the world greeting and preserve the
confirmed slot, tick and input sequence when a standby takes over.

The [authority commander feed](../agent-handoffs/fledge-media-commander-feed.md)
uses the C++ packet sequence for a running match. Tests cover tick wrap,
value ownership, confirmations and resynchronization.

The [lockstep diagnostics](../agent-handoffs/fledge-media-lockstep-diagnostics.md)
reuse the desync codec, checksum sections, match snapshots and replay
keyframes. Tests cover explicit numeric mode admission, seek, trace
exchange, mismatch isolation and snapshot and save continuation.

Code: `audio`, `voice`, `video`, `net`, `grpc`, `platform`, `xr`. Rules: [Fledge in the engine](../fledge-in-engine.md).

The [Mac landing check](../agent-handoffs/fledge-media-land-mac.md) runs with the system Bash and xargs.

The [Caverns streaming check](../agent-handoffs/fledge-media-caverns-streaming.md) links the same surface queries as the `cave_show` test while the planet adapter still calls C++.

The [battle load options](../agent-handoffs/fledge-media-battle-options.md) share their configuration with the virtual-clock load runner. Project reading and match startup remain separate from argument parsing.

The [battle commands](../agent-handoffs/fledge-media-battle-commands.md) use the existing Fledge ticket, control, datagram and stream modules. The program supplies time, randomness, asset reading and transport.

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Short effects from layers, notes of generated music, WAV files, loops without a seam | `engine/fledge/sound.fdg` | C++ of `engine/audio/Synth.cpp`, `gen/NoteRender.cpp`, `gen/NoteRenderMath.h` |
| Words to effects and music, in English and Russian | `engine/fledge/sound_words.fdg`, `music.fdg` | C++ of `gen/SoundDescribe.cpp`, `gen/DescribeWords.cpp`, `gen/MusicCompose.cpp` |
| Microphone: rumble, noise, is somebody speaking, even loudness | `engine/fledge/voice_sound.fdg` | C++ of `engine/voice/VoiceDsp.cpp` |
| Voice through the network: packets, the buffer against uneven arrival, the microphone, who hears whom, the chat of a player, the relay server | `engine/fledge/voice_net.fdg`, `voice_ends.fdg`, `voice_chat.fdg`, `voice_relay.fdg`, `voice_rooms.fdg` | C++ of `engine/voice/VoiceFormat.cpp`, `JitterBuffer.cpp`, `VoiceTransmitter.cpp`, `VoiceRelay.cpp`, `VoiceChat.cpp`, `VoiceRelayServer.cpp`, but for Opus and links |
| The page of a game in a browser: keys, pointer, fingers, screen, saved files, clipboard, plugins, pads, vibration, voice, HTTP requests, sockets, gRPC, codecs, cameras, headsets and AR | `engine/platform/web/fledge` (`nemi_web_fdg`) | JavaScript in `engine/platform/web/PlatformWeb.cpp`, `HttpWeb.cpp`, `WebSocket.cpp`, `WebTransport.cpp`, `GamepadWeb.cpp`, `HapticsWeb.cpp`, `SystemSpeechWeb.cpp`, `engine/video/web`, `engine/xr/WebXrHost.cpp`, and `webxr.js`; the main loop and the loss of WebGL stay there |
| The online service of a game: requests for accounts, saves, boards, queues and parties, what an answer means, how far the servers are | `engine/fledge/online.fdg` | C++ of `engine/net/online/Online.cpp`, but for the way out, callbacks and threads |
| A video that plays: when a picture is decoded, which one is shown, loops and jumps | `engine/fledge/video_player.fdg` | C++ of `engine/video/VideoPlayer.cpp`, but for the file, the decoder and its thread |
| A match in step with the server: which ticks are confirmed, running ahead, going back, catching up, checksums, the result | `engine/fledge/net_rollback.fdg`, `net_pace.fdg` | C++ of `engine/net/Rollback.cpp`, but for the simulation, its saved states, commands and callbacks |
| The client of a match server: when it greets, asks for a new connection or gives up, the way there and back, how a pause and its edits go to all, when the result is told | `engine/fledge/net_client.fdg` | C++ of `engine/net/NetClient.cpp`, but for the connection, the messages with their texts, the session and the simulation |
| Connections over UDP, open and encrypted: one end, and a server that lets clients in | `engine/fledge/net_channel.fdg`, `net_end.fdg`, `net_door.fdg` | `engine/net/Udp.cpp`, `SecureUdp.cpp`; sockets, addresses and locks are in `engine/net/NetEnd.cpp` |
| Movies in MP4 and MOV files: tables of samples, reading and writing | `engine/fledge/movie_file.fdg` | C++ of `engine/video/Mp4.cpp`, but for files and memory |
| Records of the codecs: H.264, HEVC and AAC settings, start codes and lengths | `engine/fledge/video_codec.fdg` | C++ of `engine/video/CodecConfig.cpp` |
| Pictures and clock of a video: colours between YUV and RGBA, half size, which picture is due, the sound as the clock, plain sound, choice of a camera's mode; recording: size, which pictures are taken, times in the file, what happens when an encoder refuses, what an instant replay keeps and how it becomes a file | `engine/fledge/video_colour.fdg`, `video_play.fdg`, `clip.fdg`, `clip_recorder.fdg` | C++ of `engine/video/VideoColor.h`, `VideoClock.h`, `VideoAudio.h`, `VideoSystem.cpp`, `CameraCapture.cpp`, `ClipRecorder.cpp`, but for encoders, files and threads |
| Pictures of decoders and cameras put into frames: NV12, NV21, P010, I420, YUYV | `engine/fledge/video_planes.fdg` | loops of `engine/video/VideoCodecPlatform.h` |
| The calls of a gRPC channel: when one waits, starts, is sent again, ends, what its owner hears; what the headers of an answer mean and the headers of a question over HTTP/2, gRPC-Web and the WebSocket bridge | `engine/fledge/grpc_calls.fdg`, `grpc_answer.fdg` | C++ of `engine/grpc/Channel.cpp`, `Http2Transport.cpp`, `GrpcWebTransport.cpp`, `WebTransport.cpp`, but for the streams, callbacks and the gate |
| Calls to servers (gRPC): packed headers, HTTP/2, HTTP/1.1 as it comes in, pieces of messages, addresses, results, when a call is tried again | `engine/fledge/hpack.fdg`, `grpc_link.fdg`, `grpc_text.fdg`, `net_web.fdg` | C++ of `engine/grpc/Hpack.cpp`, `Http2.cpp`, `Http1.cpp`, `GrpcUtil.cpp`, `Transport.h` |
| A whole gRPC client: channels, gates, attempts, streams, HTTP/2, gRPC-Web, the WebSocket bridge, the same in a browser, messages of Protocol Buffers and their generator | `engine/fledge/grpc.fdg`, `grpc_talk.fdg`, `grpc_h2.fdg`, `grpc_web.fdg`, `http2.fdg`, `http_in.fdg`, `wire.fdg`, `pb.fdg`, `engine/system/fledge/lines.fdg`, `engine/platform/web/fledge/web/calls.fdg`, `tools/protoc/nemi_protoc.py --fledge` | `engine/grpc`, when no native module of a game uses it any more |
| Messages over UDP: numbers, answers, what goes again and when, the newest snapshot | `engine/fledge/net_link.fdg` | C++ of `engine/net/Reliable.cpp`, `LatestChannel.h` |
| WebSocket and HTTP/1.1: handshake, frames, messages, pings, silence, heads, bodies in chunks, addresses | `engine/fledge/net_web.fdg`, `net_ws.fdg` | C++ of `engine/net/WebSocket.cpp`, `PlainHttp.cpp`, but for sockets and time limits |
| Messages of a match: layouts, limits, what is refused | `engine/fledge/net_message.fdg` | `engine/net/Protocol.cpp`, `BattleProtocol.cpp` |
| The encrypted way to a battle server: open parts of packets, numbers seen before, tickets | `engine/fledge/net_secure.fdg` | C++ of `engine/net/SecureUdp.cpp`, `MatchTicket.cpp`, but for sessions, sockets and locks |
| A bad network for tests and hosts in the local network | `engine/fledge/net_air.fdg`, `net_lan.fdg` | C++ of `engine/net/SimNet.cpp`, `Loopback.cpp`, `LanDiscovery.cpp`, but for queues and sockets |
| Sounds of blows, scraping and rolling: vibrations of a shape, materials, the force, the resonators | `engine/fledge/contact_modes.fdg`, `contact_sound.fdg` | `engine/audio/contact/ModalShape.cpp` and C++ of `ContactSound.cpp` |
| Speech from text: numbers, stress and sounds in Russian and English, melody, letters of the IPA, shapes of the mouth, the voice | `engine/fledge/speech_words.fdg`, `speech_plan.fdg`, `speech_ipa.fdg`, `speech_voice.fdg` | `engine/audio/speech/SpeechText.cpp`, `SpeechIpa.cpp`, `SpeechRender.cpp` |
| Objects that a server shows to its clients: layout of the fields, who sees what, snapshots, what is shown between them, the clock | `engine/fledge/replica_layout.fdg`, `replica_server.fdg`, `replica_client.fdg` | C++ of `engine/net/replica/ReplicaServer.cpp`, `ReplicaClient.cpp`, `ReplicaSchema.cpp`, but for messages, input frames and callbacks |
| Reports of desyncs, traces of checksums and their comparison; the pace of a match with rollback and the offsets after a correction | `engine/fledge/desync.fdg`, `net_pace.fdg` | C++ of `engine/net/lockstep/Desync.cpp`, `TimeTravel.cpp`, `engine/net/Rollback.cpp`, `Smoothing.h`, but for what runs a simulation |
| Ways of sound through a level: around corners, through openings and walls, the room of the ear | `engine/fledge/sound_space.fdg` | `engine/audio/propagation/SoundSpace.cpp` |
| The mixer: places in space, limits of voices, resampling and filters, music with layers, reverb, ducking, limiter | `engine/fledge/mixer.fdg` | `engine/audio/AudioMixer.cpp`, `AudioReverb.cpp`, but for clips, feeds, decoders and the queue |
| What a player feels: effects, rules for events, the mix, what goes to pads and phones, events of vehicles, contacts and earthquakes; the files about it | `engine/fledge/haptics.fdg`, `haptics_file.fdg` | C++ of `engine/platform/HapticsData.h`, `HapticSources.h`, `haptics/HapticsCommon.cpp`, but for the devices |
| Actions of a player from keys, sticks and fingers: modifiers, triggers, chords, contexts, who uses up a control, conflicts | `engine/fledge/input_flow.fdg` | C++ of `engine/platform/input/EnhancedInputCore.h` |
| The files about it: `input/actions.json`, the profile of a player, the layouts that every game can start from | `engine/fledge/input_file.fdg`, `input_presets.fdg` | C++ of `engine/platform/EnhancedInputConfig.h`, `EnhancedInputPresets.h` |
| Fingers, spoken commands and the hands of a headset as controls | `engine/fledge/touch_motion.fdg`, `voice_command.fdg`, `xr_hands.fdg` | C++ of `EnhancedInputAdapter.h`, `input/VoiceInput.h`, `input/XrInput.h`, but for events of the system |
| Sounds of a game from audio.json: which one plays, how loud, limits, settings; the lines that characters speak, and who speaks when | `engine/fledge/sound_bank.fdg`, `sound_choice.fdg`, `speech_line.fdg`, `speech_desk.fdg` | C++ of `engine/audio/AudioEngine.cpp`, `SpeechPlayer.cpp`, but for files, handles and devices |
| Voice chat: what the player set, as text and back, and how loud he is | `engine/fledge/voice_settings.fdg` | C++ of `engine/voice/VoiceChat.cpp`, but for sound, links and speakers |
| A city on a server: what moves and what stands, what is near each player, all packets, tickets, the hero drawn ahead of the server | `engine/fledge/city.fdg` | C++ of `engine/net/city/CityNet.cpp`, `CityMirror.cpp`, but for the world, accounts and connections |
| Descriptions of synthetic sounds and contacts in audio.json, the sound of a physics scene, neural voices: their settings, letters, pieces of a line, times | `engine/fledge/synth_file.fdg`, `contact_file.fdg`, `physics_sound.fdg`, `neural_lines.fdg` | C++ of `engine/audio/Synth.cpp`, `contact/ContactSound.cpp`, `contact/PhysicsSound.cpp`, `speech/NeuralVoice.cpp`, but for bodies, streams and the model |
| The server of matches: its clock, who plays with whom, the seats, ratings after a match | `engine/fledge/match_queue.fdg` | C++ of `engine/net/server/Matchmaker.cpp`, `ServerMatch.cpp`, but for rooms and connections |
| A running match on the server: which ticks are final, who is sent what, the common speed, a pause, checksums that differ, who left | `engine/fledge/match_relay.fdg` | C++ of `engine/net/server/ServerMatch.cpp`, but for rooms, connections and the commands themselves |
| Edits of the fields of a world from an editor to a server: packets, both sides, the journal | `engine/fledge/field_edits.fdg` | C++ of `engine/net/physis/PhysisRemote*.h`, but for the world, permissions and the file |
| A world on several servers: owners of regions, which region moves, who must hear of an entity, what is near a point, packets | `engine/fledge/world_regions.fdg` | C++ of `engine/net/shard/WorldShard.cpp`, but for entities, the journal and the order of ticks |
| A player in a headset: steps, turns, jumps along an arc, things held and thrown, panels of the interface under a ray or a finger | `engine/fledge/xr_pose.fdg`, `xr_rig.fdg`, `xr_panel.fdg`, `xr_sim.fdg` | C++ of `engine/xr/XrRig.h`, `XrGrab.h`, `XrTeleport.h`, `XrWorldUi.h`, `XrPanelView.h`, but for entities and drawing |
| The room that a phone sees: planes, what a ray meets, things kept in place; the camera, its picture, the light and the distances; films of all that; frames of WebXR; what OpenXR is asked for; the player in Studio | `engine/fledge/ar.fdg`, `ar_camera.fdg`, `ar_record.fdg`, `webxr.fdg`, `xr_runtime.fdg`, `xr_tools.fdg`, `places.fdg` | C++ of `engine/xr/ArSession.h`, `ArNativeMapping.h`, `ArProbe.h`, `WebXrProtocol.h`, `XrTools.h`, `XrHaptics.h`, `OpenXrBindings.h`, but for entities and the calls of ARKit, ARCore, WebXR and OpenXR |
| Sockets and their addresses: UDP for both families, packets to everyone near, TCP that never waits. TLS of OpenSSL and of Windows | `engine/system/fledge/sockets.fdg`, `tls_openssl.fdg`, `tls_schannel.fdg`, `native.fdg` | C++ of `engine/net/Socket.cpp`, `engine/grpc/TlsOpenSsl.cpp`, `TlsWindows.cpp`, but for the classes that others hold |
| The system on a desktop: windows, pointer and keys of Linux (X11, EGL) and Windows, the clipboard, cameras of Linux, pads and their motors, the voice of Linux, memory and version of the system | `engine/system/fledge/window_x11.fdg`, `window_win32.fdg`, `desktop.fdg`, `camera_v4l2.fdg`, `pads.fdg`, `speech_linux.fdg`, `vitals.fdg` | C++ of `engine/platform/linux`, `windows`, `gamepad`, `haptics`, `speech`, `DeviceVitals.cpp` and `engine/video/linux`, but for the device of the GPU, the calls of the program and the threads |
| The codecs of Windows: H.264, HEVC and AAC through Media Foundation; its voice (SAPI) and Narrator | `engine/video/windows/fledge/codecs.fdg`, `engine/system/fledge/speech_windows.fdg` | C++ of `engine/video/windows` and `SystemSpeechWin.cpp`, but for the classes of `VideoCodec.h` |
| The platforms: JSON of plugins, names and codes of keys on every system, settings of the window and the graphics, typed text, places of content, laptops with two GPUs, held keys and fingers, the headset that keyboard and mouse drive | `engine/fledge/plugin_text.fdg`, `key_codes.fdg`, `game_settings.fdg`, `host_rules.fdg`, `sim_headset.fdg` | C++ of `engine/platform/PluginJson.cpp`, `KeyNames.h`, `LinuxKey.h`, `WindowSettings.h`, `GraphicsSettings.h`, `GpuSettings.h`, `WindowPresence.h`, `InputWatchdog.h`, `GpuOffload.h`, `XrSimulator.h` and the same rules inside `Platform*.cpp`, `.mm` |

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
- Files, memory and the system codecs stay C++ (`Mp4.cpp`, `engine/video/apple`, `web`): they call the platform.
- HTTP: a status, a length or the size of a chunk is a number of digits. The C++ also took signs and line ends before it, so only broken
  answers read differently.
- Addresses: a port is a number from 1 to 65535. The C++ cut larger ones to 16 bits. An IPv6 address without brackets has no port.
- `GPU-TWIN: exempt` and `SIMD: exempt` for the network: some hundred bytes for each packet, one after the other.
- Reliable messages: a tick with a message of 60 bytes takes 0.35 µs (C++ 0.28), with 20 000 bytes 5.5 µs (C++ 16).
- Messages of a match: ticks without commands are written in 0.07 µs (C++ 0.10) and read in 0.05 µs (0.01), 500 commands (60 KB) in 28 µs
  (56) and 46 µs (33). Writing and reading together take less time than in the C++. A refused message leaves the struct as it was; the C++
  left half of it there.
- Rooms of a phone: a film of 2.5 MB is read in 13 ms (C++ 43), a frame is recorded in 0.05 ms (0.19 to 0.3), a camera picture of 1280x720 is
  packed in 0.09 ms (0.15), a frame of WebXR with 10 planes read in 1.5 µs (1.9 to 2.8), one without planes in 0.23 µs (0.18 to 0.25). Single
  poses take 20 to 30 ns (0 to 9): that is the price of a call from C++.
- Films of a room are written without spaces and line ends. A number that is none is 0 in them; the C++ wrote "nan", which nobody could read.
  Ids above 2^53 lose their last digits; phones count from 1. A plane whose kind changes is reported as changed; the C++ was silent.
- A page whose frame is broken leaves the last frame as it was; the C++ had half of the new one by then.
- WebXR and OpenXR stay calls to the platform: `WebXrHost.cpp`, `OpenXrInput.cpp`. ARKit and ARCore have a section below.
- `GPU-TWIN: exempt` for headsets and rooms: some planes and poses for each frame. The picture of the camera is turned to colours by a shader.
- The clock and random numbers of the system stay C++ (`Udp.cpp`, `Crypto.cpp`): they call the platform.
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
- A description of a sound is read in 0.7 µs (C++ 0.08 to 0.24), because `Json` of C++ goes to Fledge as text; its sound takes 90 µs to make. A
  bank of 40 such sounds loads in the same time (1.00 to 1.02).
- Numbers of synthetic sounds keep all their digits; the C++ rounded them to 1/65536. Of two equal keys in a description the last one counts,
  so `{"box": …, "box": …}` is no fault any more.
- The sound of a physics scene chooses the same blows and streams. 60 rolling bodies take 7.0 µs for each tick (C++ 8.0) without the sound
  itself, which takes 240 µs for five streams in both.
- Neural voices: the same numbers for the model and the same times. For a line of 80 letters the numbers take 2.0 µs (C++ 1.6), the times
  1.0 µs (1.0); the settings of a voice 7.5 µs (7.3). The model then needs some 100 ms. A symbol of a voice has 8 bytes at most; a sound of
  speech has 4. The change of the graph of Kokoro is `mend_angle` in `neural_voice.fdg`.
- A line that a character says again is found in 0.08 µs (C++ 0.14), a long one in 0.19 µs (0.25).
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
- Nothing of this area was taken away because nobody calls it. `engine/spatial/SparseCellBuckets.h` is `frames` of `engine/fledge/cell_stores.fdg` now.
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
  block of a game takes 20 µs (C++ 15), once at the start. If a file has a field twice, the last one counts; before it was the first.
  `GPU-TWIN: exempt` and `SIMD: exempt`: at most 16 effects.
- Input: the same actions, texts and messages as in the C++ for 20 000 random schemes, 150 000 random files and random fingers, words and hands.
  A frame with 12 actions takes 2.2 to 3.4 µs (C++ 7.8 to 12), with 80 actions 9 to 16 µs (C++ 125 to 241). Reading a file of actions takes
  0.6 times as long, the profile of a player 0.7 times.
- Slower than the C++, because each is a call of its own: one key 28 to 50 ns (C++ 10 to 14), a moving finger 80 to 100 ns (11 to 21), both hands
  of a headset 650 ns (380 to 440), a spoken sentence among 20 up to 1 µs (0.5 to 0.7), writing a file into the tree of Json that Studio shows 56 µs (28).
- Writing a file as text takes 18 µs (C++ 40). A ready layout is made once and then only copied.
- Numbers with an exponent, such as `1e2`, are now accepted in the files about input. A number that no f64 can hold makes the file unreadable.
- `GPU-TWIN: exempt` and `SIMD: exempt` for input: some dozens of actions, one after the other.
- Control of sounds: audio.json, the limits, variants and distant sounds, settings and lines of speech give the same as in the C++ for 1280 random
  banks and 2176 random speech parts. Starting a sound takes 0.9 times as long, one that is too far away 0.6 times, the loudness of a clip 0.5 times.
- Slower: reading a bank of 60 sounds takes 0.10 ms (C++ 0.06; the next version of Fledge: 0.06) and the settings 1.4 µs (1.0), once at the start; the key of a
  spoken line 0.22 µs (0.10).
- Values such as 0.4 in audio.json keep all their digits; the C++ rounded them to 1/65536.
- The player in a headset: 4 000 random ticks and 12 000 random frames give the same as the C++, with gcc and clang. A frame with everything at
  once (input, rig, both hands, an arc, five panels) takes 1.1 to 1.2 times as long: 0.3 to 0.6 µs more, the price of 15 calls.
- `GPU-TWIN: exempt` and `SIMD: exempt` for the player in a headset: a few numbers in a frame.
- The platforms: the same texts, keys and numbers as in the C++, 6 million values with gcc and clang. The code of a key of the system takes
  3 ns (C++ 10 to 20), a long typed text 0.7 times as long, large JSON the same.
- Slower, all of them once for an event or a frame, by the price of a call: a frame's time 13 ns (C++ 2), a moving finger 26 ns (1 to 2), a key
  of the browser 70 ns (37), a small message to a plugin 0.7 µs (0.2), the settings of the window 1.3 µs (0.3, once at the start). Pull requests
  83, 86, 87 and 89 of chromealex/fledge make these calls cheaper. Saving a picture of 1920x1080 takes 4.7 ms (C++ 2.4 to 3.3) and 2.4 ms with
  the version of Fledge that has pull request 79.
- A code of the browser must be exact: before, "F1 " and "DigitA" were read as F1 and A. No browser sends them.
- These parts of `engine/platform` stay a thin layer of C++ over the system: windows, their loops and pads, plugins as libraries (locks and
  callbacks), crash reports (a signal handler must not ask for memory), heat and battery, files and folders.
- `GPU-TWIN: exempt` and `SIMD: exempt` for the platforms: a few numbers and texts in a frame.
- Pictures of a video and recording: the same bits, and the same files of 60 recordings, as with the C++, with gcc and clang. A picture of
  1920x1080 to NV12 takes 5.7 ms (C++ 12 to 29), to RGBA 5.8 ms (6.7 to 9.6), to half its size 1.3 ms (1.9 to 3.9), a picture of an instant replay of
  30 s 9.8 µs (12). Writing plain sound takes 0.8 times as long, reading it 1.15 times.
- Slower by the price of a call, once for each picture: the clock 30 ns (C++ 2), the choice of the picture 22 ns (2), the voice as the clock 29 to 75 ns (2 to 4).
- `GPU-TWIN` of the colours: `engine/compute/shaders/video_colors.fdg`, as before. JPEG stays the C library stb. The module `image` of Fledge writes JPEG
  2.6 times as fast, but the C that the compiler gives out does not hold it; a package for JPEG in Fledge is the next step there.
- gRPC: the same bytes, events and texts as the C++ with gcc and clang (first number: C++ of the two). A call with its answer over HTTP/2
  4.8 µs (4.3 to 7.1); with 100 kB each way 9.5 µs (41 to 49), with 4 MB 1.7 ms (25 to 26). Headers written 1.1 µs (1.4 to 2.2), read 2.0 µs
  (1.9 to 3.2), all from the table 0.24 µs (0.15 to 0.2). An answer of HTTP/1.1 0.42 µs (0.32 to 0.48), one in 50 chunks 2.2 µs (4.3 to 6.4). A frame of
  WebSocket with 4 kB 0.36 µs (3.4 to 6.6).
- Slower by the price of a call: one message taken out of the stream 34 ns (9), the text of a time 34 ns (8 to 16), the address of a channel
  240 ns (31 to 49), which is now read once and not for each call. 100 messages in one piece take 0.9 to 1.0 µs (0.5 to 0.6).
- Voice chat: the same texts for 3000 random settings, also from broken ones. Writing takes 0.54 µs (C++ 1.65), reading 2.0 µs (2.4). A number such as `1e3`
  in the text stopped the C++; now the usual value is taken.
- City on a server: the same packets, picture at the player, news and drawn hero as the C++ with gcc and clang, also from 20 000 rows of broken packets. One
  player's turn on the server takes 3.9 µs with 19 units in view (C++ 14.5) and 51 µs with 220 (203); reading it at the player 0.88 µs (0.88) and 16 µs (22).
  A tick past 2^31 is now a broken packet; the C++ believed it.
- Server of matches: the same groups, seats, ratings and times for random players as the C++. The rating of each guest is looked up once and not for every pair.
- `GPU-TWIN: exempt` and `SIMD: exempt` for the three: some dozens or hundreds of things for each player.
- Edits from afar: the same packets, answers and journals as the C++ in 900 random sessions over links that lose and damage packets, with gcc and
  clang. Writing a question takes 31 ns (C++ 96), an answer 53 ns (162), reading an answer 48 ns (22, by the price of a call), an edit 61 ns (102).
- A world on several servers: the same regions, packets and worlds as the C++ for random worlds of 1 to 9 servers and spoiled packets. What is near a
  point takes 290 ns (289), a tick of 4000 people on one server 7.1 ms (7.5), of 40 on four 85 µs (97), the choice of a region 59 µs (164).
- `GPU-TWIN: exempt` and `SIMD: exempt` for both: packets and bookkeeping.

A server of matches takes the same time as before (2 to 8 players: 0.2 to 0.6 us for an update without news). A native end of a WebSocket gives the same bytes, messages and states as the C++ in 1,200 random connections with damaged and split frames, and takes
half the time: a message of 60 bytes there and back 0.7 µs (1.8), of 20,000 bytes 50 µs (76). The way back in ms is 0 if the clock of the host went
backwards; it was garbage. Lines of speech: the same sound to the bit, captions and warnings in 250 random scenes with neural voices that are late, fail
or are refused; an update with 20 characters takes the same time. Lines that are rendered at the same moment are taken in the order they were asked for.

Pictures of 1920 x 1080 put into
frames, old and new in ms: NV12 0.31 and 0.31, NV21 0.40 and 0.40, P010 2.06 and 1.88, I420 0.56 and 0.47, YUYV 1.47 and 1.33. The sum of two
parts of music with two million values takes 4.7 ms instead of 5.3.

### Sockets and TLS

`engine/system/fledge` is a library of its own (`nemi_system_fdg`, target `nemi_system`): a page in a browser never links it.

- Thin layer, in C: `SocketHost.c` calls the sockets of the system, whose names, numbers and types differ between Winsock and the others, so that
  only the system's headers know them. `NativeCall.c` looks for a library and a function while the program runs and calls it with numbers.
  With that, OpenSSL and SChannel need no headers and no import libraries. `tests/fledge/tls_layout.cpp` holds the numbers and layouts of
  Windows that the Fledge code has by heart against the headers of Windows.
- The same as the C++: every check of `tests/fledge/sockets.cpp` with old and new code on Linux and under Wine, also as a DLL; states, errors,
  protocols and bytes of TLS connections, OpenSSL with itself and SChannel under Wine with OpenSSL (right and wrong names, own and missing roots, 8 MB).
- Times, new and old: a packet sent and received 0.87 and 0.82 µs, a look for a packet when none waits 126 and 107 ns, a TLS handshake of both sides
  13.2 and 13.3 ms, 4 MB 10.4 and 10.5 ms, 100 bytes there 1.6 and 1.4 µs. With the version of Fledge that has pull request 89 the packet takes 0.84 µs,
  the look 113 ns and the 100 bytes 1.5 µs. 8 MB through SChannel take 38 ms (120): the C++ copied what was left after each record.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the system.

### Windows, cameras, pads

They are in the same library and call the system through `native.fdg`, so that no header and no import library of X11, EGL, Xcursor, XInput or
Video4Linux is needed for them. A program without a screen starts and says so.

- `engine/platform/DesktopWindow.h` has the frames, the pictures for tests and the events of both desktops, which were written twice before. When the
  user closes the window on Linux, the program ends without one more frame, as on Windows. A failed picture is now reported on Windows too.
- What the program finds: cameras are listed by number, not by text (video10 after video2).
- Stays C++: the device of the GPU, `wglCreateContext` of `engine/gfx`, threads, and the classes. Memory and heat of Apple systems too, until they
  can be tried on a Mac.
- The same as the C++, side by side: 91 cases of a played camera; pads and motors with faults of the device; 48 cases of a window on Linux without
  a window manager and 6 with one, driven by XTEST, with the pointer as the X server shows it; 17 of a window under Wine; XInput with a played DLL.
  `tests/fledge/linux_devices.cpp` and `window.cpp` keep the most of that, `linux_layout.cpp` and `window_layout.cpp` hold the numbers and layouts.
- Times, new and old: a look for events of X11 0.43 and 0.40 µs, an event 50 and 45 ns, a look for pads 25 and 25 ns, memory of the system 4.6 and 5.7 µs.
  Under Wine a look at four pads takes 0.31 µs and took 0.12.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the system.

### Codecs of Windows

`engine/video/windows/fledge` is a library that only Windows has (`nemi_codecs_fdg`, `nemi_fledge_add_codecs`). `bind.sh` writes the bindings of
Media Foundation with `fledge bind`; they find its functions while the program runs. A codec keeps its state in 208 bytes of its C++ class.
A picture for the encoder goes straight into the buffer of Windows, without the copy between.

- `tests/fledge/windows_codecs.cpp` plays the transforms: 2000 streams with samples of the transform or of the caller, changes of the format,
  full queues, broken sizes and a failure at every place. Its five sums are those of the C++ under Wine.
- Not tried: the codecs that Windows really has. The option `NEMI_VIDEO_MEDIA_FOUNDATION` stays off until then, as before.

### Codecs of Android

`engine/system/fledge/codecs_android.fdg` calls `AMediaCodec` of `libmediandk`, which it finds while the program runs, so one build serves every
Android from 5.0 on. A codec keeps its state in 256 bytes of its C++ class. Times of 64 bits go in two registers on 32-bit ARM. Results come to the
class as addresses, without a copy between.

- `tests/fledge/android_codecs.cpp` runs on Linux with a played `libmediandk`: 5000 streams with new formats, distances between lines, edges, full
  queues, broken sizes and a failure at every place. Its five sums are those of the C++, and so is every single stream.
- A sample costs 0.2 µs more than in C++ (1.0 and 0.8 µs with the played library, which decodes nothing).
- Built with the headers of NDK r27 for 64-bit and 32-bit ARM.
- Not tried: a phone.

### Camera, TLS, window and input of Android

- `engine/system/fledge/jni.fdg` is Java from Fledge: the table of functions that the virtual machine gives to native code. No `jni.h` is needed.
- `camera_ndk.fdg` calls the camera of the NDK, which it finds while the program runs, and `video_planes.stepped` takes the planes of its pictures.
- `tls_java.fdg` drives `SSLEngine` for gRPC. `TlsAndroid.cpp` keeps only the class.
- `activity.fdg` calls the methods of `NemiActivity` by name and signature. `ActivityAndroid.cpp` has the keyboard, the clipboard, links, speech,
  plugins and the permissions for the camera and the microphone. An older activity without a method answers "no", as before.
- `android_input.fdg` makes events from the queue of Android: keys, a mouse, fingers and four gamepads. `android_start.fdg` reads the wishes that
  `adb` left, picks the fast cores and writes the log.
- `http_java.fdg` makes web requests with Java's `HttpURLConnection`. `engine/system/http/HttpNative.cpp` keeps the threads and the file that a download writes. The
  test makes the same requests as the one of Apple to a server of its own (`tests/fledge/web_server.h`): old and new gave the same text, and a request
  takes 0.55 ms with both.
- `android_screen.fdg` has the size of the picture and OpenGL ES in the window, `android_files.fdg` the files of the APK, the prints of the engine and
  the events that a long frame leaves unread, `frame_times.fdg` the lines of `NEMI_PERF_LOG`. `PlatformAndroid.cpp` keeps the loop, the thread of the
  watchdog, the device and what comes from Java. The test plays nine whole runs of a game on a phone of its own (`played_android.cpp`), with a clock
  that it moves: old and new gave the same 2477 lines.
- The tests run on Linux. The Java side is the Java of the computer, with a certificate of its own for TLS and with the classes of
  `tests/fledge/java` in place of Android's. The functions of the NDK are played. Old and new gave the same: 600 rounds of the camera, 200 TLS
  connections, and 7617 lines of events, calls and answers. Without Java the tests end at once and say so.
- Times, new and old, on a desktop: a call of the activity with a text 0.42 and 0.38 µs, two fingers that move 0.12 and 0.07 µs, a key with its sign
  0.20 and 0.12 µs, a gamepad 0.05 and 0.01 µs, a row of a camera picture 0.22 and 0.16 µs for its way, a TLS connection the same.
- Built with the headers of NDK r27 for 64-bit and 32-bit ARM, `ArCoreBackend.cpp` too.
- Not tried: a phone.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the system.

### Codecs, TLS and camera of Apple

- `engine/system/fledge/codecs_apple.fdg` calls VideoToolbox and AudioToolbox, `tls_apple.fdg` Secure Transport, `camera_apple.fdg` AVFoundation. They
  find the functions while the program runs, so no headers and no Objective-C are needed. `AppleCalls.c` has what numbers cannot say: times, which
  Apple passes as structs, and the functions that Apple's threads call.
- `engine/video/SystemCodec.h` is shared by the codecs of Android and Apple. The C++ classes keep only what the engine asks of them.
- The tests run on Linux. `played_videotoolbox.cpp`, `played_securetransport.cpp` and `played_avfoundation.cpp` play Apple's functions, the second one
  with real handshakes of OpenSSL 3. Old and new gave the same: 1000 streams for each of five codecs, 1000 TLS connections with errors at every
  function, 2000 cameras. `apple_layout.cpp` holds the numbers against Apple's headers when it is built on a Mac.
- Times, new and old, on a desktop with played libraries that do no work: a sample of H.264 6.3 and 3.1 µs, of AAC 8.5 and 6.9 µs, a picture to H.264
  13 and 6.8 µs, sound to AAC 10.3 and 8 µs, each with its part of opening a codec for 12 samples; a step of TLS with 200 bytes 0.15 and 0.12 µs, with
  8000 bytes 1.34 and 1.34 µs, without any 5 and 14 ns; a picture of a camera 0.39 and 0.35 µs.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the system.

### Window, services, web requests and plugins of Apple

`engine/platform/apple/fledge` is a library that only macOS and iOS have (`nemi_apple_fdg`, CMake target `nemi_apple`). It uses `std/objc` of Fledge and
finds the classes of the frameworks while the program runs, so one C file serves a Mac, a phone and a simulator.

- `messages.txt` lists the messages of Objective-C that it sends. `bind.py` writes `apple/api.c` and `apple/api.fdg` from it, as only a C compiler knows
  how a processor passes rectangles and points.
- `mac.fdg` is the window of macOS and `phone.fdg` the one of iOS with its scene, touches and keyboards. `small.fdg` has the clipboard, links, folders,
  permissions, speech and gamepads, `haptics.fdg` the motors, `http.fdg` web requests and downloads, `plugins.fdg` the plugins of `NemiPlugin.h`.
- The functions of a class that lives as long as the program are made inside `run`, which does not return, or take no variables of their own:
  Fledge frees a function value with the function that made it.
- `PluginsApple.mm` stays Objective-C++ with one short function: nothing else can catch the exceptions of a plugin.
- A download writes the file as the parts come and may be dropped halfway. What came stays, and the next one goes on from there.
- `tests/fledge/apple_window.mm` and `apple_services.mm` run on a Mac only: the window beyond all screens with events of the test's own, and requests to a
  server of the test, downloads and a plugin.
- An event, a touch or a frame comes as a `ptr` and is read by functions that call nothing of the program, so that their memory ends with them. What the
  callback of a system object leaves behind is never freed.
- `generate.py` changes the entry of library calls for this library: a call from within a callback must leave the pools of autorelease alone.
- On a Mac both tests give the texts of the code before: 100 lines of the window, 49 of the services. A small request takes 1.0 to 1.2 ms (0.9 to 1.2
  before), a big one 1.4 to 1.7 ms (1.2 to 1.3 before), on a busy computer. The simulator of iOS plays a match with touches. Not tried: a real phone, pads
  and motors.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the system.

### Augmented reality of phones

- `engine/system/fledge/arcore.fdg` calls the C library of ARCore, which it finds while the program runs. Its header is not needed any more: CMake asks
  only for `ARCORE_LIB_DIR`. `ArCoreBackend.cpp` keeps the addresses that ARCore gave and fills the frame.
- `engine/platform/apple/fledge/apple/ar.fdg` sends the messages of ARKit. What a session knows by number hangs on the session object. `head.c` has the
  messages with matrices. `ArKitBackend.cpp` fills the frame.
- A frame is filled in place now (`arClearFrame`, `arNextPlane`), so the outlines keep their memory from frame to frame.
- `tests/fledge/android_ar.cpp` runs on Linux with an ARCore of the test's own (`played_arcore.cpp`) and the Java of the computer: 40 sessions of 60
  frames with planes that come, go and swallow each other, anchors, pictures, depth, refusals and errors. The 55,535 lines that old and new gave are the
  same, and nothing stays held at the end.
- A frame with 20 planes and 4 anchors takes 2.2 µs, 2.7 µs before.
- `tests/fledge/apple_ar.mm` runs on a Mac with an ARKit of the test's own (`played_arkit.h`) and gives the 5202 lines of the code before. A frame with 21
  planes and 4 anchors takes 11.1 to 11.6 µs, 9.8 to 10.1 µs before.
- Not tried: a phone.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the system.
- UDP connections: 600 random scenes with lost, late and forged packets give what the C++ gave, in 0.7 to 0.8 of its time.
- `GPU-TWIN: exempt` and `SIMD: exempt` for connections and the voice relay: small packets, one after the other.

### The page of a browser

- `nemi_web_fdg` is a library of its own, built only for the web. Its JavaScript (`generated/nemi_web_fdg.js`) goes into every program for the web with
  `--js-library`; the CMake target `nemi_web` does that. Fetch and the socket library of Emscripten are not linked any more.
- Make a handler once, keep it with `js.callback` and bind what it serves with `Function.bind` (`web/tools.fdg`). A handler made for each call dies.
- What the page throws comes back as a value from `web/attempt.js`. Bytes go straight into the memory that the C++ gives (`room`).
- `web::breathe()` frees what handlers left. 40,000 messages of a socket and 4000 requests leave the memory where it was.
- The C of Fledge asks Emscripten for `getentropy` since Fledge daf7494932, so the engine needs no `arc4random` of its own for the web.
- Tests in Chromium: `tests/web/network` (35 cases), `tests/web/page` (321 lines), `tests/web/video` (748) and `tests/web/xr` (310), each with `build.sh`, `run.mjs` and the results of the old code.
- Other than before: after WebGPU gives way to WebGL2 a key is reported once, not twice. An event of a plugin with `null` as data gives `{}`. An answer
  that a plugin refuses may come two steps of the promise queue earlier.
- `GPU-TWIN: exempt` and `SIMD: exempt`: calls of the browser.
- The probes in `tests/video/web` ran too: Chromium plays and records real H.264 and shows its test camera.
- Not tried: a real headset, HEVC, AAC, Safari, Firefox, phones, side modules.

## Ready, waits for its callers

- `engine/net/replica/ReplicaPrefab.h`: `replica_prefab.fdg` (local catalog, part validation, clip timing and playback codec)
- `engine/net/replica/EcsReplica.h`: `ecs_replica.fdg` (live bindings, incarnation checks, private leases and revocation cache)

- `engine/data/JsonCompose.h`: `json_compose.fdg` (reader, ordered source bytes and split documents)
- `engine/data/JsonCompose.cpp`: `json_compose.fdg`, `game_data.fdg` (read queue, composition, inheritance and origin-aware splitting)

- `engine/nav/BestFirstSearch.h`: `best_first.fdg` (seeded integer Dijkstra with forward relaxation and custom infinity)
- `engine/nav/GraphSearch.h`: `graph_ways.fdg` (checked A*, Dijkstra and multi-goal reverse flow over directed graphs)

- `engine/nav/GraphHierarchy.h`: `graph_ways.fdg` (directed corridors, portal statistics, cluster limits and full-search fallback)
- `engine/nav/GraphRegionCache.h`: `graph_ways.fdg` (owned rows, atomic edits, cached HPA and complete flow fields with visit limits)

- `engine/net/shard/ShardTrial.h`: `game/shard_trial.fdg` (crowd rules, cluster, network options and audit result)
- `engine/net/shard/ShardTrial.cpp`: `game/shard_trial.fdg` (population, packet delivery, recovery, ownership and per-tick comparison)

- `engine/net/shard/WorldShard.h`: `game/world_shard.fdg` (ECS rule factories, ownership, queries and server API)
- `engine/net/shard/WorldShard.cpp`: `game/world_shard.fdg`, `world_regions.fdg` and `shard_journal.fdg` (distributed tick, transport, restart and audit)

- `engine/net/shard/ShardJournal.h`: `shard_journal.fdg` (lease API and memory-backed crash injection)
- `engine/net/shard/ShardJournal.cpp`: `shard_journal.fdg`, `world_wal.fdg` and `kept_file.fdg` (file-backed recovery and replacement)

- `engine/net/city/CityMirror.h`: `game/city_mirror.fdg` (session, local map, interpolation and prediction state)
- `engine/net/city/CityMirror.cpp`: `game/city_mirror.fdg` and `city.fdg` (shared hero movement)
- `engine/net/city/CityNet.h`: `city.fdg` and the public options, accounts, server and client records in `game/city_*.fdg`
- `engine/net/city/CityNet.cpp`: `city.fdg`, `game/city_project.fdg`, `game/city_server.fdg`, `game/city_broadcast.fdg`, `game/city_client.fdg`
- `engine/net/city/CityMeta.cpp`: `game/city_meta.fdg`
- `engine/net/city/CityMeta.h`: `game/city_meta.fdg`

Only native modules of games in C++ and the C++ tests still use `engine/grpc`.

- `engine/grpc/Grpc.h`: `grpc.fdg`, `grpc_talk.fdg`
- `engine/grpc/Channel.cpp`: `grpc.fdg`
- `engine/grpc/Transport.h`: `grpc_talk.fdg` (`Carrier`), `wire.fdg`
- `engine/grpc/GrpcUtil.cpp`: `grpc_talk.fdg`
- `engine/grpc/Hpack.h`: `http2.fdg`
- `engine/grpc/Hpack.cpp`: `http2.fdg`
- `engine/grpc/Http2.h`: `http2.fdg`
- `engine/grpc/Http2.cpp`: `http2.fdg`
- `engine/grpc/Http2Transport.cpp`: `grpc_h2.fdg`
- `engine/grpc/Http1.h`: `http_in.fdg`
- `engine/grpc/Http1.cpp`: `http_in.fdg`
- `engine/grpc/GrpcWebTransport.cpp`: `grpc_web.fdg`
- `engine/grpc/WebTransport.cpp`: `web/calls.fdg` in `engine/platform/web/fledge`
- `engine/grpc/pb/Pb.h`: `pb.fdg`
- `engine/grpc/ByteStream.h`: `lines.fdg` in `engine/system/fledge`
- `engine/grpc/ByteStream.cpp`: `lines.fdg`
- `engine/grpc/Tls.h`: `lines.fdg` (`Trust`)
- `engine/grpc/TlsOpenSsl.cpp`: `lines.fdg`
- `engine/grpc/TlsWindows.cpp`: `lines.fdg`
- `engine/grpc/TlsApple.cpp`: `lines.fdg`
- `engine/grpc/TlsAndroid.cpp`: `lines.fdg`

The sound engine is whole in Fledge (`sound_engine.fdg`, docs/agent-handoffs/fledge-media-sound-engine.md). Its C++ goes with the view, the client and
the Studio. `SoundDevice.c` joins the build (`platform/cmake/Fledge.cmake`, library `nemi_system_fdg`, with miniaudio) when the first caller moves.

- `engine/audio/Audio.h`: `sound_engine.fdg`, `mixer_clip.fdg`
- `engine/audio/AudioEngine.cpp`: `sound_engine.fdg`
- `engine/audio/Mixer.h`: `sound_mixer.fdg`
- `engine/audio/AudioMixer.h`: `sound_mixer.fdg`
- `engine/audio/AudioMixer.cpp`: `sound_mixer.fdg`
- `engine/audio/AudioFeed.h`: `sound_feed.fdg`
- `engine/audio/AudioDecode.cpp`: `sound_device.fdg` in `engine/system/fledge`
- `engine/audio/AudioCapture.h`: `sound_device.fdg` (`Microphone`)
- `engine/audio/AudioCapture.cpp`: `sound_device.fdg`
- `engine/audio/Synth.h`: `sound_maker.fdg`
- `engine/audio/Synth.cpp`: `sound_maker.fdg`
- `engine/audio/propagation/SoundSpace.h`: `sound_field.fdg`, `sound_space.fdg`
- `engine/audio/propagation/SoundSpace.cpp`: `sound_field.fdg`
- `engine/audio/propagation/SoundPropagation.h`: `sound_field.fdg`
- `engine/audio/propagation/SoundPropagation.cpp`: `sound_field.fdg`
- `engine/audio/contact/ContactSound.h`: `contact_body.fdg`
- `engine/audio/contact/ContactSound.cpp`: `contact_body.fdg`
- `engine/audio/contact/ModalShape.h`: `contact_body.fdg`
- `engine/audio/gen/MusicCompose.h`: `sound_maker.fdg`
- `engine/audio/gen/NoteRender.h`: `sound_maker.fdg`
- `engine/audio/gen/ProceduralSound.h`: `sound_maker.fdg`
- `engine/audio/gen/ProceduralSound.cpp`: `sound_maker.fdg`
- `engine/audio/gen/SoundDescribe.h`: `sound_maker.fdg`
- `engine/audio/gen/SoundDescribe.cpp`: `sound_maker.fdg`
- `engine/audio/gen/SoundProvider.h`: `sound_maker.fdg`
- `engine/audio/fledge/Contact.cpp`: `contact_body.fdg`
- `engine/audio/fledge/Sound.cpp`: `sound_mixer.fdg`
- `engine/audio/fledge/SoundWords.cpp`: `sound_maker.fdg`
- `engine/audio/AudioEmitter.h`: `sound_emitters.fdg`
- `engine/audio/contact/PhysicsSound.h`: `body_sounds.fdg`
- `engine/audio/contact/PhysicsSound.cpp`: `body_sounds.fdg`
- `engine/audio/SpeechPlayer.h`: `speaker.fdg`
- `engine/audio/SpeechPlayer.cpp`: `speaker.fdg`
- `engine/audio/NeuralSpeechBackend.h`: `neural_voices.fdg`
- `engine/audio/NeuralSpeechBackend.cpp`: `neural_voices.fdg`
- `engine/audio/speech/NeuralVoice.h`: `neural_voice.fdg`
- `engine/audio/speech/NeuralVoice.cpp`: `neural_voice.fdg`
- `engine/audio/speech/Speech.h`: `speech.fdg`
- `engine/audio/fledge/Speech.cpp`: `speech.fdg`
- `libraries/include/nemilib/net/Admission.h`: `net_admission.fdg` wraps `net_conn.fdg` with the host verifier, authorization lifetime and admission queue.
- `libraries/include/nemilib/net/LocalTickets.h`: `net_local_tickets.fdg` validates trusted local tables and translates UTC expiry to the connection clock.
- `examples/native/strategy/AdmissionConsumer.cpp`: `tests/fledge/modules/net_admission_test.fdg` exercises the original acceptance exchange and revocation.
- `engine/net/Conn.h`: `net_conn.fdg`
- `engine/net/Loopback.cpp`: `net_conn.fdg`
- `engine/net/NetEnd.cpp`: `net_udp.fdg`
- `engine/net/Udp.h`: `net_udp.fdg`
- `engine/net/SecureUdp.h`: `net_udp.fdg`
- `engine/net/Datagram.h`: `net_udp.fdg`
- `engine/net/SimNet.h`: `net_sim.fdg`
- `engine/net/SimNet.cpp`: `net_sim.fdg`
- `engine/net/MatchTicket.h`: `net_tickets.fdg`
- `engine/net/MatchTicket.cpp`: `net_tickets.fdg`
- `engine/net/Crypto.h`: `net_tickets.fdg`
- `engine/net/Crypto.cpp`: `net_tickets.fdg`
- `engine/net/WebSocket.h`: `net_ways.fdg`
- `engine/net/WebSocket.cpp`: `net_ways.fdg`
- `engine/net/Socket.h`: `net_ways.fdg`
- `engine/net/Socket.cpp`: `net_ways.fdg`
- `engine/net/LanDiscovery.h`: `net_ways.fdg`
- `engine/net/LanDiscovery.cpp`: `net_ways.fdg`
- `engine/net/PlainHttp.h`: `net_ways.fdg`
- `engine/net/PlainHttp.cpp`: `net_ways.fdg`
- `engine/net/server/ServerExtension.h`: `game/server_session.fdg` and `project_server.fdg` provide project factories, configuration and extension hooks. C++ project extensions still need the native header.
- `engine/net/server/ServerExtension.cpp`: `game/server_session.fdg` registers, replaces and looks up constructors and lists sorted names. See [server checks](../agent-handoffs/fledge-world-server-extension.md).
- `engine/net/server/Server.h`: `match_host.fdg`
- `engine/net/server/Server.cpp`: `match_host.fdg`
- `engine/net/server/ServerInternal.h`: `match_house.fdg`
- `engine/net/server/ServerMatch.cpp`: `match_play.fdg`
- `engine/net/server/ServerHosted.cpp`: `match_hosted.fdg`
- `engine/net/server/ServerReserved.cpp`: `match_guests.fdg`
- `engine/net/server/ServerVoice.cpp`: `match_host.fdg`
- `engine/net/server/Matchmaker.cpp`: `match_guests.fdg`
- `engine/net/server/BattleControl.h`: `match_ports.fdg`
- `engine/net/server/BattleControl.cpp`: `battle_control.fdg`
- `engine/platform/input/InputFlow.cpp`: `input_names.fdg`
- `engine/platform/input/InputFlowCore.h`: `input_names.fdg`
- `engine/platform/input/TouchMotion.h`: `input_hands.fdg`
- `engine/platform/EnhancedInputAdapter.h`: `input_hands.fdg`

The client of a match is whole in Fledge too (docs/agent-handoffs/fledge-media-match-client.md).

- `engine/net/NetClient.h`: `match_client.fdg` in `engine/fledge/game`
- `engine/net/NetClient.cpp`: `match_client.fdg`
- `engine/net/Rollback.h`: `match_peer.fdg`
- `engine/net/Rollback.cpp`: `match_peer.fdg`
- `engine/net/authority/Commander.h`: `game/actor_commander.fdg`, `game/actor_authority.fdg`
- `engine/net/authority/Commander.cpp`: `game/actor_commander.fdg`, `game/actor_authority.fdg`, `game/actor_wire.fdg`
- `engine/net/replica/Replica.h`: `replica_schema.fdg`, `replica_authority.fdg`, `replica_guest.fdg`, `replica_predictor.fdg`. The [prediction checks](../agent-handoffs/fledge-media-replica-predictor.md) cover the remaining template.
- `engine/net/replica/ReplicaClient.cpp`: `replica_guest.fdg`, `replica_viewer.fdg`, `replica_client.fdg`. See [client checks](../agent-handoffs/fledge-media-replica-guest.md).
- `engine/net/replica/ReplicaServer.cpp`: `replica_authority.fdg`, `replica_host.fdg`, `replica_server.fdg`. The [standalone server](../agent-handoffs/fledge-media-replica-authority.md) shares the host with the native adapter.
- `engine/net/replica/ReplicaSchema.cpp`: `replica_schema.fdg`, `replica_layout.fdg`
- `engine/net/authority/Session.h`: `game/actor_authority.fdg`, `game/actor_wire.fdg`, `game/actor_persistence.fdg`
- `engine/net/authority/Session.cpp`: `game/actor_authority.fdg`, `game/actor_wire.fdg`, `game/actor_prediction.fdg`, `game/actor_persistence.fdg`, `game/actor_commander.fdg`. [100-client comparison](../agent-handoffs/fledge-media-authority-stress.md). Native clients still use the original.
- `engine/net/authority/Wire.h`: `game/actor_wire.fdg` (protocol 6)
- `engine/net/lockstep/Lockstep.h`: `lockstep_mode.fdg`, `project_multiplayer.fdg`, `game/match_peer.fdg`, `game/match_client.fdg`, `game/replay.fdg`, `game/lockstep_reports.fdg` (include-only header)
- `engine/net/lockstep/ProjectMultiplayer.h`: `project_multiplayer.fdg`
- `engine/net/lockstep/Desync.h`: `game/lockstep_reports.fdg`, `desync.fdg`
- `engine/net/lockstep/Desync.cpp`: `game/lockstep_reports.fdg`, `game/hash_sections.fdg`, `desync.fdg`
- `engine/net/lockstep/TimeTravel.h`: `game/time_travel.fdg`, `game/replay.fdg`
- `engine/net/lockstep/TimeTravel.cpp`: `game/time_travel.fdg`, `game/lockstep_reports.fdg`, `desync.fdg`
- `engine/net/lockstep/MatchRecord.h`: `match_peer.fdg` (`record`)
- `engine/net/lockstep/MatchRecord.cpp`: `match_peer.fdg`
- `engine/net/BattleJoin.h`: `match_join.fdg`
- `engine/net/BattleJoin.cpp`: `match_join.fdg`
- `engine/net/Protocol.h`: `match_letters.fdg`
- `engine/net/BattleProtocol.h`: `match_letters.fdg`
- `engine/net/NetText.h`: `match_letters.fdg` (`Text`)
- `engine/net/NetLocalize.h`: `match_letters.fdg` (`shown`)
- `engine/net/Smoothing.h`: `net_pace.fdg` (`Smooth`)
- `engine/net/Smoothing.cpp`: `net_pace.fdg`
- `engine/net/HeroInput.h`: `hero_input.fdg` (`Hands`)

## To speed up before 6.0.0

New time (time of the C++). The price of a call from C++ goes away with the C++ around it.

- Voice relay: a packet for 15 listeners 465 ns (390); the relay server as a whole takes 4 to 8 % longer.
- Android: two fingers 0.12 µs (0.07), a key 0.20 (0.12), a pad 0.05 (0.01), a call of the activity 0.42 (0.38).
- Apple: a small request 0.94 to 1.29 ms (0.91 to 1.22), a large one 1.44 to 1.65 ms (1.24 to 1.35), an AR frame 11.1 to 11.6 µs (9.8 to 10.1).
- Camera: a picture through 221 ns (155), JPEG 12.7 µs (11.4). Plain sound of a movie 7.7 µs (6.6).
- Online service: a request with its answer about 1.25 times the time of the C++, some microseconds.
- Client of a match: about 0.2 µs more for a frame.
- gRPC channel: about 0.1 µs more for one `poll()`.
- gRPC header tables, addresses and time limits; JSON of plugins and windows; single keys and poses.
- The whole gRPC client in Fledge (`grpc.fdg`) has not been timed against the C++ one. Only its parts have (above).
- A match in Fledge leaves about 98 KB of memory in each step with 14 units (movement 74, garrison 12): gigabytes in 20 minutes. Numbers for each system:
  `tests/fledge/rules/match_memory.fdg`. It is the first thing to mend in `engine/fledge/game`. A moment to go back to costs 4.5 KB, going back 21 KB.
- The C++ option `incrementalWorldSnapshots` (a moment holds only what has changed) is not taken over.
- Compiler: a program with one `spawn` has all code that function values can reach checked for data races. With a whole game that took more than two
  minutes, so `match_host.fdg` starts no thread; `judge_thread.fdg` does, for programs that want it.

Strategy session admission. Port the host-side connection decorators and
bounded pending queue from nemilib/net/Admission.h using net_conn. Match
the positive admission consumer and rejection cases from SessionProbe
before switching the host. Player identity comes from the verifier.

Local strategy tickets. Port the trusted local table from LocalTickets.h
and the server's admission reload and lease logic. Check invalid and
duplicate entries, slot reservation, expiry and revocation against the
original SessionProbe and actor server before using it with an authority.

### Cave trial area selection

Keep all 32 area bits and the original draw order on the new compiler.
Verify four C++ cave digests in each numeric mode.
