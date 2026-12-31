# Standalone Gather alongside a desktop loader

Base 5c68625bb9, registration 742a8710d2, implementation 14cbd0c94d.

CommunityLlmHost.cpp constructs its own GameCore with createAiGatherLab. A desktop game with native factories can still require C++ while Gather uses community.fdg. Allow that combination only with the actual nemi_native_hot target present. Keep the independent OFF and protected-content checks and the game selector unchanged. The C++ host remains for builds without the compiler or a matching kit.

Mac arm64 Release, deterministic:

- tests/tools/fledge_community_auto.cmake passed including float selection and opt-outs. Built nemi_community_llm_host in the mixed selection fixture with client loader target and native project. This tests target selection, not dynamic replacement of a real module.
- tests/tools/fledge_community_host.py passed against the original native 257968fad3 executable. All five provider-free captures matched including cross playback, negative inputs, corruption and pending advice.
- Configured both Gather timers to 2. Compared recordings of 1220 ticks without a provider. The encoded simulation payloads matched. Alternating playback of the same native recording, one warmup then 12 pairs, median wall time including startup was 34.25 ms C++ and 17.19 ms Fledge.
- The previous generation of local kits failed manifest validation. Fresh headless and community kits passed tests/tools/fledge_headless_kit_auto.py --community and tests/tools/fledge_community_distribution.py. Both tests retain refusal when the loader target is missing.
- Last measured progress 31.4% switched, 59.3% written.

Next compare Linux before making a default selection there.

## Combined verification at fdefa78962

The same integration includes ECS copy recovery 18087069ad, imported project configuration 445f70b836 and shared playtest documents 418b314810. The three stage notes identify their original branch commits.

- Eleven suites together passed 409/409 in each numeric mode. Fresh arm64 Release runners passed 32/32 desktop CTests, all 108 native deterministic checksums and six float project hook comparisons.
- Both user_config.lua variants from project_config_test.fdg matched all four native hashes. Default player, 10000 ticks, seed 7, eight pairs in each mode measured 20 to 9 ms median loop and 3 to 1 microseconds p95. Income measured 17 to 8 ms over 11000 ticks.
- fledge_headless_report_tools.verify passed for both builds. With 50 synthetic runs (five maps, three results, no incidents), stdout, stderr and all three output files matched. Twelve alternating pairs after warmup took 15.61 to 5.28 ms fixed and 16.19 to 5.92 ms float including launch.
- Progress 31.4% switched and 59.4% written. ECS.h remains incomplete. Neither it nor the native project fallback was removed.
