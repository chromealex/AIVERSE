# 5.1.0 integration into main

Base a1055bd6f3500e154adba30ae43a425160dac2f7, incoming 0299a50d482af3b0d9f11998d30b4cb68c5fb607. Earlier deliveries already include the version through f03224632c, as recorded by b0723e838a and b7e28d2e52. Keep subsequent main changes, merge the remaining Workshop and inspection shadow work, then squash this candidate once. No release tag or binary publication.

The two branches already share the rollback, lockstep client and match clock implementation. Keep their newer main acceptance records and separate pending platform work intact. Integrate the confirmed server delay prefix, checkpoint ordering and Workshop-specific tests. Preserve the existing main publication record for the regional service. Update the eleven gameplay roadmap items, the two supporting checks, inspection shadows and the public lab.

## Combine 5.1.0 with current main and update Workshop site assets · b3cbbe051837d77591cae2bfd776632fa4060b08

The 501 paths since the previous integration were compared with main. All changed network files match the version, including the regional restart test. CMakeLists.txt and engine/compute/ComputeTwinCatalog.h retain the newer main entries. Updated the release plan and 14 roadmap records. Metadata checks passed for all 18 changed feature records. The compute catalog has 318 entries, the library catalog 167 and the skill catalog 344. Site checks passed 325 entries.

Rebuilt demos/mechanics520/build.sh against main WebGPU, then ran demos/mechanics520/check.cjs. All eleven scenes, mouse, touch, keyboard, reset, Russian and English, direct links and the unavailable state passed. First visit 158 ms, cached 76 ms with zero Wasm transfer. Both reviewed screenshots are byte-identical to the earlier 5.1.0 captures. Updated site/manifest.json and the existing bilingual article. Next run the combined native checks, strict manifest checks and full Mac quick on the exact candidate.
