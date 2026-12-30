# Dynamic NativeState fields and arrays

Implementation f13a280dd1.

Base `e0e8b6bbf1`. The latest pre-landing `python3 tools/fledge/progress.py` figures were 31.3% switched and 56.0% written.

Compared `engine/fledge/game/native_fields.fdg` to `hashState` and the legacy branch of `NativeModules::serialize` in `engine/game/Native.cpp`, the container codecs in `engine/core/Archive.h` and the checksum primitives in `engine/core/Hash.h`. The payload contains the scalar map followed by the vector map. Both use sorted string keys, 32-bit counts and signed 64-bit values. The hash uses signed words even in float mode. As with C++ map emplace, a repeated key consumes its whole payload and retains its first value.

Read validates counts against remaining bytes before allocating vectors. Temporary maps keep the two live tables intact on failure. A successful read replaces their contents together and leaves any trailing module bytes to the caller. Module headers, reload checks and the commit across multiple modules belong to `game/native.fdg`.

`tests/fledge/modules/native_fields_test.fdg` checks a 68-byte fixture, including an empty vector, shared key names and signed extremes. Independent little-endian packing and FNV-1a gave 6987361826530983123. Tests exercised all 68 incomplete prefixes, six corrupted lengths, wrong archive directions, empty restore and duplicate keys. Pinned Fledge check passed. The linked module test with `--filter "native fields"` passed 3/3 in default mode and 3/3 with `--feature float`. This was a source comparison and a format test. No native build ran. Next, exercise the payload through a multi-module match save and restore.
