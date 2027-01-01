#include "AnimationGraph.h"
#include "AnimationRig.h"
#include "FullBodyIK.h"
#include "AnimationMotion.h"
#include "AnimationController.h"
#include "PoseCalls.h"
#include <algorithm>
#include <cmath>
#include <exception>
#include <functional>
#include <limits>
#include <stdexcept>

// Graphs are in Fledge: engine/fledge/graph_settings.fdg reads them, graph.fdg has their clocks and transitions, pose.fdg their mixes. Here is
// what goes through the nodes, since operations, traits and the parameters by name belong to the host.
namespace nemi::render {
// A node has at most one subgraph, motion search, or layer controller.
// Exclusive ownership makes copies independent even several subgraphs deep.
struct GraphNodePlayback {
    struct Trait {
        std::vector<float> data;
        bool enabled = true;
        std::optional<AnimationRigState> rig;
    };
    std::vector<Trait> traits;
    std::unique_ptr<AnimationGraphPlayback> child;
    std::unique_ptr<MotionPlayback> motion;
    std::unique_ptr<ControllerPlayback> controller;
    std::unique_ptr<AnimationRigState> rig;

    GraphNodePlayback() = default;
    GraphNodePlayback(GraphNodePlayback&&) noexcept = default;
    GraphNodePlayback& operator=(GraphNodePlayback&&) noexcept = default;
    GraphNodePlayback(const GraphNodePlayback& other)
        : traits(other.traits),
          child(other.child ? std::make_unique<AnimationGraphPlayback>(*other.child) : nullptr),
          motion(other.motion ? std::make_unique<MotionPlayback>(*other.motion) : nullptr),
          controller(other.controller ? std::make_unique<ControllerPlayback>(*other.controller) : nullptr),
          rig(other.rig ? std::make_unique<AnimationRigState>(*other.rig) : nullptr) {}
    GraphNodePlayback& operator=(const GraphNodePlayback& other) {
        if(this != &other) *this = GraphNodePlayback(other);
        return *this;
    }
};

AnimationGraphPlayback::AnimationGraphPlayback() = default;
AnimationGraphPlayback::~AnimationGraphPlayback() = default;
AnimationGraphPlayback::AnimationGraphPlayback(const AnimationGraphPlayback&) = default;
AnimationGraphPlayback& AnimationGraphPlayback::operator=(const AnimationGraphPlayback& other) {
    if (this != &other) *this = AnimationGraphPlayback(other);
    return *this;
}
AnimationGraphPlayback::AnimationGraphPlayback(AnimationGraphPlayback&&) noexcept = default;
AnimationGraphPlayback& AnimationGraphPlayback::operator=(AnimationGraphPlayback&&) noexcept = default;

std::unique_ptr<AnimationGraphInstance> AnimationGraphInstance::cloneForPreparation() const {
    auto next = std::unique_ptr<AnimationGraphInstance>(new AnimationGraphInstance(*this));
    next->playback_.executionProfile_.reset();
    return next;
}

namespace {
using Graph = AnimationGraph;
static_assert(sizeof(Graph::Transition) == sizeof(GraphWay) && offsetof(Graph::Transition, count) == offsetof(GraphWay, count) &&
              offsetof(Graph::Transition, after) == offsetof(GraphWay, after));
static_assert(sizeof(Graph::Condition) == sizeof(GraphCondition) && offsetof(Graph::Condition, value) == offsetof(GraphCondition, value) &&
              offsetof(Graph::Condition, test) == offsetof(GraphCondition, test_is));
static_assert(sizeof(Graph::ClipStep) == sizeof(GraphClip) && offsetof(Graph::ClipStep, leader) == offsetof(GraphClip, leader) &&
              offsetof(Graph::ClipStep, length) == offsetof(GraphClip, length) && offsetof(Graph::ClipStep, part) == offsetof(GraphClip, part) &&
              offsetof(Graph::ClipStep, second) == offsetof(GraphClip, second));
static_assert(int(Graph::Kind::Bind) == GraphKind_Bind && int(Graph::Kind::Additive) == GraphKind_Add && int(Graph::Kind::TwoBoneIK) == GraphKind_Reach &&
              int(Graph::Kind::Native) == GraphKind_Own && int(Graph::Kind::Stack) == GraphKind_Stack && int(Graph::Kind::Subgraph) == GraphKind_Child &&
              int(Graph::Kind::Rig) == GraphKind_Rig && int(Graph::Kind::MotionMatching) == GraphKind_Search && int(Graph::Kind::Controller) == GraphKind_Control);

float value(const AnimationParameters& p, const std::string& name, float fallback) {
    auto i = p.values.find(name);
    return i == p.values.end() || !std::isfinite(i->second) ? fallback : i->second;
}

// In a graph without shapes every pose has those of the bind pose, so only places, turns and sizes are worked on.
fl_arr_f32 shapes(const Pose& pose, bool morph) { return morph ? numbers(pose) : fl_arr_f32{}; }

void blend(Pose& a, const Pose& b, float w, const std::vector<uint8_t>& mask, bool morph) {
    nemi_fdg_pose_blend(rows(a), shapes(a, morph), rows(b), shapes(b, morph), {}, {}, w, {const_cast<uint8_t*>(mask.data()), int64_t(mask.size())});
}

void assignPose(Pose& to, const Pose& from, bool morph) {
    if (morph || to.size() != from.size()) to = from;
    else nemi_fdg_pose_rest(rows(to), rows(from));
}

bool validPose(const Pose& p, size_t size) { return p.size() == size && nemi_fdg_pose_finite(numbers(p)); }
}
bool AnimationParameters::set(const std::string& name,float v) {
    if(name.empty() || name.size()>128 || !std::isfinite(v) || std::abs(v)>1000000 || (!values.count(name)&&values.size()>=128)) return false;
    values[name]=v; return true;
}
bool AnimationParameters::set(const std::string& name,float3 v) {
    if(name.empty() || name.size()>128 || !std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z) ||
       std::max({std::abs(v.x),std::abs(v.y),std::abs(v.z)})>1000000 || (!vectors.count(name)&&vectors.size()>=128)) return false;
    vectors[name]=v; return true;
}
// Makes the graphs from the pieces that graph_settings.fdg gives. What throws in here must not go through Fledge: it is kept, and thrown again
// after the call.
struct GraphReader {
    using Node = AnimationGraph::Node;
    struct Open {
        std::shared_ptr<AnimationGraph> graph;
        const Json* settings;
        Node next; // what is known already of the node that is read
    };
    const Model& model;
    const AnimationOperations& operations;
    const AnimationTraits& traits;
    std::map<std::string, const Json*> graphs;
    std::vector<Open> open;
    std::shared_ptr<const AnimationGraph> left; // that was read last
    std::exception_ptr failure;

