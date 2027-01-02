# Community live loop and replay boundaries

Implementation 36e22084ed.

Compared apps/headless/CommunityLlmHost.cpp with the local session, replay,
transport and entry point. The authority initializes seed 29, rate 20 and
delay 2. A completed step records its checkpoint before polling. The host
can submit only the authorized speaker command for the next tick. The
replay checks module, data, command owner, sequence, bounds, every available
checkpoint and final sum without touching a provider.

Factored the live loop out of file handling. On the authored Gather Lab
map, dialogue, strategy and combined modes passed 3/3 in fixed and 3/3
in float. Each ran 21 ticks, shut down the pump once and compared tick 20
and final state to a fresh independent match. No inference was requested
during those initial ticks. The spool and actual provider were not used.
Run tests/tools/fledge_community_host.py against both compiled executables
before changing the default or removing the C++ host.
