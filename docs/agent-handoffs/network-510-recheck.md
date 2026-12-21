# Network verification on 5.1.0

Base 773b14710f9c5ed8d7ec6a7343a35e13c756c2af, macOS Debug.
Stage 2a54613aa5325ca4128580dde0d62e3f20eb808d updated
docs/features/multiplayer-wave-eleven.json with the clean checkout
[online_backend run](../evidence/network-wave-eleven-773b14710f.json).
Reused quick binaries with isolated CTest metadata. The two-peer ECS
snapshot matched replay, lost replies reconciled, invalid history was
rejected and idle shutdown passed. check_feature.py --ready passed.
No fresh packaged Studio or cross-platform claim.

Two exploratory network runs passed 9/9 then 8/9 CTest suites.
The first wrapper also expected a Place-only marker in Replica, so its
overall result was discarded. The second failed tests/actor/authority_handoff.py
line 114 during a concurrent build (13.28 s total with 10 s standby).
Three consecutive isolated retries passed. The assertion combined exit
status and recovery text, and temporary worker logs did not survive.
Do not infer a timeout from total elapsed time. Capture the standby exit
code and sanitized output on recurrence before closing waves 12 and 13.
Next verify the four Place and Replica suites in fast Debug.

Stage af691f4926f55abb908eee39683113fd48f3eafd updated
docs/features/replica-mirrors.json with the [Place run](../evidence/network-replica-mirrors-773b14710f.json)
on 5619950b7d001a6b958e5cbb2e49a496231a20bb (records only since base).
Mac Debug with AIVERSE_PLACE_FAST_DEBUG enabled, headless Place,
four CTest suites passed. Replica reported 65979 checks, Place 1502,
secure 1260. With 523 bodies the average tick was 1.258 ms, worst
9.588 ms. The explicit ECS privacy revocation case passed. Both
manifests passed check_feature.py --ready separately.

Five more direct Python runs of tests/actor/authority_handoff.py used
the quick actor binaries and a line observer at standby launch and
immediately after the recovery assertion. All five exited successfully.
Standby exited 0 with recovery at 96, byte-identical state at 150.
Measured launch to assertion took 3.85, 7.31, 8.51, 5.98 and 4.55 s.
This interval includes resumed simulation. None reached 10 s.
No claim of a cause for the original failure. Repeat packaged
Studio, web policy and per-wave checks before refreshing other reports.

Additional evidence 355ed99a1395249f7d34e6d3093a8a4ab1feec8c
on records-only revision 1cc4f362b63c6251fe8e020e02d997f66f03b395.
The [Studio Session test](../evidence/network-session-773b14710f.json)
passed in 105.59 s. [Node 22.23.5](../evidence/network-studio-web-773b14710f.json)
passed all 29 lobbyPolicy and replicaFields tests without skips.
These cover session and web policy, not packaged application resources,
graphical Place, other operating systems or site publication.
No additional readiness claims. No engine or test edits.
