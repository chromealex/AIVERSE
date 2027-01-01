// Calls of hero_controls.fdg.
#include "DocumentRows.h"
#include "engine/data/ProjectKeys.h"
#include "engine/platform/KeyNames.h"
#include "engine/view/game/DirectControls.h"

namespace nemi::game {
using namespace fledge::detail;

namespace {
StickLook row(const DirectControlStickConfig& c) {
    return {c.enabled, c.floating, c.radius, c.deadzone, c.area[0], c.area[1], c.area[2], c.area[3], c.center[0], c.center[1]};
}
DirectControlStickConfig config(const StickLook& s) {
    return {s.enabled != 0, s.floating != 0, s.radius, s.still, {s.left, s.top, s.right, s.bottom}, {s.x, s.y}};
}
HeroButton row(const DirectControlButtonConfig& b, bool shown) {
    return {b.abilityIndex, b.weaponStep, b.padButton, int(b.mode), shown, b.dragRadius, b.radius, b.anchor[0], b.anchor[1], b.offset[0], b.offset[1],
            b.color[0], b.color[1], b.color[2]};
}
static_assert(sizeof(ViewDrawVertex) == sizeof(HeroPoint) && offsetof(ViewDrawVertex, rgba) == offsetof(HeroPoint, color));
std::vector<ViewDrawVertex> corners(std::span<const HeroPoint> from) {
    std::vector<ViewDrawVertex> out(from.size());
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), from.data(), from.size_bytes());
    return out;
}
} // namespace

DirectControlControlConfig parseDirectControls(const Json& game, const std::vector<std::string>& heroAbilities, const Json& mapCamera) {
    DirectControlControlConfig c;
    const Json& block = project_keys::control(game);
    if (!block.isObject()) return c;
    const DocumentRows doc(block);
    std::vector<fl_str> abilities;
    for (const auto& a : heroAbilities) abilities.push_back(given(a));
    HeroSettings s{};
    StickLook sticks[2]{};
    {
        const ThreadMemory memory;
        nemi_fdg_hero_read(doc.texts(), doc.spots(), items(std::span(abilities)), direct_control::kEscapeAbility, {&s, 1}, {sticks, 2},
            {[](void* to, HeroButton b, fl_str ability, fl_str key, fl_str action, fl_str id, fl_str icon) {
                DirectControlButtonConfig n;
                n.ability = text(ability); n.abilityIndex = b.ability; n.mode = DirectControlButtonConfig::Mode(b.mode);
                n.dragRadius = b.drag; n.weaponStep = b.step; n.key = int(platform::keyFromName(text(key))); n.padButton = b.pad;
                n.anchor[0] = b.left; n.anchor[1] = b.top; n.offset[0] = b.x; n.offset[1] = b.y; n.radius = b.radius;
                n.action = text(action); n.id = text(id); n.icon = text(icon); n.shown = b.shown != 0;
                n.color[0] = b.r; n.color[1] = b.g; n.color[2] = b.b;
                static_cast<DirectControlControlConfig*>(to)->buttons.push_back(std::move(n));
            }, &c},
            {[](void* to, fl_str action, int32_t command, int64_t param) {
                static_cast<DirectControlControlConfig*>(to)->moduleActions.push_back({text(action), uint16_t(command), param});
            }, &c});
    }
    c.enabled = s.enabled != 0;
    c.touch = DirectControlControlConfig::Touch(s.touch);
    c.mouseAim = DirectControlControlConfig::MouseAim(s.mouse_aim);
    c.screenStick = s.screen != 0;
    c.padDeadzone = s.still;
    c.move = config(sticks[0]);
    c.aim = config(sticks[1]);
    c.assist = {s.help_touch != 0, s.help_pad != 0, s.help_mouse != 0, s.cone, s.range, s.sticky, s.tap != 0, s.tap_time, s.tap_fires};
    render::readCameraFollow(block["camera"], c.camera);
    if (mapCamera.isObject()) render::readCameraFollow(mapCamera, c.camera);   // the map's own framing on top
    render::finishCameraFollow(c.camera);
    return c;
}

bool VirtualStick::begin(int64_t id, float x, float y, float W, float H) {
    if (active_) return false;
    const SmallMemory memory;
    const auto s = nemi_fdg_stick_begin(row(cfg_), {0, ox_, oy_, vx_, vy_}, {x, y}, {W, H});
    if (!s.held) return false;
    active_ = true;
    pointer_ = id;
    ox_ = s.x; oy_ = s.y; vx_ = s.dx; vy_ = s.dy;
    return true;
}

bool VirtualStick::move(int64_t id, float x, float y) {
    if (!active_ || id != pointer_) return false;
    const SmallMemory memory;
    const auto s = nemi_fdg_stick_move(row(cfg_), {1, ox_, oy_, vx_, vy_}, {x, y});
    ox_ = s.x; oy_ = s.y; vx_ = s.dx; vy_ = s.dy;
    return true;
}

void VirtualStick::value(float& x, float& y) const {
    x = y = 0;
    if (!active_) return;
    const SmallMemory memory;
    const auto v = nemi_fdg_stick_value(row(cfg_), {1, ox_, oy_, vx_, vy_});
    x = v.x; y = v.y;
}

void DirectControls::screenToWorldDir(float sx, float sy, float yaw, float& wx, float& wz) {
    const SmallMemory memory;
    const auto w = nemi_fdg_hero_ground(sx, sy, yaw);
    wx = w.x; wz = w.y;
}

