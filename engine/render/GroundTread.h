// Trodden plants (docs/game-format.md § Ground cover): where bodies walked, small plants lie down and rise again.
// Presentation only: nothing here is simulation state, nothing is hashed, saved or read by a game.
//
//   TreadField     CPU map of one square window around the camera. A host reports every body that stands or moves on
//                  the ground (a unit, an animal, a player, a vehicle); the field knows no game types.
//   treadGraph()   the shared material ShaderGraph that bends vertices by that map (graph texture 0).
//
// A cell keeps a lean: the angle a plant is pushed over by (radians, up to kTreadFlat) as an X/Z vector, and the height
// of the body that did it. A plant turns about its root, so grass keeps its length; above the height of the body a plant
// is only carried along, so a hedgehog does not fell a tree.
//
// The bytes of the map are the contract between bend() here and kBody below: keep both the same
// (tests/ground_tread_test.cpp checks bend(), tests/ground_tread_glsl_test.cpp compiles the shader).
//
// GPU-TWIN: exempt — control path over the few cells under moving bodies; the per-vertex work is on the GPU already.
// SIMD: exempt — sparse list of touched cells, tens to a few thousand, visited at most kTreadHz times a second.
#pragma once
#include "engine/gfx/Gfx.h"
#include "engine/render/Math3D.h"
#include "engine/render/graph/ShaderGraph.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace aiverse::render {

inline constexpr int kTreadSide = 256;          // cells along one side of the window
inline constexpr int kTreadSnap = 16;           // the window moves in steps of so many cells
inline constexpr float kTreadFlat = 1.42f;      // radians a trodden plant leans at most
inline constexpr float kTreadTallest = 16.f;    // world units; the height of a body is kept up to here
inline constexpr float kTreadHz = 20.f;         // uploads a second at most

struct TreadConfig {
    float recover = 45;                         // seconds until a trodden plant stands again
    float strength = 1;                         // 0..1 of kTreadFlat
};

// One body on the ground this frame. `id` ties it to the frame before: the ground between the two places is trodden too.
struct TreadBody {
    uint64_t id = 0;
    float3 pos;                                 // where it touches the ground
    float radius = .4f, height = 1;             // world units
};

class TreadField {
public:
    // `reach`: half the width that has to be covered, world units.
    void configure(const TreadConfig& config, float reach) {
        config_ = config;
        cell_ = std::clamp(2.f * reach / float(kTreadSide - 2 * kTreadSnap), .05f, .25f);
        clear();
    }
    void clear() {
        cells_.assign(size_t(kTreadSide) * kTreadSide, {});
        live_.clear(); bodies_.clear();
        bytes_.assign(size_t(kTreadSide) * (kTreadSide + 1) * 4, 0);
        for (size_t i = 0; i < size_t(kTreadSide) * kTreadSide; ++i) rest(i);
        header();
        dirtyFrom_ = 0; dirtyTo_ = kTreadSide + 1;
        packed_ = -1e30; placed_ = false;
    }
    float cell() const { return cell_; }
    size_t live() const { return live_.size(); }
    const std::vector<uint8_t>& bytes() const { return bytes_; }

    // `now`: presentation seconds. Going back in time (another match, a loaded save) forgets every trail.
    void step(const std::vector<TreadBody>& bodies, float focusX, float focusZ, double now) {
        if (cells_.empty() || !std::isfinite(now) || !std::isfinite(focusX) || !std::isfinite(focusZ)) return;
        if (now < now_ - 1e-3) clear();
        now_ = now;
        ++frame_;
        place(focusX, focusZ);
        for (const auto& b : bodies) {
            if (!std::isfinite(b.pos.x) || !std::isfinite(b.pos.y) || !std::isfinite(b.pos.z) || !(b.radius > 0) || !(b.height > 0)) continue;
            auto [it, fresh] = bodies_.try_emplace(b.id, Seen{b.pos, frame_});
            Seen& s = it->second;
            const float dx = b.pos.x - s.pos.x, dz = b.pos.z - s.pos.z, far = 4.f * b.radius + 2.f;
            press(!fresh && dx * dx + dz * dz < far * far ? s.pos : b.pos, b.pos, b.radius, b.height);   // farther in one frame: it was put there
            s = {b.pos, frame_};
        }
        if ((frame_ & 63u) == 0) std::erase_if(bodies_, [&](const auto& e) { return e.second.frame + 64 < frame_; });
        if (!live_.empty() && (now - packed_) * kTreadHz >= 1.) pack();
    }

