# Snapshot delta standalone consumer

CI job 143651841838 on 44db10b15 reached the standalone public library project and failed to find engine/net/SnapshotDelta.h. The delta test specified only the old libraries/include directory. Commit 4261564df links the registered AIVERSE::lib_snapshot_delta interface target, which supplies the engine include root.

On macOS, configuring tests/libraries as a standalone Release project, building its default target and running ctest --output-on-failure --no-tests=error -j2 passed all 30 cases. The library_snapshot_delta case also passed in isolation. The external native module and relocated source export compiled with tests/libraries/native_consumer.py.
