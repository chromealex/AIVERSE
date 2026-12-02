# Stage 3D.8.4.29

Commits e022bfc3975e320369f030c9a1cba30471a79a72 and f94c4c3bf8cdf8c5c82e66627089b7fa153a736d replace common revision validation in clip traversal with independent per-page expected slot/generation/revision arrays and extend RHI dispatch to seven storage bindings. Host must supply authoritative expected arrays, immutable atlas ownership and matching lengths. Packing/upload of expected arrays, signed retention and coordinated atlas promotion remain pending. Seven-slot Vulkan layout and shader compilation unverified. No builds/tests or main merge.
