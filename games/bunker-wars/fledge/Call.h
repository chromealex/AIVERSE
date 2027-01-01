#pragma once
// Like engine/fledge/Call.h, for the C functions of this library. Only for the .cpp files of native/bw-ai.
#include "engine/fledge/Call.h"

// In a namespace of its own: the library of the engine has types with the same names.
namespace nemi_bunker_wars_c {
#include "games/bunker-wars/fledge/generated/nemi_bunker_wars_fdg.h"
}

namespace nemi::fledge::detail {

struct BunkerWarsMemory {
    ~BunkerWarsMemory() { nemi_bunker_wars_c::nemi_bunker_wars_fdg_thread_end(); }
};

} // namespace nemi::fledge::detail
