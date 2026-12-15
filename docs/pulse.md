# PULSE · 5.0.0 delivery plan

Owner: agents. One active capability, branch feature/aiv20261215_pulse, base 6e554be049.
The first delivery is a local, opt-in game frame recorder and analysis of existing renderbench and client traces.
It observes the presentation host only. It must not change simulation, compute policy, input or save formats.

- Recorder: engine/pulse/Recorder.h, C++20 standalone, fixed memory after start. Test ring wrap, trigger and manual stop.
- Client: apps/client, typed camera context and event names, frame interval sampled at the next frame, no untagged GPU estimates.
- Offline analysis: tools/pulse/analyze.py, frame and GPU join by serial, spatial and event groups, baseline comparison.
- Integration: public target, CTest, workflow skill, compact results for agents and real trace checks. Reuse Compute Profiler for twin decisions.

Use JSONL compatible with FrameStalls: f, serial, t in seconds, ms, body, startup, s (named host durations in ms),
ctx (eye XYZ, yaw in radians, region, tick and events where known), trigger. GPU rows use gpu (serial), ms and optional p.
Keep unknown timing unknown. Acceptance requires a real native trace through the analyzer with the slow location
and situation identified, negative tests for missing data, client verification and measured overhead.

Future stages: linked Studio and MCP sessions, critical path and entity/asset provenance, controlled replay with
state and visual checks, interactive 3D coverage and traversal, memory and device support, CI regression bisection.
Only comparable repeated experiments can confirm a cause.
