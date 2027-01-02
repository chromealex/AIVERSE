# Typed command handlers on a restored module

Implementation 6df6d872d6.

Base cf72018fa3. Shared progress 31.3% switched and 57.6% written.

## Native comparison

NativeSystem.h merges commandAccess with the command system's existing
declaration and adds a write of State. Every tick, command and script
command looks up that resource again. Native.cpp dispatches direct
commands by type and script commands by module id. The script host
checks eligibility, then pays and sets the cooldown only on acceptance.

game/native_system now takes the resource access key at create or
encoded registration. The slot carries the match, module id and access
key so step and bind_commands share the same owner across loads.
game/native rejects duplicate claims within a match, including two
schemas for one resource label. The access key is project supplied in
Fledge, unlike the compiler's type identity in C++. Projects must use
the same key for the same State type. No new bytes enter saves.

game/script_commands.detached protects nested prices, arguments and
types from callback changes. The regular dispatchers still isolate
command inputs. game/strategy_demo uses the binding for the encoded
Strategy.cpp owner, including its ordered command access when no
command number is assigned. native_registry_test also uses the binding.

## Checks

The pinned interpreter passed native_commands_test 2/2 fixed and 2/2
float. This reproduces the non-Lua Accounting case of
tests/game/native_system.cpp with the original two pawns, 17 gold and
four commands at tick one. The second step produced ticks 2, direct
13, accepted 1 and gold 14. A callback tried to erase the price and
cooldown on its copy. Only player one's accepted command cooled down.
Changing ready changed the checksum. After ten steps and COW rollback
the bytes and checksum matched. A second loaded match received both
kinds of command and agreed on the next checksum. Its replaced Ledger
remained untouched. Duplicate ownership and missing command access
also refused registration.

strategy_demo_test passed 5/5 and native_registry_test 4/4 in each
mode. native_system_test passed 5/5 fixed. Source comparison only
for C++, no native rebuild. No Ready additions. Remaining work includes
openLua and the full native code replacement path. Next compare a mixed
legacy reader and typed writer with the access audit enabled.
