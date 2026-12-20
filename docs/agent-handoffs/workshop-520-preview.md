# 5.2.0 Workshop site preview · b5c32f46265086f82e6b3a31935c0498f7fed1c1

This experimental site entry points to 6693d65b73487f31e2851a8e62374f3304c92dd4 on 5.2.0. No gameplay or release code moves into main. The entry and its two real frames are under docs/devlog/entries and docs/devlog/media with ID 2026-12-20-gameplay-workshop-preview. The five SHA-256 values in site/manifest.json pin the verified AIVERSE Wasm build. The first publication needs the verified build under the mechanics520 folder of the demo root.

Ran demos/mechanics520/check.cjs with a 1360 px viewport. All eleven scenes, both actions, reset, keyboard, touch, Russian and English, direct links and missing WebGPU passed. Cold 203 ms, repeat 41 ms on the local server. Real Chrome WebGPU with WebGL calls forbidden. The published page is a preview of local scenes. No release status was changed. The 325-entry site check, local build with the five demo files and live parity checks passed. Next run the Mac gate on the exact squash and verify the HTTPS payload and controls after publication.

## Live preview receipt

Source 85e6577a9017ca3753c244b004b03b7a1111d9ad landed as a1055bd6f3500e154adba30ae43a425160dac2f7 on main. The unchanged merged Mac tree passed quick after the first attempt was stopped on online_backend worker restart (missing worker field). The repeat ran all 1051 registrations, 1044 passed, seven unrelated fixtures skipped, zero failures. Site check passed 325 entries.

Initial Site publication required the new THIRD_PARTY_NOTICES.txt with the other four demo assets. Published the reviewed bundle through tools/site/build.py publish --demo-root from clean main. Pages built 692677cad36c6fe4fbe4346ec764d25aa0c9cc4a. [Site retry](https://github.com/chromealex/AIVERSE/actions/runs/50682156229) passed. All five HTTPS digests matched, the entry and demo link were present in nine daily feeds and both JPGs were byte-identical.

The [live lab](https://chromealex.github.io/AIVERSE/demos/mechanics520/?lang=ru) passed the same Chrome fixture as the local build on both languages, eleven scenes, direct links, actions, reset, keyboard, touch, mouse and unsupported WebGPU. First visit 2178 ms, repeat 41 ms with zero Wasm transfer. This is a preview only. Engine integration stays on 5.2.0.
