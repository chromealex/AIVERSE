# fledge-media: connections, mixer and voice keep their state in Fledge

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-android-window.md
and the stages of Apple and ARCore (fledge-media-apple.md, fledge-media-phone-ar.md).

- Objects of Fledge with a memory of their own took the place of C++ classes. `engine/fledge/HeldObject.h` holds one for C++.
- `net_channel.fdg`: one reliable stream with the newest snapshot. `net_end.fdg`: one end of a UDP connection, open or encrypted. `net_door.fdg`: the
  server that lets clients in. `engine/net/NetEnd.cpp` has the sockets, the addresses and the locks; `Udp.cpp` and `SecureUdp.cpp` are gone.
- `replica_client.fdg`, `replica_host.fdg`: what a server shows to its clients. `mixer.fdg`: the voices, the music and the buses.
- `voice_ends.fdg` (microphone, buffer of one speaker), `voice_chat.fdg`, `voice_relay.fdg` (who hears whom), `voice_rooms.fdg` (the relay server).
  `JitterBuffer.cpp` and `VoiceTransmitter.cpp` are gone. Opus stays C.
- A connection that ended by silence sends no more datagrams. The C++ still sent them.

Trap: an array that is an argument of an operation leaves a view of 16 bytes in the memory of the object. Operations take `ptr` and numbers;
arrays come only when the object is made.

Checks on Linux against the C++ of before, random scenes with the same results: voice chat 550, relay server 700, relay 300, UDP connections
600. Memory stays the same over 12,000 to 24,000 steps. 102 tests of the area pass on this branch with compiler `90dc4d3cc0`, before the UDP connections
and before the merge with the shared branch; after it the changed files passed a check of the syntax. The sum of the music in
`fledge_video_planes` counts only with glibc: the C library of macOS rounds `sin` and `pow` in another way.

Mac Studio, before the parts above: macOS, the iOS simulator and iOS devices build; 76 of 78 tests passed. The two others: the sum of the music, and
`geometry_clipmap_gpu_contract`, which fails without this work too.

Not run: MSVC, a phone, a browser, IPv6; voice and UDP of this stage on Mac and Windows.

Next: the online services (`online.fdg`), then the match server, which waits for Fledge PR 124
in the compiler.
