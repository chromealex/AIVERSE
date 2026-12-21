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
