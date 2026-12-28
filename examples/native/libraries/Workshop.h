#pragma once
#include <nemilib/systems/Persistence.h>

namespace workshop_demo {
struct Workshop {
    nemi::lib::systems::ReservationBook book;
    nemi::lib::systems::SequenceState sequence;
    nemi::lib::systems::LootState loot;
    int64_t capacity = 10, lastLoot = -1;
};
void initialize(Workshop&);
bool step(nemi::Simulation&, Workshop&);
bool read(const nemi::game::NativeState&, Workshop&);
void write(nemi::game::NativeState&, const Workshop&);
}
