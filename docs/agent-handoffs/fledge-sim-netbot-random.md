# Netbot random stream

Implementation d8d364cb39.

Compared with `apps/netbot/main.cpp` and `engine/net/NetClient.h` at `0efb4c99de` on `codex/nemi-dec29-port`.

The previous standalone CLI used eight random bytes per draw. The native bot seeds one `std::mt19937_64` from one unsigned `std::random_device` result. `game/netbot_random.fdg` now reads four bytes in little-endian order and owns that one stream. The bot uses it first for matchmaking rating identities in client order, then for every controlled AI seat in slot order including replacements. The network protocol, transport keys, reconnect tokens and the simulation's PCG are unchanged.

`Netbot random` passed 3/3 fixed and 3/3 float via the interpreter. Compared the 10000th output at the default seed to the C++ standard engine requirement (9981545732273789042). Additional vectors from an independent unrolled recurrence check the 156/157 and 312/313 boundaries, seeds 0, 0x12345678 and 0xffffffff, and client then seat consumption. The staged bot entry point passed `fledge check`. No native compile or real connections were run. The same seed gives the same sequence, while actual CLI sessions remain nondeterministically seeded.

The RNG difference in the earlier server comparison is addressed. Keep the bot entry point outside Ready until native loopback and project loading checks have completed.
