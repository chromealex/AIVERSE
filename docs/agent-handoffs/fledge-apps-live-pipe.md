# Standalone output before a blocking checkpoint

Changes 008578b2a4 and b862dbef53 on 7520d3dbeb.

Run tests/tools/fledge_headless_live.py with the reference and candidate
executables on POSIX. The test creates a private project and a FIFO with
no reader, requires both a match line and script output, then stops the
child it started. It never waits for a successful save. This isolates
output timing from disk speed and from the final report.

Native 257968fad3 passed. The previous standalone executable timed out
at 15 seconds. The first implementation also timed out despite passing
the in-memory callback checks because print buffers redirected output.
The compiler reserves tn_flush for the runtime. The final implementation
uses the standard terminal.write with an empty string after print so it
flushes without truncating messages containing zero bytes. Both programs
passed the FIFO check after rebuilding.

A separate full 60-second run of the same script captured 1200 matching
lines and checksum 8730e6514bfd8b80. Eleven alternating pairs after a
warmup took median wall time 133.29 ms native and 66.86 ms standalone on
macOS arm64 Release. These measurements include startup and pipe output.
Next run the same FIFO test on Linux. Windows requires a different fixture.
