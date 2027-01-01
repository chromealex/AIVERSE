# Waypoint training records across headless programs

Implementation 05e247dab5.

Based on 11b0cb001a. Before listing the verified waypoint modules,
progress was 31.3% switched and 55.5% written. The WaypointModule.cpp,
WaypointPolicy.h, WaypointModule.h, CollectiveRoute.h and RouteAnalysis.h
implementations are now present, including authorized capture. See
fledge-world-waypoint-capture.md for the two C++ reference runs and
226 checks per number format. Native callers still require the factory.
DirectorDelivery.h is a separate API and stays out of this list.

tests/tools/fledge_headless_director.py --waypoints capture now compares
the entire log with the native runner and inspects the archive for the
five original receipts at ticks 0, 86 and 88. The Python check accepted
the expected binary layout and rejected truncation and duplicate records.
The executable comparison, save exchange and replay are still pending
the build window. Run these before landing.
