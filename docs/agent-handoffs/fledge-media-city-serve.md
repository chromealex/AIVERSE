# CityNet authority and restart

Base 38a59ed0ec. The merge b82bad4c5d matched that tree exactly, including
the integrated mirror probes. Implementation 586d207ddf, tests cb10d64876.
Latest integrated progress.py reading was 31.4% switched and 58.9% written.

## What moved

`engine/fledge/game/city_serve.fdg` follows runServe in `apps/city/main.cpp`.
Project preparation and script binding stay in city_load_run. The city_server
authority owns tickets, seats, queues, saves and statistics. The serve loop
calls city_broadcast.step at most once per poll. It samples peak connections
before processing the hello, performs initial and periodic sweeps, measures
late ticks, emits five-second deltas through city_load.state and saves all
clients before closing. A nonpositive duration keeps the loop running.
A host supplies the UDP listener, monotonic milliseconds, sleep, output
and memory sample. The port diagnostic keeps the original untruncated value.

File accounts and the embedded meta service use the same Unix clock as
ticket admission. Meta configuration takes precedence over file accounts.
For a persisted meta state, `engine/fledge/meta_service.fdg` now exposes
apply_rows, the existing service update applied to a prospective snapshot
before writing a sibling temporary file and renaming it. The live state only
advances after a successful commit. Its revision and timestamp match the
candidate. Temporary symlinks are refused. The local service only calls
profile and world operations, which require no reward draws.

## Verification

* Fledge 7e23e18aa9 check passed. The staged city_serve, city_meta and
  city_accounts tests passed 6/6 in fixed and 6/6 in float. They check
  admission errors, a 151 ms stall and recovery, interval rollover, final
  snapshots, offline sale, operation identity and commit rejection.
* `python3 -B tests/tools/fledge_city_serve.py <reference-build> --release`
  compiles the original runServe and real CityNet, CityMeta and Service
  with a loopback listener, fixed clocks and virtual sleep. The same
  streams exercise real Fledge clients. Checks cover content id, client
  status, byte and entity rates, late counts and reports, ignoring only
  the two measured step timings. Both backends restart from each other's
  account and service files. The check compares complete decoded JSON
  after each initial run and each cross-language restart.
* On Darwin arm64, fixed matched all 40 rows and 4 snapshots. Float matched
  the same 40 rows and 4 snapshots.
  Medians below include project loading and 10 virtual seconds with one
  client and no store. Five repeats after warmup, in milliseconds.

| Mode | Native | Fledge |
| --- | ---: | ---: |
| Fixed | 1.338 | 0.730 |
| Float | 2.172 | 0.668 |

These timings exclude real UDP latency. No entry point, generated code
or build selection changed here. Next, connect the city CLI and its actual
UDP host and check an external bot against a running server.
