# City traffic and packet scratch storage

Implementation 80293396c4.

Base 457746a3cc. Integration progress 31.4% switched and 58.8% written.

game/city_server.fdg now accepts a rule binding through start_bound. The
existing start_with passes none. Each server owns transient scratch for
game/city_broadcast.fdg. Capacity for work, sizes and encoded bytes grows
independently. The unit table follows the live count. No scratch is saved.

## Checks

Run tests/tools/fledge_city_traffic.py with the arm64 reference build from
257968fad3 in each numeric mode. The driver checks the original CityNet
sources and exercises All and Involved. It compares reliable and unreliable
payloads in hex and the resulting client view. Three cars cover real driver
entry and exit. Incident cases include a missing subject, radius four,
distance five and a stale event ID. The shots include a shooter, an unowned
projectile and an out-of-range one. The first fixture used an immutable
transform and failed compilation. With the mutable fixture 37/37 rows
matched in each mode. The existing city server comparison passed 445/445
rows per mode in JIT, including both seat policies over 80 ticks. The
broadcast module passed 3/3 tests in each mode. In the 12-player Release
load test the median broadcast cost was 3 microseconds in each mode vs
4 fixed and 5 float in C++.

The new --release flag of tests/tools/fledge_city_server.py compiles the
whole probe. With --continuous --release the float run matched 441/443.
Both mismatches are at tick 43. Packets and counters match. See the prior
city broadcast note about fused native sin/cos. Keep exact comparisons
and the native application until this trajectory agrees. The Release
receive benchmark in that run measured 1.44 microseconds vs 1.57 native
per 250-unit snapshot (median of seven batches of 2048, before scratch
reuse). The JIT receive path remains slower at 2.26/2.31 vs 1.50/1.49.
