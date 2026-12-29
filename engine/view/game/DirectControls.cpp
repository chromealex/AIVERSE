// Pointers and buttons of a hero that a player leads directly (DirectControls.h). What sticks do, the input of a frame and the picture are in
// hero_controls.fdg (engine/view/fledge/HeroControls.cpp).
#include "DirectControls.h"
#include <algorithm>
#include <cmath>
#include "../../game/GameData.h"

namespace nemi::game {

void DirectControls::configure(const Json& gameJson, const DirectControlRules& rules, const Rules& rts, const Json& mapCamera) {
    rules_ = rules;
    std::vector<std::string> abilities;
    if (rules.enabled && !rules.heroTypes.empty() && rules.heroTypes[0] < rts.types.size())
        for (auto& a : rts.types[rules.heroTypes[0]].abilities) abilities.push_back(a.id);
    cfg_ = parseDirectControls(gameJson, abilities, mapCamera);
    move_.configure(cfg_.move);
    aim_.configure(cfg_.aim);
    buttonPointers_.assign(cfg_.buttons.size(), -1);
    dragX_.assign(cfg_.buttons.size(), 0); dragY_ = downX_ = downY_ = dragX_;
    keyHeld_.assign(cfg_.buttons.size(), 0);
    shown_.assign(cfg_.buttons.size(), 1);
    for (size_t i = 0; i < cfg_.buttons.size(); ++i) shown_[i] = cfg_.buttons[i].shown ? 1 : 0;
    events_.clear();
    escape_ = {};
    haveSent_ = false;
    follow_.reset(); stickLook_ = true;
    tapPending_ = false; tapUntil_ = 0; lockId_ = tapId_ = 0;
}

// ================================================================= sticks

bool VirtualStick::end(int64_t id) {
    if (!active_ || id != pointer_) return false;
    cancel();
    return true;
}

float VirtualStick::rawDeflection() const {
    return active_ && cfg_.radius > 0 ? std::hypot(vx_, vy_) / cfg_.radius : 0.0f;
}

// ================================================================= pointers

void DirectControls::buttonCenter(size_t i, float W, float H, float& x, float& y) const {
    const auto& b = cfg_.buttons[i];
    x = b.anchor[0] * W + b.offset[0];
    y = b.anchor[1] * H + b.offset[1];
}

int DirectControls::buttonAt(float x, float y, float W, float H) const {
    for (size_t i = 0; i < cfg_.buttons.size(); ++i) {
        if (!shown(i)) continue;
        float bx, by;
        buttonCenter(i, W, H, bx, by);
        if (std::hypot(x - bx, y - by) <= cfg_.buttons[i].radius) return int(i);
    }
    return -1;
}

bool DirectControls::pointerDown(int64_t id, float x, float y, float W, float H, bool touchUi) {
    if (!active() || !touchUi) return false;
    if (int b = buttonAt(x, y, W, H); b >= 0) {   // buttons first: they sit inside the aim stick's area
        if (buttonPointers_[size_t(b)] >= 0) return true;   // a second finger on a held button
        buttonPointers_[size_t(b)] = id;
        downX_[size_t(b)] = dragX_[size_t(b)] = x; downY_[size_t(b)] = dragY_[size_t(b)] = y;
        buttonDown(b);
        return true;
    }
    if (move_.begin(id, x, y, W, H)) return true;
    if (!aim_.begin(id, x, y, W, H)) return false;
    aimDownAt_ = clock_;
    aimMaxDefl_ = aim_.rawDeflection();
    return true;
}

bool DirectControls::pointerMove(int64_t id, float x, float y) {
    if (!active()) return false;
    bool used = move_.move(id, x, y);
    if (!used && aim_.move(id, x, y)) { used = true; aimMaxDefl_ = std::max(aimMaxDefl_, aim_.rawDeflection()); }
    for (size_t i = 0; i < buttonPointers_.size(); ++i)
        if (buttonPointers_[i] == id) { dragX_[i] = x; dragY_[i] = y; used = true; }
    return used;
}

bool DirectControls::pointerUp(int64_t id, float x, float y) {
    if (!active()) return false;
    bool used = move_.end(id);
    if (!used && aim_.end(id)) {
        used = true;
        // a short tap that barely moved the stick: shoot at the nearest target (aim assist)
        if (cfg_.assist.touch && cfg_.assist.tapFire && clock_ - aimDownAt_ <= cfg_.assist.tapTime && aimMaxDefl_ < 0.35f) tapPending_ = true;
    }
    for (size_t i = 0; i < buttonPointers_.size(); ++i)
        if (buttonPointers_[i] == id) {
            dragX_[i] = x; dragY_[i] = y;
            buttonUp(int(i));
            buttonPointers_[i] = -1;
            used = true;
        }
    return used;
}

void DirectControls::cancelAll() {
    move_.cancel();
    aim_.cancel();
    for (size_t i = 0; i < buttonPointers_.size(); ++i)   // held aim / hold buttons: nothing is cast
        if ((buttonPointers_[i] >= 0 || keyHeld_[i]) && cfg_.buttons[i].mode != DirectControlButtonConfig::Mode::Tap)
            events_.push_back({int(i), direct_control::Phase::Cancel, false, 0, 0});
    tapPending_ = false; tapUntil_ = 0;
    std::fill(buttonPointers_.begin(), buttonPointers_.end(), -1);
    std::fill(keyHeld_.begin(), keyHeld_.end(), 0);
}

void DirectControls::buttonDown(int b) {
    if (b < 0 || size_t(b) >= cfg_.buttons.size()) return;
    const auto& bc = cfg_.buttons[size_t(b)];
    if (buttonPointers_[size_t(b)] < 0) keyHeld_[size_t(b)] = 1;
    if (bc.mode == DirectControlButtonConfig::Mode::Tap) events_.push_back({b, direct_control::Phase::Tap, false, 0, 0});
    else events_.push_back({b, direct_control::Phase::Press, false, 0, 0});
}

void DirectControls::buttonUp(int b) {
    if (b < 0 || size_t(b) >= cfg_.buttons.size()) return;
    const auto& bc = cfg_.buttons[size_t(b)];
    const bool touch = buttonPointers_[size_t(b)] >= 0;
    if (!touch && !keyHeld_[size_t(b)]) return;
    keyHeld_[size_t(b)] = 0;
    if (bc.mode == DirectControlButtonConfig::Mode::Tap) return;
    DirectControlButtonEvent e{b, direct_control::Phase::Release, false, 0, 0};
    if (touch && bc.mode == DirectControlButtonConfig::Mode::Aim) {   // the drag aims: direction + share of the range
        const float dx = dragX_[size_t(b)] - downX_[size_t(b)], dy = dragY_[size_t(b)] - downY_[size_t(b)];
        const float len = std::hypot(dx, dy);
        if (len > bc.radius * 0.35f) {
            const float k = std::min(1.0f, len / bc.dragRadius) / len;
            e.hasDir = true; e.dirX = dx * k; e.dirY = dy * k;
        }
    }
    events_.push_back(e);
}

void DirectControls::setShown(const std::string& id, bool on) {
    for (size_t i = 0; i < cfg_.buttons.size() && i < shown_.size(); ++i) {
        if (id.empty() || cfg_.buttons[i].id != id || bool(shown_[i]) == on) continue;
        shown_[i] = on ? 1 : 0;
        if (!on && buttonPointers_[i] >= 0) {   // a finger on a button that goes away: release it (hold stops)
            buttonUp(int(i));
            buttonPointers_[i] = -1;
        }
    }
}

bool DirectControls::actionHeld(const std::string& action) const {
    for (size_t i = 0; i < cfg_.buttons.size() && i < buttonPointers_.size(); ++i)
        if (buttonPointers_[i] >= 0 && cfg_.buttons[i].action == action) return true;
    return false;
}

// ================================================================= camera

void DirectControls::snapCamera(render::Camera& cam, render::float3 hero, float mapW, float mapH) {
    follow_.reset();
    updateCamera(cam, hero, true, 0, mapW, mapH);
}

void DirectControls::updateCamera(render::Camera& cam, render::float3 hero, bool haveHero, float dt, float mapW, float mapH) {
    render::CameraFollowInput in;
    in.focus = hero; in.haveFocus = haveHero;
    in.moveX = moveDirX_; in.moveZ = moveDirZ_;
    in.aiming = aiming_; in.aimX = aimDirX_; in.aimZ = aimDirZ_;
    in.moveLookAhead = stickLook_;
    in.mapW = mapW; in.mapH = mapH; in.dt = dt;
    follow_.update(cfg_.camera, in, cam);
}

float DirectControls::fogScale() const { return render::cameraFogScale(cfg_.camera); }

} // namespace nemi::game
