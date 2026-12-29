#include "engine/cables/Cables.h"
#include "engine/fledge/Call.h"
#include <cstddef>
#include <stdexcept>

namespace nemi::cables {
using namespace fledge::detail;

Mesh build(const Options& o, const std::atomic<bool>* cancel) {
    const auto whole = [](unsigned n) { return int32_t(std::min(n, 100000u)); };
    const CableForm form{.sag = o.sag, .radius = o.radius, .repeat = o.uvRepeat, .spacing = o.spacing, .down = {o.down.x, o.down.y, o.down.z},
                         .across = {o.bundleAxis.x, o.bundleAxis.y, o.bundleAxis.z}, .segments = whole(o.segments), .sides = whole(o.sides),
                         .strands = whole(o.strands), .caps = o.caps};
    Mesh m;
    const ThreadMemory memory;
    fl_arr_Full made{};
    if (nemi_fdg_cable(form, items(std::span(o.anchors)),
                       {[](void* stop) { return stop && static_cast<const std::atomic<bool>*>(stop)->load(); }, const_cast<std::atomic<bool>*>(cancel)},
                       {[](void* list, int32_t a, int32_t b, int32_t c) {
                            for (const int32_t i : {a, b, c}) static_cast<std::vector<uint32_t>*>(list)->push_back(uint32_t(i));
                        }, &m.indices},
                       {&m.length, 1}, &made)) {
        if (cancel && cancel->load()) throw std::runtime_error(nemi_fdg_error());
        throw std::invalid_argument(nemi_fdg_error());
    }
    m.vertices.reserve(size_t(made.len));
    for (int64_t i = 0; i < made.len; ++i) {
        const Full& v = made.ptr[i];
        m.vertices.push_back({{v.at.x, v.at.y, v.at.z}, {v.normal.x, v.normal.y, v.normal.z}, {v.u, v.v}});
    }
    return m;
}

} // namespace nemi::cables
