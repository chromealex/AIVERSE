#pragma once
// On-screen controls for hosts driven by InputFlow actions (any project on a phone, a tablet or a touch browser):
// a floating move stick, buttons that press the binding of an action, pedals, and dragging anywhere else to look.
// Hit testing is the touch-accessibility library; the output goes through InputFlow, so consumers only see actions.
// game.json "touchControls": {"show": "auto" | "always" | "never", "scale": 0.5..2, "lookSpeed": 0.1..10}
// (default: auto, 1, 2.5). NEMI_TOUCH_CONTROLS=1 shows them on a desktop; the left mouse button is a finger there.
#include "engine/data/Json.h"
#include "engine/platform/InputFlow.h"
#include "engine/platform/Platform.h"
#include "engine/gameplay/TouchAccessibility.h"
#include "third_party/imgui/imgui.h"
#include <algorithm>
#include <cfloat>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace nemi::ui {

struct TouchControlButton {
    std::string action;       // InputFlow action the button presses
    std::string label;
    float anchorX = 1, anchorY = 1;   // corner or edge of the safe area: 0 left / top, 1 right / bottom
    float x = 0, y = 0;       // offset of the centre from the anchor, logical points at scale 1
    float radius = 26;
    bool toggle = false;      // a tap turns it on, the next one off
    bool look = false;        // dragging the held button also looks (fire and aim with one thumb)
    float throttle = 0;       // pedal: move axis forward (1) or back (-1) instead of an action
    bool plain = false;       // only the hit area: the host draws the button itself (a hotbar slot)
};

