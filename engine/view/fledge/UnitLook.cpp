// Calls of unit_look.fdg: how a type looks, the clips and motions of its models and what is fastened to them. Files are loaded by GameLook.cpp.
#include "engine/view/game/GameView.h"
#include "engine/view/ModelPublicationEpoch.h"
#include "DocumentRows.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <initializer_list>
#include <numeric>

namespace nemi::game {
using namespace fledge::detail;
using namespace render;

static_assert(kProcIdle == 1 && kProcMoving == 2 && kProcAttacking == 4 && kProcGathering == 8 && kProcBuilding == 16 && kProcCarrying == 32 &&
              kProcConstructing == 64 && kProcProducing == 128 && kProcDead == 256 && kProcAir == 512);
static_assert(kProcEvNone == -1 && kProcEvAttack == 0 && kProcEvHit == 1 && kProcEvSpawn == 2 && kProcEvDeath == 3);
static_assert(ProcAnim::Scale == 2 && ProcAnim::Const == 5 && ProcAnim::Suspension == 7 && Animator::kLayers == 3);
static_assert(GameView::kAnimDie == 6 && GameView::kAnimCast == 11 && GameView::kAnimCount == 12);

namespace {
template <class Row> Items one(Row& row) { return items(std::span<Row, 1>(&row, 1)); }

enum Wanted { Node, Clip, Resource };

// What a reader asks and says while it reads.
struct Talk {
    const GameView::LookWarning& warn;
    const Model* model = nullptr;
    const Rules* rules = nullptr;
    std::vector<std::string> names{};

