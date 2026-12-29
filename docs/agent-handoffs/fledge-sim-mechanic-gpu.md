# Fledge: UMBRA, RESONANCE and POLARIS on the GPU

Area sim of the move to Fledge, 2026-12-29. Not connected: only tests and the catalogue of twins use the C++ classes.

- `mechanic_gpu.fdg`: the words of shadows, feet on shadows, tones, joints and pairs of magnets, and the run of their three kernels.
- Checked: old and new with 4,000 random cases, two seeds, fixed point and float, on a device that writes down every call and refuses some: equal. `fledge test`.
- Not run: a real GPU, the whole engine and test suite, macOS, iOS, Android, Windows, WebAssembly.
