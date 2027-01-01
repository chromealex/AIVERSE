# Fledge port: the services of a game

Branch: the shared branch of the port. Area core.

## Done

- The rules of `engine/meta` are Fledge now: `engine/fledge/meta_*.fdg` (economy, boards, chats, friends, clans, items, tournaments,
  entitlements, the 15 live policies, worlds that run on, ratings, experiments with difficulty, the check of all definitions).
  40 files of C++ are gone.
- `meta_service.answer` works on rows that the host hands out and takes back. `meta_service.Service` keeps the state in memory for hosts in
  Fledge. `engine/meta/Service.{h,cpp}` does the same for hosts in C++ through `meta_host.fdg`; `Economy` is one purse for them.
- A server names its parts (`Modules`); a part that was not picked answers Unsupported. All parts are in one library now, so what a kit
  links is the same for all; `tests/skills/isolation.py` still checks what each one offers.

## Differences to the C++, all on purpose

- A number like 5.0 counts as 5. Refused requests carry `{}` as data. The largest revision of a profile is 2^53.
- The state has no empty objects for live policies that a player has not used, and a reward does not name assets of which there are none.
- `DifficultyWindow` and the board, chat and rating classes are for Fledge only; no C++ of the engine used them.

## Checked on Linux x64

- 193 requests to all parts with the answers and the state of the old C++: `tests/meta/story.json`, CTest `nemi_meta_tests`. 17 000 random
  requests against the old C++ gave the same answers and states.
- The old tests of the service, the live policies, the client, kits and rewards of matches pass with the new code.
- `tools/fledge/module_tests.py` runs `tests/fledge/modules/meta_test.fdg`: shop, orders, boards, chats, ratings, experiments.
- Time of a request that gives gold, with 2000 receipts in the state: 5.0 ms before (it copied the whole state), 0.07 ms in Fledge.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly, the showcase of the libraries, the full CTest, Mac quick.

## Next

`Client.h`, `Backend.cpp` and `MsgPack.cpp` go when `Json` and the network clients are Fledge; `tools/meta/*.cpp` when tools can be
built from Fledge without a C++ host.