direct_control::Ability DirectControls::abilityEvent(const DirectControlButtonEvent& e, int abilityIndex, float yaw) {
    direct_control::Ability a;
    a.index = abilityIndex;
    a.phase = e.phase;
    if (!e.hasDir) return a;
    const SmallMemory memory;
    const auto c = nemi_fdg_hero_cast(e.dirX, e.dirY, yaw);
    a.hasAngle = c.aims != 0;
    a.angle = c.turn;
    a.distance = c.far;
    return a;
}

bool DirectControlEscapePreview::update(float dt, float dirX, float dirZ, const std::function<bool(float, float)>& passable) {
    if (!active) return false;
    const float step = std::min(speed * std::min(std::hypot(dirX, dirZ), 1.0f) * dt, std::max(0.0f, budget - travelled));
    if (step > 0) {
        const SmallMemory memory;
        const auto g = nemi_fdg_hero_flee({x, z, travelled}, dirX, dirZ, step, {[](void* self, float atX, float atZ) {
            const auto& free = *static_cast<const std::function<bool(float, float)>*>(self);
            return !free || free(atX, atZ);
        }, const_cast<std::function<bool(float, float)>*>(&passable)});
        x = g.x; z = g.z; travelled = g.gone;
    }
    timeLeft -= dt;
    if (timeLeft > 0) return false;
    active = false;
    return true;
}

direct_control::Input DirectControls::compose(const DirectControlFrameInput& in, float yaw) {
    clock_ = in.time;
    HeroFrame f{};
    f.time = in.time; f.turn = yaw;
    move_.value(f.move_x, f.move_y);
    aim_.value(f.aim_x, f.aim_y);
    f.pad_x = in.padMoveX; f.pad_y = in.padMoveY; f.pad_aim_x = in.padAimX; f.pad_aim_y = in.padAimY;
    f.keys_x = float(in.right) - float(in.left); f.keys_y = float(in.down) - float(in.up);
    if (in.mouseAim) { f.mouse_x = in.mouseDirX; f.mouse_z = in.mouseDirZ; }
    f.fire = in.fireKey || in.padFire;
    const auto& help = cfg_.assist;
    const ::HeroRules rules{cfg_.padDeadzone, help.cone, help.stickiness, help.tapFireTime, help.touch, help.pad, help.mouse, cfg_.screenStick,
                          cfg_.mouseAim != DirectControlControlConfig::MouseAim::Off};
    static_assert(sizeof(DirectControlFrameInput::Target) == sizeof(HeroTarget));
    const ThreadMemory memory;
    const auto o = nemi_fdg_hero_frame(rules, f, {const_cast<HeroTarget*>(reinterpret_cast<const HeroTarget*>(in.targets.data())), int64_t(in.targets.size())},
                                       {int64_t(lockId_), int64_t(tapId_), tapUntil_, tapPending_});
    lockId_ = uint64_t(o.aim.locked); tapId_ = uint64_t(o.aim.tapped); tapUntil_ = o.aim.until; tapPending_ = o.aim.tap != 0;
    moveDirX_ = o.move_x; moveDirZ_ = o.move_z; aimDirX_ = o.aim_x; aimDirZ_ = o.aim_z;
    aiming_ = o.aims != 0;
    return directControlRequantize(rules_, {o.move_turn, o.move_part, o.aim_turn, o.aims != 0, o.fires != 0});
}

std::vector<ViewDrawBatch> DirectControls::draw(float W, float H, const std::vector<float>& ready) const {
    StickLook looks[2] = {row(cfg_.move), row(cfg_.aim)};
    StickHold holds[2] = {{move_.active_, move_.ox_, move_.oy_, move_.vx_, move_.vy_}, {aim_.active_, aim_.ox_, aim_.oy_, aim_.vx_, aim_.vy_}};
    std::vector<HeroButton> buttons;
    std::vector<ButtonHold> now;
    size_t icons = 0;
    for (size_t i = 0; i < cfg_.buttons.size(); ++i) {
        const auto& b = cfg_.buttons[i];
        const bool icon = shown(i) && !b.icon.empty();
        icons += icon;
        buttons.push_back(row(b, shown(i)));
        now.push_back({buttonPointers_[i] >= 0, icon, dragX_[i] - downX_[i], dragY_[i] - downY_[i], i < ready.size() ? std::clamp(ready[i], 0.0f, 1.0f) : 1.0f});
    }
    const ThreadMemory memory;
    const auto all = nemi_fdg_hero_picture({looks, 2}, {holds, 2}, items(std::span(buttons)), items(std::span(now)), {W, H}, direct_control::kEscapeAbility,
                                           escape_.active ? std::clamp(escape_.progress(), 0.0f, 1.0f) : -1.0f);
    const std::span<const HeroPoint> points(all.ptr, size_t(all.len));
    auto icon = points.last(icons * 6);
    std::vector<ViewDrawBatch> out;
    out.push_back({"", 100, corners(points.first(points.size() - icon.size()))});
    for (size_t i = 0; i < now.size(); ++i) {
        if (!now[i].icon) continue;
        out.push_back({cfg_.buttons[i].icon, 101, corners(icon.first(6))});
        icon = icon.subspan(6);
    }
    return out;
}

ViewDrawBatch DirectControls::drawLock(float x, float y, float r, float time) {
    const ThreadMemory memory;
    const auto all = nemi_fdg_hero_lock(x, y, r, time);
    return {"", 99, corners({all.ptr, size_t(all.len)})};
}

} // namespace nemi::game