    static GraphReader& of(void* x) { return *static_cast<GraphReader*>(x); }
    AnimationGraph& graph() { return *open.back().graph; }
    Node& next() { return open.back().next; }
    AnimationGraph::State& state() { return graph().states_.back(); }
    const Json& settings(int node) { return (*open.back().settings)["nodes"][size_t(node)]; }
    void enter(const Json& settings) {
        open.push_back({std::make_shared<AnimationGraph>(), &settings, {}});
        graph().model_ = &model;
    }
    void leave();

    template <class R, class F> R guarded(R stopped, F&& f) {
        try {
            return f();
        } catch (...) {
            failure = std::current_exception();
            return stopped;
        }
    }
    AnimationGraph::Trait& trait(int number) {
        auto& list = next().traits;
        if (list.size() <= size_t(number)) list.resize(size_t(number) + 1);
        return list[size_t(number)];
    }

    static bool rig(void* x, int node, int number);
    static int search(void* x, int node);
    static bool controller(void* x, int node);
    static int operation(void* x, int node, fl_str name);
    static int implementation(void* x, int node, int number, fl_str name);
    static void node(void* x, GraphNode from, fl_str id, fl_str parameter, fl_str target, fl_str pole);
    static void condition(void* x, fl_str parameter, GraphTest test, float value);
    static void initial(void* x, fl_str id, int output, bool first);
};

bool GraphReader::rig(void* x, int node, int number) {
    GraphReader& r = of(x);
    return r.guarded(false, [&] {
        const Json& own = r.settings(node);
        auto made = AnimationRig::compile(r.model, (number < 0 ? own : own["traits"][size_t(number)])["units"], r.graph().defaults_);
        (number < 0 ? r.next().rig : r.trait(number).rig) = std::move(made);
        return true;
    });
}

int GraphReader::search(void* x, int node) {
    GraphReader& r = of(x);
    return r.guarded(-1, [&] {
        r.next().motion = MotionDatabase::compile(r.model, r.settings(node)["database"], r.graph().defaults_);
        return int(r.next().motion->frames.size());
    });
}

bool GraphReader::controller(void* x, int node) {
    GraphReader& r = of(x);
    return r.guarded(false, [&] {
        r.next().controller = AnimationController::compile(r.model, r.settings(node)["controller"], r.graph().defaults_);
        return true;
    });
}

int GraphReader::operation(void* x, int node, fl_str name) {
    GraphReader& r = of(x);
    return r.guarded(2, [&] {
        const auto i = r.operations.find(text(name));
        if (i == r.operations.end() || !i->second || !i->second->evaluate || i->second->stateFloats > 256) return 1;
        r.next().operation = i->second;
        r.next().config = r.settings(node)["config"];
        if (i->second->validate) i->second->validate(r.model, r.next().config);
        return 0;
    });
}

int GraphReader::implementation(void* x, int node, int number, fl_str name) {
    GraphReader& r = of(x);
    return r.guarded(2, [&] {
        const auto i = r.traits.find(text(name));
        if (i == r.traits.end() || !i->second || i->second->stateFloats > 256) return 1;
        AnimationGraph::Trait& trait = r.trait(number);
        trait.implementation = i->second;
        trait.config = r.settings(node)["traits"][size_t(number)]["config"];
        if (i->second->validate) i->second->validate(r.model, trait.config);
        return 0;
    });
}

void GraphReader::node(void* x, GraphNode from, fl_str id, fl_str parameter, fl_str target, fl_str pole) {
    GraphReader& r = of(x);
    Node& n = r.next();
    n.kind = AnimationGraph::Kind(from.kind);
    n.id = text(id);
    n.parameter = text(parameter);
    n.target = text(target);
    n.pole = text(pole);
    n.a = from.a; n.b = from.b; n.clip = from.clip;
    n.hip = from.hip; n.knee = from.knee; n.foot = from.foot;
    n.weight = from.weight; n.speed = from.speed;
    n.loop = from.loop; n.sync = from.sync;
    if (from.mask >= 0) n.mask = subtreeMask(r.model, from.mask);
    if (n.kind == AnimationGraph::Kind::Subgraph) n.subgraph = std::move(r.left);
    AnimationGraph::ClipStep& step = r.graph().clipSteps_.emplace_back();
    step.node = int(r.graph().nodes_.size());
    step.first = int(r.graph().noteTimes_.size());
    step.loop = n.loop;
    if (n.clip >= 0) step.length = r.model.clips[size_t(n.clip)].duration;
    r.graph().nodes_.push_back(std::move(n));
    n = {};
}

void GraphReader::initial(void* x, fl_str id, int output, bool first) {
    AnimationGraph& g = of(x).graph();
    if (first) g.initial_ = int(g.states_.size());
    AnimationGraph::State& s = g.states_.emplace_back();
    s.id = text(id);
    s.output = output;
}

void GraphReader::condition(void* x, fl_str parameter, GraphTest test, float value) {
    AnimationGraph::State& s = of(x).state();
    const std::string name = text(parameter);
    const size_t at = size_t(std::find(s.parameters.begin(), s.parameters.end(), name) - s.parameters.begin());
    if (at == s.parameters.size()) s.parameters.push_back(name);
    s.conditions.push_back({int(at), value, test});
    ++s.transitions.back().count;
}

