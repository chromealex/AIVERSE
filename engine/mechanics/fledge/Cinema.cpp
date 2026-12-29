#include "engine/mechanics/fledge/Cinema.h"
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

#define SHEET(s) items(std::span(s.head)), items(s.cues), items(std::span(s.syncs)), items(std::span(s.waits)), items(std::span(s.listed)), items(std::span(s.keys)), \
                 items(std::span(s.steps)), items(std::span(s.marks)), items(std::span(s.places)), items(std::span(s.actors))
#define LISTS(r) items(std::span(r.done)), items(std::span(r.records)), items(std::span(r.markers)), items(std::span(r.people)), items(std::span(r.results)), \
                 items(std::span(r.queue)), items(std::span(r.ties))

int64_t clockPace(int64_t much, int64_t of) { return nemi_fdg_cutscene_pace(much, of); }
std::string clocksFault(LifeWords domains) {
    const SmallMemory memory;
    return text(nemi_fdg_cutscene_clocks_fault(items(domains)));
}
bool soundClockAsk(LifeWords domains, std::span<const int64_t, 6> ask) { return nemi_fdg_cutscene_ask_sound(items(domains), items(ask)); }
bool soundClocks(LifeWords clocks, LifeWords active, int64_t next, int64_t last, bool begun) {
    return nemi_fdg_cutscene_clocks_sound(items(clocks), items(active), next, last, begun);
}
bool clocksFit(LifeWords domains, LifeWords clocks, LifeWords active, int64_t next, int64_t last, bool begun) {
    const SmallMemory memory;
    return nemi_fdg_cutscene_clocks_fit(items(domains), items(clocks), items(active), next, last, begun);
}
bool stepClocks(const ClockTick& c, std::span<int64_t, 3> told) {
    const SmallMemory memory;
    return nemi_fdg_cutscene_clocks_step(items(c.domains), items(c.clocks), items(c.active), c.count, c.next, c.last, c.begun, c.tick, items(c.add), items(c.cancel),
                                         items(c.tags), items(c.events), items(c.domainTicks), items(told));
}

bool soundKeyOptions(std::span<const int64_t, 5> options) { return nemi_fdg_cutscene_options_sound(items(options)); }
std::string keysFault(std::span<const int64_t, 16> keys, LifeWords steps) {
    const SmallMemory memory;
    return text(nemi_fdg_cutscene_keys_fault(items(keys), items(steps)));
}
std::pair<uint32_t, uint32_t> keysWindow(uint32_t open, uint32_t close, int64_t thousandths) {
    const auto both = uint64_t(nemi_fdg_cutscene_keys_window(open, close, thousandths));
    return {uint32_t(both), uint32_t(both >> 32)};
}
void startKeys(std::span<const int64_t, 16> keys, LifeWords steps, std::span<const int64_t, 5> options, uint32_t tick, std::span<int64_t, 14> to) {
    nemi_fdg_cutscene_keys_start(items(keys), items(steps), items(options), tick, items(to));
}
int32_t judgeKeys(std::span<const int64_t, 16> keys, LifeWords steps, std::span<int64_t, 14> progress, LifeWords inputs, uint32_t tick) {
    return nemi_fdg_cutscene_keys_judge(items(keys), items(steps), items(progress), items(inputs), tick);
}
bool soundKeys(std::span<const int64_t, 14> progress) { return nemi_fdg_cutscene_keys_sound(items(progress)); }

template <class S> std::string sceneFault(const SceneSheet<S>& s, LifeWords clocks, LifeWords presets) {
    const ThreadMemory memory;
    return text(pick<S>(nemi_fdg_cutscene_fault, nemi_fdg_cutscene_fault_float)(SHEET(s), items(clocks), items(presets)));
}
std::string sceneRulesFault(LifeWords clocks, LifeWords presets, int64_t scenes) {
    const SmallMemory memory;
    return text(nemi_fdg_cutscene_rules_fault(items(clocks), items(presets), scenes));
}

std::vector<std::array<int64_t, 4>> sceneStopRows(LifeWords syncs, LifeWords keys) {
    const SmallMemory memory;
    const fl_arr_long rows = nemi_fdg_cutscene_stops(items(syncs), items(keys));
    std::vector<std::array<int64_t, 4>> out(size_t(rows.len / 4));
    std::copy(rows.ptr, rows.ptr + rows.len, reinterpret_cast<int64_t*>(out.data()));
    return out;
}

bool soundScenePerson(std::span<const int64_t, 6> person) { return nemi_fdg_cutscene_person_sound(items(person)); }
bool soundSceneRecord(int64_t over, LifeWords markers) { return nemi_fdg_cutscene_record_sound(over, items(markers)); }
bool soundSceneTies(LifeWords ties) { return nemi_fdg_cutscene_ties_sound(items(ties)); }
bool soundScene(const SceneRows& rows) {
    const SmallMemory memory;
    return nemi_fdg_cutscene_state_sound(items(std::span(rows.state)), LISTS(rows));
}
template <class S> bool sceneFits(const SceneRows& rows, const SceneSheet<S>& s) {
    const ThreadMemory memory;
    return pick<S>(nemi_fdg_cutscene_state_fits, nemi_fdg_cutscene_state_fits_float)(items(std::span(rows.state)), LISTS(rows), SHEET(s));
}
template <class S> bool stepSceneRows(SceneRows& rows, const SceneSheet<S>& s, uint32_t tick, const SceneAsked<S>& a, LifeRow& out) {
    const ThreadMemory memory;
    const fl_arr_long got = pick<S>(nemi_fdg_cutscene_step, nemi_fdg_cutscene_step_float)(
        items(std::span(rows.state)), LISTS(rows), SHEET(s), items(std::span(a.others)), items(std::span(a.othersPeople)), tick, items(std::span(a.orders)),
        items(std::span(a.ties)), items(std::span(a.finished)), items(std::span(a.markers)), items(std::span(a.standing)), items(std::span(a.spots)), items(a.arrived),
        items(std::span(a.keys)), items(std::span(a.steps)), items(a.options));
    out.assign(got.ptr, got.ptr + got.len);
    return got.len > 0;
}
#define EACH(S)                                                                     \
    template std::string sceneFault(const SceneSheet<S>&, LifeWords, LifeWords);    \
    template bool sceneFits(const SceneRows&, const SceneSheet<S>&);                \
    template bool stepSceneRows(SceneRows&, const SceneSheet<S>&, uint32_t, const SceneAsked<S>&, LifeRow&);
EACH(Fixed)
EACH(FloatReal)

void readScenes(const Json& file, LifeRow& out) {
    JsonRows all;
    all.add(file);
    const ThreadMemory memory;
    fl_arr_long got{};
    if (nemi_fdg_cutscene_read({reinterpret_cast<uint8_t*>(all.texts.data()), int64_t(all.texts.size())}, items(std::span<const JsonRows::Spot>(all.rows)), &got) != 0)
        throw JsonError(nemi_fdg_error());
    out.assign(got.ptr, got.ptr + got.len);
}

} // namespace nemi::fledge
