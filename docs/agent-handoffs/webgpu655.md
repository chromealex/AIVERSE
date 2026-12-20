# WebGPU pack and optional FX client checks

Code 893ef3999df2f1156eb02a03e16437e06b8038d6 from cee45320b515dd0de3ffa27cdb9a57053e67d2a3
on codex/webgpu655. See docs/features/webgpu-web.json and docs/features/spectrafx-functional-volumes.json.
Paths include .github/workflows/ci.yml, apps/client/GameClient.cpp, docs/devlog/systems.json,
docs/webgpu.md, tools/webgpu/record_misses.mjs, tools/webgpu/record_pack.sh,
tests/web/webgpu_record_pack_python_test.py and tests/web/webgpu_ship_pack_test.py.

Issue 655 reproduced with Apple Clang and cached client target flags using
-fsyntax-only -DAIVERSE_CLIENT_NO_FX=1 on the original GameClient.cpp. The stub
had no particles() accessor. The edited unit passed with the same flags and with
the normal FX configuration. CI adds an Emscripten compile of the affected object.

Job 156141996675 compiled the WebGPU backend. Eight passes saw zero misses
without a pack, and the empty corpus failed translation. The old filter hid
the selected backend. The precise browser failure cannot be established from
that log. CI pins Playwright 1.59.1 and explicitly selects SwiftShader for
recording, playback and twins. Capture now rejects fallback, including with a
stale corpus, and rejects an empty initial capture before translation.

Local checks passed
- bash -n tools/webgpu/record_pack.sh
- node --check tools/webgpu/record_misses.mjs
- node tests/web/webgpu_chrome_flags_test.mjs and node tests/web/webgpu_twin_results_test.mjs
- python3.12 -B tests/web/webgpu_record_pack_python_test.py and webgpu_ship_pack_test.py
  (stubbed browser and translator)
- python3.12 -B tests/web/webgpu_pack_extend_test.py (5 cases)
- Feature manifest structure for both files and git diff --check.

CI 50615286311 was pending when checked. Next run the complete web and web-webgpu jobs
on the new revision. Actual Linux browser, Emscripten, release and Mac quick are pending.

## Linux WebGL confirmation

[Run 50617299653](https://github.com/chromealex/AIVERSE/actions/runs/50617299653/job/156186868786)
on 95a805799375beb5db9d16f6305947e60a71e412 passed the Emscripten GameClient.cpp
object build with AIVERSE_CLIENT_WITH_FX=OFF. Both Chromium smoke tests ran on
the standard build. No claim of running the no-FX configuration in Chromium.
The WebGPU job is tracked separately. The owner permits integration after
focused checks and full Mac quick. Earlier feature readiness stays open.
