#include "../CollectEvents.h"
#include "engine/audio/GameAudio.h"
#include "engine/view/game/fledge/GameSounds.h"
#include "GameAcoustics.h"
#include <algorithm>
#include <filesystem>
#include "engine/game/GameCore.h"

namespace nemi::game {

using audio::kNoSound;
using audio::SoundId;

namespace {

constexpr int kMaxCombatSoundsPerFrame = 16;
constexpr float kFlyHeight = 2.4f;     // matches GameView's flying height

float fl(Real f) { return float(f.toDouble()); }

} // namespace

// Shared with the system registered in the simulation, so a destroyed GameAudio never dangles.
struct GameAudio::Collector {
    std::vector<SimEvent> events;
    bool enabled = true;
};

GameAudio::GameAudio() : sounds_(std::make_unique<fledge::SoundTable>()) {}
GameAudio::~GameAudio() = default;

bool GameAudio::init(audio::AudioEngine& engine, const Rules& rules, const Json& bank, std::string* error) {
    stopConstructionLoops();
    lastWeapon_.clear();
    engine_ = &engine;
    rules_ = &rules;
    warnings_.clear();
    resetSelectionClicks();
    std::string wrong = sounds_->read(rules, bank, [&](const std::string& name) { return engine.find(name); }, warnings_);
    if (wrong.empty()) try { acoustics_ = GameAcoustics::make(bank, rules); } catch (const std::exception& e) { wrong = e.what(); }
    if (!wrong.empty() && error) *error = "audio: " + wrong;
    return wrong.empty();
}

void GameAudio::resetSelectionClicks() {
    clickedUnit_ = kNullEntity;
    sounds_->forgetClicks();
}

bool GameAudio::playAt(SoundId s, const Vec3& pos, bool positional, float height, int variant) {
    if (s == kNoSound || !engine_) return false;
    audio::PlayParams p;
    p.positional = positional;
    p.x = fl(pos.x);
    p.y = height;
    p.z = fl(pos.z);
    p.variant = variant;
    if (engine_->play(s, p) == audio::kNoVoice) return false;
    ++played_;
    return true;
}

std::string GameAudio::musicName(const char* base) const {
    if (engine_ && !map_.empty()) {
        std::string own = std::string(base) + "." + map_;
        if (engine_->hasMusic(own)) return own;
    }
    return base;
}

void GameAudio::attach(Simulation& sim, uint8_t viewer, const std::string& map) {
    detach();
    viewer_ = viewer;
    collector_ = std::make_shared<Collector>();
    std::weak_ptr<Collector> weak = collector_;
    restoreSerial_ = sim.stateRestoreSerial();
    sim.addStateRestoredHook([weak](Simulation&) {
        if (auto c = weak.lock()) c->events.clear();
    });
    // Runs last in every tick and only copies events out: nothing is written into the simulation,
    // so checksums and replays are unaffected (covered by a determinism test).
    view::collectEvents(sim, "audio.collect", weak);
    resetSelectionClicks();
    time_ = 0;
    lastAlert_ = -1e9;
    intensity_ = 0;
    calmSince_ = 0;
    inBattle_ = false;
    played_ = 0;
    map_ = std::filesystem::path(map).stem().string();
    if (!engine_) return;
    if (acoustics_) acoustics_->attach(*engine_, sim, map_);
    engine_->setMusicIntensity(0);
    if (engine_->scripted()) return;   // the game's scripts own the music
    if (!engine_->playMusic(musicName("match"))) engine_->stopMusic(1.0f);
}

size_t GameAudio::pendingEvents() const {
    return collector_ ? collector_->events.size() : 0;
}

void GameAudio::stopConstructionLoops() {
    for (size_t i = 0; i < constructionVoices_.size(); ++i)
        engine_->stop(constructionVoices_.dataAt(i).voice, 0.15f);
    constructionVoices_.clear();
}

void GameAudio::detach() {
    stopConstructionLoops();
    lastWeapon_.clear();
    if (acoustics_) acoustics_->detach();
    if (collector_) collector_->enabled = false;
    collector_.reset();
}

void GameAudio::handle(Simulation& sim, const SimEvent& ev, bool worldSounds) {
    auto* mod = sim.module().getIf<GameCore>();
    if (!mod) return;
    World& w = sim.world();
    const bool mine = viewer_ != 0 && ev.player == viewer_;
    auto typeOf = [&](Entity e) -> int {
        auto* u = w.alive(e) ? w.tryGetConst<Unit>(e) : nullptr;
        return u ? int(u->type) : -1;
    };
    auto ownerOf = [&](Entity e) -> int {
        auto* o = w.alive(e) ? w.tryGetConst<Owner>(e) : nullptr;
        return o ? int(o->player) : -1;
    };
    auto seen = [&](const Vec3& p) { return viewer_ == 0 || mine || mod->isVisible(sim, viewer_, p); };
    fledge::SoundNews news{.value = ev.value, .event = weaponCueEventType(ev.type, ev.flags), .kind = typeOf(ev.a), .source = typeOf(ev.b), .mine = mine, .viewer = viewer_, .player = ev.player};
    if (news.event == kEvAttack && news.kind >= 0 && ev.value >= 0 && ev.value < 255) {
        if (lastWeapon_.size() > 4096) lastWeapon_.clear();
        if (lastWeapon_.has(ev.a.index) && !lastWeapon_.hasEntity(ev.a)) lastWeapon_.remove(ev.a.index);
        lastWeapon_.emplace(ev.a, uint8_t(ev.value));
    }
    if (news.event == kEvHit && lastWeapon_.hasEntity(ev.b)) news.last = lastWeapon_.get(ev.b.index);
    const fledge::SoundAnswer a = sounds_->answer(news);
    using How = fledge::SoundAnswer;
    // the sim is flat: height comes from the cliff level (like the view draws it) and flying units
    const float y = float(mod->levelAt(sim, ev.pos)) * fl(rules_->levelHeight) + (a.above ? kFlyHeight : 0.0f);
    if (a.how != How::InWorld || (worldSounds && seen(ev.pos))) playAt(a.sound, ev.pos, a.how != How::InEar, a.how != How::InEar ? y : 0.0f);
    if (news.event != kEvHit || !engine_) return;
    const float heard = engine_->audibility(audio::kNoSound, fl(ev.pos.x), y, fl(ev.pos.z));
    if (heard > 0.3f && seen(ev.pos)) intensity_ += 1.0f;
    if (viewer_ != 0 && ownerOf(ev.a) == viewer_ && ev.player != viewer_ && mod->hostile(sim, viewer_, ev.player) &&
        playAt(sounds_->alarm(news.kind, heard, time_ - lastAlert_), ev.pos, false))
        lastAlert_ = time_;
}

void GameAudio::updateConstructionLoops(Simulation& sim) {
    auto* core = sim.module().getIf<GameCore>();
    if (!sounds_->loops || !core) return;
    const World& world = sim.world();
    world.eachExistingConst<Unit>([&](Entity e, const Unit& unit) {
        if (!(unit.flags & kUnitUnderConstruction) || unit.hp <= Real{} || unit.type >= sounds_->voices.size()) return;
        const SoundId sound = sounds_->voices[unit.type].loop;
        const auto* tr = world.tryGetConst<Transform>(e);
        const auto* owner = world.tryGetConst<Owner>(e);
        if (!tr || !owner || sound == kNoSound ||
            (viewer_ && owner->player != viewer_ && !core->isVisible(sim, viewer_, tr->pos))) return;
        audio::refreshEmitter(constructionVoices_, *engine_, e, sound, tr->pos);
    });
    audio::finishEmitters(constructionVoices_, *engine_);
}

void GameAudio::update(Simulation& sim, double dt) {
    time_ += dt;
    if (!collector_ || !engine_) return;
    if (restoreSerial_ != sim.stateRestoreSerial()) {
        restoreSerial_ = sim.stateRestoreSerial();
        stopConstructionLoops();
        lastWeapon_.clear();
    }
    if (acoustics_) acoustics_->update(sim, dt);
    updateConstructionLoops(sim);
    std::vector<SimEvent> events;
    events.swap(collector_->events);
    // A flood (big battle, several ticks in one frame) is capped here only to bound the work per
    // frame; per-sound cooldowns and instance limits do the audible thinning.
    int combat = 0;
    for (auto& ev : events) {
        const bool isCombat = weaponCueEventType(ev.type, ev.flags) == kEvAttack || ev.type == kEvHit || ev.type == kEvMiss;
        handle(sim, ev, !isCombat || ++combat <= kMaxCombatSoundsPerFrame);
    }

    // battle music: in when fighting is heavy near the camera, out after a calm period
    intensity_ = fledge::fightCooled(intensity_, dt);
    if (engine_->scripted()) return;
    if (intensity_ > 1.0f) calmSince_ = time_;
    const std::string match = musicName("match"), battle = musicName("battle");
    if (engine_->musicHasLayers(engine_->currentMusic())) { // adaptive music: fighting near the camera fades the stems in, calm fades them out
        engine_->setMusicIntensity(fledge::fightLevel(intensity_));
        return;
    }
    const int change = fledge::fightMusic(intensity_, time_ - calmSince_, inBattle_);
    if (change == 1 && engine_->hasMusic(battle) && engine_->currentMusic() == match) inBattle_ = engine_->playMusic(battle, 2.0f);
    if (change != 2) return;
    inBattle_ = false;
    engine_->playMusic(match, 4.0f);
}

bool GameAudio::onSelectionClick(Simulation& sim, Entity unit) {
    const auto* u = sim.world().alive(unit) ? sim.world().tryGet<Unit>(unit) : nullptr;
    const int again = u && u->type < sounds_->voices.size() ? sounds_->voices[u->type].again : kNoSound;
    if (again == kNoSound) {
        resetSelectionClicks();
        return false;
    }
    if (clickedUnit_ != unit) resetSelectionClicks();
    clickedUnit_ = unit;
    const auto* sound = engine_ ? engine_->sound(again) : nullptr;
    const int clip = sounds_->click(int(u->type), time_, sound ? int(std::max(size_t(1), sound->clips.size())) : 1);
    playAt(clip < 0 ? sounds_->cue(int(u->type), Cue::Select) : again, {}, false, 0, clip == fledge::SoundTable::kAny ? -1 : clip);
    return true;
}

void GameAudio::onSelect(Simulation& sim, Entity unit) {
    auto* u = sim.world().alive(unit) ? sim.world().tryGet<Unit>(unit) : nullptr;
    if (u) playAt(sounds_->cue(int(u->type), Cue::Select), {}, false);
}

void GameAudio::onCommand(Simulation& sim, Entity firstUnit, uint16_t commandType) {
    resetSelectionClicks(); // any issued order ends the local repeated-selection sequence
    auto* u = sim.world().alive(firstUnit) ? sim.world().tryGet<Unit>(firstUnit) : nullptr;
    if (u) playAt(sounds_->order(int(u->type), commandType), {}, false);
}

void GameAudio::onMatchEnd(bool won) {
    play(won ? Cue::Victory : Cue::Defeat);
    if (!engine_ || engine_->scripted()) return;
    const std::string m = musicName(won ? "victory" : "defeat");
    if (engine_->hasMusic(m)) engine_->playMusic(m, 1.0f);
    else engine_->stopMusic(2.0f);
}

void GameAudio::onMissingResource(int64_t resource) { playAt(sounds_->missing(resource), {}, false); }

void GameAudio::play(Cue c) { playAt(sounds_->plain(c), {}, false); }

audio::ListenerPose GameAudio::cameraListener(const float target[3], const float eye[3], float referenceDistance) {
    return fledge::cameraEar(target, eye, referenceDistance);
}

} // namespace nemi::game
