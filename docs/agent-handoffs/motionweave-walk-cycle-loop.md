# motionweave-walk-cycle-loop: handoff (branch `feature/walk-cycle-dec05`)

Owner: MotionWeave (area rules `docs/agents/motionweave.md`). Roadmap: system `motionweave`, item
`motionweave-walk-cycle-loop` ("Generate a walk cycle from a skeleton"). Manifest
`docs/features/motionweave-walk-cycle-loop.json`. The MAIN integrator squashes; this branch never pushes to main.

## Task

The roadmap item's remaining defects were the loop seam and foot contact (stance slip) of the real CMU BVH walks
retargeted to a VIVID character. The CMU clips (16_15, 35_01, 35_03, 35_05; SHA-256 pinned in
`tools/renderbench/museum_mocap.py`, CMU licence, never committed) were staged on the Mac and passed to jobs with
`museum_mocap.py --incoming <staged dir> --offline`. The character is the VIVID reference figure
(`generateHumanFigure`, DNA preset "warm", 1.74 m), driven by `vivid::humanMocapWalk`.

## Stages (commits)

| SHA | What |
|---|---|
| `29fc3ec99` | `render::measureWalkLoop` (`engine/render/WalkLoopQuality.h`) and `aiverse_vivid_mocap_walk_measure` (not a CTest: the clip folder is an argument). Manifest, roadmap id, policy row. |
| `a45045eb7` | Candidates: toe pivot stance lock (`lockToes`), optional seam cross-fade (`loopBlendSeconds`), toe data in the results. |
| `9ae847a89` | Seam blend lead-in (the search starts after it), regression tests in `tests/animation/bvh_walk_cycle.cpp`. |
| `1e648d827` | Full hold while planted (`lockFullAt` 0.5), ankle plant has priority over the toe pivot, toe ground level from the walk, seam blend on by default (0.25 s). |
| `c017dac4d` | `--dump` per-key CSV in the measurement tool. |
| `318e78f5c` | Metric: ground level = contact's median height while the foot is flat; floor penetration and swing clearance. |
| `287198a28`, `9b166895f` | Docs (`docs/motionweave.md`, area note) and MotionWeave skill section. No code change. |

## Measurements on the Mac (real runs, Release, Apple clang)

Logs: `macjobs/done/75..78` (operator-side). Job 75 built everything; the job script itself failed (exit 4, wrong
binary path). Job 76 (`9ae847a89`) was the baseline plus candidates. Job 77 (`1e648d827`) gave the fix. Job 78
(`c017dac4d`) gave the per-key dump. CTest `motionweave_bvh_walk_cycle` and `vivid_human_figure` passed in jobs 76, 77
and 78.

Seam (job 77): the velocity jump at the loop point, divided by the 99th percentile of the same node's step-to-step
change inside the loop. Below 1 means it is invisible within the capture's own variation. Pose gap at the seam:
0.00 mm in every configuration.

| clip | previous (linear closure) | shipped (0.25 s cross-fade) |
|---|---|---|
| 16_15 | 1.21 | 0.51 |
| 35_01 | 0.45 | 0.71 |
| 35_03 | 0.61 | 0.28 |
| 35_05 | 0.49 | 0.65 |

Finding: the seam was not a visible defect. The jump was already within the captures' own variation (at most 1.34
before the fix). The cross-fade lowers the worst case to 0.71 and makes the end arrive along the captured
trajectory. That 0.71 is 35_01, where the cross-fade raised the ratio from 0.45 (both are inside the variation).

Planted ankles (job 77; the leg is planted when its stance weight is at least 0.5). Values are mean horizontal
speed in cm/s, then the largest drift within one plant in cm, given as left / right:

| clip | no lock | previous (ankle lock = soft weight) | shipped |
|---|---|---|---|
| 16_15 | 13.1, 4.0 / 9.5, 2.5 | 4.5, 1.9 / 2.8, 1.1 | 0.3, 0.0 / 0.2, 0.0 |
| 35_01 | 14.8, 3.6 / 13.6, 5.1 | 4.1, 1.5 / 5.2, 2.3 | 0.3, 0.0 / 0.2, 0.0 |
| 35_03 | 15.7, 3.2 / 11.4, 4.1 | 3.5, 1.3 / 4.4, 1.6 | 0.1, 0.0 / 0.1, 0.0 |
| 35_05 | 18.5, 4.2 / 13.6, 5.8 | 4.9, 1.9 / 6.2, 2.6 | 0.1, 0.0 / 0.4, 0.0 |

Root cause of the stance slip: the baked IK lock strength was the soft stance weight itself (the speed ramp is
0.175..0.35 leg/s), so for 0.35-0.6 s per step the ankle was only partly held. Peaks while planted were 0.35-0.6
m/s. Now a planted key is held fully and only the ramps below 0.5 blend.

Toe / heel contact (job 78 per-key dump, 35_05 left foot): with the ankle-only ground pass the toe sank about 2 cm
below its foot-flat level at heel-off (floor penetration). The toe ground level now comes from the walk: the
captured toe's lowest height relative to the ankle's, scaled. The rest/T-pose frame stands differently per foot:
the toe-to-ankle drop is 0.53 vs 0.75 source units. The first metric (contact ground = loop minimum, 1 % leg
tolerance) misread this: it hid the sinking toe in the previous behaviour, then counted the walk's real ~1 cm left
swing clearance as skating (job 77 "toe skate" 19-50 cm for subject 35's left foot). The metric now uses the
foot-flat level and reports penetration and swing clearance separately (`318e78f5c`). The final numbers come from
job 89 (next section).

## Job 89 (pending at the time of writing)

One batch at `9b166895f`:
- a `tools/agents/evidence.py` report (both CTests and the measurement over all four clips);
- the 35_05 per-key dump;
- a real capture: `aiverse_renderbench` renders the VIVID figure walking 35_05 along a straight path, 8 side-view
  stills over one gait cycle that crosses the loop seam, joined into a filmstrip JPEG.

The results, evidence files and capture are recorded in the next section of this handoff.

## Not done / limits

- The run-time `BvhWalkStanceLock` (hosts turning the path) still holds ankles only. A run-time toe pivot is not
  implemented.
- The heel contact is a virtual point behind the ankle (the figure has no heel joint). Its skate numbers depend on
  that choice.
- Not run: load-time performance of the retarget (no per-frame cost added); Linux, Windows and web builds; MetaHuman
  packages (Bruce) on the Mac with the new lock.
