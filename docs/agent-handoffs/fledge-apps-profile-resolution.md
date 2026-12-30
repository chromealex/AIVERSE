# Check headless profile files at the measured resolution

Implementation 49c0b36b8e.

Observed 20 split rows and 7 folded ticks in the Release kit CLI run.
The other 13 ticks had a zero microsecond sample. The C++ reference had
20 positive samples. Script.cpp luaProfileTickEnd and twin_profile.finish
both emit split rows for every tick and add the tail only when positive.
No profiling code was changed.

Check each positive tick and sampled value, both aggregate totals,
elapsed time bounds and the appended runs. The isolated profile fixture
passed on both C++ 257968fad3 and the kit runner. The complete CLI suite
passed three times with the final assertions on macOS arm64 Release.
Next repeat on other platforms. 31.3% switched and 58.3% written.