    fl_fn_int_str__long ask() {
        return {[](void* self, int32_t what, fl_str said) -> int64_t {
                    const Talk& t = *static_cast<Talk*>(self);
                    const std::string name = text(said);
                    if (what == Resource) return t.rules ? t.rules->findResource(name) : -1;
                    return !t.model ? -1 : what == Clip ? t.model->findClip(name) : t.model->findNode(name);
                }, this};
    }
    std::string clips() const {
        std::string all;
        for (const auto& clip : model->clips) all += (all.empty() ? " (has: " : ", ") + clip.name;
        return all.empty() ? " (no clips)" : all + ")";
    }
    fl_fn_int_str__void tell() {
        return {[](void* self, int32_t what, fl_str said) {
                    Talk& t = *static_cast<Talk*>(self);
                    if (what == 1) t.names.push_back(text(said));
                    else t.warn(what == 0 ? text(said) : text(said) + t.clips());
                }, this};
    }
};

// The members of a description that a reader asks for; the others can be large.
struct Members : DocumentRows {
    size_t count = 0;
    Members(const Json& from, std::initializer_list<std::string_view> wanted) {
        const size_t object = rows.object();
        for (const auto& [name, value] : from.members()) {
            if (std::find(wanted.begin(), wanted.end(), name) == wanted.end()) continue;
            rows.member(object, name);
            rows.add(value);
            ++count;
        }
    }
};

float3 from(const vec3& v) { return {v.x, v.y, v.z}; }
} // namespace

bool GameView::saysTeam(std::string_view material) {
    constexpr std::string_view word = "team";
    const auto same = [](char a, char b) { return (a >= 'A' && a <= 'Z' ? char(a + 32) : a) == b; };
    return std::search(material.begin(), material.end(), word.begin(), word.end(), same) != material.end();
}

const char* GameView::animName(int k) {
    static const auto names = [] {
        std::array<std::string, kAnimCount + 1> all;
        const ThreadMemory memory;
        for (int i = 0; i <= kAnimCount; ++i) all[size_t(i)] = text(nemi_fdg_unit_kind_name(i));
        return all;
    }();
    return names[size_t(k >= 0 && k < kAnimCount ? k : kAnimCount)].c_str();
}

// Which models of the list to load first; the others are appended later.
std::vector<size_t> GameView::firstModels(const Json& view) {
    const auto most = std::clamp<int64_t>(view["streaming"].getInt("initialModels", 0), 0, 1 << 30);
    if (most == 0) {
        std::vector<size_t> all(view["model"].items().size());
        std::iota(all.begin(), all.end(), size_t(0));
        return all;
    }
    const ThreadMemory memory;
    const DocumentRows doc(view["model"]);
    const fl_arr_int all = nemi_fdg_unit_first_models(doc.texts(), doc.spots(), int32_t(most));
    return {all.ptr, all.ptr + all.len};
}

template <class Shadow> static Shadow shadowOf(fl_str image, const UnitShadow& row) {
    if (image.len == 0) return {};
    return {text(image), row.w, row.d, row.x, row.z, row.lift, uint32_t(row.colour), row.flip_u != 0, row.flip_v != 0};
}

GameView::TypeLook::GroundShadow GameView::parseGroundShadow(const Json& view) {
    const ThreadMemory memory;
    const DocumentRows doc(view);
    UnitShadow row;
    const fl_str image = nemi_fdg_unit_shadow(doc.texts(), doc.spots(), one(row));
    return shadowOf<TypeLook::GroundShadow>(image, row);
}

bool GameView::readLook(const UnitType& t, TypeLook& L, const LookWarning& warn) {
    const Json& v = t.view;
    const ThreadMemory memory;
    const Members doc(v, {"scale", "color", "corpse", "corpseFade", "turnSpeed", "impactHeight", "tracer", "projectileScale", "flyHeight", "construction",
                          "hitFlash", "dissolve", "dissolveSpawn", "dissolveDeath", "transparent", "groundShadow"});
    GivenTexts weapons;
    for (const auto& w : t.weapons) weapons.list.push_back(given(w.id));
    std::vector<float> sizes(t.weapons.size());
    UnitLook u;
    UnitShadow shade;
    Talk talk{warn};
    const fl_str image = nemi_fdg_unit_look(doc.texts(), doc.spots(), t.structure, weapons, one(u), one(shade), items(std::span(sizes)), talk.ask(), talk.tell());
    L.scale = u.scale;
    L.tint = {u.tint.x, u.tint.y, u.tint.z, 1};
    L.corpse = u.corpse;
    L.corpseFade = u.corpse_fade;
    L.turnSpeed = u.turn_speed;
    L.impactHeight = u.impact_height;
    L.tracer = u.tracer != 0;
    L.projectileScaleDefault = u.shot_size;
    if (u.sizes) L.projectileScale = std::move(sizes);
    L.flyHeight = u.fly_height;
    L.construction = u.construction < 0 ? Construction::Grow : Construction(u.construction);
    L.hitFlashStrength = u.flash_strong;
    L.hitFlashDuration = u.flash_time;
    L.hitFlashColor = uint32_t(u.flash_colour);
    L.dissolveSpawn = u.appears != 0;
    L.dissolveDeath = u.vanishes != 0;
    L.transparent = u.clear != 0;
    L.shadow = shadowOf<TypeLook::GroundShadow>(image, shade);
    return u.faults == 0;
}

void GameView::configureClips(const UnitType& t, const Json& animations, ModelChoice& c, const LookWarning& warn) {
    const ThreadMemory memory;
    const DocumentRows doc(animations);
    GivenTexts all;
    if (!animations.isObject()) for (const auto& clip : c.model->clips) all.list.push_back(given(clip.name));
    std::array<UnitClips, kAnimCount> rows;
    Talk talk{warn, c.model};
    const fl_arr_f32 numbers = nemi_fdg_unit_clips(doc.texts(), doc.spots(), all, float(t.speed.toDouble()), items(std::span(rows)), given(c.model->path),
                                                  talk.ask(), talk.tell());
    const float* at = numbers.ptr;
    size_t name = 0;
    for (size_t k = 0; k < rows.size(); ++k) {
        const UnitClips& row = rows[k];
        ClipSpec& to = c.clips[k];
        to.speed = row.speed; to.speedRef = row.speed_ref; to.fade = row.fade;
        to.layer = row.layer; to.mask = row.mask;
        to.loop = row.loops != 0;
        to.clips.assign(at, at + row.clips);
        at += row.clips;
        to.events.clear();
        for (int i = 0; i < row.events; ++i) to.events.emplace_back(*at++, std::move(talk.names[name++]));
        to.blend.clear();
        for (int i = 0; i < row.blends; ++i, at += 2) to.blend.push_back({int(at[0]), at[1]});
        c.hasClip[k] = row.clips > 0;
    }
}

void GameView::configureMotions(const UnitType& t, const Json& view, const TypeLook& L, ModelChoice& c, const LookWarning& warn) {
    const ThreadMemory memory;
    const DocumentRows doc(view["procedural"]);
    UnitFacts facts{float(t.speed.toDouble()), L.corpse, t.structure, L.air, 0};
    for (int k = 0; k < kAnimCount; ++k) facts.clips |= int(c.hasClip[k]) << k;
    Talk talk{warn};
    const int usual = !view.has("procedural") ? 2 : view.getBool("proceduralDefaults") ? 1 : 0;
    const fl_arr_UnitMove rows = nemi_fdg_unit_moves(doc.texts(), doc.spots(), facts, usual, talk.ask(), talk.tell());
    for (int64_t i = 0; i < rows.len; ++i) {
        const UnitMove& row = rows.ptr[i];
        ProcAnim& p = c.procs.emplace_back();
        if (size_t(i) < talk.names.size()) p.nodeName = std::move(talk.names[size_t(i)]);
        p.channel = ProcAnim::Channel(row.channel);
        p.axis = from(row.axis);
        p.amp = row.amp;
        p.wave = ProcAnim::Wave(row.wave);
        p.freq = row.freq;
        p.by = ProcAnim::Driver(row.by_way);
        p.phase = row.phase;
        p.randomPhase = row.own_phase != 0;
        p.spin = row.spin;
        p.on = row.on;
        p.attack = row.attack; p.decay = row.decay;
        p.when = uint32_t(row.when);
        p.fade = row.fade;
        p.special = ProcAnim::Special(row.special);
        p.limit = row.limit; p.turnSpeed = row.turn;
        p.scaleBySpeed = row.by_speed != 0;
        p.speedRef = row.speed_ref;
        p.wheel = row.wheel;
    }
}

void GameView::fasten(const Json& view, const Rules& rules, ModelChoice& c, const LookWarning& warn, const std::function<Model*(const std::string&)>& load) {
    enum Kind { Has, Socket, Pose, Suffix, Muzzle, Effect, Additive, Leg }; // the kinds of rows of unit_look.fdg
    const Members doc(view, {"attach", "weaponAnimations", "weaponClipSets", "muzzle", "fx", "additive", "footIK"});
    if (!doc.count) return;
    const ThreadMemory memory;
    Talk talk{warn, c.model, &rules};
    const fl_arr_UnitPart got = nemi_fdg_unit_parts(doc.texts(), doc.spots(), given(c.model->path), talk.ask(), talk.tell());
    const std::vector<UnitPart> parts(got.ptr, got.ptr + got.len); // loading a model calls Fledge too
    const auto has = [&](Kind k) { return (parts[0].when >> k & 1) != 0; };
    if (has(Socket)) { c.attach.clear(); c.attachmentsComplete = true; }
    if (has(Pose)) { c.weaponPoses.clear(); c.weaponMask = parts[0].node; }
    if (has(Suffix)) c.weaponClipSets.clear();
    if (has(Effect)) c.fx.clear();
    if (has(Additive)) c.additive.clear();
    if (has(Leg)) c.legs.clear();
    size_t name = 0;
    for (const UnitPart& p : parts) switch (Kind(p.kind)) {
        case Has: break;
        case Socket: {
            const std::string file = std::move(talk.names[name++]);
            Attachment to;
            to.weapon = std::move(talk.names[name++]);
            to.model = load(file);
            if (!to.model) { c.attachmentsComplete = false; break; }
            to.modelGeneration = view::ModelPublicationEpoch::next();
            to.materials = to.model->materials;
            for (auto& m : to.materials) if (m.team == TeamMode::None && saysTeam(m.name)) m.team = TeamMode::Tint;
            to.node = p.node;
            to.socketValid = p.fits != 0;
            to.local = mat4::translate(from(p.offset)) * mat4::rotateY(p.turn.y) * mat4::rotateX(p.turn.x) * mat4::rotateZ(p.turn.z) *
                       mat4::scale({p.size, p.size, p.size});
            to.when = uint32_t(p.when);
            to.carry = p.cargo;
            c.attach.push_back(std::move(to));
            break;
        }
        case Pose: c.weaponPoses.push_back({std::move(talk.names[name++]), p.node, p.second, p.third}); break;
        case Suffix: c.weaponClipSets.push_back(std::move(talk.names[name++])); break;
        case Muzzle: c.muzzle = p.node; c.muzzleOffset = from(p.offset); break;
        case Effect: c.fx.push_back({std::move(talk.names[name++]), p.node, from(p.offset), uint32_t(p.when), p.below, p.strong}); break;
        case Additive: c.additive.push_back({p.node, uint32_t(p.when), p.strong}); break;
        case Leg: c.legs.push_back({p.node, p.second, p.third}); break;
    }
}

} // namespace nemi::game
