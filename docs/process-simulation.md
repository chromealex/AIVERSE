# Process simulation · H10

Header-only analytical computation in `aiverse::lib::process`. No dependency on a genre or application. Host projects supply immutable snapshots; this is not a second authoritative ECS world.

- `Scenario{horizon, pools, jobs}`: each pool has a unique positive ID and capacity. Each job has a unique positive ID, arrival in [0,horizon), and ordered positive-duration steps referencing a pool. Durations use one caller-selected integer unit; jitter is optional, symmetric, discrete uniform and smaller than duration.
- `run(scenario, seed)`: event time jumps, release and collect all events at a timestamp, FIFO with job-ID tie break, then dispatch. Completion at the horizon counts; no new work starts there. Unfinished jobs are explicitly queued or in service. Observed wait includes time already spent waiting, even for censored jobs; it is not eventual wait. Pool busy time is clipped to the horizon; divide by horizon times capacity for utilization.
- `compare(baseline, variant, repeats, seed)`: same job IDs, arrivals and horizon; matched random streams keyed by seed/job/step index; returns paired raw means/completion counts and nearest-rank p05/p95 of wait deltas. Comparable stochastic steps must preserve step identity/order. Mean deltas use integer truncation. These are empirical scenario statistics, not calibrated clinical forecasts.
- Limits: 366 days in milliseconds (or same numeric bound in caller unit), 4096 pools, 100000 jobs, 1024 steps/job and 1000000 total steps, <=1000 repeats and <=2000000 combined steps across repeats. Invalid inputs throw invalid_argument.

Example: one pool of capacity 1, two simultaneous 5-unit jobs; with horizon 20, observed waits are 0 and 5. Increasing capacity to 2 yields both waits 0. No writes occur.

Remaining: SDK adapter, ECS snapshot extraction, graph authoring, time-varying schedules, multi-resource atomic acquisition, priority/preemption, travel, calibration and validation. This core is not a hospital simulator by itself.

Verification: standalone CTest `library_process_simulation`; native consumer, Mac quick gate and SDK tests pending.
