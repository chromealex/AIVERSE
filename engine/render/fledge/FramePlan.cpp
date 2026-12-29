#include "engine/render/PrismaRenderGraph.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;

PrismaGraphPlan PrismaRenderGraph::compile() const {
    PrismaGraphPlan plan;
    std::vector<FramePicture> pictures;
    std::vector<FrameUse> uses(resources_.size());
    std::vector<FrameSlot> slots(resources_.size());
    std::vector<fl_str> names, passes;
    std::vector<int32_t> links;
    for (const auto& r : resources_) {
        pictures.push_back({int(r.format), int(r.width), int(r.height), (r.external ? 1 : 0) | (r.history ? 2 : 0) | (r.allowAlias ? 4 : 0)});
        names.push_back(given(r.name));
    }
    for (const auto& p : passes_) {
        passes.push_back(given(p.name));
        for (const auto* list : {&p.reads, &p.writes, &p.after}) links.push_back(int(list->size()));
        for (const auto* list : {&p.reads, &p.writes, &p.after}) links.insert(links.end(), list->begin(), list->end());
    }
    int64_t bytes[2] = {};
    const ThreadMemory memory;
    fl_arr_int order{};
    plan.resources.resize(resources_.size());
    if (nemi_fdg_frame_plan(items(std::span(pictures)), {names.data(), int64_t(names.size())}, {passes.data(), int64_t(passes.size())}, items(std::span(links)),
                            items(std::span(uses)), items(std::span(slots)), {bytes, 2}, &order)) {
        plan.error = nemi_fdg_error();
        return plan;
    }
    plan.valid = true;
    plan.order.assign(order.ptr, order.ptr + order.len);
    for (size_t i = 0; i < uses.size(); ++i) plan.resources[i] = {uses[i].first, uses[i].last, uses[i].slot};
    for (const FrameSlot& s : std::span(slots).first(size_t(bytes[1])))
        plan.slots.push_back({PrismaGraphFormat(s.format), uint32_t(s.width), uint32_t(s.height), s.last, s.own != 0, uint64_t(s.bytes)});
    plan.bytes = uint64_t(bytes[0]);
    return plan;
}

} // namespace nemi::render
