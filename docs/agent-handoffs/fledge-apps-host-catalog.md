# Script catalog for actor and voxel manifests

Plan f2e7d379bf, changes b711f88b68 and 80e67eef86 on e22fdd0e63.
The original apps/headless/main.cpp chooses ActorRunner when launching
an actor project. It reads composed rules without embedding loose
scripts. A voxel project uses GameCore. It embeds sources but returns
from setup before installing scripts when host systems own all content.
The previous actor view stage preserved the first distinction at runtime.
Keep using the existing project catalog for every declared script and
map. Reject unexpected native owners, unsupported registrations and
changed cached inputs. No extension of explicit rule or lab bindings.

tests/tools/fledge_headless_catalog_auto.py tested both modes and a
same-timestamp change between configure and build. The actor_content
comparison swaps saves after a loose script change and now checks a fresh
start too. Shared actor with a tick script, 2400 ticks, seed 7, eight
alternating pairs after warmup, Mac arm64 Release, C++ from 257968fad3
against standalone. Simulation 11 to 7 ms in both modes. Total process
time 27.55 to 12.90 ms fixed, 28.16 to 13.10 ms float.

Before optimization the scripted voxel_sandbox fixture matched the native
save and replay checks but missed the timing target. At 600 ticks the
fixed step was 145.32 us vs 130.01 native. Float 140.21 vs 138.70 us.
After de819f798d the short and sustained comparisons passed. Use
tests/tools/fledge_headless_voxel.py with native, standalone, voxel_sandbox,
--scripted --benchmark and additionally --float for the float binaries.
Check the first 60 and 600 ticks separately. The gridless host must not
execute a loose start handler. The comparison covers restore, playback,
cross-build float rejection, saves, AI sidecars, checksums and dump.

Eight alternating pairs on the second Release build, C++ to Fledge.
Fixed mean tick median 116.8 to 54.2 us for 60 ticks, 123.1 to 55.4 us
for 600. Float 142.2 to 58.5 us and 119.0 to 45.6 us. Total loop for 600
ticks 500 to 461.5 ms fixed and 483.5 to 455.5 ms float. All checkpoints
and save comparisons passed. Next cover custom native host installers
separately before admitting them with an actor or voxel script catalog.
