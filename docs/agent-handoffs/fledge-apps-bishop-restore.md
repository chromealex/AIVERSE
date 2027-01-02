# Resume Bishop without an unscheduled scan

Implementation 8494e1e37f.

In the compiled hard/bishop game, the first save at second 12 resumed
to a different result. BwAI.cpp archiveBwAI keeps bScan_ but omits
bScans_, bOutlook_, bClusters_ and bReserved_. BwAIBots.cpp runs look
when that first array is empty, even if the previous timer is positive.

The controller can now provide optional continuation bytes separately
from its C++ archive. The numeric .sav.ai keys are unchanged. Only a
populated Bishop scan adds continuation.<slot>, read with that seat
before installing its candidate. The original C++ reader looks up
numeric keys only. Old files still load but cannot recover information
that was never written. External Fledge Seat constructors must specify
continuation:none if no extra state is needed.

The controller tests passed 3/3 fixed and float, including a fresh
simulation, re-save, truncation, extra bytes and an invalid version.
In both modes the interpreter passed 6 registered bot, 5 project AI,
4 server parity, 2 sidecar and 1 focused restore checks. A compiled
deterministic hard/bishop match now reached bef721816859f942 at tick
1481 both continuously and after loading. The compiled check also
matched 240 per-tick checks in all three restore modes from tick 240.

No native binary comparison. The old controller depends on GameCore
methods that no longer exist. Next run the complete four-pair test
as part of the project build.
