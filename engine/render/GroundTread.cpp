// Calls ground_tread.fdg and tread_roots.fdg for GroundTread.h and GroundTreadModel.h.
#include "GroundTreadModel.h"
#include "PoseCalls.h"
#include <cmath>

namespace nemi::render {

struct TreadField::State {
    TreadMap map{};
    std::vector<TreadCell> cells = std::vector<TreadCell>(size_t(kTreadSide) * kTreadSide);
    std::vector<int32_t> live = std::vector<int32_t>(size_t(kTreadSide) * kTreadSide);
};
#define TREAD state_->map, {state_->cells.data(), int64_t(state_->cells.size())}, {state_->live.data(), int64_t(state_->live.size())}, {bytes_.data(), int64_t(bytes_.size())}

void TreadField::configure(const TreadConfig& config, float reach) {
    config_ = config;
    if (!state_) state_ = std::make_shared<State>(), state_->map.now = -1e30;
    state_->map.cell = nemi_fdg_tread_size(reach);
    clear();
}

void TreadField::clear() {
    if (!state_) state_ = std::make_shared<State>(), state_->map.now = -1e30, state_->map.cell = .25f;
    bodies_.clear();
    bytes_.resize(size_t(kTreadSide) * (kTreadSide + 1) * 4);
    state_->map.recover = config_.recover, state_->map.strength = config_.strength;
    state_->map = nemi_fdg_tread_clear(TREAD);
}

float TreadField::cell() const { return state_ ? state_->map.cell : .25f; }
size_t TreadField::live() const { return state_ ? size_t(state_->map.live) : 0; }

void TreadField::step(const std::vector<TreadBody>& bodies, float focusX, float focusZ, double now) {
    if (!state_ || !std::isfinite(now) || !std::isfinite(focusX) || !std::isfinite(focusZ)) return;
    if (now < state_->map.now - 1e-3) clear();
    state_->map.now = now;
    ++frame_;
    const SmallMemory memory;
    state_->map = nemi_fdg_tread_place(TREAD, focusX, focusZ);
    for (const auto& b : bodies) {
        if (!std::isfinite(b.pos.x) || !std::isfinite(b.pos.y) || !std::isfinite(b.pos.z) || !(b.radius > 0) || !(b.height > 0)) continue;
        auto [it, fresh] = bodies_.try_emplace(b.id, Seen{b.pos, frame_});
        Seen& s = it->second;
        const float dx = b.pos.x - s.pos.x, dz = b.pos.z - s.pos.z, far = 4.f * b.radius + 2.f;
        press(!fresh && dx * dx + dz * dz < far * far ? s.pos : b.pos, b.pos, b.radius, b.height);   // farther in one frame: it was put there
        s = {b.pos, frame_};
    }
    if ((frame_ & 63u) == 0) std::erase_if(bodies_, [&](const auto& e) { return e.second.frame + 64 < frame_; });
    if (state_->map.live && (now - state_->map.packed) * kTreadHz >= 1.) state_->map = nemi_fdg_tread_pack(TREAD);
}

void TreadField::press(const float3& from, const float3& to, float radius, float height) {
    if (state_) state_->map = nemi_fdg_tread_press(TREAD, given(from), given(to), radius, height);
}

float3 TreadField::bend(const float3& root, float high, float amount) const {
    if (!state_) return {0, 0, 0};
    const vec3 v = nemi_fdg_tread_bend(state_->map, {const_cast<uint8_t*>(bytes_.data()), int64_t(bytes_.size())}, given(root), high, amount);
    return {v.x, v.y, v.z};
}

bool TreadField::upload(gfx::Device& dev) {
    if (!state_) clear();
    int &from = state_->map.from, &to = state_->map.to;
    if (!texture_.valid()) {
        gfx::TextureDesc d;
        d.width = kTreadSide; d.height = kTreadSide + 1;
        d.format = gfx::PixelFormat::RGBA8;
        d.filter = gfx::Filter::Nearest; d.repeat = false; d.mipmaps = false;
        d.data = bytes_.data(); d.label = "ground tread";
        texture_ = dev.createTexture(d);
    } else if (from < to) {
        dev.updateTexture(texture_, 0, from, kTreadSide, to - from,
                          bytes_.data() + size_t(from) * kTreadSide * 4, kTreadSide * 4);
    }
    from = kTreadSide + 1, to = 0;
    return texture_.valid();
}

float tread_detail::packUv(float uv, float share) { return nemi_fdg_tread_uv_pack(uv, share); }
float tread_detail::unpackUv(float uv) { return nemi_fdg_tread_uv_unpack(uv); }

bool writeTreadRoots(Model& m, TreadModel& out) {
    if (m.vertices.empty() || m.indices.empty() || m.bindWorld.size() != m.nodes.size()) return false;
    // Where each mesh stands in the model; a coarse level stands where its fine one does.
    std::vector<int> node(m.meshes.size(), -1);
    for (size_t i = 0; i < m.nodes.size(); ++i)
        if (const int k = m.nodes[i].mesh; k >= 0 && size_t(k) < node.size() && node[size_t(k)] < 0) node[size_t(k)] = int(i);
    for (size_t k = 0; k < m.meshes.size(); ++k)
        for (const auto& l : m.meshes[k].lods)
            if (l.mesh >= 0 && size_t(l.mesh) < node.size() && node[size_t(l.mesh)] < 0) node[size_t(l.mesh)] = node[k];
    std::vector<::mat4> places(m.meshes.size());
    std::vector<TreadPart> parts;
    for (size_t k = 0; k < m.meshes.size(); ++k) {
        if (node[k] < 0) continue;
        places[k] = given(m.bindWorld[size_t(node[k])]);
        for (const auto& p : m.meshes[k].primitives) parts.push_back({int32_t(k), int32_t(p.firstIndex), int32_t(p.indexCount)});
    }
    const ThreadMemory memory;
    const TreadRoots r = nemi_fdg_tread_roots({reinterpret_cast<BodyPoint*>(m.vertices.data()), int64_t(m.vertices.size())}, {m.indices.data(), int64_t(m.indices.size())},
                                              {parts.data(), int64_t(parts.size())}, {places.data(), int64_t(places.size())}, given(m.boundsMin), given(m.boundsMax));
    if (!r.done) return false;
    out.reach = r.reach, out.up = r.up;
    return true;
}

TreadModel bindTread(Model& m, gfx::TextureHandle map) {
    TreadModel out;
    out.height = std::max(m.boundsMax.y, 0.f);
    if (m.vb.valid() || !map.valid() || m.skinned() || m.materials.empty()) return out;
    for (const auto& mat : m.materials) if (mat.shaderGraph) return out;
    (void)writeTreadRoots(m, out);
    Image img;
    img.name = "ground-tread";
    img.width = kTreadSide; img.height = kTreadSide + 1;
    img.nearest = true; img.repeat = false; img.preserveAlphaCoverage = false;
    img.tex = map; img.borrowedTexture = true;
    const int slot = int(m.images.size());
    m.images.push_back(std::move(img));
    for (auto& mat : m.materials) { mat.shaderGraph = treadGraph(); mat.graphTextures[0] = slot; }
    m.batching.mergeRigid = false;                    // each mesh keeps its own axes
    m.markMaterialChanged();
    out.rooted = true;
    return out;
}

} // namespace nemi::render