class TouchControls {
    using Touch = lib::gameplay::touch::Touch;
public:
    void configure(const Json& block) {
        const std::string show = block.getStr("show", "auto");
        show_ = show == "always" ? Show::Always : show == "never" ? Show::Never : Show::Auto;
        scale_ = std::clamp(float(block["scale"].toDouble(1.0)), 0.5f, 2.0f);
        lookSpeed_ = std::clamp(float(block["lookSpeed"].toDouble(2.5)), 0.1f, 10.0f);
    }
    bool active() const {
        static const bool forced = [] { const char* v = std::getenv("NEMI_TOUCH_CONTROLS"); return v && *v == '1'; }();
        return forced || show_ == Show::Always || (show_ == Show::Auto && platform::isTouchDevice());
    }
    // Buttons for what the player does now; call every frame. Another set releases everything held.
    // steerOnly: the stick only steers, pedals drive.
    void setButtons(std::vector<TouchControlButton> buttons, bool steerOnly, platform::InputFlowAdapter& input) {
        bool same = steerOnly == steerOnly_ && buttons.size() == buttons_.size();
        for (size_t i = 0; same && i < buttons.size(); ++i)
            same = buttons[i].action == buttons_[i].action && buttons[i].throttle == buttons_[i].throttle;
        if (!same) cancel(input);
        buttons_ = std::move(buttons);
        steerOnly_ = steerOnly;
    }
    // True when the event belongs to the on-screen controls.
    bool event(const platform::Event& e) {
        using E = platform::EventType;
        if (!active()) return false;
        const bool mouse = !platform::isTouchDevice();
        switch (e.type) {
        case E::TouchBegin: begin(e.touchId, e.x, e.y); return true;
        case E::TouchMove:   // a finger put down before the controls appeared, or kept down when the buttons changed
            if (fingers_.contains(e.touchId)) move(e.touchId, e.x, e.y); else begin(e.touchId, e.x, e.y);
            return true;
        case E::TouchEnd: case E::TouchCancel: end(e.touchId, e.x, e.y); return true;
        case E::MouseDown: if (mouse && e.button == 0) begin(-1, e.x, e.y); return mouse;
        case E::MouseMove: if (mouse) move(-1, e.x, e.y); return mouse;
        case E::MouseUp: if (mouse && e.button == 0) end(-1, e.x, e.y); return mouse;
        default: return false;
        }
    }
    // Once per frame before InputFlowAdapter::pollGamepads() and InputFlow::update().
    void apply(lib::gameplay::inputflow::InputFlow& flow, platform::InputFlowAdapter& input, float dt) {
        namespace lt = lib::gameplay::touch;
        if (!active()) return;
        layout();
        std::vector<Touch> now;
        float lookX = 0, lookY = 0;
        for (auto& [id, f] : fingers_) now.push_back({id, f.x, f.y, f.down});
        const lt::TouchFrame frame = lt::updateTouch(layout_, state_, now, dt);
        for (auto it = fingers_.begin(); it != fingers_.end();) {
            Finger& f = it->second;
            const auto t = std::find_if(state_.touches.begin(), state_.touches.end(), [&](const auto& x) { return x.id == it->first; });
            if (t != state_.touches.end()) {
                const bool looks = t->stick < 0 && (t->button < 0 || buttons_[size_t(t->button)].look);
                if (looks && f.seen) { lookX += f.x - f.lastX; lookY += f.y - f.lastY; }
            }
            f.lastX = f.x; f.lastY = f.y; f.seen = true;
            if (!f.down) { it = fingers_.erase(it); continue; }
            if (f.ending) f.down = false;   // a tap within one frame: pressed in this one, released in the next
            ++it;
        }
        using namespace lib::gameplay::inputflow;
        if (lookX != 0) flow.addDelta({Device::MouseAxis, 0}, lookX * lookSpeed_);
        if (lookY != 0) flow.addDelta({Device::MouseAxis, 1}, lookY * lookSpeed_);
        const auto& stick = frame.sticks.front();
        stickX_ = stick.x; stickY_ = steerOnly_ ? 0 : stick.y; stickHeld_ = stick.active;
        stickBaseX_ = stick.centerX; stickBaseY_ = stick.centerY;
        float throttle = 0;
        held_.assign(buttons_.size(), false);
        for (size_t i = 0; i < buttons_.size(); ++i) {
            held_[i] = frame.buttons[i].held;
            if (buttons_[i].throttle != 0) { if (held_[i]) throttle += buttons_[i].throttle; }
            else input.pressAction(buttons_[i].action, held_[i]);
        }
        input.setVirtualAxis(platform::PadAxis::LX, stickX_);
        input.setVirtualAxis(platform::PadAxis::LY, -std::clamp(stickY_ + throttle, -1.0f, 1.0f));   // gamepad Y points down
    }
    void cancel(platform::InputFlowAdapter& input) {
        for (const auto& b : buttons_) if (b.throttle == 0) input.pressAction(b.action, false);
        input.setVirtualAxis(platform::PadAxis::LX, 0);
        input.setVirtualAxis(platform::PadAxis::LY, 0);
        fingers_.clear(); state_ = {}; held_.clear();
        stickX_ = stickY_ = 0; stickHeld_ = false;
    }
    void draw() {
        if (!active()) return;
        layout();
        auto* list = ImGui::GetForegroundDrawList();
        auto* font = ImGui::GetFont();
        const auto& s = layout_.sticks.front();
        const ImVec2 base = stickHeld_ ? ImVec2(stickBaseX_, stickBaseY_) : ImVec2(s.centerX, s.centerY);
        list->AddCircleFilled(base, s.radius, IM_COL32(12, 16, 22, 70), 48);
        list->AddCircle(base, s.radius, IM_COL32(255, 255, 255, stickHeld_ ? 150 : 90), 48, 2);
        list->AddCircleFilled({base.x + stickX_ * s.radius, base.y - stickY_ * s.radius}, s.radius * 0.42f, IM_COL32(255, 255, 255, stickHeld_ ? 170 : 90), 32);
        for (size_t i = 0; i < buttons_.size(); ++i) {
            if (buttons_[i].plain) continue;
            const auto& b = layout_.buttons[i];
            const bool on = i < held_.size() && held_[i];
            list->AddCircleFilled({b.x, b.y}, b.radius, on ? IM_COL32(120, 200, 255, 150) : IM_COL32(12, 16, 22, 110), 32);
            list->AddCircle({b.x, b.y}, b.radius, IM_COL32(255, 255, 255, on ? 220 : 120), 32, 1.5f);
            const std::string& text = buttons_[i].label;
            float px = std::min(ImGui::GetFontSize(), b.radius * 0.8f);
            const float width = font->CalcTextSizeA(px, FLT_MAX, 0, text.c_str()).x, room = b.radius * 1.75f;
            if (width > room) px *= room / width;   // long words in some languages
            const ImVec2 size = font->CalcTextSizeA(px, FLT_MAX, 0, text.c_str());
            list->AddText(font, px, {b.x - size.x / 2, b.y - size.y / 2}, IM_COL32(255, 255, 255, 235), text.c_str());
        }
    }
    // Upper edge of the resting stick and left edge of the top button row, for panels that must stay clear of them.
    float stickTop() const { return platform::windowHeight() - platform::safeAreaInsets().bottom - 166 * scale(); }
    float topRowLeft() const {
        const auto in = platform::safeAreaInsets();
        float left = platform::windowWidth() - in.right;
        for (const auto& b : buttons_)
            if (b.anchorY == 0) left = std::min(left, in.left + (platform::windowWidth() - in.left - in.right) * b.anchorX + (b.x - b.radius) * scale());
        return left;
    }
    // Size of the controls on this screen: 1 on a phone held sideways, larger on a tablet.
    float scale() const {
        const float shorter = std::min(platform::windowWidth(), platform::windowHeight());
        return std::clamp(shorter / 390.0f, 0.7f, 1.5f) * scale_;
    }

private:
    enum class Show { Auto, Always, Never } show_ = Show::Auto;
    struct Finger { float x = 0, y = 0, lastX = 0, lastY = 0; bool down = true, seen = false, ending = false; };
    void begin(int64_t id, float x, float y) { fingers_[id] = {x, y, x, y}; }
    void move(int64_t id, float x, float y) {
        if (const auto it = fingers_.find(id); it != fingers_.end()) { it->second.x = x; it->second.y = y; }
    }
    void end(int64_t id, float x, float y) {
        const auto it = fingers_.find(id);
        if (it == fingers_.end()) return;
        it->second.x = x; it->second.y = y;
        if (it->second.seen) it->second.down = false; else it->second.ending = true;
    }
    void layout() {
        const float w = platform::windowWidth(), h = platform::windowHeight(), k = scale();
        const auto in = platform::safeAreaInsets();
        layout_.sticks.resize(1);
        auto& s = layout_.sticks[0];
        s.radius = 62 * k; s.deadZone = 0.05f; s.floating = true;
        s.centerX = in.left + 108 * k; s.centerY = h - in.bottom - 104 * k;
        s.areaX0 = 0; s.areaY0 = h * 0.3f; s.areaX1 = w * 0.42f; s.areaY1 = h;
        layout_.buttons.resize(buttons_.size());
        for (size_t i = 0; i < buttons_.size(); ++i) {
            const auto& b = buttons_[i];
            layout_.buttons[i] = {b.action, in.left + (w - in.left - in.right) * b.anchorX + b.x * k,
                                  in.top + (h - in.top - in.bottom) * b.anchorY + b.y * k, b.radius * k, b.toggle};
        }
    }
    float scale_ = 1, lookSpeed_ = 2.5f;
    std::vector<TouchControlButton> buttons_;
    bool steerOnly_ = false;
    lib::gameplay::touch::Layout layout_;
    lib::gameplay::touch::TouchState state_;
    std::map<int64_t, Finger> fingers_;
    std::vector<bool> held_;
    float stickX_ = 0, stickY_ = 0, stickBaseX_ = 0, stickBaseY_ = 0;
    bool stickHeld_ = false;
};

} // namespace nemi::ui
