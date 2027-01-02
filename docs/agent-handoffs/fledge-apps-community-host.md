# Local Gather Lab authority in Fledge

Implementation 8f035cc183.

Base 70bc7780c3. The last tools/fledge/progress.py run measured 31.3%
switched and 55.6% written. Compared the live loop, request vocabulary,
command timing, argument handling and offline playback with
apps/headless/CommunityLlmHost.cpp. Both Fledge programs share their
build ID and CMake compilation recipe. The local program alone imports
the POSIX spool. A replay opens no job directory. Live operation paces
only pending requests and submits at the next tick.

The pinned compiler checked both entry points with a temporary build ID.
The fixed interpreter passed both focused vocabulary and tick limit tests.
The CMake default selection script passed. Both Python CLI help checks
and tests/fledge/source_lines.py passed. No provider, POSIX file tests,
native builds or cross-host replay runs during the machine hold.
The command collision at 0x7ffe still has the same priority in both
dispatchers. This stage does not claim delivery to the handler.

After the hold, build with NEMI_FLEDGE_HEADLESS and
NEMI_FLEDGE_COMMUNITY_HOST enabled on macOS arm64 or Linux x86_64/arm64.
Run tests/tools/fledge_community_host.py with both executables and
exercise a pending request, cancellation and timeout. The new option
defaults off until ABI and interoperability are verified. Preserve the
native host on unsupported targets. See fledge-sim-ai-llm-spool.md.
