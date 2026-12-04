# Studio spawn review • 2026-12-04

Head e37405b51f22c7042d7636bcdb419c355f7c3513

Changed apps/studio-native/tests/StudioSessionTests.cpp. The first run stopped at Save changes before Play after undo. The fixture now saves the restored world before starting Play and obtains a fresh document scope. Rebuilt the native session suite with ASan and UBSan. The scene contacts run and the full studio_session CTest passed, including slot 2 preview, invalid slots and coordinates, mixed edits, repeat application, undo and save. No production code, persistence or protocol change. Next include in the combined Mac quick run.