void GraphReader::leave() {
    AnimationGraph& g = graph();
    const auto contacts = [](const auto& rig) {
        return rig && std::any_of(rig->units().begin(), rig->units().end(),
                                  [](const auto& unit) { return unit.locomotion || (unit.fullBody && unit.fullBody->contacts()); });
    };
    g.morphFree_ = true;
    for (const auto& clip : model.clips)
        for (const auto& ch : clip.channels) g.morphFree_ = g.morphFree_ && ch.path != AnimChannel::Weights;
    for (const Node& n : g.nodes_) {
        if (n.operation || n.controller || (n.subgraph && !n.subgraph->morphFree())) g.morphFree_ = false;
        if ((n.subgraph && n.subgraph->hasContacts()) || contacts(n.rig)) g.contacts_ = true;
        for (const auto& t : n.traits) {
            if (t.implementation) g.morphFree_ = false;
            if (contacts(t.rig)) g.contacts_ = true;
        }
    }
    left = std::move(open.back().graph);
    open.pop_back();
}

std::shared_ptr<const AnimationGraph> AnimationGraph::compile(const Model& m, const Json& j, const AnimationOperations& operations,
                                                              const AnimationTraits& traits, const AnimationGraphs& graphs) {
    GraphReader r{m, operations, traits, {}, {}, {}, {}};
    Json more = Json::object();
    for (const auto& [id, definition] : graphs) {
        more.set(id, definition);
        r.graphs[id] = &definition;
    }
    for (const auto& [id, definition] : j["graphs"].members()) r.graphs[id] = &definition;
    r.enter(j);
    std::vector<int> parents;
    for (const auto& n : m.nodes) parents.push_back(n.parent);
    const std::string settings = j.dump(-1), others = more.dump(-1);
    const ThreadMemory memory;
    const int refused = nemi_fdg_graph_read(
        given(settings), given(others), {[](void* x, fl_str name) { return GraphReader::of(x).model.findNode(text(name)); }, &r},
        {[](void* x, fl_str name) { return GraphReader::of(x).model.findClip(text(name)); }, &r},
        {[](void* x, int clip) { return GraphReader::of(x).model.clips[size_t(clip)].duration; }, &r}, whole(parents),
        {[](void* x, fl_str name, float v) { return GraphReader::of(x).graph().defaults_.set(text(name), v); }, &r},
        {[](void* x, fl_str name, vec3 v) { return GraphReader::of(x).graph().defaults_.set(text(name), float3{v.x, v.y, v.z}); }, &r},
        {[](void* x, fl_str name) { return GraphReader::of(x).graph().defaults_.values.count(text(name)) != 0; }, &r},
        {[](void* x, fl_str name) { return GraphReader::of(x).graph().defaults_.vectors.count(text(name)) != 0; }, &r},
        {[](void* x, fl_str name) {
             const AnimationParameters& of = GraphReader::of(x).left->defaults();
             return of.values.count(text(name)) ? 1 : of.vectors.count(text(name)) ? 2 : 0;
         }, &r},
        {GraphReader::rig, &r}, {GraphReader::search, &r}, {GraphReader::controller, &r}, {GraphReader::operation, &r}, {GraphReader::implementation, &r},
        {[](void* x, fl_str name) { GraphReader::of(x).enter(*GraphReader::of(x).graphs.at(text(name))); }, &r},
        {[](void* x) { GraphReader::of(x).leave(); }, &r}, {GraphReader::node, &r},
        {[](void* x, float time, fl_str name) {
             AnimationGraph& g = GraphReader::of(x).graph();
             g.nodes_.back().notifies.push_back(text(name));
             g.noteTimes_.push_back(time);
             ++g.clipSteps_.back().count;
         }, &r},
        {[](void* x, fl_str child, fl_str own) { GraphReader::of(x).graph().nodes_.back().bindings[text(child)] = text(own); }, &r},
        {GraphReader::initial, &r}, {[](void* x, int node) { GraphReader::of(x).state().program.push_back(node); }, &r},
        {[](void* x, int to, float fade, float after) {
             State& s = GraphReader::of(x).state();
             s.transitions.push_back({to, int(s.conditions.size()), 0, fade, after});
         }, &r},
        {GraphReader::condition, &r});
    if (r.failure) std::rethrow_exception(r.failure);
    if (refused) throw std::runtime_error(nemi_fdg_error());
    r.leave();
    return r.left;
}
void AnimationGraphInstance::reset(AnimationGraphPlayback& playback, std::shared_ptr<const AnimationGraph> g) {
    playback.executionProfile_.reset();
    playback.graph_ = std::move(g);
    playback.parameters_ = {};
    playback.healthy_ = true;
    playback.error_.clear();
    playback.state_ = 0;
    playback.time_ = playback.fadeTime_ = playback.fadeDuration_ = 0;
    playback.source_.clear();
    playback.last_.clear();
    playback.bind_.clear();
    playback.poses_.clear();
    playback.nativeState_.clear();
    playback.world_.clear();
    playback.clocks_.clear();
    playback.notifies_.clear();
    playback.nodes_.clear();
    if (!playback.graph_)
        return;
    playback.parameters_ = playback.graph_->defaults();
    playback.state_ = playback.graph_->initial();
    bindPose(*playback.graph_->model(), playback.bind_);
    playback.poses_.resize(playback.graph_->nodes().size(), playback.bind_);
    playback.nativeState_.resize(playback.poses_.size());
    playback.clocks_.resize(playback.poses_.size());
    playback.last_ = playback.bind_;
    playback.clipSteps_ = playback.graph_->clipSteps();
    playback.pending_.clear();
    for (size_t i = 0; i < playback.poses_.size(); ++i)
        if (playback.graph_->nodes()[i].operation)
            playback.nativeState_[i].resize(playback.graph_->nodes()[i].operation->stateFloats);
    resetNodes(playback);
}
void AnimationGraphInstance::resetNodes(AnimationGraphPlayback& playback) {
    playback.nodes_.resize(playback.graph_->nodes().size());
    for (size_t i = 0; i < playback.nodes_.size(); ++i) {
        const auto& node = playback.graph_->nodes()[i];
        auto& state = playback.nodes_[i];
        if (node.rig)
            state.rig = std::make_unique<AnimationRigState>();
        if (node.subgraph) {
            if (!state.child)
                state.child = std::make_unique<AnimationGraphPlayback>();
            reset(*state.child, node.subgraph);
        }
        if (node.motion) {
            if (!state.motion)
                state.motion = std::make_unique<MotionPlayback>();
            MotionPlayer::reset(*state.motion, node.motion);
        }
        if (node.controller) {
            if (!state.controller)
                state.controller = std::make_unique<ControllerPlayback>();
            AnimationControllerPlayer::reset(*state.controller, node.controller);
        }
        state.traits.clear();
        for (const auto& trait : node.traits) {
            auto& entry = state.traits.emplace_back();
            if (trait.implementation)
                entry.data.resize(trait.implementation->stateFloats);
            if (trait.rig)
                entry.rig.emplace();
        }
    }
}
void AnimationGraphInstance::bindChild(AnimationGraphPlayback& playback, size_t i) {
    auto& child = *playback.nodes_[i].child;
    child.parameters().environment = playback.parameters_.environment;
    for (const auto& [to, from] : playback.graph_->nodes()[i].bindings) {
        auto scalar = playback.parameters_.values.find(from);
        auto vector = playback.parameters_.vectors.find(from);
        if (child.graph()->defaults().values.count(to) && scalar != playback.parameters_.values.end())
            child.parameters().set(to, scalar->second);
        else if (vector != playback.parameters_.vectors.end())
            child.parameters().set(to, vector->second);
    }
}
AnimationGraphPlayback* AnimationGraphInstance::child(AnimationGraphPlayback& playback, const std::string& name) {
    if (playback.graph_)
        for (size_t i = 0; i < playback.nodes_.size(); ++i)
            if (playback.graph_->nodes()[i].id == name)
                return playback.nodes_[i].child.get();
    return nullptr;
}
const ControllerPlayback* AnimationGraphInstance::controller(const AnimationGraphPlayback& playback,
                                                             const std::string& name) {
    if (playback.graph_)
        for (size_t i = 0; i < playback.nodes_.size(); ++i)
            if (playback.graph_->nodes()[i].id == name)
                return playback.nodes_[i].controller.get();
    return nullptr;
}
const MotionPlayback* AnimationGraphInstance::motion(const AnimationGraphPlayback& playback, const std::string& name) {
    if (playback.graph_)
        for (size_t i = 0; i < playback.nodes_.size(); ++i)
            if (playback.graph_->nodes()[i].id == name)
                return playback.nodes_[i].motion.get();
    return nullptr;
}
bool AnimationGraphInstance::hasContacts(const AnimationGraphPlayback& playback) {
    return playback.graph_ && playback.graph_->hasContacts();
}
AnimationContactReport AnimationGraphInstance::contactReport(const AnimationGraphPlayback& playback) {
    AnimationContactReport result;
    if (!playback.graph_ || playback.last_.empty())
        return result;
    std::vector<mat4> world;
    worldMatrices(*playback.graph_->model(), playback.last_, world);
    auto add = [&](const AnimationContactReport& r) {
        result.supports += r.supports;
        result.collisions += r.collisions;
        result.penetration = std::max(result.penetration, r.penetration);
        result.balanceError = std::max(result.balanceError, r.balanceError);
        result.supportError = std::max(result.supportError, r.supportError);
    };
    auto rig = [&](const AnimationRig& r, const AnimationRigState* state) {
        if (!state)
            return;
        for (size_t i = 0; i < r.units().size() && i < state->contacts.size(); ++i) {
            auto& u = r.units()[i];
            if (u.fullBody && u.fullBody->contacts())
                add(u.fullBody->contacts()->report(*playback.graph_->model(), playback.parameters_, playback.last_,
                                                   world, state->contacts[i]));
        }
    };
    for (int index : playback.graph_->states()[size_t(playback.state_)].program) {
        size_t i = size_t(index);
        const auto& n = playback.graph_->nodes()[i];
        if (n.rig)
            rig(*n.rig, playback.nodes_[i].rig.get());
        for (size_t t = 0; t < n.traits.size(); ++t)
            if (n.traits[t].rig && playback.nodes_[i].traits[t].enabled)
                rig(*n.traits[t].rig, playback.nodes_[i].traits[t].rig ? &*playback.nodes_[i].traits[t].rig : nullptr);
        if (playback.nodes_[i].child)
            add(AnimationGraphInstance::contactReport(*playback.nodes_[i].child));
    }
    result.supported = result.supports > 0;
    result.stable =
        result.supported && result.supportError < .005f && result.penetration < .005f && result.balanceError < .005f;
    return result;
}
SurfaceLocomotionReport AnimationGraphInstance::locomotionReport(const AnimationGraphPlayback& playback) {
    if (!playback.graph_)
        return {};
    for (int index : playback.graph_->states()[size_t(playback.state_)].program) {
        size_t i = size_t(index);
        if (playback.nodes_[i].rig)
            for (auto& s : playback.nodes_[i].rig->locomotion)
                if (s.report.active)
                    return s.report;
        for (auto& t : playback.nodes_[i].traits)
            if (t.enabled && t.rig)
                for (auto& s : t.rig->locomotion)
                    if (s.report.active)
                        return s.report;
        if (playback.nodes_[i].child) {
            auto r = AnimationGraphInstance::locomotionReport(*playback.nodes_[i].child);
            if (r.active)
                return r;
        }
    }
    return {};
}
void AnimationGraphInstance::traitFailure(AnimationGraphPlayback& playback, size_t i, size_t t) {
    playback.nodes_[i].traits[t].enabled = false;
    playback.healthy_ = false;
    playback.error_ = "trait failed at node '" + playback.graph_->nodes()[i].id + "'";
}
const std::string& AnimationGraphInstance::state(const AnimationGraphPlayback& playback) {
    static const std::string empty;
    return playback.graph_?playback.graph_->states()[size_t(playback.state_)].id:empty;
}
// Stage 40: preserve presentation time only when the compiled graph has no
// mutable CPU simulation state other than its state timer and clip clocks.
// This snapshot contains no GPU handles, Model pointers, poses or callbacks.
std::optional<AnimationGraphInstance::PreviewClockSnapshot>
AnimationGraphInstance::snapshotPreviewClocks(const AnimationGraphPlayback& playback) {
    if (!playback.graph_ || !playback.healthy_ || !std::isfinite(playback.time_) || playback.time_ < 0 ||
        (playback.fadeDuration_ > 0 && playback.fadeTime_ < playback.fadeDuration_))
        return std::nullopt;
    const Model* model = playback.graph_->model();
    if (!model || playback.clocks_.size() != playback.graph_->nodes().size()) return std::nullopt;
    PreviewClockSnapshot snapshot;
    snapshot.state = state(playback);
    snapshot.stateTime = playback.time_;
    for (const auto& st : playback.graph_->states()) snapshot.stateIds.push_back(st.id);
    for (const auto& bone : model->nodes)
        snapshot.skeleton.emplace_back(bone.name, bone.parent);
    for (size_t i = 0; i < playback.graph_->nodes().size(); ++i) {
        const auto& n = playback.graph_->nodes()[i];
        // No hidden state: native operations, traits, rigs, controllers,
        // subgraphs and motion matching have additional mutable state.
        switch (n.kind) {
        case AnimationGraph::Kind::Bind:
        case AnimationGraph::Kind::Clip:
        case AnimationGraph::Kind::Blend:
        case AnimationGraph::Kind::Additive:
        case AnimationGraph::Kind::TwoBoneIK: break;
        default: return std::nullopt;
        }
        if (!n.traits.empty() || n.operation || n.subgraph || n.rig ||
            n.motion || n.controller) return std::nullopt;
        snapshot.nodeKinds.emplace_back(n.id, n.kind);
        if (n.kind != AnimationGraph::Kind::Clip) continue;
        if (n.clip < 0 || size_t(n.clip) >= model->clips.size()) return std::nullopt;
        const auto& clip = model->clips[size_t(n.clip)];
        const double clock = playback.clocks_[i].time, duration = double(clip.duration);
        if (!std::isfinite(clock) || !std::isfinite(duration) || duration < 0 ||
            clock < 0 || clock > duration + 1e-4) return std::nullopt;
        snapshot.clips.push_back({n.id, clip.name, duration, clock, n.loop});
    }
    return snapshot;
}
bool AnimationGraphInstance::restorePreviewClocks(AnimationGraphPlayback& playback, const PreviewClockSnapshot& snapshot) {
    // Validate ALL state and model layout before mutating the live instance.
    // The caller must also verify the full authored graph program key.
    const auto current = snapshotPreviewClocks(playback);
    if (!current || current->skeleton != snapshot.skeleton ||
        current->stateIds != snapshot.stateIds ||
        current->nodeKinds != snapshot.nodeKinds ||
        current->clips.size() != snapshot.clips.size() ||
        !std::isfinite(snapshot.stateTime) || snapshot.stateTime < 0 ||
        snapshot.stateTime > 1000000.f) return false;
    int nextState = -1;
    for (size_t i = 0; i < current->stateIds.size(); ++i)
        if (current->stateIds[i] == snapshot.state) {
            nextState = int(i); break;
        }
    if (nextState < 0) return false;
    for (size_t i = 0; i < current->clips.size(); ++i) {
        const auto& a = current->clips[i];
        const auto& b = snapshot.clips[i];
        if (a.nodeId != b.nodeId || a.clipName != b.clipName ||
            a.loop != b.loop || std::abs(a.duration - b.duration) > 1e-4 ||
            !std::isfinite(b.clock) || b.clock < 0 ||
            b.clock > a.duration + 1e-4) return false;
    }
    playback.state_ = nextState;
    playback.time_ = snapshot.stateTime;
    playback.fadeTime_ = playback.fadeDuration_ = 0;
    playback.source_.clear();
    size_t clipIndex = 0;
    for (size_t i = 0; i < playback.graph_->nodes().size(); ++i)
        if (playback.graph_->nodes()[i].kind == AnimationGraph::Kind::Clip)
            playback.clocks_[i].time = snapshot.clips[clipIndex++].clock;
    return true;
}
AnimationGraphInstance::PlaybackSnapshot
AnimationGraphInstance::snapshotPlayback(const AnimationGraphPlayback& playback) {
    PlaybackSnapshot out;
    if(!playback.graph_ || !playback.healthy_)return out;
    out.state=state(playback);
    out.stateTime=playback.time_;
    out.clips.reserve(playback.graph_->nodes().size());
    for(size_t i=0;i<playback.graph_->nodes().size();++i) {
        const auto& node=playback.graph_->nodes()[i];
        if(node.kind!=AnimationGraph::Kind::Clip || node.clip<0 ||
           size_t(node.clip)>=playback.graph_->model()->clips.size())continue;
        const auto& clip=playback.graph_->model()->clips[size_t(node.clip)];
        if(!(clip.duration>0.f) || !std::isfinite(clip.duration) ||
           !std::isfinite(playback.clocks_[i].time))continue;
        out.clips.push_back({node.id,clip.name,
            std::clamp(float(playback.clocks_[i].time/double(clip.duration)),0.f,1.f),
            node.loop});
    }
    return out;
}

