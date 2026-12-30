# Play the ported template rules alongside a native Lua client
Apps, claude/project-thread-85kgdi.
Implementation 0836be2194.


Compared the installed scripted template entries, view source and
scripts/lib/util.lua with the Fledge registration in template_rules.fdg.
Loaded those sources on the tiled survival fixture. Native C++ and Fledge
clients played together with each side creating the UDP room in turn.
Repeated both directions with the two server implementations.

All four games reported team 1 without desync. Native and standalone
headless each accepted all four recordings with 21 ticks, two commands
and one checkpoint. A separate root CTest run passed fledge_server_netbot,
fledge_server_replay and fledge_server_scripted 3/3 in 7.17 seconds.
The additional CTest runs only with the standard bindings and the
installed template. No custom credentials or public hosting.

The one-second fixture exercises startup and replay, not the later
five- and thirty-second callbacks. Keep longer scripted comparisons
in the catalog suite. Next test a custom compiled script registry.
