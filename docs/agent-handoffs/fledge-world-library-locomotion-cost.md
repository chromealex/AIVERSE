# Library startup movement settings

Implementation e01ce73317.

Base cf3db29a52. The previous of_settings rebuilt the entire gameplay
schema for every scalar. Extract the locomotion row once per call and
keep the established ordering for lengths, timers and switches.

The complete native ActionBotsConsumer.cpp and its five companion
translation units agreed on the configuration hashes with dashTicks 12,
glideEnabled true and climbStamina 400. Existing ground speed and default
save checks still passed. JIT library_spawn_test ran 39/39 in each mode.
Five samples of six conversions in one JIT process per mode gave median
microseconds per conversion of 9029 to 129 fixed and 9166 to 134 float.
These are startup measurements only. Next compare the Release runners.
Progress before integration 31.4% switched, 58.6% written.
