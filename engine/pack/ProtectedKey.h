// Protected-build key (engine/pack/PackCrypto.h, docs/protected-build.md).
//
// Offline ("derived") key source: the build tool generates a random per-build key, seals the
// resource pack with it, and compiles a scrambled copy of it into the game binary. At runtime the
// pack mount reconstructs it through protectedBuildKey(). The key never ships next to the data.
//
// This is the inherent limit of an offline scheme: a key compiled into the binary can, with effort,
// be recovered by a determined reverse engineer. The scramble only raises the cost above reading a
// plain 32-byte constant. Projects that need a real wall use the "server" key source (a key fetched
// after activation, never embedded) — a later stage.
#pragma once
#include "PackCrypto.h"

namespace aiverse::pack {

// XOR a key with a fixed in-code keystream. Symmetric: applying it twice returns the original, so
// the build tool scrambles and the runtime unscrambles with the same call. Used to avoid storing a
// usable key as a contiguous constant in the binary.
Key scrambleKey(const Key& k);

// The build's resource key reconstructed from the scrambled copy compiled in (AIVERSE_PROTECTED_KEY),
// or nullptr in an ordinary (unprotected) build. The returned pointer is to a function-local static;
// it stays valid for the process.
const Key* protectedBuildKey();

} // namespace aiverse::pack
