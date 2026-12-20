# AIVERSE 5.2.0 · host integration

Base 5aa63c4ea151d1dcf14af63e6e1d81c7af050ac7. Q3 and Q4 share a replay scenario in tests/libraries/mechanics520_replay_tests.cpp. A4 and F3 join the host checks on the integration branch. Run both numeric modes. Keep the 11 mechanics in progress and isolate the new tests from projects that do not opt in.

Check the live player and double against the same authoritative event. Refuse unauthorized requests, persist HP, links, clips, queue and cursor, then compare an uninterrupted run, byte restore and rollback. Check that the next independent event still applies. Recheck all combined and per-owner consumers after integration.
