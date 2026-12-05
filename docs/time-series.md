# Recording synchronized signals

A host owns a `series::Recording` from `engine/core/TimeSeries.h`. Use one recording per
session. Store its exported bytes with the owning project/session. External devices are
inputs only. During replay use the recorded samples and the same session timestamp for
all channels. No sampling thread, wall clock or implicit ECS state is installed.

```cpp
using namespace aiverse;
series::Recording capture;
if (!capture.add("height", "camera", units::Unit::Millimeter, 0, 500000) ||
    !capture.add("speed", "tracker", units::Unit::MillimetersPerSecond, -100000, 1000000))
    return false;
if (!capture.record(0, 0, 10_fx) || !capture.record(0, 500000, 12_fx) ||
    !capture.record(1, 100000, 3_fx) || !capture.record(1, 1100000, std::nullopt))
    return false;
auto readings = capture.replay(250000); // 11 mm interpolated, speed missing
auto text = capture.encode();
series::Recording restored;
return restored.restore(text);
```

Channels are indexed in insertion order. Session time is source microseconds plus
the signed offset. Calibrate offsets before ingestion. Supply per-sample timestamps
for irregular rates. Correct clock drift upstream. Append in increasing order within
each channel. A missing reading has no numeric meaning, even if its storage is zero.
Linear interpolation uses bounded Fixed arithmetic and only adjacent present samples
within maxGapUs. No extrapolation or smoothing. Readings retain recorded/interpolated
quality. Query a single channel with `channels()[i].at(timeUs)` to avoid allocating a
replay vector. Access channels through a const reference. Do not keep references
across append, restore or rollback.

## AITS1 exchange format

Plain ASCII. LF or CRLF. One space between fields. The first line is AITS1.
A channel header contains @, unique ID, source, physical unit symbol, signed offset
and maximum gap in microseconds. Subsequent lines are source time and signed
Q47.16 raw integer or ? for a missing sample. Use raw integers to avoid rounding.
Source and ID are 1–64 ASCII letters, digits, dots, underscores or hyphens.
No patient identifiers or other private data in shared examples or logs.

```text
AITS1
@ height camera mm 0 500000
0 655360
500000 786432
@ speed tracker mm/s -100000 1000000
100000 196608
1100000 ?
```

Maximum 32 channels, 65536 total samples, 4 MiB input, absolute raw values up to
2^60. Local and aligned times and offsets are bounded to ±2^44 µs, gap to 1…2^44 µs.
Invalid input leaves the previous recording intact. This text format has no checksum.
Use an enclosing integrity check when an incomplete but valid prefix must be detected.

## Simulation Profiler

Open a project in native Studio, open Simulation Profiler and choose Time series.
Load example exercises two synthetic sources. Alternatively paste AITS1 and click
Import text. Use Play, Pause, Rewind or the event slider to inspect synchronized
samples. Orange ticks mark missing readings. Each channel has its own vertical scale.
Export recording exposes the canonical source text for copying. Imports are local
previews and never overwrite project files. Switching projects clears the view.

The same read-only projection is available through MCP `time_series_preview`
with a single string argument `recording`. It accepts up to 64 KiB, 2048 unique
times and 8192 displayed cells. A gap beyond maxGapUs adds a missing marker one
microsecond after the previous sample. Returned timeUs are session microseconds.
Each channel has id, source, unit and readings. A reading is null or an object
containing the exact raw integer string and a recorded flag. Use recording for
lossless export. The chart converts raw values to approximate numbers for display only.