bool AnimationGraphInstance::restorePlayback(AnimationGraphPlayback& playback, const PlaybackSnapshot& snapshot) {
    if(!playback.graph_ || snapshot.state.empty() ||
       !std::isfinite(snapshot.stateTime) || snapshot.stateTime<0.f)return false;
    size_t targetState=playback.graph_->states().size();
    for(size_t i=0;i<playback.graph_->states().size();++i)
        if(playback.graph_->states()[i].id==snapshot.state) {
            targetState=i;
            break;
        }
    if(targetState>=playback.graph_->states().size())return false;
    std::vector<std::pair<size_t,double>> matched;
    matched.reserve(snapshot.clips.size());
    for(size_t i=0;i<playback.graph_->nodes().size();++i) {
        const auto& node=playback.graph_->nodes()[i];
        if(node.kind!=AnimationGraph::Kind::Clip || node.clip<0 ||
           size_t(node.clip)>=playback.graph_->model()->clips.size())continue;
        const auto& clip=playback.graph_->model()->clips[size_t(node.clip)];
        if(!(clip.duration>0.f) || !std::isfinite(clip.duration))continue;
        const auto prev=std::find_if(snapshot.clips.begin(),snapshot.clips.end(),
            [&](const PlaybackSnapshot::Clip& candidate) {
                return candidate.node==node.id && candidate.clip==clip.name &&
                       candidate.loop==node.loop &&
                       std::isfinite(candidate.phase) && candidate.phase>=0.f &&
                       candidate.phase<=1.f;
            });
        if(prev==snapshot.clips.end())continue;
        const double seconds=std::clamp(double(prev->phase),0.,
                              node.loop?0.999999:1.)*double(clip.duration);
        matched.emplace_back(i,seconds);
    }
    // A graph with entirely renamed/removed clips must restart, not
    // accidentally restore only its state clock.
    if(!snapshot.clips.empty() && matched.empty())return false;
    // The previous source's poses, native state, events and contact caches
    // remain discarded. Only the current named state and clip phases survive.
    playback.state_=int(targetState);
    playback.time_=std::clamp(snapshot.stateTime,0.f,1000000.f);
    playback.fadeTime_=playback.fadeDuration_=0.f;
    playback.notifies_.clear();
    for(const auto& [i,seconds]:matched)
        playback.clocks_[i]={seconds,seconds,false}; // do not synthesize time-zero notify on reload
    return true;
}
bool AnimationGraphInstance::rebindPlayback(AnimationGraphPlayback& playback,
        std::shared_ptr<const AnimationGraph> nextGraph) {
    if(playback.graph_.get()==nextGraph.get())return bool(playback.graph_);
    // A pure playback snapshot contains only names, phases and a scalar
    // state clock. Never retain a pointer into an unloaded source Model.
    const bool previousValid=bool(playback.graph_) && playback.healthy_;
    const auto old=previousValid?snapshotPlayback(playback):PlaybackSnapshot{};
    reset(playback, std::move(nextGraph));
    return previousValid && restorePlayback(playback, old);
}
std::optional<float> AnimationGraphInstance::clipTime(const AnimationGraphPlayback& playback, const std::string& node) {
    if(!playback.graph_)return std::nullopt;
    for(size_t i=0;i<playback.graph_->nodes().size();++i)
        if(playback.graph_->nodes()[i].id==node &&
           playback.graph_->nodes()[i].kind==AnimationGraph::Kind::Clip)
            return float(playback.clocks_[i].time);
    return std::nullopt;
}
bool AnimationGraphInstance::seekClipNode(AnimationGraphPlayback& playback, const std::string& node,float seconds) {
    if(!playback.graph_ || !std::isfinite(seconds) || seconds<0.f)return false;
    for(size_t i=0;i<playback.graph_->nodes().size();++i) {
        const auto& n=playback.graph_->nodes()[i];
        if(n.id!=node || n.kind!=AnimationGraph::Kind::Clip)continue;
        const float duration=playback.graph_->model()->clips[size_t(n.clip)].duration;
        if(duration<=0.f)return false;
        const double time=n.loop?nemi_fdg_graph_in_round(double(seconds),duration):
            std::min(double(seconds),double(duration));
        playback.clocks_[i]={time,time,false}; // never generate phantom time-zero notifies
        return true;
    }
    return false;
}
bool AnimationGraphInstance::copyExecutionProfileFrom(AnimationGraphPlayback& playback, const AnimationGraphPlayback& published) {
    if(!playback.graph_||playback.graph_!=published.graph_||!published.executionProfile_)return false;
    if(&playback==&published)return true;
    playback.executionProfile_.emplace(*published.executionProfile_);
    return true;
}
void AnimationGraphInstance::enableExecutionProfile(AnimationGraphPlayback& playback, bool enabled) {
    if(!enabled){playback.executionProfile_.reset();return;}
    if(!playback.graph_)throw std::logic_error("execution profile requires a compiled graph");
    playback.executionProfile_.emplace(playback.graph_->nodes().size());
}
Json AnimationGraphInstance::executionProfileReport(const AnimationGraphPlayback& playback) {
    Json r=Json::object();r.set("available",Json::fromBool(bool(playback.executionProfile_)));
    if(!playback.executionProfile_||!playback.graph_)return r;
    r.set("scope",Json::string("root-node-inclusive-cpu-scopes"));
    const char* phases[]={"sync","update","evaluate"};
    Json rows=Json::array(),events=Json::array();
    for(size_t i=0;i<playback.executionProfile_->nodes().size();++i){
        Json row=Json::object();row.set("node",Json::string(playback.graph_->nodes()[i].id));
        for(size_t p=0;p<3;++p){
            const auto& c=playback.executionProfile_->nodes()[i][p];Json value=Json::object();
            value.set("calls",Json::string(std::to_string(c.calls)));
            value.set("totalUs",Json::number(c.totalUs,3));value.set("maxUs",Json::number(c.maxUs,3));
            row.set(phases[p],value);
        }
        rows.push(row);
    }
    for(const auto& e:playback.executionProfile_->events()){
        Json row=Json::object();row.set("node",Json::string(playback.graph_->nodes()[e.node].id));
        row.set("phase",Json::string(phases[size_t(e.phase)]));
        row.set("startUs",Json::number(e.startUs,3));row.set("durationUs",Json::number(e.durationUs,3));
        events.push(row);
    }
    r.set("nodes",rows);r.set("events",events);
    r.set("droppedEvents",Json::string(std::to_string(playback.executionProfile_->droppedEvents())));
    r.set("note",Json::string("Inclusive CPU wall-clock scopes. Subgraphs/rigs are included in parent node time; sync, transition and final pose work outside scopes is not fully attributed. Trace stores only the latest explicitly begun interval; instrumentation overhead is included."));
    return r;
}
void AnimationGraphInstance::stepClips(AnimationGraphPlayback& playback, float dt) {
    auto& steps = playback.pending_;
    if (steps.empty()) return;
    constexpr size_t kNotifyLimit = 1024;
    GraphTold told[kNotifyLimit];
    const size_t before = playback.notifies_.size();
    const int count = nemi_fdg_graph_go_on(items(std::span(steps)), items(std::span(playback.clocks_)), view(playback.graph_->noteTimes()), dt,
                                           {told, int64_t(before < kNotifyLimit ? kNotifyLimit - before : 0)});
    for (int i = 0; i < count; ++i) {
        const AnimationGraph::Node& n = playback.graph_->nodes()[size_t(steps[size_t(told[i].clip)].node)];
        playback.notifies_.push_back({n.id, n.notifies[size_t(told[i].note)], told[i].part, told[i].round});
    }
    if (playback.notifies_.size() >= kNotifyLimit &&
        std::any_of(steps.begin(), steps.end(), [](const auto& s) { return s.count > 0 && s.length > 0; })) {
        playback.healthy_ = false;
        playback.error_ = "animation notify budget exceeded";
    }
    steps.clear();
}
void AnimationGraphInstance::update(AnimationGraphPlayback& playback, float dt) {
    playback.notifies_.clear();
    if (!playback.graph_ || !std::isfinite(dt) || dt < 0)
        return;
    const SmallMemory memory;
    dt = std::min(dt, 1.f); // bound work and clocks after a suspended host resumes
    playback.time_ = std::min(playback.time_ + dt, 1000000.f);
    playback.fadeTime_ += dt;
    // Sync groups: a synced blend drives both clips at the weight-blended
    // cycle rate; the later clip follows the earlier clip's normalized phase.
    const auto& program = playback.graph_->states()[size_t(playback.state_)].program;
    for (int instruction : program) {
        const auto& n = playback.graph_->nodes()[size_t(instruction)];
        if (n.kind == AnimationGraph::Kind::Clip) {
            playback.clipSteps_[size_t(instruction)].pair = false;
            playback.clipSteps_[size_t(instruction)].leader = -1;
        }
        if (!n.sync)
            continue;
        graph_profile::Scope timing(playback.executionProfile_ ? &*playback.executionProfile_ : nullptr,
                                    size_t(instruction), graph_profile::Phase::Sync);
        const float part = value(playback.parameters_, n.parameter, n.weight);
        const auto pair = [&](int own, int other, bool second) {
            const auto& of = playback.graph_->nodes()[size_t(own)];
            auto& step = playback.clipSteps_[size_t(own)];
            step.pair = true;
            step.second = second;
            step.part = part;
            step.speed = playback.clipSteps_[size_t(other)].otherSpeed = value(playback.parameters_, of.parameter, of.speed);
            step.otherLength = playback.clipSteps_[size_t(other)].length;
            if (own > other) step.leader = other;
        };
        pair(n.a, n.b, false);
        pair(n.b, n.a, true);
    }
    for (int instruction : program) {
        const size_t i = size_t(instruction);
        const auto& n = playback.graph_->nodes()[i];
        graph_profile::Scope timing(playback.executionProfile_ ? &*playback.executionProfile_ : nullptr, i,
                                    graph_profile::Phase::Update);
        if (n.kind == AnimationGraph::Kind::Clip) {
            auto& step = playback.clipSteps_[i];
            if (!step.pair) step.speed = value(playback.parameters_, n.parameter, n.speed);
            playback.pending_.push_back(step);
            if (playback.executionProfile_) stepClips(playback, dt);
            continue;
        }
        if (n.subgraph || !n.traits.empty()) stepClips(playback, dt); // what those tell or refuse comes after what the clips before them do
        if (playback.nodes_[i].rig)
            playback.nodes_[i].rig->pendingTime = std::min(.1f, playback.nodes_[i].rig->pendingTime + dt);
        for (auto& t : playback.nodes_[i].traits)
            if (t.enabled && t.rig)
                t.rig->pendingTime = std::min(.1f, t.rig->pendingTime + dt);
        for (size_t t = n.traits.size(); t-- > 0;) {
            auto& st = playback.nodes_[i].traits[t];
            const auto& op = n.traits[t].implementation;
            if (st.enabled && op && op->preUpdate &&
                !op->preUpdate(n.traits[t].config, playback.parameters_, dt, st.data))
                traitFailure(playback, i, t);
        }
        if (playback.nodes_[i].child) {
            bindChild(playback, i);
            AnimationGraphInstance::update(*playback.nodes_[i].child, dt);
            for (const auto& notify : playback.nodes_[i].child->notifies())
                playback.notifies_.push_back({n.id + "/" + notify.node, notify.name, notify.framePhase, notify.cycle});
            if (!playback.nodes_[i].child->healthy()) {
                playback.healthy_ = false;
                playback.error_ = playback.nodes_[i].child->error();
            }
        }
        if (playback.nodes_[i].motion)
            MotionPlayer::update(*playback.nodes_[i].motion, dt, playback.parameters_);
        if (playback.nodes_[i].controller)
            AnimationControllerPlayer::update(*playback.nodes_[i].controller, dt, playback.parameters_);
        if (n.operation && n.operation->update)
            n.operation->update(n.config, playback.parameters_, dt, playback.nativeState_[i]);
        for (size_t t = 0; t < n.traits.size(); ++t) {
            auto& st = playback.nodes_[i].traits[t];
            const auto& op = n.traits[t].implementation;
            if (st.enabled && op && op->postUpdate &&
                !op->postUpdate(n.traits[t].config, playback.parameters_, dt, st.data))
                traitFailure(playback, i, t);
        }
    }
    stepClips(playback, dt);
    std::stable_sort(
        playback.notifies_.begin(), playback.notifies_.end(),
        [](const AnimationGraphNotify& a, const AnimationGraphNotify& b) { return a.framePhase < b.framePhase; });
    const auto& state = playback.graph_->states()[size_t(playback.state_)];
    if (state.transitions.empty()) return;
    playback.values_.clear();
    for (const std::string& name : state.parameters) playback.values_.push_back(value(playback.parameters_, name, 0));
    const int way = nemi_fdg_graph_open_way(items(std::span(state.transitions)), items(std::span(state.conditions)), view(playback.values_), playback.time_);
    if (way >= 0) {
        const auto& t = state.transitions[size_t(way)];
        evaluate(playback, playback.last_);
        playback.source_ = playback.last_;
        playback.state_ = t.to;
        playback.time_ = 0;
        playback.fadeTime_ = 0;
        playback.fadeDuration_ = t.fade;
        std::fill(playback.clocks_.begin(), playback.clocks_.end(), AnimationGraphPlayback::Clock{});
        for (auto& storage : playback.nativeState_)
            std::fill(storage.begin(), storage.end(), 0);
        resetNodes(playback);
    }
}
void AnimationGraphInstance::evaluateCurrent(AnimationGraphPlayback& playback, Pose& result) {
    const auto& nodes = playback.graph_->nodes();
    const auto& model = *playback.graph_->model();
    const auto& state = playback.graph_->states()[size_t(playback.state_)];
    const int output = state.output;
    const bool morph = !playback.graph_->morphFree();
    for (int instruction : state.program) {
        const size_t i = size_t(instruction);
        const auto& n = nodes[i];
        auto& p = playback.poses_[i];
        graph_profile::Scope timing(playback.executionProfile_ ? &*playback.executionProfile_ : nullptr, i,
                                    graph_profile::Phase::Evaluate);
        float w = std::clamp(value(playback.parameters_, n.parameter, n.weight), 0.f, 1.f);
        if (n.kind == AnimationGraph::Kind::Subgraph) {
            bindChild(playback, i);
            AnimationGraphInstance::evaluate(*playback.nodes_[i].child, p);
            if (!playback.nodes_[i].child->healthy()) {
                playback.healthy_ = false;
                playback.error_ = playback.nodes_[i].child->error();
            }
        } else if (n.kind == AnimationGraph::Kind::MotionMatching)
            MotionPlayer::evaluate(*playback.nodes_[i].motion, p);
        else if (n.kind == AnimationGraph::Kind::Controller)
            AnimationControllerPlayer::evaluate(*playback.nodes_[i].controller, p, playback.parameters_);
        else if (n.kind == AnimationGraph::Kind::Bind)
            assignPose(p, playback.bind_, morph);
        else if (n.kind == AnimationGraph::Kind::Clip) {
            assignPose(p, playback.bind_, morph);
            const auto& clip = model.clips[size_t(n.clip)];
            sampleClip(clip, float(playback.clocks_[i].time), p);
        } else {
            assignPose(p, playback.poses_[size_t(n.a)], morph);
            if (n.kind == AnimationGraph::Kind::Stack) {
                for (size_t t = n.traits.size(); t-- > 0;) {
                    auto& st = playback.nodes_[i].traits[t];
                    const auto& op = n.traits[t].implementation;
                    if (st.enabled && op && op->preEvaluate) {
                        Pose candidate = p;
                        if (!op->preEvaluate(n.traits[t].config, playback.parameters_, st.data, candidate) ||
                            !validPose(candidate, p.size()))
                            traitFailure(playback, i, t);
                        else
                            p = std::move(candidate);
                    }
                }
                for (size_t t = 0; t < n.traits.size(); ++t) {
                    auto& st = playback.nodes_[i].traits[t];
                    const auto& trait = n.traits[t];
                    if (st.enabled && trait.rig)
                        trait.rig->execute(model, playback.parameters_, p, playback.world_,
                                           st.rig ? &*st.rig : nullptr);
                    if (st.enabled && trait.implementation && trait.implementation->postEvaluate) {
                        Pose candidate = p;
                        if (!trait.implementation->postEvaluate(trait.config, playback.parameters_, st.data,
                                                                candidate) ||
                            !validPose(candidate, p.size()))
                            traitFailure(playback, i, t);
                        else
                            p = std::move(candidate);
                    }
                }
            } else if (n.kind == AnimationGraph::Kind::Rig)
                n.rig->execute(model, playback.parameters_, p, playback.world_, playback.nodes_[i].rig.get());
            else if (n.kind == AnimationGraph::Kind::Blend)
                blend(p, playback.poses_[size_t(n.b)], w, n.mask, morph);
            else if (n.kind == AnimationGraph::Kind::Additive) {
                const auto& delta = playback.poses_[size_t(n.b)];
                nemi_fdg_pose_blend(rows(p), shapes(p, morph), rows(delta), shapes(delta, morph), rows(playback.bind_), shapes(playback.bind_, morph), w,
                                    {const_cast<uint8_t*>(n.mask.data()), int64_t(n.mask.size())});
            } else if (n.kind == AnimationGraph::Kind::Native) {
                n.operation->evaluate(model, n.config, playback.parameters_, playback.nativeState_[i], p);
            } else {
                auto target = playback.parameters_.vectors.find(n.target),
                     pole = playback.parameters_.vectors.find(n.pole);
                if (target != playback.parameters_.vectors.end() && pole != playback.parameters_.vectors.end()) {
                    auto finite = [](float3 v) {
                        return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
                    };
                    if (finite(target->second) && finite(pole->second)) {
                        worldMatrices(model, p, playback.world_);
                        solveTwoBoneIK(model, p, playback.world_, n.hip, n.knee, n.foot, target->second, pole->second,
                                       w);
                    }
                }
            }
        }
    }
    result = playback.poses_[size_t(output)];
}
void AnimationGraphInstance::evaluate(AnimationGraphPlayback& playback, Pose& result) {
    if (!playback.graph_) {
        result.clear();
        return;
    }
    const SmallMemory memory;
    evaluateCurrent(playback, result);
    if (playback.fadeDuration_ > 0 && playback.fadeTime_ < playback.fadeDuration_ && !playback.source_.empty()) {
        float w = std::clamp(playback.fadeTime_ / playback.fadeDuration_, 0.f, 1.f);
        blend(result, playback.source_, 1 - w, {}, !playback.graph_->morphFree());
    }
    assignPose(playback.last_, result, !playback.graph_->morphFree());
}
} // namespace nemi::render
