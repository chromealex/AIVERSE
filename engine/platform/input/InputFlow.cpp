// The host side of engine/fledge/input_flow.fdg: names of actions and contexts, and the rows that a frame needs.
#include "EnhancedInputCore.h"
#include "engine/fledge/Call.h"

#include <cstddef>

namespace nemi::lib::gameplay::enhanced {
namespace {

using namespace detail;
using fledge::detail::items;
using fledge::detail::value;

#define SAME(Row, Item, last, field) static_assert(sizeof(Row) == sizeof(Item) && offsetof(Row, last) == offsetof(Item, field))
SAME(Value, InputAmount, z, z);
SAME(ActionRow, InputAction, triggerCount, trigger_count);
SAME(ContextRow, InputContext, active, active);
SAME(BindingRow, InputBinding, consume, consume);
SAME(ModifierRow, InputModifier, fromZ, from_z);
SAME(TriggerRow, InputTrigger, action, action);
SAME(ControlRow, InputControl, once, once);
SAME(RunRow, InputRun, known, known);
SAME(EventRow, InputEvent, phase, phase);
SAME(ActionState, InputState, triggered, triggered);
#undef SAME

template <class List> auto row(List& list) { return items(std::span(list)); }

int count(const auto& list) { return int(list.size()); }

ModifierRow rowOf(const Modifier& m) {
    return {m.scalar.x, m.scalar.y, m.scalar.z, m.threshold, int(m.kind), m.swizzle[0], m.swizzle[1], m.swizzle[2]};
}

bool chord(const Trigger& t) { return t.kind == TriggerKind::Chord || t.kind == TriggerKind::NotChord; }

// The place of a name in a sorted list, or -1.
int find(const std::vector<std::string>& names, const std::string& name) {
    const auto it = std::lower_bound(names.begin(), names.end(), name);
    return it == names.end() || *it != name ? -1 : int(it - names.begin());
}

void forget(std::vector<RunRow>& runs, int first, int n) { nemi_fdg_input_forget(row(runs), first, n); }

// Are the chords of these actions and contexts free of circles? `also` and `with` take the place of what has their name.
bool free(const std::map<std::string, Action>& actions, const std::map<std::string, MappingContext>& contexts, const Action* also, const MappingContext* with) {
    std::vector<std::string> names;
    names.reserve(actions.size() + 1);
    for (const auto& [name, action] : actions) names.push_back(name);
    if (also && !actions.contains(also->name)) names.insert(std::lower_bound(names.begin(), names.end(), also->name), also->name);
    std::vector<int32_t> from, to;
    const auto add = [&](const std::string& action, const std::vector<Trigger>& triggers) {
        for (const Trigger& t : triggers) {
            if (!chord(t)) continue;
            const int a = find(names, action), b = find(names, t.chordAction);
            if (a < 0 || b < 0) continue;
            from.push_back(a);
            to.push_back(b);
        }
    };
    for (const auto& [name, action] : actions) if (!also || name != also->name) add(name, action.triggers);
    if (also) add(also->name, also->triggers);
    for (const auto& [name, context] : contexts)
        if (!with || name != with->name) for (const Mapping& m : context.mappings) add(m.action, m.triggers);
    if (with) for (const Mapping& m : with->mappings) add(m.action, m.triggers);
    return from.empty() || nemi_fdg_input_acyclic(count(names), row(from), row(to));
}

} // namespace

bool detail::chordGraphAcyclic(const std::map<std::string, Action>& actions, const std::map<std::string, MappingContext>& contexts) {
    return free(actions, contexts, nullptr, nullptr);
}

Value applyModifiers(Value v, std::span<const Modifier> modifiers) {
    if (modifiers.empty()) return v;
    std::array<ModifierRow, 16> rows;
    for (size_t done = 0; done < modifiers.size(); done += rows.size()) {
        const auto part = modifiers.subspan(done, std::min(rows.size(), modifiers.size() - done));
        std::transform(part.begin(), part.end(), rows.begin(), rowOf);
        const InputAmount a = nemi_fdg_input_modify(value(v), items(std::span(rows).first(part.size())));
        v = {a.x, a.y, a.z};
    }
    return v;
}

bool InputFlow::defineAction(Action action) {
    if (action.name.empty()) return false;
    // without a chord of its own it closes no circle
    if (std::any_of(action.triggers.begin(), action.triggers.end(), chord) && !free(actions_, contexts_, &action, nullptr)) return false;
    if (const int i = find(rows_.names, action.name); i >= 0) forget(rows_.acts, i, 1);
    std::string name = action.name;
    actions_[std::move(name)] = std::move(action);
    rows_.stale = true;
    return true;
}

bool InputFlow::registerContext(MappingContext context) {
    if (context.name.empty()) return false;
    std::vector<uint64_t> ids;
    ids.reserve(context.mappings.size());
    for (const Mapping& m : context.mappings) {
        if (m.action.empty() || !actions_.contains(m.action)) return false;
        ids.push_back(m.id);
    }
    if (!nemi_fdg_input_number(row(ids))) return false;
    for (size_t i = 0; i < ids.size(); ++i) context.mappings[i].id = ids[i];
    if (!free(actions_, contexts_, nullptr, &context)) return false;
    const std::string name = context.name;
    if (const int i = contextAt(name); i >= 0) rows_.contextNames[size_t(i)].clear();   // its bindings start anew
    contexts_[name] = std::move(context);
    rows_.stale = true;
    if (active_.contains(name)) {
        arrange();
        seed(contextAt(name));
    }
    return true;
}

void InputFlow::arrange() const {
    if (!rows_.stale) return;
    Rows old = std::move(rows_);
    Rows& r = rows_;
    r = {};
    r.controls = std::move(old.controls);
    r.places = std::move(old.places);
    for (const auto& [name, action] : actions_) r.names.push_back(name);
    const auto tail = [&](const std::vector<Modifier>& modifiers, const std::vector<Trigger>& triggers) {
        for (const Modifier& m : modifiers) r.modifiers.push_back(rowOf(m));
        for (const Trigger& t : triggers) r.triggers.push_back({int(t.kind), t.seconds, chord(t) ? find(r.names, t.chordAction) : -1});
    };
    r.acts.resize(r.names.size());
    r.states.resize(r.names.size());
    forget(r.acts, 0, count(r.acts));
    for (const auto& [name, a] : actions_) {
        const size_t i = r.actions.size();
        r.actions.push_back({int(a.type), count(r.modifiers), count(a.modifiers), count(r.triggers), count(a.triggers)});
        tail(a.modifiers, a.triggers);
        if (const int was = find(old.names, name); was >= 0) {
            r.acts[i] = old.acts[size_t(was)];
            r.states[i] = old.states[size_t(was)];
        }
    }
    for (const auto& [name, c] : contexts_) {
        const auto active = active_.find(name);
        const int first = count(r.bindings), n = count(c.mappings);
        r.contexts.push_back({first, n, active == active_.end() ? 0 : active->second, active != active_.end()});
        r.contextNames.push_back(name);
        for (const Mapping& m : c.mappings) {
            r.bindings.push_back({m.id, find(r.names, m.action), place(m.control), count(r.modifiers), count(m.modifiers), count(r.triggers), count(m.triggers), m.consume});
            tail(m.modifiers, m.triggers);
        }
        r.runs.resize(r.bindings.size());
        const auto was = std::find(old.contextNames.begin(), old.contextNames.end(), name);
        if (was == old.contextNames.end()) forget(r.runs, first, n);
        else std::copy_n(old.runs.begin() + old.contexts[size_t(was - old.contextNames.begin())].first, n, r.runs.begin() + first);
    }
    r.events.resize(r.names.size() * 4);
}

int InputFlow::contextAt(const std::string& name) const {
    const auto it = std::find(rows_.contextNames.begin(), rows_.contextNames.end(), name);
    return it == rows_.contextNames.end() ? -1 : int(it - rows_.contextNames.begin());
}

int InputFlow::place(Control control) const {
    auto& places = rows_.places;
    const auto it = std::lower_bound(places.begin(), places.end(), control, [](const auto& p, const Control& c) { return p.first < c; });
    if (it != places.end() && it->first == control) return it->second;
    const int at = count(rows_.controls);
    rows_.controls.push_back({});
    places.insert(it, {control, at});
    return at;
}

void InputFlow::seed(int context) {
    Rows& r = rows_;
    nemi_fdg_input_seed(row(r.actions), value(r.contexts[size_t(context)]), row(r.bindings), row(r.modifiers), row(r.controls), row(r.runs), row(r.acts), row(r.states));
}

bool InputFlow::activateContext(const std::string& name, int priority) {
    if (!contexts_.contains(name)) return false;
    const bool first = active_.insert_or_assign(name, priority).second;
    arrange();
    const int c = contextAt(name);
    rows_.contexts[size_t(c)].priority = priority;
    rows_.contexts[size_t(c)].active = true;
    if (first) seed(c);
    return true;
}

void InputFlow::deactivateContext(const std::string& name) {
    active_.erase(name);
    const int c = contextAt(name);
    if (c < 0) return;
    ContextRow& context = rows_.contexts[size_t(c)];
    context.active = false;
    context.priority = 0;
    forget(rows_.runs, context.first, context.count);
}

void InputFlow::clearContexts() {
    active_.clear();
    for (ContextRow& c : rows_.contexts) c = {c.first, c.count, 0, false};
    forget(rows_.runs, 0, count(rows_.runs));
}

const Action* InputFlow::actionDefinition(const std::string& name) const {
    const auto it = actions_.find(name);
    return it == actions_.end() ? nullptr : &it->second;
}

const MappingContext* InputFlow::context(const std::string& name) const {
    const auto it = contexts_.find(name);
    return it == contexts_.end() ? nullptr : &it->second;
}

bool InputFlow::rebind(const std::string& contextName, std::uint64_t id, Control control, RebindPolicy policy) {
    const auto it = contexts_.find(contextName);
    if (it == contexts_.end()) return false;
    arrange();
    const int c = contextAt(contextName);
    const ContextRow context = rows_.contexts[size_t(c)];
    const int to = place(control);
    std::array<int32_t, 1> other{};
    const int at = nemi_fdg_input_rebind(row(rows_.bindings), context.first, context.count, id, to, int(policy), row(other));
    if (at < 0) return false;
    auto& mappings = it->second.mappings;
    const auto give = [&](int binding, int place, Control what) {
        mappings[size_t(binding - context.first)].control = what;
        rows_.bindings[size_t(binding)].control = place;
        forget(rows_.runs, binding, 1);
    };
    if (other[0] >= 0) give(other[0], rows_.bindings[size_t(at)].control, mappings[size_t(at - context.first)].control);
    give(at, to, control);
    if (context.active) seed(c);
    return true;
}

std::vector<BindingConflict> InputFlow::conflicts(bool activeOnly, std::size_t limit, std::uint64_t* total) const {
    arrange();
    std::array<int64_t, 1> all{};
    const fledge::detail::ThreadMemory memory;
    const auto pairs = nemi_fdg_input_conflicts(row(rows_.contexts), row(rows_.bindings), count(rows_.controls), activeOnly,
                                                int64_t(std::min<std::uint64_t>(limit, INT64_MAX)), row(all));
    if (total) *total = uint64_t(all[0]);
    const auto of = [&](int binding) {
        const auto& contexts = rows_.contexts;
        const auto next = std::upper_bound(contexts.begin(), contexts.end(), binding, [](int b, const ContextRow& c) { return b < c.first + c.count; });
        return contexts_.find(rows_.contextNames[size_t(next - contexts.begin())]);
    };
    std::vector<BindingConflict> out;
    out.reserve(size_t(pairs.len) / 2);
    for (int64_t i = 0; i + 1 < pairs.len; i += 2) {
        const auto higher = of(pairs.ptr[i]), lower = of(pairs.ptr[i + 1]);
        const auto mapping = [&](const auto& context, int binding) -> const Mapping& {
            return context->second.mappings[size_t(binding - rows_.contexts[size_t(contextAt(context->first))].first)];
        };
        const Mapping &a = mapping(higher, pairs.ptr[i]), &b = mapping(lower, pairs.ptr[i + 1]);
        out.push_back({a.control, higher->first, lower->first, a.action, b.action, a.id, b.id, a.consume});
    }
    return out;
}

void InputFlow::setControl(Control control, float value) {
    const int i = place(control);
    nemi_fdg_input_set(row(rows_.controls), i, value);
}

void InputFlow::placesOf(Control first, std::span<std::int32_t> at) const {
    const auto& places = rows_.places;
    size_t near = 0;
    for (size_t i = 0; i < at.size(); ++i, ++first.code) {
        // the next code is a few rows further, one for each index of the device
        for (int step = 0; step < 4 && near < places.size() && places[near].first < first; ++step) ++near;
        if (near >= places.size() || places[near].first != first) {
            at[i] = place(first);
            near = size_t(std::lower_bound(places.begin(), places.end(), first, [](const auto& p, const Control& c) { return p.first < c; }) - places.begin());
        } else at[i] = places[near].second;
    }
}

void InputFlow::setControls(Device device, int deviceIndex, std::span<const float> values) {
    std::array<int32_t, 64> at;
    for (size_t done = 0; done < values.size(); done += at.size()) {
        const auto part = values.subspan(done, std::min(at.size(), values.size() - done));
        const auto to = std::span(at).first(part.size());
        placesOf({device, int(done), deviceIndex}, to);
        nemi_fdg_input_set_all(row(rows_.controls), items(to), items(part));
    }
}

void InputFlow::addDeltas(Control first, std::span<const float> amounts) {
    std::array<int32_t, 8> at;
    const auto to = std::span(at).first(std::min(at.size(), amounts.size()));
    placesOf(first, to);
    nemi_fdg_input_move_all(row(rows_.controls), items(to), items(amounts.first(to.size())));
}

void InputFlow::addDelta(Control control, float amount) {
    if (!std::isfinite(amount)) return;
    const int i = place(control);
    nemi_fdg_input_move(row(rows_.controls), i, amount);
}

void InputFlow::cancelDevices(std::initializer_list<Device> devices, int deviceIndex) {
    arrange();
    const auto gone = [&](const Control& c) {
        return std::find(devices.begin(), devices.end(), c.device) != devices.end() && (deviceIndex < 0 || c.deviceIndex == deviceIndex);
    };
    std::vector<bool> lost(rows_.controls.size());
    for (const auto& [control, at] : rows_.places) {
        if (!gone(control)) continue;
        rows_.controls[size_t(at)] = {};
        lost[size_t(at)] = true;
    }
    for (int i = 0; i < count(rows_.bindings); ++i) {
        const BindingRow& b = rows_.bindings[size_t(i)];
        if (!lost[size_t(b.control)]) continue;
        rows_.acts[size_t(b.action)].cut = true;
        forget(rows_.runs, i, 1);
    }
}

void InputFlow::cancelAll() {
    for (size_t i = 0; i < rows_.names.size(); ++i)
        if (rows_.acts[i].known && rows_.states[i].active) pendingCanceled_.push_back({rows_.names[i], Phase::Canceled, {}});
    events_ = pendingCanceled_;
    eventsRead_ = false;
    std::fill(rows_.controls.begin(), rows_.controls.end(), ControlRow{});
    forget(rows_.runs, 0, count(rows_.runs));
    forget(rows_.acts, 0, count(rows_.acts));
}

std::span<const ActionEvent> InputFlow::update(float deltaSeconds) {
    arrange();
    Rows& r = rows_;
    const int n = nemi_fdg_input_frame(row(r.actions), row(r.contexts), row(r.bindings), row(r.modifiers), row(r.triggers), row(r.controls), row(r.runs),
                                       row(r.acts), row(r.states), row(r.events), deltaSeconds);
    if (eventsRead_) pendingCanceled_.clear();
    eventsRead_ = false;
    const size_t before = pendingCanceled_.size();
    events_.resize(before + size_t(n));
    std::move(pendingCanceled_.begin(), pendingCanceled_.end(), events_.begin());
    pendingCanceled_.clear();
    for (size_t i = 0; i < size_t(n); ++i) {
        const EventRow& e = r.events[i];
        ActionEvent& to = events_[before + i];
        to.action = r.names[size_t(e.action)];
        to.phase = Phase(e.phase);
        to.value = {e.x, e.y, e.z};
    }
    return events_;
}

const ActionState* InputFlow::state(const std::string& name) const {
    const int i = find(rows_.names, name);
    return i < 0 || !rows_.acts[size_t(i)].known ? nullptr : &rows_.states[size_t(i)];
}

std::vector<std::string> InputFlow::registeredContexts() const {
    std::vector<std::string> names;
    names.reserve(contexts_.size());
    for (const auto& [name, context] : contexts_) names.push_back(name);
    return names;
}

std::vector<std::string> InputFlow::activeContexts() const {
    std::vector<std::string> names;
    names.reserve(active_.size());
    for (const auto& [name, priority] : active_) names.push_back(name);
    return names;
}

} // namespace nemi::lib::gameplay::enhanced