    // Everything between two places of one body: plants give way to the sides and along the way it went.
    void press(const float3& from, const float3& to, float radius, float height) {
        const float wx = to.x - from.x, wz = to.z - from.z, w2 = wx * wx + wz * wz, way = std::sqrt(w2);
        const float edge = radius + std::max(.35f * radius, cell_);              // full under the body, nothing past here
        const int x0 = std::max(int(std::floor((std::min(from.x, to.x) - edge) / cell_)) - x_, 0);
        const int x1 = std::min(int(std::floor((std::max(from.x, to.x) + edge) / cell_)) - x_, kTreadSide - 1);
        const int z0 = std::max(int(std::floor((std::min(from.z, to.z) - edge) / cell_)) - z_, 0);
        const int z1 = std::min(int(std::floor((std::max(from.z, to.z) + edge) / cell_)) - z_, kTreadSide - 1);
        for (int z = z0; z <= z1; ++z)
            for (int x = x0; x <= x1; ++x) {
                const float px = (float(x_ + x) + .5f) * cell_ - from.x, pz = (float(z_ + z) + .5f) * cell_ - from.z;
                const float t = w2 > 1e-8f ? std::clamp((px * wx + pz * wz) / w2, 0.f, 1.f) : 0.f;
                float ox = px - wx * t, oz = pz - wz * t;
                const float off = std::sqrt(ox * ox + oz * oz);
                if (off >= edge) continue;
                const float k = std::clamp((edge - off) / (edge - radius), 0.f, 1.f), a = kTreadFlat * config_.strength * k * k * (3.f - 2.f * k);
                Cell& c = cells_[size_t(z) * kTreadSide + size_t(x)];
                const float left = c.live ? length(c) * stands(now_ - c.when) : 0.f;
                if (a < left || !(a > .01f)) continue;                            // it lies lower than this body would push it
                if (c.live && left > .5f * a && px * wx + pz * wz < 0) {          // behind it: what it has laid down stays as it lies
                    const float n = length(c), k0 = a / std::max(n, 1e-4f);
                    c = {c.x * k0, c.z * k0, std::max(c.high, std::min(height, kTreadTallest)), now_, true};
                    continue;
                }
                // Sideways out of the body, and with it where it walks; straight under it only the way matters.
                const float aside = off / radius;
                float lx = off > 1e-4f ? ox / off * aside : 0.f, lz = off > 1e-4f ? oz / off * aside : 0.f;
                if (way > 1e-4f) { lx += wx / way * (1.f - .5f * std::min(aside, 1.f)); lz += wz / way * (1.f - .5f * std::min(aside, 1.f)); }
                float n = std::sqrt(lx * lx + lz * lz);
                if (c.live && left > .2f && way <= 1e-4f) { lx = c.x; lz = c.z; n = length(c); }   // standing on it does not turn it round
                if (!(n > 1e-4f)) { lx = 1; lz = 0; n = 1; }
                if (!c.live) live_.push_back(uint32_t(z) * kTreadSide + uint32_t(x));
                c = {lx / n * a, lz / n * a, std::max(c.live ? c.high : 0.f, std::min(height, kTreadTallest)), now_, true};
            }
    }

    // How far a point of a plant moves, `high` above the root of the plant (world). The same words as kBody.
    float3 bend(const float3& root, float high, float amount = 1) const {
        high = std::max(high, 0.f);
        const float u = root.x / cell_ - .5f - float(x_), v = root.z / cell_ - .5f - float(z_);
        if (!(u >= 0 && v >= 0 && u < float(kTreadSide - 1) && v < float(kTreadSide - 1))) return {0, 0, 0};
        const int iu = int(u), iv = int(v);
        const float fu = u - float(iu), fv = v - float(iv);
        float s[3] = {};
        for (int k = 0; k < 4; ++k) {
            const uint8_t* p = &bytes_[(size_t(iv + (k >> 1)) * kTreadSide + size_t(iu + (k & 1))) * 4];
            const float w = (k & 1 ? fu : 1 - fu) * (k >> 1 ? fv : 1 - fv);
            s[0] += w * (float(p[0]) - 128.f) / 127.f; s[1] += w * (float(p[1]) - 128.f) / 127.f; s[2] += w * float(p[2]) / 255.f;
        }
        const float n = std::sqrt(s[0] * s[0] + s[1] * s[1]);
        if (!(n > .002f)) return {0, 0, 0};
        const float a = std::min(n, 1.f) * kTreadFlat * amount, h = std::min(high, s[2] * kTreadTallest);
        const float side = std::sin(a) * h;
        return {s[0] / n * side, (std::cos(a) - 1.f) * h, s[1] / n * side};
    }

