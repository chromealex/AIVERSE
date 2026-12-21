# Network platform coverage on 773b14710f9c5ed8d7ec6a7343a35e13c756c2af

[Run 50811636520](https://github.com/chromealex/AIVERSE/actions/runs/50811636520).
Compared exact CTest result rows in each completed Linux job with the
test_reports commands in the four manifests. Each log records this commit
and 1081 CTest entries with zero failures. The final skipped lists contain
13 entries on arm64 and three on each x64 job, none in this matrix.

| CTest | [arm64 GCC](https://github.com/chromealex/AIVERSE/actions/runs/50811636520/job/156810999682) | [x64 GCC](https://github.com/chromealex/AIVERSE/actions/runs/50811636520/job/156810999738) | [x64 Clang](https://github.com/chromealex/AIVERSE/actions/runs/50811636520/job/156811000021) |
|---|---|---|---|
| #58 mp_execution | pass 0.00 s | pass 0.00 s | pass 0.00 s |
| #59 ecs_cow_rollback_session_test | pass 0.00 s | pass 0.01 s | pass 0.01 s |
| #60 aiverse_replica_tests | pass 0.65 s | pass 0.82 s | pass 0.92 s |
| #267 aiverse_net_tests | pass 18.58 s | pass 29.16 s | pass 27.24 s |
| #729 physis_remote_edit | pass 0.01 s | pass 0.00 s | pass 0.01 s |
| place, place_input, place_secure, place_studio_group, studio_session | absent | absent | absent |

- typed-ecs-replication and replica-fields each cover 1 of 5 requested CTests
  (#60). Both typed_entity_replication_tracks_native_components and
  ecs_field_policy_validates_and_filters_player_data belong to place
  (tests/place/place_tests.cpp), so neither has a result here. No
  tests/editor/replica_fields_mcp.py evidence.
- project-place covers 0 of 1 requested CTests (studio_session missing).
  The packaged arena runs with and without --windows remain unverified.
- multiplayer-wave-one covers 4 of 7 desktop entries (#58, #59, #267, #729)
  and 3 of 7 headless entries (#58, #59, #60). The union covers 5 of 10.
  Neither packaged Studio assets nor the scene launch checks are established.

The Place targets require AIVERSE_ENABLE_PHYSICS=ON (default OFF in
CMakeLists.txt), tests enabled and a non-Emscripten build. The Studio group
also needs desktop and Python. Enable the Studio target with its prebuilt
frontend and platform dependencies for studio_session. Run the five missing
CTest entries and the packaged, MCP and graphical scenarios explicitly.

## Windows follow-up

[MSVC](https://github.com/chromealex/AIVERSE/actions/runs/50811636520/job/156811000119)
finished with zero failures across 1084 CTest entries. Exact result rows
confirmed mp_execution (0.01 s), ecs_cow_rollback_session_test (0.02 s),
aiverse_replica_tests (1.76 s), aiverse_net_tests (44.26 s),
physis_remote_edit (0.02 s) and studio_session (27.51 s). Also passed
authority_server_handoff (9.08 s for the suite) and library_glyph (0.01 s).
No CTest rows for place, place_input, place_secure or place_studio_group.
Keep all four network platform checks open until the missing test and
packaged scenario coverage is established.
