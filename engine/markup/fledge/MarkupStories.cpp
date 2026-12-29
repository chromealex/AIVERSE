// The C++ side of MarkupCauses.h and MarkupRepro.h: causes of a change and the replay of a marked frame. The code is engine/fledge/markup_story.fdg.
#include "engine/fledge/Call.h"
#include "engine/markup/MarkupRepro.h"

namespace nemi::markup {
using namespace nemi::fledge::detail;

namespace {
std::vector<fl_str> words(std::span<const std::string> terms) {
    std::vector<fl_str> out;
    for(const auto& t : terms) out.push_back(given(t));
    return out;
}

std::string causeName(bool state, int i) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_cause_name(state, i));
}
} // namespace

std::string CauseReport::state() const { return causeName(true, int(status)); }
std::string CauseReport::name(Kind k) { return causeName(false, int(k)); }

std::string CauseReport::value(const ExecutionTrace::Value& v) const {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_value(int(kind), items(std::span(v.components))));
}

namespace {
// The nodes as rows of numbers, as markup_story.fdg has them.
std::pair<std::vector<int64_t>, std::vector<fl_str>> rowsOf(const std::vector<CauseReport::Node>& nodes) {
    std::vector<int64_t> rows;
    std::vector<fl_str> systems;
    for(const auto& n : nodes) {
        rows.insert(rows.end(), {n.id, n.tick, int64_t(n.kind), n.parent, n.context, n.previous, n.type, n.player, n.seq, n.index, n.a.valid(), int64_t(n.a.packed()),
                                 n.b.valid(), int64_t(n.b.packed())});
        rows.insert(rows.end(), n.before.components.begin(), n.before.components.end());
        rows.insert(rows.end(), n.after.components.begin(), n.after.components.end());
        systems.push_back(given(n.system));
    }
    return {std::move(rows), std::move(systems)};
}
} // namespace

std::vector<std::string> CauseReport::trail(const Node& change) const {
    if(nodes.empty()) return {};
    auto [rows, systems] = rowsOf(nodes);
    const ThreadMemory memory;
    return texts(nemi_fdg_mark_trail(items(std::span(rows)), items(std::span(systems)), int(change.id - nodes.front().id)));
}

Json CauseReport::json(std::span<const std::string> terms) const {
    std::array<int64_t, 7> facts{int64_t(entity.packed()), int64_t(kind), int64_t(status), start, end, gaps, evicted};
    auto [rows, systems] = rowsOf(nodes);
    auto secret = words(terms);
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_mark_causes(items(std::span(facts)), given(component), given(field), items(std::span(rows)), items(std::span(systems)),
                                                 items(std::span(secret)))));
}

bool reproPath(std::string_view p) noexcept { const SmallMemory memory; return nemi_fdg_mark_path_good(given(p)); }

Json reproEntityTrace(const Replay& r, const ReproPoint& at, ReproSelection pick, std::span<const std::string> terms) {
    if(!entityTarget(pick.packed) || !at.valid || at.tick != r.endTick || at.checksum != r.finalChecksum || at.executedCount != r.commands.size()) return {};
    const auto entity = Entity::fromPacked(pick.packed);
    std::vector<uint64_t> events, units;
    for(const auto& e : at.eventTail) events.insert(events.end(), {e.a.packed(), e.b.packed(), e.type, e.presentation == SimEvent::Presentation::MotionFinished});
    // The newest commands are enough.
    const size_t first = r.commands.size() > 4096 ? r.commands.size() - 4096 : 0;
    std::vector<int64_t> commands;
    std::vector<int32_t> edits;
    std::vector<std::string> names;
    for(size_t i = first; i < r.commands.size(); ++i) {
        const auto& c = r.commands[i];
        commands.insert(commands.end(), {c.tick, c.type, c.player, int64_t(c.target.packed()), int64_t(c.units.size())});
        for(const auto& u : c.units) units.push_back(u.packed());
        LiveEdit edit;
        if(c.type == kLiveEditCommand && decodeLiveEdit(c, edit) && edit.entity == entity) {
            edits.insert(edits.end(), {int32_t(i - first), int32_t(edit.op)});
            names.insert(names.end(), {edit.component, edit.field});
        }
    }
    auto secret = words(terms);
    GivenTexts named(names);
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_mark_trace(pick.packed, pick.projected, items(std::span(events)), int64_t(at.skippedEvents), items(std::span(commands)),
                                                items(std::span(units)), items(std::span(edits)), named, int64_t(first), items(std::span(secret)))));
}

std::string reproManifest(const Replay& r, FrameKey frame, std::optional<std::uint64_t> mapIndex, std::string_view replayFile, const ReproPoint* at,
                          std::optional<ReproSelection> selection, std::span<const std::string> terms) {
    std::vector<uint64_t> n{r.seed, uint64_t(r.tickRate), r.endTick, r.finalChecksum, r.commands.size(), frame.epoch, frame.serial, frame.width, frame.height};
    if(mapIndex) n.push_back(*mapIndex);
    std::array<fl_str, 4> names{given(replayFile), given(r.module), given(r.rulesPath), given(r.mapPath)};
    std::string about, why;
    if(at && selection) {
        const auto trace = reproEntityTrace(r, *at, *selection, terms);
        if(trace.isObject()) {
            about = trace.dump(-1);
            if(at->causes && at->causes->entity.packed() == selection->packed) why = at->causes->json(terms).dump(-1);
        }
    }
    const ThreadMemory memory;
    return text(nemi_fdg_mark_manifest(items(std::span(names)), items(std::span(n)), given(about), given(why)));
}

} // namespace nemi::markup
