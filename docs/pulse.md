# PULSE · frame investigations for 5.0.0

PULSE records a local window of game frames and ranks observed camera positions, viewing directions and events by
the time spent over budget. Start with the worst frame, inspect its scopes, and test a hypothesis by repeating the
same route. The recorder observes the presentation host. It does not choose simulation work, change the compute
policy or write game state.

## Capture and inspect

Use a standalone GameClient build with its normal game content. Set a new file under an existing writable directory.
The recorder is off unless a destination is specified. The client refuses to overwrite an existing capture.

```sh
export AIVERSE_PULSE_CAPTURE="$BUILD_ROOT/walk-1.jsonl"
AIVERSE_PULSE_THRESHOLD_MS=33.33 AIVERSE_PULSE_GPU=1 "$CLIENT" --map 0 --spectate
python3 tools/pulse/analyze.py "$AIVERSE_PULSE_CAPTURE" --limit 5
python3 tools/pulse/analyze.py "$AIVERSE_PULSE_CAPTURE" --view hotspots --cell-size 8
python3 tools/pulse/analyze.py "$AIVERSE_PULSE_CAPTURE" --view situations
python3 tools/pulse/analyze.py "$AIVERSE_PULSE_CAPTURE" --frame "$FRAME_ID"
```

Set FRAME_ID from a group's worstFrame. Repeat the route on the same hardware, with the same configuration, camera,
cache state and gameplay workload, changing only one variable. Save these settings alongside each trace.

```sh
export AIVERSE_PULSE_BASELINE="$AIVERSE_PULSE_CAPTURE"
export AIVERSE_PULSE_CAPTURE="$BUILD_ROOT/walk-2.jsonl"
AIVERSE_PULSE_THRESHOLD_MS=33.33 AIVERSE_PULSE_GPU=1 "$CLIENT" --map 0 --spectate
python3 tools/pulse/analyze.py "$AIVERSE_PULSE_CAPTURE" --baseline "$AIVERSE_PULSE_BASELINE"
```

The optional trigger uses a strict threshold on the completed frame interval. It skips startup and freezes up to
1,800 earlier intervals, the triggering frame and 300 subsequent intervals. With the default threshold of zero
the client keeps a rolling window of up to 1,801 intervals. Both modes write once on normal shutdown.
A crash before shutdown loses the capture. The last callback has no next start and is omitted. Startup and menu
frames are excluded from analysis. Hosted previews do not enable this capture.

The camera is the main shaken pose before projection jitter. The region is a map slot, e.g. map.0.
The first observed gameplay view after startup is tagged first_view and stays measurable.
The client can tag playback, pause, pending background loads and multi-tick frames. Local event names come from
the final advanced tick, scanning at most 64 events, with up to eight distinct tags total. Earlier ticks during
catch-up and network event payloads are not sampled. Empty event lists do not prove that no activity occurred.
Recordings can reveal scene layout and activity. Keep them local unless reviewed.

## How to read the report

- Intervals run from one host callback start to the next and can include display waits. Body time includes waits
  inside the callback. Stages are wall times, not worker CPU utilization. The sim stage includes setup and input.
  The render.scene, render.fx and render.post scopes time main renderer submission, effect rendering and post
  resolve calls inside render. They can include host waits and initialization. Never add them to render.
- GPU capture in GameClient requires AIVERSE_PULSE_GPU=1 on Metal. It subscribes to GpuTimingRouter without a
  forced wait, with eight outstanding requests at most. Command-buffer duration cannot identify a specific pass.
  Renderbench captures with pass labels contribute those details. Only a unique nonzero serial on each side joins.
  Missing or ambiguous results stay unknown. Check coverage before interpreting p95.
- The default budget is 1000/60 ms. Percentiles use nearest rank. lostMs sums positive interval excess over budget.
  Cells use floor(position / cellSize) on all three axes and the starting angle of a 45-degree yaw sector.
  Coverage counts observed groups only. A hotspot locates the camera, which can be far from the expensive asset.
