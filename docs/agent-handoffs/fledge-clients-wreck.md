# fledge-clients, stage 21: the examples of breaking things

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- New library `nemi_wreck_fdg` in `examples/destruction/fledge` (target `nemi_wreck_fledge`): the shell and the frame building in parts, their
  joints, the car, the gate, the aim of the player, sky, road, gun, shots and the cross in the picture. `building_demo.cpp` has 254 lines less.

Results (Linux container, x64), old and new programs side by side with the same engine: `building_demo` plain, with a layout, with a frame,
with a frame and chosen columns: same checksum, same export file. 150 frames at 480x270 and 60 frames of the gate at 640x360 are the same to
the pixel. `fledge_wreck` passes with GCC and Clang.

NOT RUN: `tools/renderbench/shatter_street.py` (its layout was written by hand from its code), `nemi_tests` as a whole, the full build of the
merged tree, MSVC and MinGW, macOS.

Next: the examples of the world (`examples/world`), cloth, modeling, native.
