# Audio phase precision in browser twins

5.0 GPU twins. Branch `claude/project-thread-fqlwc9`, synced with main at
`70af99c1c2998e8a4e6ceef1fdfe9ece9cc72037`. Reproduced synthetic/chunked
max error 0.00245 on Apple Metal in Chrome. Stabilize the unmodulated phase
across CPU and GPU using a per-note wrapping phase increment. Preserve chunk
independence, the 0.002 / 70 dB limits, score format, and the 32-byte GPU record.
Verify analytical frequency, deterministic sample access and GPU readback.