- Situations include individual events and exact combinations. Groups can overlap. Do not sum their losses.
  For an over-budget frame, contrast ranks host scopes and GPU passes by increase over their in-budget median
  in the same observed region, cell and direction. Missing labels never become zero. Check sample counts and
  avoid adding overlapping CPU, GPU or nested scopes. Empty contrast can mean no suitable reference.
- Compare reports candidate minus baseline. GPU delta requires complete coverage. sameObservedMix compares counts
  of observed location/event buckets, with no check of device, build, sequence or hidden state. An association
  is a hypothesis. Confirm with controlled repeated runs and visual or simulation equivalence checks.

## MCP

Launch aiversemcp with the absolute capture path in AIVERSE_PULSE_CAPTURE and, for comparison, the original
in AIVERSE_PULSE_BASELINE. Use a standalone server with --no-editor for offline work. A linked host needs the same
environment. The server requires Python 3 and the matching engine tools. AIVERSE_PYTHON can select an interpreter.
Only the operator selects files. No tool accepts a path or modifies the project.

| Operation | Result |
| --- | --- |
| pulse_summary | Coverage, percentiles, worst frame, contrast, top locations and situations |
| pulse_hotspots | Ranked spatial groups |
| pulse_situations | Ranked events and combinations |
| pulse_frame | Frame detail and contrast for the required integer frame id |
| pulse_compare | Baseline, candidate, deltas and observed mix check |

Optional integers are fps (1–1000, default 60), cellSize (1–100000, default 16) and limit (1–20, default 5).
The read-only query runs the shared analyzer over local snapshots, up to 16 MiB and 32,768 lines per file.
Verify captureSha256 on subsequent calls. Use the CLI for larger captures. No live control or remote upload.

## C++20

Link the header-only AIVERSE::Pulse target. Record on a single host thread. After start the storage is fixed,
with a hard maximum of 8,192 slots. Startup, manual stop and rearming are covered by tests/pulse/recorder.cpp.

```cpp
#include "engine/pulse/Recorder.h"

bool recordExample(std::ostream& out) {
    aiverse::pulse::Recorder recorder;
    if (!recorder.start({.preFrames=30, .postFrames=0, .thresholdMs=25})) return false;
    aiverse::pulse::Frame f;
    f.frame=1; f.ms=36; f.hasCamera=true; f.eye={10,2,6}; f.yaw=0;
    f.region="river";
    if (!f.addEvent("rain") || !f.addScope("sim", 28)) return false;
    return recorder.record(f) && recorder.ready() && recorder.writeJsonl(out);
}
```

Supply increasing frame numbers and monotonic start seconds. Supply serial only when known and increasing.
mark() triggers the next accepted frame. stop() freezes a partial capture. Deliver only valid completed GPU
durations to recordGpu(serial, ms). Detach the prior session's subscriber before rearming. Each frame accepts
16 distinct scope labels and 8 event IDs with 1–63 ASCII letters, digits, dots, underscores or hyphens.
Repeated scope IDs accumulate. Check insertion return values. Export on a cold path.

The JSONL vocabulary extends renderbench FrameStalls. Each frame has f and ms, optional serial, t in seconds,
body, startup, s (named host durations in ms), ctx (eye XYZ, yaw in radians, region, tick and events), trigger.
GPU rows use gpu (serial), ms and optional p (pass durations). Use one capture per file.
GPU-TWIN: exempt — bounded owner-thread diagnostic control, clock sampling, trace I/O and offline analysis.

## Delivery

The first stage covers local frame capture and offline investigation. For per-system tick profiling and compute
twin selection use the existing Studio profilers. Planned stages include linked live control, dependency and
asset attribution, controlled replay with quality checks, Studio coverage and traversal, memory and device
support, and CI regression isolation. The roadmap is tracked under agents in docs/devlog/systems.json.
