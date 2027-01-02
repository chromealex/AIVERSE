# Separation workspace

Implementation 7e3dcd1a12.

Base 6ddec8658b. Last measurement 31.3% switched, 56.0% written.

Compared d5df4972c4^ engine/game/MechCrowd.cpp and the generic
separation path in engine/fledge/game/units.fdg. Keep the candidate
order, previous position buckets, overlap direction and anchor cap.
The old thread-local grid now belongs to each match. Each worker
adds to the current body's sum and flag. Clear both before dispatch,
then deliver pushes in body order. Bodies and pushes have value semantics.

tests/fledge/modules/separation_scratch_test.fdg passed 2/2 fixed and
2/2 float in the interpreter. The 12-step checksum comparison with the
generic path and rewind also passed on the parent. The second test
forces a grid reshape and removes a body after exact overlap.

A temporary getrusage wrapper sampled peak RSS before and after each
system in a fixed Fledge run of Lua Lab seed 2 with bots. Increments
inside movement over 5000 ticks fell from 363040 to 172800 KiB.
Garrison and weapons also changed in the working tree. This sampling
estimates where the process reached new peaks and cannot measure
individual allocation sizes. Checksums matched through 17db6ebe80f94a7e
at tick 5000. Next repeat the full match and native checks after the hold.