    bool upload(gfx::Device& dev) {
        if (!texture_.valid()) {
            gfx::TextureDesc d;
            d.width = kTreadSide; d.height = kTreadSide + 1;
            d.format = gfx::PixelFormat::RGBA8;
            d.filter = gfx::Filter::Nearest; d.repeat = false; d.mipmaps = false;
            d.data = bytes_.data(); d.label = "ground tread";
            texture_ = dev.createTexture(d);
        } else if (dirtyFrom_ < dirtyTo_) {
            dev.updateTexture(texture_, 0, dirtyFrom_, kTreadSide, dirtyTo_ - dirtyFrom_,
                              bytes_.data() + size_t(dirtyFrom_) * kTreadSide * 4, kTreadSide * 4);
        }
        dirtyFrom_ = kTreadSide + 1; dirtyTo_ = 0;
        return texture_.valid();
    }
    // The owner releases after every model that borrows the texture has been retired.
    gfx::TextureHandle texture() const { return texture_; }
    gfx::TextureHandle releaseTexture() { auto t = texture_; texture_ = {}; return t; }

private:
    struct Cell { float x = 0, z = 0, high = 0; double when = 0; bool live = false; };
    struct Seen { float3 pos; uint64_t frame = 0; };
    static float length(const Cell& c) { return std::sqrt(c.x * c.x + c.z * c.z); }
    // The share of the lean that is left after `age` seconds: it lies for a while, then rises slowly.
    float stands(double age) const {
        const float t = std::clamp((float(age) / std::max(config_.recover, .1f) - .15f) / .85f, 0.f, 1.f);
        return 1.f - t * t * (3.f - 2.f * t);
    }
    void rest(size_t i) { bytes_[i * 4] = bytes_[i * 4 + 1] = 128; bytes_[i * 4 + 2] = 0; bytes_[i * 4 + 3] = 255; }
    void touch(int row) { dirtyFrom_ = std::min(dirtyFrom_, row); dirtyTo_ = std::max(dirtyTo_, row + 1); }
    void header() {
        // Last row: the window's low corner in cells (24 bits, from -2^23) and the size of a cell (16 bits, 1/65536).
        const auto put = [&](int texel, uint32_t v) {
            uint8_t* p = &bytes_[(size_t(kTreadSide) * kTreadSide + size_t(texel)) * 4];
            p[0] = uint8_t(v); p[1] = uint8_t(v >> 8); p[2] = uint8_t(v >> 16); p[3] = 255;
        };
        put(0, uint32_t(x_ + (1 << 23))); put(1, uint32_t(z_ + (1 << 23))); put(2, uint32_t(std::lround(cell_ * 65536.f)));
        cell_ = float(std::lround(cell_ * 65536.f)) / 65536.f;
        touch(kTreadSide);
    }
    void place(float fx, float fz) {
        const auto corner = [&](float f) {
            const double c = std::floor(double(f) / double(cell_) / kTreadSnap + .5) * kTreadSnap - kTreadSide / 2;
            return int(std::clamp(c, -8388608., 8388607. - kTreadSide));
        };
        const int nx = corner(fx), nz = corner(fz);
        if (placed_ && nx == x_ && nz == z_) return;
        // Trails that stay inside keep their place in the world.
        struct Kept { uint32_t at; Cell cell; };
        std::vector<Kept> kept;
        kept.reserve(live_.size());
        for (uint32_t i : live_) {
            const int x = int(i % kTreadSide) + x_ - nx, z = int(i / kTreadSide) + z_ - nz;
            if (x >= 0 && z >= 0 && x < kTreadSide && z < kTreadSide) kept.push_back({uint32_t(z) * kTreadSide + uint32_t(x), cells_[i]});
            cells_[i] = {}; rest(i); touch(int(i / kTreadSide));
        }
        live_.clear();
        for (const auto& k : kept) { cells_[k.at] = k.cell; live_.push_back(k.at); }
        x_ = nx; z_ = nz; placed_ = true;
        header();
        pack();
        packed_ = -1e30;                        // this frame's bodies go along
    }
    void pack() {
        size_t keep = 0;
        for (uint32_t i : live_) {
            Cell& c = cells_[i];
            const float left = stands(now_ - c.when);
            touch(int(i / kTreadSide));
            if (!(left * length(c) > .01f)) { c = {}; rest(i); continue; }
            const auto side = [&](float v) { return uint8_t(std::clamp(std::lround(v * left / kTreadFlat * 127.f) + 128l, 1l, 255l)); };
            bytes_[size_t(i) * 4] = side(c.x); bytes_[size_t(i) * 4 + 1] = side(c.z);
            bytes_[size_t(i) * 4 + 2] = uint8_t(std::clamp(std::lround(c.high / kTreadTallest * 255.f), 1l, 255l));
            live_[keep++] = i;
        }
        live_.resize(keep);
        packed_ = now_;
    }

