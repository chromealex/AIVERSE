// What a player of a character game does with the controls, in Fledge (actor_hands.fdg).
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::fledge::hands {

struct Hands {
    int32_t held = 0;   // bits by the place of an action in `names`
    int32_t waits = 0;  // pressed since the last tick that was sent
    int32_t action = 0, argument = 0;
    int32_t weapon = 0; // to take into the hands, from 1
    int32_t choice = 0; // what Buy buys
    bool prone = false;
};
struct Said {
    int32_t buttons = 0, action = 0, argument = 0; // actor::Buttons, actor::Action
    int32_t ahead = 0, right = 0;                  // -1000 to 1000
};

const std::vector<std::string>& names();
int32_t bit(const char* name); // of an action that `names` has
void press(Hands& hands, int32_t which);
void letGo(Hands& hands);  // nothing is held or waits any more
void forget(Hands& hands); // what waits is dropped or was sent
Said say(const Hands& hands, float right, float ahead, bool melee, bool moves);

} // namespace nemi::fledge::hands
