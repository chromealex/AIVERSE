// Moved from libraries/include/nemilib/gameplay/EnhancedInput.h (2026-11-21); old include still works.
// Nemi Enhanced Input: presentation-side action mapping, independent of games.
// The rules are Fledge (engine/fledge/input_flow.fdg), InputFlow.cpp keeps names and rows.
// See docs/enhanced-input-agent-handoff.md. No simulation or platform dependencies.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <compare>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <limits>
#include <optional>
#include <span>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace nemi::lib::gameplay::enhanced {

enum class ValueType : std::uint8_t { Boolean, Axis1D, Axis2D, Axis3D };
enum class Device : std::uint8_t {
    Keyboard, MouseButton, MouseAxis, MouseWheel, GamepadButton, GamepadAxis, Touch,
    Voice,  // code = VoiceCommand id (engine/platform/input/VoiceInput.h); one-frame pulse; deviceIndex = local user
    XrButton, XrAxis  // code = XrButton / XrAxis ordinal (engine/platform/input/XrInput.h); deviceIndex = hand (0 left, 1 right)
};

// Code is the platform::Key, mouse button/axis or platform::PadButton/PadAxis ordinal.
// Device index is normally 0; 0..3 identify gamepads.
struct Control {
    Device device = Device::Keyboard;
    int code = 0;
    int deviceIndex = 0;
    auto operator<=>(const Control&) const = default;
};

struct Value {
    float x = 0, y = 0, z = 0;
    float length() const { return std::sqrt(x*x + y*y + z*z); }
    bool actuated(float epsilon = 0.00001f) const { return length() > epsilon; }
    Value& operator+=(const Value& other) {
        x += other.x; y += other.y; z += other.z; return *this;
    }
};

enum class ModifierKind : std::uint8_t { Scale, Negate, DeadZone, Swizzle, Normalize };
struct Modifier {
    ModifierKind kind = ModifierKind::Scale;
    Value scalar{1, 1, 1};
    float threshold = 0.1f;
    std::array<int, 3> swizzle{0, 1, 2};

    static Modifier scale(float x, float y = 1, float z = 1) {
        Modifier m; m.scalar = {x,y,z}; return m;
    }
    static Modifier negate() { Modifier m; m.kind = ModifierKind::Negate; return m; }
    static Modifier deadZone(float threshold) {
        Modifier m; m.kind = ModifierKind::DeadZone; m.threshold = threshold; return m;
    }
    // For a 1D key feeding Axis2D Y: swizzle({1,0,2}).
    static Modifier swapXY() {
        Modifier m; m.kind = ModifierKind::Swizzle; m.swizzle = {1,0,2}; return m;
    }
    static Modifier normalize() { Modifier m; m.kind = ModifierKind::Normalize; return m; }
};

Value applyModifiers(Value v, std::span<const Modifier> modifiers);

enum class TriggerKind : std::uint8_t { Down, Pressed, Released, Hold, Tap, Chord, DoubleTap, HoldAndRelease, Pulse, NotChord };
struct Trigger {
    TriggerKind kind = TriggerKind::Down;
    float seconds = 0;
    std::string chordAction{};

    static Trigger down() { return {}; }
    static Trigger pressed() { return {TriggerKind::Pressed}; }
    static Trigger released() { return {TriggerKind::Released}; }
    static Trigger hold(float seconds) { return {TriggerKind::Hold, seconds}; }
    static Trigger tap(float seconds) { return {TriggerKind::Tap, seconds}; }
    static Trigger chord(std::string action) { return {TriggerKind::Chord, 0, std::move(action)}; }
    static Trigger doubleTap(float window) { return {TriggerKind::DoubleTap, window}; }
    static Trigger holdAndRelease(float seconds) { return {TriggerKind::HoldAndRelease, seconds}; }
    static Trigger pulse(float interval) { return {TriggerKind::Pulse, interval}; }
    static Trigger notChord(std::string action) { return {TriggerKind::NotChord,0,std::move(action)}; }
};

enum class Phase : std::uint8_t { Started, Ongoing, Triggered, Completed, Canceled };
struct ActionEvent {
    std::string action;
    Phase phase = Phase::Started;
    Value value;
};
struct ActionState {
    Value value;
    bool active = false;
    bool triggered = false;
};

struct Action {
    std::string name;
    ValueType type = ValueType::Boolean;
    std::vector<Modifier> modifiers{};
    std::vector<Trigger> triggers{};
};

struct Mapping {
    std::uint64_t id = 0;   // Unique inside its context; 0 = assign at registration.
    std::string action;
    Control control;
    std::vector<Modifier> modifiers;
    std::vector<Trigger> triggers;
    bool consume = true;
};
enum class RebindPolicy : std::uint8_t { Allow, Reject, Swap };

// A collision is descriptive, not an error: shared controls may be intentional.
// Ordered by the same context priority/name order as dispatch.
struct BindingConflict {
    Control control;
    std::string higherContext, lowerContext;
    std::string higherAction, lowerAction;
    std::uint64_t higherMappingId=0, lowerMappingId=0;
    bool shadowed=false; // the earlier active binding consumes the control
};

struct MappingContext {
    std::string name;
    std::vector<Mapping> mappings{};

    void bind(std::string action, Control control,
              std::vector<Modifier> modifiers = {}, std::vector<Trigger> triggers = {},
              bool consume = true) {
        mappings.push_back({0, std::move(action), control,
                            std::move(modifiers), std::move(triggers), consume});
    }
};

