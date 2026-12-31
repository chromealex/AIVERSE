# Library demo bot startup and waypoints

Implementation 1daa11c7f0.

Compared examples/native/libraries/BotConsumer.cpp and the Commander and
Waypoints headers with game/library_bots.fdg and game/bot_waypoints.fdg.
The original C++ example produced 65 entries (two ones and 63 zeroes)
in bots.fps in both numeric modes. A two-node fixture with repeated links
returned cover and sorted links 0,1. The initial float probe linked the
fixed library by mistake and failed to resolve soundBotPoints. Linking
the matching float library passed. The first Fledge test used the wrong
archive module and optional map lookup. After correction the module ran
186/186 checks per mode including both fixtures and malformed input.

The example uses the existing combatant memory codec, AI presets and
navigation validator. No new per-tick work. Wire initialize into the
library startup alongside action bots and encounter data before AUTO.
Commander persistence and update are outside this helper. No switch claimed.
Progress before integration 31.4% switched, 58.6% written.
