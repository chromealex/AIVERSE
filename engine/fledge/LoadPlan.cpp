#include "LoadPlan.h"
#include "Call.h"

namespace nemi::fledge::loading {
using namespace nemi::fledge::detail;

static_assert(sizeof(Kind) == sizeof(LoadKind) && sizeof(Thing) == sizeof(LoadThing));

float reach(float streaming, float wide, float high) { return nemi_fdg_load_reach(streaming, wide, high); }
float far(float x, float z, float reach) { return nemi_fdg_load_far(x, z, reach); }

void marks(std::span<const Thing> things, std::span<const Kind> kinds, const Look& look, std::span<int> out) {
    nemi_fdg_load_marks(items(things), items(kinds), {look.x, look.z}, look.ring, look.seen, look.planet, items(out));
}

std::vector<Task> tasks(std::span<const int> marks, std::span<const Kind> kinds, const Look& look, bool warm) {
    std::vector<Task> out(marks.size());
    nemi_fdg_load_tasks(items(marks), items(kinds), look.ring, look.planet, warm, items(std::span(out)));
    return out;
}

int nearest(std::span<const Thing> things, std::span<const Kind> kinds, const Look& look, std::span<const int> waiting) {
    const ThreadMemory memory;
    return nemi_fdg_load_nearest(items(things), items(kinds), {look.x, look.z}, items(waiting));
}

int warmup(std::string_view word, int other) { return nemi_fdg_load_warmup(given(word), other); }
float progress(size_t done, float part, size_t all, bool shadersReady) { return nemi_fdg_load_progress(float(done), part, int32_t(all), shadersReady); }

} // namespace nemi::fledge::loading