namespace detail {
// Chord / NotChord dependencies must be acyclic, including mapping-level edges.
// This makes negative gates and chained dependencies order-independent.
bool chordGraphAcyclic(const std::map<std::string,Action>& actions,
                       const std::map<std::string,MappingContext>& contexts);

// Rows of input_flow.fdg: InputAction, InputContext and so on.
struct ActionRow { std::int32_t type, modifiers, modifierCount, triggers, triggerCount; };
struct ContextRow { std::int32_t first, count, priority; bool active; };
struct BindingRow { std::uint64_t id; std::int32_t action, control, modifiers, modifierCount, triggers, triggerCount; bool consume; };
struct ModifierRow { float x, y, z, threshold; std::int32_t kind, fromX, fromY, fromZ; };
struct TriggerRow { std::int32_t kind; float seconds; std::int32_t action; };
struct ControlRow { float amount; bool pressed, released, once; };
struct RunRow { float seconds, since, pulse; bool down, held, armed, skip, wait, cut, known; };
struct EventRow { float x, y, z; std::int32_t action, phase; };
struct Rows {
    std::vector<ActionRow> actions;      // in the order of their names
    std::vector<ContextRow> contexts;    // the same
    std::vector<BindingRow> bindings;    // of the contexts, one after the other
    std::vector<ModifierRow> modifiers;
    std::vector<TriggerRow> triggers;
    std::vector<ControlRow> controls;    // in the order in which they came
    std::vector<RunRow> runs, acts;      // of the bindings and of the actions
    std::vector<ActionState> states;
    std::vector<EventRow> events;
    std::vector<std::string> names, contextNames;
    std::vector<std::pair<Control,int>> places;   // of the controls, sorted
    bool stale = false;                  // actions or contexts changed since
};
} // namespace detail

class InputFlow {
public:
    // Defining an action or context with an existing name replaces it and resets its runtime state.
    // Invalid cycles of chords leave everything as it was.
    bool defineAction(Action action);
    bool registerContext(MappingContext context);
    bool activateContext(const std::string& name, int priority = 0);
    void deactivateContext(const std::string& name);
    void clearContexts();
    bool isContextActive(const std::string& name) const { return active_.contains(name); }
    // Read-only declaration access for editor/host trigger-aware presentation.
    const Action* actionDefinition(const std::string& name) const;
    const MappingContext* context(const std::string& name) const;
    // Runtime rebinding is scoped to a mapping id and leaves all other contexts untouched.
    bool rebind(const std::string& contextName, std::uint64_t id, Control control,
                RebindPolicy policy = RebindPolicy::Allow);

    // Optional editor/user-facing collision report, using actual dispatch precedence.
    // Disabled contexts are ignored by default because they cannot shadow an action.
    std::vector<BindingConflict> conflicts(bool activeOnly=true, std::size_t limit=std::numeric_limits<std::size_t>::max(),
                                           std::uint64_t* total=nullptr) const;

    void setControl(Control control, float value);
    // The controls 0, 1, 2 ... of a device at once, e.g. all buttons of a gamepad.
    void setControls(Device device, int deviceIndex, std::span<const float> values);
    // Relative mouse axes / wheel: deltas accumulate and are automatically cleared after update.
    void addDelta(Control control, float amount);
    // The same for up to 8 codes in a row, from that of `first` on.
    void addDeltas(Control first, std::span<const float> amounts);

    // Release only a physical device category while preserving keyboard,
    // pointer, touch and gamepad controls owned by the same local player.
    // The next update() emits Canceled for affected Actions that no longer
    // have another live mapping; unchanged devices remain active.
    void cancelDevices(std::initializer_list<Device> devices, int deviceIndex = -1);

    // Use on global focus loss. Emits Canceled and drops all held devices.
    // Canceled phases stay visible through events() right away and are
    // also handed out by the next update() unless events() was read first,
    // so a consumer that only reads update()'s return value never loses them.
    void cancelAll();

    std::span<const ActionEvent> update(float deltaSeconds);

    // Valid until the next change of actions or contexts.
    const ActionState* state(const std::string& name) const;
    std::span<const ActionEvent> events() const { eventsRead_ = true; return events_; }
    // Enumerate every declared context (including inactive UI/vehicle/modal contexts) for Settings UI.
    std::vector<std::string> registeredContexts() const;
    std::vector<std::string> activeContexts() const;

private:
    void arrange() const;                          // brings the rows up to date
    int place(Control control) const;              // of a control in the rows; new ones get one
    void placesOf(Control first, std::span<std::int32_t> at) const;   // of codes in a row
    int contextAt(const std::string& name) const;  // -1: not in the rows
    void seed(int context);
    std::map<std::string,Action> actions_;
    std::map<std::string,MappingContext> contexts_;
    std::map<std::string,int> active_;
    mutable detail::Rows rows_;
    std::vector<ActionEvent> events_;
    std::vector<ActionEvent> pendingCanceled_;   // cancelAll() phases not yet returned by update()
    mutable bool eventsRead_ = false;
};

// Compatibility alias: callers using the old Enhanced Input type keep working.
// New native clients should include engine/platform/input/InputFlowCore.h and use
// nemi::lib::gameplay::inputflow::InputFlow.
using InputSystem = InputFlow;

} // namespace nemi::lib::gameplay::enhanced
