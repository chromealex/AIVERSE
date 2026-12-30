# Independent Gather host for macOS AUTO builds

Base `3bb66d97e1`. Implementation `5891743c65`. Latest progress before integration was 31.3% switched and 58.3% written.

## Native comparison

`apps/headless/CommunityLlmHost.cpp` installs just `createAiGatherLab` from `examples/native/universal_ai_gather/native/GatherModule.cpp`. Its command line, spool and replay paths are independent of the selected game's factories. The Fledge entry `apps/headless/fledge/community.fdg` uses that same built-in Gather configuration. See the [five paired recordings and macOS checks](fledge-apps-community-auto-float.md).

## Change

When headless AUTO has validated the release compiler, vendor directory and four codecs but the game still needs C++, `Default.cmake` can return that checkout separately. Root CMake keeps the native runner. `Community.cmake` sets up only the host in function scope. The standalone helper uses a scoped include guard so later network programs can still initialize their own rule inputs. A project rule index is irrelevant to Gather.

The independent selection applies to single-architecture macOS arm64 or x86_64 desktop builds with a native Clang/GCC toolchain and deterministic or float numbers. Explicit OFF for either program, protected content, hot reload and missing or mismatched compilers retain the native path. Existing standalone host opt-in on Linux is unchanged.

This eliminates CommunityLlmHost.cpp and GatherModule.cpp from the selected host target. Neither source can be removed. The native fallback still needs both and the GameCore gather test also links GatherModule.cpp.

## Verification

- `cmake -P tests/tools/fledge_headless_default.cmake` passed, including explicit ON with protected content.
- `cmake -DSOURCE="$PIN" -DBUILD="$BUILD_ROOT/community-3bb/independent" -P tests/tools/fledge_community_auto.cmake` passed all 12 configurations with Fledge 1.0.0 (`7e23e18aa9`). The same cache covered empty environment before and after a verified checkout, FLEDGE discovery, arm64 deterministic, x86_64 float, both opt-outs, hot reload, each protection flag, a mismatched version with complete codec inputs and an explicit checkout. The fixture supplies a missing game-only rules file. It checks generated C source selection, test registration and the native runner dependencies.
- Reconfigured that fixture once more for standard Skirmish, clearing the native directory and rule arguments. Both standalone targets and the community test returned.
- `tests/tools/fledge_community_host.py` passed on the existing deterministic macOS Fledge executable, including five recordings, corruption, lease expiry and playback. No provider, freshly built binary or new cross-binary comparison was used. The existing native binary found for this stage was float. The next integration check is a root CMake configuration with a game requiring C++.
