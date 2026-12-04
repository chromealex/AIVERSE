# Mirror capture acceptance • 2026-12-04

Base efd334e9a632d43490e911fcd32b0e64d8dd811c. Reproduced twice on Metal:
the capture requested on frame 6 could read frame 7, which deliberately rejects
the mirror pass. Adreno GLES read frame 6 and passed. Keep failure, recovery
and color checks independent. Compare the same 960x540 fixture on both devices.
