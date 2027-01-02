# Reliable delivery and lockstep admission

Implementation 943997ab10.

Compared against `ceafb5671f` on `codex/nemi-dec29-port`.

`engine/net/Reliable.h` already dispatches through `engine/net/fledge/NetLink.cpp` to the same `net_link` and `net_channel` implementation used by the standalone UDP end. Compared magic, header size, six packet kinds, token, protocol version, message and latest queues, acknowledgements, retry policy and status. `net_end` tracks last contact, while `net_air` implements optional seeded test losses with the same PCG32 and rejection sampling as `NetEnd.cpp`. Pass a shared test network with loss only for plain connections. No process-global fault switch, new transport or wire change is needed.

`engine/net/LockstepMode.h` maps to `lockstep_mode`. The client, rollback peer, server and battle host use the same build decision. Retain the native refusal text, numeric error code and compatibility suffix. The server replay mode byte is unchanged. Authoritative and offline simulations have no admission check here.

The filtered interpreter test `Lockstep mode` passed 4/4 fixed and 4/4 float. It checks all packet header encodings, bad and truncated input, timed redundancy, duplicate receipt, latest replacement, ACK, 64 shared loss draws and the rollback diagnostic. Existing filters passed 4/4 fixed netbot, 1/1 float match client and 1/1 float battle admission. No real sockets or native binaries were used. Both headers remain for native callers. Run the broader landing gate before any switch.
