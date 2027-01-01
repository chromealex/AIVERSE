// Proxy surface of a splat scan (stage G6, docs/splats.md): splats are not geometry, so collision, navigation and
// placement need a stand-in. The proxy is a top-surface height grid in the scan's object space (engine axes, Y up):
// every splat with opacity >= minOpacity lands in the cell under its centre and raises that cell's top to
// centre.y + extentSigma * sigma_y (sigma_y = the splat's world-vertical standard deviation, from rotation and
// scale). Cells hit by fewer than minSplats splats are dropped as floaters.
//
// CPU reference in engine/fledge/splat_ground.fdg; GPU twin GpuSplatProxy.h (one body for Vulkan / GLES / Metal), check Tolerance: the proxy is
// baked data (the scan is presentation; a game that collides with it uses the baked grid, not a per-machine
// recomputation). Stated bound, checked by tests/render/splat_gpu_fixture.h: per-cell counts identical, tops within
// 1 mm, at most 0.1% of cells off (a splat whose centre or top sits on a cell / millimetre boundary).
// splatProxyMesh() turns the grid into triangles (O(cells) output formatting, outside the twin rule).
#pragma once
#include "SplatCloud.h"

#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render::splat {

struct SplatProxyParams {
    float cellSize = 0.25f;     // metres (object space)
    float minOpacity = 0.5f;
    uint32_t minSplats = 2;
    float extentSigma = 1.0f;   // top = centre.y + extentSigma * sigma_y
    uint32_t maxCells = 1u << 22;
};

struct SplatProxyGrid {
    uint32_t nx = 0, nz = 0;
    float originX = 0, originZ = 0, cell = 0.25f, baseY = 0;   // cell (0,0) starts at (originX, originZ)
    std::vector<uint32_t> top;     // 0 = empty, else 1 + millimetres above baseY
    std::vector<uint32_t> count;   // splats that landed in the cell
    bool valid() const { return nx && nz && top.size() == size_t(nx) * nz; }
    bool filled(uint32_t x, uint32_t z) const { return top[size_t(z) * nx + x] != 0; }
    float topY(uint32_t x, uint32_t z) const { return baseY + float(top[size_t(z) * nx + x] - 1) * 0.001f; }
    // Height of the proxy at object-space (x, z); false outside the grid or over an empty cell.
    bool heightAt(float x, float z, float& y) const {
        if (!valid()) return false;
        const float fx = std::floor((x - originX) / cell), fz = std::floor((z - originZ) / cell);
        if (fx < 0 || fz < 0 || fx >= float(nx) || fz >= float(nz)) return false;
        const uint32_t ix = uint32_t(fx), iz = uint32_t(fz);
        if (!filled(ix, iz)) return false;
        y = topY(ix, iz);
        return true;
    }
    uint32_t filledCells() const { uint32_t n = 0; for (uint32_t t : top) n += t != 0; return n; }
};

// Per-splat input in the kernel layout (pos.xyz + opacity, quaternion xyzw, scale.xyz + 0).
struct SplatProxySource { float a[4], b[4], c[4]; };
static_assert(sizeof(SplatProxySource) == 48);

// Uniforms of the kernel (and the CPU reference): grid frame and thresholds.
struct alignas(16) SplatProxyUniforms {
    float frame[4];      // originX, originZ, 1 / cell, baseY
    float shape[4];      // minOpacity, extentSigma, 0, 0
    uint32_t info[4];    // splats, nx, nz, 0
};

std::vector<SplatProxySource> packSplatProxySources(const SplatCloud& c);

// Grid frame from the cloud bounds; false when the cloud is empty or the grid would exceed maxCells.
bool makeSplatProxyGrid(const SplatCloud& c, const SplatProxyParams& p, SplatProxyGrid& g, SplatProxyUniforms& u);

void buildSplatProxyCpu(std::span<const SplatProxySource> src, const SplatProxyUniforms& u, SplatProxyGrid& g);

// Floater removal after the scatter (CPU and GPU paths alike).
void finishSplatProxy(SplatProxyGrid& g, uint32_t minSplats);

bool buildSplatProxy(const SplatCloud& c, const SplatProxyParams& p, SplatProxyGrid& g);

// Blocky triangle mesh of the grid (object space): a top quad per filled cell and walls down to the neighbour's
// top (or to baseY next to an empty cell / the edge). Counter-clockwise seen from outside.
struct SplatProxyMesh { std::vector<float> positions; std::vector<uint32_t> indices; };

SplatProxyMesh splatProxyMesh(const SplatProxyGrid& g);

} // namespace nemi::render::splat
