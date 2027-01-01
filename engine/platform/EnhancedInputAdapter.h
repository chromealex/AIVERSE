// Translates Nemi platform events/gamepad polls to the presentation-side Nemi InputFlow core.
// A hosted view may feed its own forwarded Event stream. Do not feed both host and guest events.
#pragma once
#include "input/InputFlowCore.h"
#include "input/TouchMotion.h"
#include "Platform.h"
#include "Gamepad.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>

namespace nemi::platform {

class InputFlowAdapter {
    using TouchMotion = lib::gameplay::enhanced::TouchMotion;
public:
    explicit InputFlowAdapter(lib::gameplay::inputflow::InputFlow& input) : input_(input) {}

    void onEvent(const Event& event) {
        using namespace lib::gameplay::inputflow;
        switch (event.type) {
        case EventType::KeyDown:
            if (event.key != Key::Unknown)
                input_.setControl({Device::Keyboard, int(event.key)}, 1);
            break;
        case EventType::KeyUp:
            if (event.key != Key::Unknown)
                input_.setControl({Device::Keyboard, int(event.key)}, 0);
            break;
        case EventType::MouseDown:
            input_.setControl({Device::MouseButton, event.button}, 1);
            break;
        case EventType::MouseUp:
            input_.setControl({Device::MouseButton, event.button}, 0);
            break;
        case EventType::MouseMove:
            if (event.deltaX != 0) input_.addDelta({Device::MouseAxis, 0}, event.deltaX);
            if (event.deltaY != 0) input_.addDelta({Device::MouseAxis, 1}, event.deltaY);
            break;
        case EventType::MouseWheel:
            if (event.wheelX != 0) input_.addDelta({Device::MouseWheel, 0}, event.wheelX);
            if (event.wheelY != 0) input_.addDelta({Device::MouseWheel, 1}, event.wheelY);
            break;
        case EventType::TouchBegin: touch(TouchMotion::Kind::Begin, event); break;
        case EventType::TouchMove: touch(TouchMotion::Kind::Move, event); break;
        case EventType::TouchEnd: touch(TouchMotion::Kind::End, event); break;
        case EventType::TouchCancel: touch(TouchMotion::Kind::Cancel, event); break;
        case EventType::FocusLost:
            focusLost();
            break;
        default:
            break; // IME/Char/text, UI and OS lifecycle events are not gameplay keys.
        }
    }

    // On-screen controls (engine/ui/TouchControls.h): act through the bindings of the player, so remapping and the
    // consumers of actions stay the same. Presses the first button bound to `action` in an active context
    // (keyboard and mouse first, then the first gamepad); false when nothing is bound.
    bool pressAction(const std::string& action, bool down) {
        using namespace lib::gameplay::inputflow;
        if (!down) {
            const auto it = pressed_.find(action);
            if (it == pressed_.end()) return false;
            const Control control = it->second;
            pressed_.erase(it);
            for (const auto& [name, other] : pressed_) { (void)name; if (other == control) return true; }   // still held by another button
            drive(control, 0);
            return true;
        }
        if (pressed_.contains(action)) return true;
        const Mapping* found = nullptr;
        for (const auto& name : input_.registeredContexts()) {
            if (!input_.isContextActive(name)) continue;
            for (const auto& mapping : input_.context(name)->mappings) {
                if (mapping.action != action) continue;
                const Device device = mapping.control.device;
                if (device == Device::Keyboard || device == Device::MouseButton) { found = &mapping; break; }
                if (device == Device::GamepadButton && mapping.control.deviceIndex == 0 && !found) found = &mapping;
            }
            if (found && found->control.device != Device::GamepadButton) break;
        }
        if (!found) return false;
        pressed_[action] = found->control;
        drive(found->control, 1);
        return true;
    }
    // On-screen stick or pedal: joins the axis of the first gamepad at the next pollGamepads(); the larger one wins.
    void setVirtualAxis(PadAxis axis, float value) { virtualAxes_[size_t(axis)] = value; }

    // Call once per presentation frame. Dead gamepads send zero levels to release held actions.
    // Do not poll a gamepad backend twice in a single frame when another host owns polling.
    void pollGamepads() {
        using namespace lib::gameplay::inputflow;
        ::nemi::platform::pollGamepads();
        for (int pad = 0; pad < kMaxGamepads; ++pad) {
            const auto& state = ::nemi::platform::gamepad(pad);
            std::array<float, std::size_t(PadButton::Count)> buttons;
            for (int button = 0; button < int(PadButton::Count); ++button) {
                const bool onScreen = pad == 0 && virtualButtons_[size_t(button)];
                buttons[size_t(button)] = onScreen || (state.connected && state.down(PadButton(button))) ? 1.0f : 0.0f;
            }
            input_.setControls(Device::GamepadButton, pad, buttons);
            std::array<float, std::size_t(PadAxis::Count)> axes;
            for (int axis = 0; axis < int(PadAxis::Count); ++axis) {
                float value = state.connected ? state.axis(PadAxis(axis)) : 0.0f;
                if (pad == 0 && std::abs(virtualAxes_[size_t(axis)]) > std::abs(value)) value = virtualAxes_[size_t(axis)];
                axes[size_t(axis)] = value;
            }
            input_.setControls(Device::GamepadAxis, pad, axes);
        }
    }

    // Per-device ownership/capture changes must not clear other local devices.
    // Canceled events for affected Actions are resolved at the next update().
    void cancelKeyboard() {
        using namespace lib::gameplay::inputflow;
        input_.cancelDevices({Device::Keyboard});
    }
    void cancelPointer() {
        using namespace lib::gameplay::inputflow;
        input_.cancelDevices({Device::MouseButton,Device::MouseAxis,Device::MouseWheel});
    }
    void cancelTouch() {
        using namespace lib::gameplay::inputflow;
        input_.cancelDevices({Device::Touch});
        touches_.clear();
    }
    void focusLost() {
        input_.cancelAll();
        pressed_.clear();
        virtualButtons_.fill(false);
        virtualAxes_.fill(0);
        touches_.clear();
    }
private:
    void drive(lib::gameplay::inputflow::Control control, float value) {
        // Gamepad levels are rewritten by every pollGamepads(), so they are merged there.
        if (control.device == lib::gameplay::inputflow::Device::GamepadButton) {
            if (control.code >= 0 && control.code < int(PadButton::Count)) virtualButtons_[size_t(control.code)] = value != 0;
        } else input_.setControl(control, value);
    }
    void touch(TouchMotion::Kind kind, const Event& event) { touches_.step(input_, kind, event.touchId, event.x, event.y); }
    lib::gameplay::inputflow::InputFlow& input_;
    TouchMotion touches_;
    std::map<std::string, lib::gameplay::inputflow::Control> pressed_;   // on-screen buttons held now
    std::array<bool, size_t(PadButton::Count)> virtualButtons_{};
    std::array<float, size_t(PadAxis::Count)> virtualAxes_{};
};

// Source compatibility for code including the historical EnhancedInputAdapter.h.
using EnhancedInputAdapter = InputFlowAdapter;
} // namespace nemi::platform
