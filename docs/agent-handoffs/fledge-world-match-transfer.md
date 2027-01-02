# Match transfer across Lua and native callbacks

Implementation 9d9e1841d7, integration base f90c9f23ca, compiler 7e23e18aa9.
The progress script reports 31.4% switched and 58.4% written.

The previous Save operation pushed every section cut and every word into
another growing Fledge array. Keep the saved arrays and pending commands
as a single result until CopyOut. Write the two counts and three blocks
directly to the caller's buffer. A subsequent Call clears the saved view
and uses the original call-result path. No new ownership on the C++ side.

The new match_transfer_test compares the previous loop with empty,
repeated and nonempty section ends, a 65,537-word payload, command tails
and guard words. It passed in both numeric modes. The linked script_data
tests passed in both modes including same-tick rollback, archived state,
Lua scheduling and deep and copy-on-write snapshots.

Release Lua Lab, workers 0, seed 1, 120 seconds. One warmup and five
rotated trials. Comparing the complete compatibility host before and after
this batch, deterministic simulation medians were 4199 and 3487 ms with
checksum 5f5331f70130c008. Float medians were 4234 and 3467 ms with
checksum e2af17d09499e50e. The original C++ host 257968fad3 took 591 ms
in the deterministic test. Mixed mode still fails the original C++ speed
target. Its remaining cost includes serializing the world around script
callbacks. Keep the standalone rules for supported projects and check
the remaining project factories before retiring the compatibility host.
