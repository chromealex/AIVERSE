# GPU LOD crossfade
In progress from 386f44a1d on codex/strata-gpu-fades. Extend the existing Metal opaque rigid two-level indirect selector and the model dither shader, with no render-stage readback. Preserve CPU and non-Metal routes. Verify the record ABI, fallback, near-plane handling, endpoint coverage and complement on a real Metal device.
