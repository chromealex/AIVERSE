#include "RigParts.h"
#include <algorithm>
#include <stdexcept>

// Rigs are in Fledge: engine/fledge/rig_settings.fdg reads them, pose_rig.fdg moves the bones.
namespace nemi::render {
namespace {
// What a rig is read into: the pieces come one after the other.
struct Reader {
    const Model& model;
    const AnimationParameters& parameters;
    std::shared_ptr<const Skeleton> skeleton;
    std::vector<MoveParts> out;
    BodyParts* body = nullptr;
    WalkParts* walk = nullptr;
    TouchParts* touches = nullptr;
};

Reader& reader(void* x) { return *static_cast<Reader*>(x); }

void takeBody(void* x, BodyRules rules, bool touches) {
    Reader& r = reader(x);
    auto body = std::make_shared<BodyParts>();
    body->rules = rules;
    body->skeleton = r.skeleton;
    if (touches) body->touches = std::make_shared<TouchParts>();
    r.body = body.get();
    r.touches = body->touches.get();
    (r.walk ? r.walk->body : r.out.back().body) = body;
}

void takeWalk(void* x, WalkRules rules, fl_str velocity, fl_str holds, fl_str again, fl_str height, fl_str tilt) {
    Reader& r = reader(x);
    auto walk = std::make_shared<WalkParts>();
    walk->rules = rules;
    walk->skeleton = r.skeleton;
    walk->velocity = text(velocity);
    walk->holds = text(holds);
    walk->again = text(again);
    walk->height = text(height);
    walk->tilt = text(tilt);
    r.walk = walk.get();
    r.touches = &walk->touches;
    r.out.back().walk = walk;
}

using Kind = AnimationRig::Kind;
static_assert(int(Kind::Transform) == Move_Set && int(Kind::Copy) == Move_Copy && int(Kind::Aim) == Move_Look && int(Kind::TwoBoneIK) == Move_Reach &&
              int(Kind::Limit) == Move_Limit && int(Kind::FullBodyIK) == Move_Body && int(Kind::AngularLimit) == Move_LimitTurn &&
              int(Kind::SurfaceLocomotion) == Move_Walk);
} // namespace

std::shared_ptr<const Skeleton> skeletonOf(const Model& m) {
    auto out = std::make_shared<Skeleton>();
    for (const Node& n : m.nodes) out->parents.push_back(n.parent);
    out->order = m.order;
    return out;
}

std::vector<MoveParts> readRig(const Model& m, const std::shared_ptr<const Skeleton>& skeleton, const Json& j, const AnimationParameters& p, bool walks) {
    Reader to{m, p, skeleton, {}};
    if (walks) to.out.emplace_back();
    Pose bind;
    bindPose(m, bind);
    const ThreadMemory memory;
    const std::string settings = j.dump(-1);
    if (nemi_fdg_rig_read(
            given(settings), walks, {[](void* x, fl_str name) { return reader(x).model.findNode(text(name)); }, &to},
            {[](void* x, fl_str name) { return reader(x).parameters.values.count(text(name)) != 0; }, &to},
            {[](void* x, fl_str name) { return reader(x).parameters.vectors.count(text(name)) != 0; }, &to}, rows(bind), whole(skeleton->parents),
            whole(skeleton->order),
            {[](void* x, RigMove move, fl_str weight, fl_str place, fl_str angles, fl_str size, fl_str target, fl_str pole) {
                 reader(x).walk = nullptr;
                 reader(x).out.push_back({move, text(weight), text(place), text(angles), text(size), text(target), text(pole), nullptr, nullptr});
             }, &to},
            {takeBody, &to}, {[](void* x, BodyJoint joint) { reader(x).body->joints.push_back(joint); }, &to},
            {[](void* x, BodyWish wish, fl_str target, fl_str angles, fl_str weight) {
                 reader(x).body->wishes.push_back(wish);
                 reader(x).body->names.push_back({text(target), text(angles), text(weight)});
             }, &to},
            {takeWalk, &to},
            {[](void* x, WalkLeg leg, fl_str on) {
                 reader(x).walk->legs.push_back(leg);
                 reader(x).walk->on.push_back(text(on));
             }, &to},
            {[](void* x, TouchRules rules) { reader(x).touches->rules = rules; }, &to},
            {[](void* x, TouchFoot foot, fl_str plant) {
                 reader(x).touches->feet.push_back(foot);
                 reader(x).touches->plants.push_back(text(plant));
             }, &to},
            {[](void* x, TouchRod rod) { reader(x).touches->rods.push_back(rod); }, &to},
            {[](void* x, TouchThing thing, fl_str place) {
                 reader(x).touches->things.push_back(thing);
                 reader(x).touches->places.push_back(text(place));
             }, &to},
            {[](void* x, TouchMass mass) { reader(x).touches->masses.push_back(mass); }, &to}) != 0)
        throw std::runtime_error(nemi_fdg_error());
    return std::move(to.out);
}

struct AnimationRig::Moves {
    std::vector<MoveParts> all;
    std::shared_ptr<const Skeleton> skeleton;
};

std::shared_ptr<const AnimationRig> AnimationRig::compile(const Model& m, const Json& j, const AnimationParameters& p) {
    auto result = std::make_shared<AnimationRig>();
    auto moves = std::make_shared<Moves>();
    moves->skeleton = skeletonOf(m);
    moves->all = readRig(m, moves->skeleton, j, p, false);
    for (const MoveParts& from : moves->all) {
        Unit u;
        u.kind = Kind(from.move.move);
        if (from.body) u.fullBody = std::make_shared<FullBodyIK>(from.body);
        if (from.walk) u.locomotion = std::make_shared<SurfaceLocomotion>(from.walk);
        u.weight = from.move.weight;
        u.weightParameter = from.weight;
        u.translation = from.place;
        u.rotation = from.angles;
        u.scale = from.size;
        u.target = from.target;
        u.pole = from.pole;
        result->units_.push_back(std::move(u));
    }
    result->moves_ = std::move(moves);
    return result;
}

void AnimationRig::execute(const Model& m, const AnimationParameters& p, Pose& pose, std::vector<mat4>& world, AnimationRigState* state) const {
    if (!moves_ || pose.size() != m.nodes.size() || pose.size() != moves_->skeleton->parents.size()) return;
    AnimationRigState temporary;
    if (!state) state = &temporary;
    state->contacts.resize(units_.size());
    state->locomotion.resize(units_.size());
    const float dt = state->pendingTime;
    state->pendingTime = 0;
    world.resize(pose.size());
    std::vector<RigMove> moves; // the ones since the last body: one call does them all
    const auto play = [&] {
        if (moves.empty()) return;
        nemi_fdg_rig_move(items(std::span(moves)), rows(pose), whole(moves_->skeleton->parents), whole(moves_->skeleton->order), items(std::span(world)));
        moves.clear();
    };
    for (size_t i = 0; i < units_.size(); ++i) {
        const Unit& u = units_[i];
        float weight = u.weight;
        const auto w = p.values.find(u.weightParameter);
        if (w != p.values.end() && std::isfinite(w->second)) weight = std::clamp(w->second, 0.f, 1.f);
        if (weight <= 0) {
            state->contacts[i].reset();
            state->locomotion[i].reset();
            continue;
        }
        if (u.locomotion || u.fullBody) {
            play();
            if (u.locomotion) u.locomotion->solve(m, p, pose, dt, state->locomotion[i], weight);
            else u.fullBody->solve(m, p, pose, weight, &state->contacts[i]);
            continue;
        }
        RigMove move = moves_->all[i].move;
        move.weight = weight;
        move.target = vectorOf(p, u.target, {});
        move.pole = vectorOf(p, u.pole, {0, 0, 1});
        move.place = vectorOf(p, u.translation, move.place);
        move.angles = vectorOf(p, u.rotation, move.angles);
        move.size = vectorOf(p, u.scale, move.size);
        moves.push_back(move);
    }
    play();
}
} // namespace nemi::render