    TreadConfig config_;
    float cell_ = .25f;
    int x_ = 0, z_ = 0;                         // low corner of the window, cells
    bool placed_ = false;
    double now_ = -1e30, packed_ = -1e30;
    uint64_t frame_ = 0;
    std::vector<Cell> cells_;
    std::vector<uint32_t> live_;                // touched cells, each once
    std::unordered_map<uint64_t, Seen> bodies_;
    std::vector<uint8_t> bytes_;
    int dirtyFrom_ = 0, dirtyTo_ = 0;           // rows
    gfx::TextureHandle texture_;
};

namespace tread_detail {
// I.anim = {world height of the root, share of the lean, reach, up axis} (TreadModel::parameters): the last two say how to
// read the way to the root of the plant out of the texture coordinates (GroundTreadModel.h).
inline constexpr const char* kBody = R"(
%VEC4% td_a=floor(SG_TEXEL0(0,%SIDE%)*255.0+0.5),td_b=floor(SG_TEXEL0(1,%SIDE%)*255.0+0.5),td_c=floor(SG_TEXEL0(2,%SIDE%)*255.0+0.5);
%VEC2% td_low=%VEC2%(td_a.x+td_a.y*256.0+td_a.z*65536.0,td_b.x+td_b.y*256.0+td_b.z*65536.0)-8388608.0;
float td_cell=max((td_c.x+td_c.y*256.0+td_c.z*65536.0)/65536.0,0.001);
%VEC2% td_way=(fract(%UV%*8192.0)*2.0-1.0)*I.anim.z;
%VEC3% td_ca=I.anim.w<0.5?sg_c1:sg_c0,td_cb=I.anim.w>1.5?sg_c1:sg_c2;
%VEC2% td_uv=(sg_world.xz+td_ca.xz*td_way.x+td_cb.xz*td_way.y)/td_cell-0.5-td_low;
%VEC3% td_move=%VEC3%(0.0,0.0,0.0);
if(td_uv.x>=0.0&&td_uv.y>=0.0&&td_uv.x<%SIDE%.0-1.0&&td_uv.y<%SIDE%.0-1.0){
  int td_x=int(td_uv.x),td_y=int(td_uv.y);
  %VEC2% td_f=td_uv-%VEC2%(float(td_x),float(td_y));
  %VEC4% td_s=mix(mix(SG_TEXEL0(td_x,td_y),SG_TEXEL0(td_x+1,td_y),td_f.x),
                 mix(SG_TEXEL0(td_x,td_y+1),SG_TEXEL0(td_x+1,td_y+1),td_f.x),td_f.y);
  %VEC2% td_lean=(td_s.xy*255.0-128.0)/127.0;
  float td_n=length(td_lean);
  if(td_n>0.002){
    float td_t=min(td_n,1.0)*%FLAT%*I.anim.y;
    float td_h=min(max(sg_world.y-I.anim.x,0.0),td_s.z*%TALL%);
    td_move=%VEC3%(td_lean.x/td_n*sin(td_t)*td_h,(cos(td_t)-1.0)*td_h,td_lean.y/td_n*sin(td_t)*td_h);
  }
}
%VEC4% td_offset=%VEC4%(dot(td_move,sg_c0)/max(dot(sg_c0,sg_c0),1e-12),
                       dot(td_move,sg_c1)/max(dot(sg_c1,sg_c1),1e-12),
                       dot(td_move,sg_c2)/max(dot(sg_c2,sg_c2),1e-12),0.0);
)";
inline std::string specialize(bool metal) {
    std::string s = kBody;
    const auto rep = [&](const std::string& from, const std::string& to) {
        for (size_t at = 0; (at = s.find(from, at)) != std::string::npos; at += to.size()) s.replace(at, from.size(), to);
    };
    rep("%UV%", metal ? "in.uv" : "a_uv");
    rep("%SIDE%", std::to_string(kTreadSide));
    rep("%FLAT%", std::to_string(kTreadFlat));
    rep("%TALL%", std::to_string(kTreadTallest));
    for (int n = 2; n <= 4; ++n) rep("%VEC" + std::to_string(n) + "%", (metal ? "float" : "vec") + std::to_string(n));
    return s;
}
} // namespace tread_detail

// Shared program of every material that gives way; the picture of the material is unchanged. Works for rotated, scaled
// and node-placed parts (axes of the object at right angles).
inline const std::shared_ptr<const graph::Program>& treadGraph() {
    static const auto program = [] {
        auto p = std::make_shared<graph::Program>();
        p->domain = "material";
        p->minQuality = 0;
        p->textures = {"aiverse:ground-tread"};
        p->outputs["color"] = "sg_input";
        p->outputs["vertexOffset"] = "td_offset";
        p->vertexGlsl = tread_detail::specialize(false);
#if !defined(__EMSCRIPTEN__)
        p->vertexMsl = tread_detail::specialize(true);
#endif
        return std::shared_ptr<const graph::Program>(std::move(p));
    }();
    return program;
}

} // namespace aiverse::render
