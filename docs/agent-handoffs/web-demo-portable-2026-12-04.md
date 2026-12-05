# 2026-12-04 • Portable Play Web packages

Build owner, codex/web-demo-portable-dec04. Plan c92c10f5033d3c0e21920d7f2729c677b25e3cf1. Implementation 0d95fe201e47cbdee0c3be36f8bb3eb01fa3ab31.

## Paths

- docs/agents/feature-policy.json
- docs/devlog/systems.json
- demos/lift-cabin/build.sh
- demos/ui-model-view/build.sh
- tools/site/web_demos.py
- tests/site_web_demos.py
- site/manifest.json
- CMakeLists.txt
- demos/lift-cabin/check.cjs
- docs/features/web-demo-portable.json
- docs/agent-handoffs/web-demo-portable-initial.md

## Verification and compatibility

Both Emscripten launchers use index.data for the package and the add/remove dependency pair. New browser museum builds use the virtual content mount. Native renderbench retains its original fallback. No models or simulation parameters changed. Existing museum module SHA-256 7aa0bbc8237df0b9a4476cd174db1a1194ff782c88043d7125461aeae6d85fde was verified before relocating exactly three NUL-delimited asset roots to the virtual mount, left-padded with directory separators to keep the data offsets identical. Verified original inputs against their manifest before updating the three approved digests. WebAssembly.validate passed. No fresh full museum compilation.

- tests/site_web_demos.py passed 5 tests, bash -n passed for both build scripts. Built 729 pages in nine languages, 123 entries, 268 media files. A Linux path check first flagged the virtual Emscripten web_user directory. Added a regression and rescanned all 1396 files including decompressed archive entries, zero local markers.
- Headless Chrome at a nested URL. Lift test initially expected obsolete punctuation. Corrected the assertion to match the current page. Both cold desktop and repeat narrow visits passed pause, visible movement and round trip. UI model pause, step, reset and resume passed both visits.
- Museum startup screenshot initially showed only splash. Software rendering timed out on scene warmup. With Chrome ANGLE Metal the actual oak hall appeared and camera input changed the frame on both visits. Measured 69.51 s cold and 59.34 s repeat including sampling and input, no page or HTTP failures. Latency remains high.

Next sync the current site changes, rebuild and scan the final public tree and run the integrated Mac gate. First publication requires the verified demo root. Later publications may reuse matching assets from Pages.
