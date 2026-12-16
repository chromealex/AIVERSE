# Physical sky mobile limit · PR #616

On 2026-12-16, feature/aiv616_mobile_sky integrates the existing fix from
299a050132 with main at affc2c4b13 in b5932f3a52bdfefacb0e172129f038369020b73e.
See [device investigation](physical-sky-mobile-limit-2026-12-16.md).
An initial manual link omitted JSON and failed. Linking with Json, Fixed and
FixedMath passed the existing tests/render/physical_sky.cpp probe on macOS.
Next, cover the Vulkan and WebGPU branches of the same backend policy,
record the results and preserve authored settings and native interfaces.
