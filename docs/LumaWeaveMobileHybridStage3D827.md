# Stage 3D.8.2.7

Commit 38e7cc6c38a0271b43d7cdfd913bbc1d91dcf936 adds bounded in-memory certificate cache and versioned 120-byte little-endian record codec. Keys contain three caller-provided 256-bit digests for original, proxy and policy (including transform, numeric policy and algorithm version). Lookup checks tolerance; decode rejects invalid values/version. Trusted cooked data only: codec does not authenticate certificates. Digest generation, disk I/O, native STRATA cook integration and async workers remain pending. Linear cache lookup. No builds/tests or main merge.
