#pragma once
// A call of post_*.fdg that draws.
#include "PrismaGiven.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/render/PrismaPasses.h"

namespace nemi::render {
// What each call takes first, and what it gives.
struct PrismaDrawingCall {
    gfx::DeviceDoor door;
    std::span<int64_t> all;
    const PrismaDrawing& d;
    int32_t drawn[2] = {};

    explicit PrismaDrawingCall(const PrismaDrawing& drawing) : door(*drawing.device), all(drawing.store.rows()), d(drawing) {}
    fl_arr_long rows() { return {all.data(), int64_t(all.size())}; }
    fl_arr_int pipelines() { return {reinterpret_cast<int32_t*>(const_cast<gfx::PipelineHandle*>(d.pipelines.data())), int64_t(d.pipelines.size())}; }
    DrawnWith with() { return {d.size, int32_t(d.triangle.id), d.passes, d.hdr}; }
    fl_arr_int out() { return {drawn, 2}; }
    gfx::TextureHandle picture() {
        d.passes = drawn[0];
        return {uint32_t(drawn[1])};
    }
};
struct Seeing : View {
    explicit Seeing(const PrismaPassView& s) : View(s.viewProj, s.inverse, s.camera) {}
    operator fl_arr_f32() { return {v, 35}; }
};
inline int32_t id(gfx::TextureHandle t) { return int32_t(t.id); }
inline int32_t id(gfx::PipelineHandle p) { return int32_t(p.id); }
} // namespace nemi::render
