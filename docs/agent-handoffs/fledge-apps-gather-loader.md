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
