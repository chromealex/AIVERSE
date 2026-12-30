# Standalone character arena authority

Implementation 15e486869e.

Compared apps/actor/server.cpp with the Fledge slot adapter and protocol
6 character session. The actor-server entry in tools/fledge/build_battle.py
uses the shared project loader, real transport listeners and the same
host accumulator with an eight-step catch-up cap. It accepts the project,
port, ticks, loopback, seed and paired admission file and audience options.

This opt-in program covers nonpersistent character-only deathmatch.
It refuses other modes, shared grid content, streamed worlds and
unsupported snapshot features. The default C++ server still owns the
broader protocol, persistent world and managed-worker paths.

Three actor_server tests passed in fixed and float. Built the deterministic
standalone server with the pinned compiler. The first cold native startup
exceeded the test timeout. Retried with a longer startup allowance. The
first comparison found the same checksum printed in different bases.
After restoring unsigned decimal output, both servers printed
ticks=60 checksum=8766335436372162831 rejected=0 on the two-player arena.
The unmodified C++ SessionProbe joined the Fledge server over loopback
UDP and acknowledged more than 20 inputs, reconnected over WebSocket and
observed revocation after replacing the local ticket file. Next run the
reverse pairing. Progress before this stage was 31.3% switched and 57.5%
written.
