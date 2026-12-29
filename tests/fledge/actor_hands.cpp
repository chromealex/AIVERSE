// Controls of the character client (engine/fledge/actor_hands.fdg): players who press by chance. The sum is that of the C++ that was in
// apps/actor/client.cpp before.
#include <cinttypes>
#include <cstdio>
#include "engine/actor/ActorSystems.h"
#include "engine/actor/ActorComponents.h"
#include "engine/core/Hash.h"
#include "engine/core/Random.h"
#include "engine/fledge/ActorHands.h"

using namespace nemi;
namespace hands = fledge::hands;

int main() {
    const auto& names = hands::names();
    Hasher all;
    Random chance(9);
    hands::Hands player;
    for (int frame = 0; frame < 200000; ++frame) {
        if (chance.below(50) == 0) hands::letGo(player);
        for (uint32_t n = chance.below(4); n > 0; --n) hands::press(player, int32_t(chance.below(19)));
        player.held = int32_t(chance.next() & chance.next() & 0x1FFFFFFF);
        if (chance.below(60) == 0) hands::forget(player);
        const bool melee = chance.below(2), moves = chance.below(2);
        for (uint32_t tick = chance.below(3); tick > 0; --tick) {
            const float right = float(int32_t(chance.below(2601)) - 1300) / 1000.0f, ahead = float(int32_t(chance.below(2601)) - 1300) / 1000.0f;
            const auto said = hands::say(player, right, ahead, melee, moves);
            for (int32_t v : {said.buttons, said.action, said.argument, said.ahead, said.right}) all.i32(v);
            if (chance.below(5)) hands::forget(player);
        }
    }
    bool ok = names.size() == 29 && all.value() == 0x62a70b227366a5dc;
    // Numbers that the module and the simulation share.
    const auto one = [&](const char* name, bool held) {
        hands::Hands h;
        if (held) h.held = hands::bit(name);
        else for (size_t i = 0; i < names.size(); ++i) if (names[i] == name) hands::press(h, int32_t(i));
        return hands::say(h, 0, 0, true, true);
    };
    const std::pair<const char*, actor::Buttons> buttons[] = {{"Fire", actor::Fire}, {"Aim", actor::Aim}, {"Crouch", actor::Crouch}, {"Sprint", actor::Sprint}, {"Reload", actor::Reload},
        {"Melee", actor::Melee}, {"Block", actor::Block}, {"LockOn", actor::LockOn}, {"Dash", actor::Dash}, {"Grapple", actor::Grapple}, {"Glide", actor::Glide}};
    for (const auto& [name, button] : buttons) ok = ok && one(name, true).buttons == int32_t(button);
    ok = ok && one("Jump", false).buttons == actor::Jump && one("Prone", false).buttons == actor::Prone && one("Weapon3", false).buttons == int32_t(actor::selectWeapon(2));
    const std::pair<const char*, actor::Action> actions[] = {{"Frag", actor::Action::Frag}, {"Smoke", actor::Action::Smoke}, {"Flash", actor::Action::Flash}, {"Heal", actor::Action::Heal},
        {"Interact", actor::Action::Interact}, {"Drop", actor::Action::Drop}, {"Buy", actor::Action::Buy}, {"Plant", actor::Action::Plant}, {"Attach2", actor::Action::Attach}, {"Vault", actor::Action::Vault}};
    for (const auto& [name, action] : actions) ok = ok && one(name, false).action == int32_t(action);
    std::printf("actor hands: %016" PRIx64 " %s\n", all.value(), ok ? "ok" : "failed");
    return ok ? 0 : 1;
}
