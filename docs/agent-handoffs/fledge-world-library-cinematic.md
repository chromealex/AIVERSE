# Library demo cinematic

Implementation 04fe243b78.

Reused scene_file, scene_runs and time_domains for the two ticks of
libraryCinematicConsumerExample. Checked the definition, clock and scene
layouts against CinematicPersistence.h. Kept the original scene fixture,
trigger, actor lock and clock order. No input device or rendering changes.

Built ActionBotsConsumer.cpp and its original companion sources in both
numeric modes. With default settings and with hitStopTicks 7 the two
stored byte sequences matched the C++ FNV-1a digests, including record
headers. Library and combined state hashes also matched. The targeted
test passed once per mode. Next run the complete v8 module in headless.

Base cf3db29a52. Progress before integration 31.4% switched, 58.6% written.
