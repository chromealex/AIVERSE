# Gameplay roadmap · 2026-12-20

Branch `feature/aiv520_mechanics` from `origin/5.2.0` at `cee45320b515dd0de3ffa27cdb9a57053e67d2a3` (same as origin/main). Stage `d8c52ea079d58a0fde515a780e196b6fa2fa48a9`. The [implementation plan](../gameplay/mechanics-5.2.md) assigns three queues. Active work is TRANSMUTE on 5.1.0, CHRONOS (Q4) and NEXUS (Q3) on 5.2.0. Nine items are planned. The [TRANSMUTE plan](../gameplay/transmute.md) and its gameplay item match the 5.1.0 documentation stage `f5ab2b213bdce2c85b497ba56715cd903cd8744f`. No runtime, save, API, tag or release change.

- Updated docs/devlog/systems.json, docs/devlog/releases.json and docs/devlog/live/site.json. Ran `python3 -B tools/site/build.py feed` (24 files) and `python3 -B tools/site/build.py check` (320 entries, zero errors). Python assertions compared all twelve localized records with the live feed, verified targets 1 + 11, unique IDs, links and unchanged earlier gameplay records.
- `python3 -B tests/site_web_demos.py` passed 11, skipped one. Built with `python3 -B tools/site/build.py build --out "$OUT"` on the build volume. Verified all twelve names and both versions on the English and Russian roadmap and releases pages. Initial brand check lacked the output argument, then lacked fontTools. With isolated fonttools, brotli and skia-pathops, `python3.12 -B tests/site_brandbook.py "$OUT"` passed for nine locales and 120 font files.
- Reviewed the patch including generated records and checked local path privacy. `git diff --name-status --no-renames origin/main HEAD` listed five documentation and editorial files. `git diff --check origin/main HEAD` and `python3.12 -B tools/agents/audit_compliance.py --base origin/main` passed (zero errors).
- Mac quick NOT RUN under the documentation and site metadata exception. Runtime and platform checks NOT RUN. No public site publication or main integration. CI not verified.

Next start the two 5.2.0 branches from the integrated plan. Record delivery and manifests before runtime work. Keep gameplay/chronos-doubles distinct from the existing medical chronos entry. Regenerate the feed after reconciling later version updates.

## 2026-12-20 · Local integration and first joint probe

Local 5.2.0 roadmap squash `eef0da6d26a079655aa55a40acb3ca79723c0ee7` matched the documentation tree. The 5.1.0 documentation candidate `134427c88e828dda024fae7a4b4c2d47e3c38a28` on `feature/aiv510_transmute_roadmap` matched `5755f7a59dcf8781b426bf87264647b64a19fd99` and passed the site check and compliance audit against origin/5.1.0. The release page in each of nine locales placed one item in 5.1.0 and eleven in 5.2.0, with correct statuses and links to gameplay. The remote version ref 5.2.0 was created from main. Automatic approval review rejected the subsequent documentation push. At this checkpoint all new plan and implementation commits are local. No changes to main, release tags or public site.

First native integration probe, separate feature branches, matching header revisions:

| Branch | Code commit | Header |
|---|---|---|
| feature/aiv510_transmute | `fa8c1089a7a5efa7428cffb9839696808cf02555` | engine/mechanics/EcsTransmute.h |
| feature/aiv520_nexus | `0d1d88c7a25bef96b21a776249cd5802b02819cf` | engine/mechanics/EcsDamageSystems.h |
| feature/aiv520_chronos | `75fa16c1b971f3f6e5931820dbfb6292bd6a13db` | libraries/include/aiverselib/mechanics/portals-rewind/Chronos.h |

Compiled a temporary C++ consumer against the three working headers and shared 5.2.0 includes. Verified the header Git blob IDs against these commits. Command for each mode 0 and 1 was `clang++ -std=c++20 -Wall -Wextra -Werror -O2 -DNDEBUG -DAIVERSE_NUMERIC_FLOAT=$mode -I"$FEATURE_TREES" -I"$PLAN" -I"$PLAN/libraries/include" "$D/scenario.cpp" -o "$D/scenario-$mode"`, followed by `"$D/scenario-$mode"`. Both runs passed. Source blob ID for the temporary probe was `e135f3401793e87a7ce1ff88820fc2e0b970cf3e`. This is exploratory evidence, outside the per-feature readiness reports.

Reproduction steps for the future permanent test:

1. Create a player, double and two targets with HitPointsComponent. Give each target one Real mass field with an enabled range from 1 through 10 kg and initial values 1 and 9. Install DamageQueue.
2. Record single-actor command 40000 at tick 10 targeting the first object, with a 30 Hz clip and player 1. Start playback at tick 11. Add a 5000 basis point link from the target to the second object.
3. Exchange mass, then transfer 2 kg from the first to the second with sequence 1. Reject the same transfer as StaleSequence. Assert 7 and 3 kg.
4. Check the proposal still targets the first object with the double as issuer. Dispatch one 35-point hit, shot 42, from that issuer. Check ordered requests 18 and 17 with the same credit. A second playback step at tick 11 must issue no command.

A three-way `git merge-tree` check between the 5.2.0 gameplay branches found an overlapping policy insertion at first. The CHRONOS registration moved and the repeat showed no conflict markers. Recheck after further work. When bringing forward 5.1 changes preserve both entries in feature-policy and both sections in the ECS composition guide. Regenerate the feed and catalogs. No full combined build, scheduled game, physics, network or Studio test was performed. Next complete host integration and promote the probe to a permanent test when the three APIs share the same target branch.
