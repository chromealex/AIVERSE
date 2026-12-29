// Calls of game_sounds.fdg.
#include "GameSounds.h"
#include "engine/view/fledge/DocumentRows.h"
#include "engine/game/Components.h"
#include "engine/game/GameData.h"

#include <bit>
#include <cstddef>

namespace nemi::game {
using namespace fledge::detail;

static_assert(int(Cue::Count) == 41 && int(Cue::Hit) == 1 && int(Cue::Captured) == 10 && int(Cue::NotEnough) == 15 && int(Cue::Wave) == 24 &&
              int(Cue::UnderAttack) == 28 && int(Cue::Move) == 31 && int(Cue::Click) == 34 && int(Cue::CardClick) == 38 && int(Cue::Rally) == 40);
static_assert(kEvSpawned == 1 && kEvAttack == 3 && kEvTrainStarted == 5 && kEvGathered == 9 && kEvCaptured == 10 && kEvPlayerDefeated == 11 && kEvNotEnough == 12 &&
              kEvResearched == 13 && kEvLevelUp == 14 && kEvAbility == 15 && kEvMiss == 16 && kEvReadyToPlace == 17 && kEvWave == 20 && kEvMessage == 23 && kEvShotEnd == 103);
static_assert(kCmdMove == 1 && kCmdAttack == 2 && kCmdPatrol == 5 && kCmdBuild == 7 && kCmdRally == 10 && kCmdSmart == 11 && kCmdSend == 12 && kCmdDeploy == 16);

const char* cueName(Cue c) {
    static const auto names = [] {
        std::array<std::string, size_t(Cue::Count) + 1> all;
        const ThreadMemory memory;
        for (size_t i = 0; i < all.size(); ++i) all[i] = text(nemi_fdg_sounds_cue(int32_t(i)));
        return all;
    }();
    return names[std::min(size_t(c), size_t(Cue::Count))].c_str();
}
} // namespace nemi::game

namespace nemi::fledge {
using namespace detail;
using namespace game;

static_assert(sizeof(SoundVoice) == sizeof(::SoundVoice) && offsetof(SoundVoice, cycle) == offsetof(::SoundVoice, cycle) && offsetof(SoundVoice, again) == offsetof(::SoundVoice, again));
static_assert(sizeof(SoundWeapon) == sizeof(::SoundWeapon) && sizeof(SoundNews) == sizeof(::SoundNews) && offsetof(SoundNews, player) == offsetof(::SoundNews, player));
static_assert(sizeof(SoundAnswer) == sizeof(::SoundAnswer));

namespace {
template <class T> Items all(const T& list) { return items(std::span(list)); }
} // namespace

#define NEMI_BANK all(cues_), all(voices), all(weapons_), all(abilities_), all(lacking_)

std::string SoundTable::read(const Rules& rules, const Json& bank, const std::function<int(const std::string&)>& find, std::vector<std::string>& warnings) {
    constexpr int32_t none = audio::kNoSound;
    voices.assign(rules.types.size(), {});
    cues_.assign((rules.types.size() + 1) * size_t(Cue::Count), none);
    lacking_.assign(rules.resources.size(), none);
    DocumentRows doc;
    doc.rows.list(3);
    doc.rows.add(bank);
    doc.rows.list(rules.resources.size());
    for (const auto& r : rules.resources) doc.rows.add(std::string_view(r.id));
    doc.rows.list(rules.types.size());
    size_t weapons = 0, abilities = 0;
    for (size_t i = 0; i < rules.types.size(); ++i) {
        const UnitType& t = rules.types[i];
        SoundVoice& v = voices[i];
        v.weaponsFrom = int32_t(weapons); v.weapons = int32_t(t.weapons.size());
        v.abilitiesFrom = int32_t(abilities); v.abilities = int32_t(t.abilities.size());
        v.structure = t.structure; v.flies = (t.layer & kLayerAir) != 0;
        weapons += t.weapons.size(); abilities += t.abilities.size();
        doc.rows.list(3);
        doc.rows.add(std::string_view(t.id));
        doc.rows.list(t.weapons.size());
        for (const auto& w : t.weapons) doc.rows.add(std::string_view(w.id));
        doc.rows.list(t.abilities.size());
        for (const auto& a : t.abilities) doc.rows.add(std::string_view(a.id));
    }
    weapons_.assign(weapons, {});
    abilities_.assign(abilities, none);
    const ThreadMemory memory;
    const fl_fn_str__int ask{[](void* of, fl_str name) { return int32_t((*static_cast<const std::function<int(const std::string&)>*>(of))(text(name))); },
                             const_cast<std::function<int(const std::string&)>*>(&find)};
    std::string wrong = text(nemi_fdg_sounds_read(NEMI_BANK, doc.texts(), doc.spots(), ask, textsInto(warnings)));
    loops = std::any_of(voices.begin(), voices.end(), [](const SoundVoice& v) { return v.loop != none; });
    return wrong;
}

int SoundTable::cue(int kind, Cue c) const {
    const SmallMemory memory;
    return nemi_fdg_sounds_for(NEMI_BANK, kind, int32_t(c));
}

int SoundTable::plain(Cue c) const {
    const SmallMemory memory;
    return nemi_fdg_sounds_plain(NEMI_BANK, int32_t(c));
}

int SoundTable::missing(int64_t resource) const {
    const SmallMemory memory;
    return nemi_fdg_sounds_missing(NEMI_BANK, resource);
}

int SoundTable::order(int kind, int command) const {
    const SmallMemory memory;
    return nemi_fdg_sounds_order(NEMI_BANK, kind, command);
}

int SoundTable::alarm(int kind, float heard, double quiet) const {
    const SmallMemory memory;
    return nemi_fdg_sounds_alarm(NEMI_BANK, kind, heard, quiet);
}

SoundAnswer SoundTable::answer(const SoundNews& news) const {
    const SmallMemory memory;
    return std::bit_cast<SoundAnswer>(nemi_fdg_sounds_answer(NEMI_BANK, std::bit_cast<::SoundNews>(news)));
}
#undef NEMI_BANK

int SoundTable::click(int kind, double time, int clips) {
    static_assert(sizeof(Clicks) == sizeof(::SoundClicks) && offsetof(Clicks, kept) == offsetof(::SoundClicks, kept));
    const SmallMemory memory;
    return nemi_fdg_sounds_click(std::bit_cast<::SoundVoice>(voices[size_t(kind)]), items(std::span(&clicks_, 1)), all(times_), time, clips);
}

float fightCooled(float heat, double seconds) {
    const SmallMemory memory;
    return nemi_fdg_sounds_cooled(heat, seconds);
}

float fightLevel(float heat) {
    const SmallMemory memory;
    return nemi_fdg_sounds_level(heat);
}

int fightMusic(float heat, double calm, bool fights) {
    const SmallMemory memory;
    return nemi_fdg_sounds_change(heat, calm, fights);
}

audio::ListenerPose cameraEar(const float target[3], const float eye[3], float usualDistance) {
    const SmallMemory memory;
    const ::SoundEar ear = nemi_fdg_sounds_ear({target[0], target[1], target[2]}, {eye[0], eye[1], eye[2]}, usualDistance);
    return {.pos = {ear.pos.x, ear.pos.y, ear.pos.z}, .forward = {ear.forward.x, ear.forward.y, ear.forward.z}, .hearing = ear.hearing};
}

} // namespace nemi::fledge
