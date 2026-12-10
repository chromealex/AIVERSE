# VIVID local portrait comparison

Run the native Studio Debug host from a disposable project named fixture/Fixture.aiverse with VividActors installed. Use a separate Studio profile. Keep all project .meta files. From a matching Studio web checkout with dependencies installed, run

```sh
node tests/vividReference.mjs "$STUDIO" "$FIXTURE" > "$LOG" 2>&1
```

Optionally pass a third argument naming a local look for a licensed MedicalAda/model.glb in that project. Keep the reference, frames and videos local. The Vite test host uses loopback port 4173. It opens only the named fixture, changes the preview and saves a run JSON and full native PNGs under .aiverse/agent-snapshots. Run one host at a time.

Pass `--hair` as the third argument for 15 stills of the five actor hairstyles at three angles. This run skips the licensed reference and timing windows. Inspect the temple, ear and nape in profile and the part and silhouette in front view.

Use the same window size and inspect front, 45° and 90° views. Neutral light, gain one, automatic LOD off, relaxed pose and a nominal camera distance of 0.58 in a normalized two-unit scene. Compare hairline, ear silhouette, eyelid contact, mouth corners and tooth exposure. The imported reference is rendered by Studio and is not evidence of parity with Unreal. For additional material context see [Epic's MetaHuman materials](https://dev.epicgames.com/documentation/metahuman/materials-and-textures).

Each character has a paused smile at 0° and 45°, 21 frames of smile onset and return at quarter speed, 18 speech samples and 24 idle samples. The transition starts from paused neutral, selects Smile for samples 1–10 and returns to Idle for 11–20. Native render time steps are clamped to 100 ms during slow readbacks. Capture completion times include readback and PNG encoding. Do not infer real-time frame rate from them. Read the separate timing-start and timing-end intervals in the combined log during live speech, with no PNG requests. interval_ms measures elapsed time between character frames, submit_ms includes CPU submission and waits and completed_gpu_ms is asynchronous. The JSON records observed load times in milliseconds and sampled peak resident memory of the Studio process in KiB, excluding WebKit helpers. Repeat under light system load before drawing performance conclusions.

From the repository root, summarize the log and optionally encode nine local VIVID clips (six on older runs) with ffmpeg. Supply the run JSON printed by the harness. Existing clips are preserved.

```sh
python3.12 -B tests/vivid/reference_report.py "$LOG" --encode "$RUN_JSON"
```

Compare two `--hair` runs from the same 678 × 576 viewport with `python3.12 -B tests/vivid/hair_samples.py BEFORE.json AFTER.json` in the generator environment. This reports isolated dark samples with at least seven neighbours brighter by more than 35 grayscale levels in fixed rectangles. Inspect framing, density and highlights separately. The first actor can shift slightly while loading. A lower count alone does not establish visual quality.

For 24 idle samples per actor use `python3.12 -B tests/vivid/hair_samples.py --idle BEFORE.json AFTER.json` with two full runs. This measures isolated dots across sampled poses. It does not measure frame-to-frame flicker at native playback speed.

## Consecutive Metal frames

Run the same harness with `--sequence` as the third argument from apps/studio-web.
The fixture must contain VividActors and the checkout must include tests/vivid/portrait_sequence.py.
Install ffmpeg and ffprobe with libx264 support. Use a stable viewport up to 524288 pixels,
for example 678 × 576. Keep at least 512 MiB free before each burst. Allow 240 MiB for the readback buffer and space for one RGBA
stream plus nine MP4 files. Each run writes unique filenames. The harness removes
its temporary RGBA stream only after checking every decoded presentation time.
The MP4 uses lossy H.264 4:4:4 with no retouching or interpolated frames. Use PNG
mode for pixel comparisons.

The host accepts a sequence request only for the fixture selected at launch by the
harness. It waits for Metal after each submitted frame, records the RHI serial
and CPU frame start in microseconds, and writes the burst after 120 frames.
The .frames table contains serial, timestamp, width and height. Recheck with
`python3.12 -B tests/vivid/portrait_sequence.py /path/to/RUN-*.frames`.
A continuous serial sequence proves that no submitted frames were skipped. It
does not prove stable pacing, unique poses or a blink in every short idle window.
Use the separate talk timing window for normal preview frame times. Peak RSS
includes capture buffers. The smile commands run on the web clock, so compare
their visible onset and return before comparing frame indices between runs.

Pass `--blink` instead of `--sequence` to record a single 120-frame idle burst per actor 200 ms after enabling idle following the paused portrait setup. This keeps the first blink near 1.7 seconds within the capture window at normal playback speed. Inspect both lids in the actual frames. The animation phase can advance during asset loading, so a successful capture alone does not guarantee closure.

## Eye reflections

Pass `--eyes` as the third argument for 18 unretouched native PNGs. The harness pauses the three actors in relaxed pose, scales the face preset distance by 0.32/0.58, then captures 0°, 45° and 90° under neutral and dramatic light. Compare the position and width of the highlights against the pupil, the sclera near each corner and the silhouette of the near lid. Use `--blink` separately at portrait distance to inspect temporal behaviour. Compare matching cameras and light settings. A still comparison cannot establish contact through an entire blink.

## Paired brow and eyelid closeups

Run `node tests/vividReference.mjs "$STUDIO" "$FIXTURE" --match "$LOCAL_LOOK"`
with the saved look name of the licensed MedicalAda import (letters, digits, underscores
and hyphens). This requests 24 native PNGs at 0.24/0.58 of the eye-framed distance. Ada and the three VIVID
actors use neutral and dramatic lighting at 0°, −16° and 30°. The negative angle
produces a double hyphen before 16 in filenames. Compare Luca at −16° to the
[MetaHuman closeup from Epic](https://www.metahuman.com/), matching pupil spacing
in the viewer. Check lower lash separation, brow direction and lid contact. Use
`--profiles "$LOCAL_LOOK"` for 24 frames at 0°, 45° and 90° with the wider
0.39/0.58 dolly ratio. Compare the nose, jaw, eye socket and hairline. Keep
reference files local. Lighting and gaze differ from Epic's published render.

Use `--blink-close` instead of `--blink` to inspect the lid margin at the same
0.24/0.58 dolly ratio as `--match`. The camera settles before enabling idle. Check the
first and last open poses, partial closure and the fully closed seam for both eyes.
Run `python3 tests/vivid/head_library.py PACK.zip --lids` on both new archives to
check the mesh loops and their attachment across all identity and expression targets.

## Full-frame comparison

With both runs from the same Studio build and fixture, run
`python3 -B tests/vivid/portrait_comparison.py "$FIXTURE_DIR/.aiverse/agent-snapshots" "$PROFILES_RUN" "$MATCH_RUN" "$PRIVATE_DIR/portraits.html"`.
The viewer embeds 48 original PNGs locally. It rejects duplicate poses, missing frames and inconsistent viewport sizes. Do not commit or distribute this file with the reference model. Inspect all three silhouettes and eye alignment visually.
