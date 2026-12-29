#pragma once

// CHRONOS records admitted semantic commands. Replaying a proposal still requires
// the host's normal ownership, action, resource and world checks on that tick.
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Doubles.h"
#include "engine/sim/Command.h"
#include <cstddef>
#include <optional>

namespace nemi::lib::mechanics {

// Type zero is an idle tick. Reserve a slot even when the actor did nothing.
struct ChronosFrame {
    uint16_t type = 0;
    uint8_t flags = 0;
    Entity target{};
    Vec3 point{};
    int64_t param = 0;
    bool operator==(const ChronosFrame&) const = default;
};

// Data-only component. Copy it once onto a double to detach its timeline.
struct ChronosClip {
    Entity source{};
    uint8_t player = 0;
    uint32_t tickRate = 0;
    uint32_t firstTick = 0;
    uint32_t oldest = 0;
    std::vector<ChronosFrame> frames;
    Entity actor{};
    uint32_t startTick = 0;
    uint32_t cursor = 0;
};

inline constexpr uint32_t kChronosMaxRate = 120;
inline constexpr uint32_t kChronosSeconds = 30;

// The rules are in engine/fledge/chronos.fdg, which reads the frames where they lie.
static_assert(sizeof(ChronosFrame) == 48 && offsetof(ChronosFrame, flags) == 2 && offsetof(ChronosFrame, target) == 4 &&
              offsetof(ChronosFrame, point) == 16 && offsetof(ChronosFrame, param) == 40);
namespace chronos {
inline fledge::ClipWords words(const ChronosClip& c) {
    return {int64_t(c.source.packed()), c.player, c.tickRate, c.firstTick, c.oldest, int64_t(c.frames.size()),
            int64_t(c.actor.packed()), c.startTick, c.cursor};
}
} // namespace chronos

inline bool valid(const ChronosFrame& f) { return fledge::soundFrames<Real>({&f, 1}); }
inline bool chronosShape(const ChronosClip& c) { return fledge::clipShaped(chronos::words(c)); }

// GPU-TWIN: exempt — single command dispatch and bounded archive validation.
// SIMD: exempt — scalar control and save I/O, no bulk simulation kernel.
inline bool valid(const ChronosClip& c) {
    return chronosShape(c) && fledge::soundFrames<Real>({c.frames.data(), c.frames.size()});
}

// Pass nullptr for idle. Only already authorized single-actor commands without
// opaque scripts are supported. Refusal leaves the clip untouched.
[[nodiscard]] inline bool recordChronos(ChronosClip& c, const World& world, uint32_t tick, const Command* cmd) {
    auto w = chronos::words(c);
    if (!world.alive(c.source) || !fledge::clipRecords(w, tick)) return false;
    ChronosFrame frame;
    if (cmd) {
        if (cmd->tick != tick || cmd->player != c.player || cmd->units.size() != 1 ||
            cmd->units.front() != c.source || !cmd->type || !cmd->args.empty() ||
            (cmd->target.valid() && !world.alive(cmd->target))) return false;
        frame = {cmd->type, cmd->flags, cmd->target, cmd->point, cmd->param};
        if (!valid(frame)) return false;
    }
    const auto place = size_t(fledge::clipPlace(w));
    if (c.frames.empty()) c.frames.reserve(c.tickRate * kChronosSeconds);
    if (place < c.frames.size()) c.frames[place] = frame;
    else c.frames.push_back(frame);
    c.firstTick = uint32_t(w[3]);
    c.oldest = uint32_t(w[4]);
    return true;
}

[[nodiscard]] inline bool startChronos(ChronosClip& c, const World& world, Entity actor, uint32_t tick) {
    auto w = chronos::words(c);
    if (!world.alive(actor) || !world.alive(c.source) || !valid(c) ||
        !fledge::clipStarts(w, actor.packed(), tick)) return false;
    c.actor = actor;
    c.startTick = tick;
    return true;
}

enum class ChronosStep { Rejected, Idle, StaleTarget, Proposed };
struct ChronosResult {
    ChronosStep step = ChronosStep::Rejected;
    std::optional<Command> proposal;
};

[[nodiscard]] inline ChronosResult stepChronos(ChronosClip& c, const World& world, uint32_t tick) {
    const auto w = chronos::words(c);
    const auto next = world.alive(c.actor) ? fledge::clipNext(w, tick) : -1;
    if (next < 0 || !valid(c.frames[size_t(next)])) return {};
    const auto& f = c.frames[size_t(next)];
    ++c.cursor;
    if (!f.type) return {ChronosStep::Idle, {}};
    // A vanished target consumes its slot without delaying later actions.
    const auto target = Entity::fromPacked(fledge::clipAims(w, f.target.packed()));
    if (target.valid() && !world.alive(target)) return {ChronosStep::StaleTarget, {}};
    Command command;
    command.tick = tick;
    command.player = c.player;
    command.type = f.type;
    command.flags = f.flags;
    command.units.push_back(c.actor);
    command.target = target;
    command.point = f.point;
    command.param = f.param;
    return {ChronosStep::Proposed, std::move(command)};
}

inline uint16_t stateKind(const ChronosClip&) { return 176; }
inline void io(Archive& a, ChronosClip& c) {
    auto mode = kNumericMode;
    a(mode, c.source, c.player, c.tickRate, c.firstTick, c.oldest, c.actor, c.startTick, c.cursor);
    const auto n = a.count(c.frames.size());
    if (!a.ok() || mode != kNumericMode || n > kChronosMaxRate * kChronosSeconds) {
        a.fail();
        return;
    }
    if (!a.writing()) c.frames.resize(n);
    for (auto& f : c.frames) {
        a(f.type, f.flags, f.target, f.point, f.param);
        if (!a.ok()) return;
    }
    if (!a.writing() && !valid(c)) a.fail();
}

} // namespace nemi::lib::mechanics
