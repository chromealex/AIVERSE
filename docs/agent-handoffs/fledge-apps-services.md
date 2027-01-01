# Fledge, apps: services of a game, telemetry and the bridge to an agent

- `engine/fledge/service_text.fdg` writes the texts for the plugins of the store, ads, analytics, achievements, notifications, links and
  consent and reads their answers; `service_mocks.fdg` is the eight plugins that play them on a computer. `engine/services/*.cpp` keep the
  state and call back. `MockClientPlugins.cpp` is gone, all eight are in `MockPlugins.cpp`.
- `engine/fledge/device_session.fdg` is the session of telemetry: intervals, heat, waiting for the server, the queue, consent, settings, the
  status. Its numbers are one row of `f64` that `Telemetry.cpp` keeps; it also reads and writes the files and sends.
  `telemetry::IntervalStats` is gone, `SessionStatus` has `frames` instead.
- `engine/fledge/agent_link.fdg` is what a device and the bridge say to each other, with the check of signatures; `DeviceClient.h` holds the
  state and sends. `engine/agent_bridge/fledge/AgentLink.h` is the way to it.
- `tools/fledge/generate.py` compiles the C for 64 and 32 bits at the same time and cuts the areas at the same time: the same files.

Compared outside of the tree with the C++ from before, the same random calls on both sides:

| Part | Runs | Result |
| --- | --- | --- |
| Services with five random plugins and with the mocks | 104 runs of 300 calls | the same but for negative zero in analytics |
| Telemetry | 640 sessions of 3,000 frames with a random server | the same reports, files, states |
| The bridge | 9,000 sessions of 60 steps, right, wrong and cut answers | the same requests and states |

Differences on purpose are in [the list of the area](../fledge/apps.md#differences-from-the-code-before).
