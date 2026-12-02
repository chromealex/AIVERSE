# Check Linux templates against the installed catalog

Issue 262. Packaged MCP resolves its resources and uses the configured external templates. ARM64 CI records a backtrace if the ray-query regression fails.

Implementation paths: tools/release/test_release.py, CMakeLists.txt, .github/workflows/ci.yml.

Combined native and platform verification is pending.

Local macOS acceptance with the just-built aiversemcp and the external catalog passed index.json and the complete relocated package fixture. The unpacked MCP listed 495 tools, created a skirmish project, generated and validated a map, returned ASCII map output and loaded the rules schema. This used a macOS executable and does not establish Linux binary or lavapipe acceptance.

Linux CI run 46936304354 passed all 30 standalone CTests and the external native strategy module. Its separate session probe failed with "rules.actor: expected object". Update its synthetic session rules to the current actor schema and exercise loopback and UDP.

Commit 3b7984a663d6c589f3671d9b59dc7decbe81f5c3 changes examples/native/strategy/SessionProbe.cpp. On macOS, the rebuilt probe linked to the combined-tree authority libraries and completed both loopback with jitter and UDP with 10% outgoing test loss. Both exercised admission, ownership, reconnect, restore, privacy and revocation.
