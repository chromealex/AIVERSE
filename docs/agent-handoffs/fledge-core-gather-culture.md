# Depot practices and individual slot preferences

Implementation 8bd494b56b.

Base 7874739ec8. Compared Community.h and BehaviorCultureEcs.h.
The shared culture.fdg routines apply a reward of 1000 or -500 with
confidence 1000, learning rate 250 and teaching rate 500. The first
successful delivery takes strength from 500 to 625 and teaches 562.
The first empty trip teaches 469. Only a verified outcome may call this
adapter. The caller must enforce worker membership and deposit ownership.

The first check rejected i16 on a local variable. After correcting that
type, fledge check passed. The focused interpreter test passed including
the v1 byte layout, duplicate receipt, unknown slot, utility weights,
truncation and registry restore. No native build or full gathering match
during the quiet window. Compare against both hosts before landing.
