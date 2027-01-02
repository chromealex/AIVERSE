# Check all Director and Waypoint restores

Implementation b1a37be27d.

Reviewed examples/native/universal_ai/native/WaypointModule.cpp,
examples/native/universal_ai_director/native/DirectorModule.cpp and
their project_modules.fdg dispatch. The existing deterministic check
only required one success message. Require exactly three messages for
both ordinary and copy-on-write snapshots. Each verifies forty ticks
from tick 80. The bound host uses the original roster and seed.

Reran tests/tools/fledge_headless_director.py against separate native
references and the standalone macOS arm64 host. Both sides matched
through 600 ticks including byte-for-byte save and AI files, reciprocal
playback and continuation. The Director checksum was 3999bea5887467eb.
The complete Waypoint fixture reached 5048b4202d044f5a. No reduced
fixture or capture mode was used. Next register both tests and enable
AUTO on the exact repository projects.
