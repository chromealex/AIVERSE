# Offscreen native note phase validation

Plan on `claude/project-thread-fqlwc9`, continuing `88e5b10102` at
`129cd08ddbab741d7b23b41909127ec1794e44e2`. This includes main
`cec3f65ba5`. The roadmap entry `audio/webgpu-note-phase` is in progress.
Use the same offscreen Vulkan and GLES setup as LIQUA F22
`d4d3580da5`, rebuilding with the current renderer and note phase sources.

Execute only the existing `runAudioNotes` comparisons, requiring hardware
support, all music stems and both long and synthetic chunking cases.
Retain the original per-stem limits of 0.002 peak error and 70 dB PSNR.
No playback, media capture, APK install, surface display, wake operation,
pack publication or unrelated compute suite. Record sanitized numeric
output, process status and binary checksums. Verify the device copies
before execution and before removing only our own temporary files.

## Reproduction and follow-up plan

On the original code Vulkan passed all 25 rows. GLES stopped at
`happy adventure/pad` with peak error 0.326 and PSNR 13.0 dB. A separate
offscreen diagnostic showed zero output for single sine voices across
all tested harmonic counts. An all-noise note matched the reference
exactly. Changing the shader's nested array lookup to explicit four-lane
groups in a temporary build restored 25/25 GLES rows.

Use the same explicit groups in the shared shader, keep all offsets and
the CPU reference, reject non-finite results in the comparison and
repeat the two offscreen runs. Check Metal and refreshed WGSL as available.
