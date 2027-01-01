#pragma once
// A model drawn flat from one side into pictures, for tools/modeling. Written in Fledge (surface_proxy.fdg).
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct SurfaceVertex {
    float x, y, z, nx, ny, nz, u, v;
    float tx, ty, tz, side;
    float r, g, b, a; // 0 to 1
};
struct SurfacePicture {
    int64_t start; // in SurfaceSource::px
    int32_t w, h, repeat, nearest;
};
struct SurfaceLook {
    float r, g, b, a; // linear
    float metallic, roughness, normalScale, occlusion, cutoff;
    float turn, moveX, moveY, scaleX, scaleY;
    int32_t base, metal, normal, shade; // pictures, -1: none
    int32_t masked, twoSided, colored;
};
struct SurfaceSource {
    std::vector<SurfaceVertex> vertices; // three for each triangle
    std::vector<int32_t> look;           // of each triangle
    std::vector<SurfaceLook> looks;
    std::vector<SurfacePicture> pictures;
    std::vector<uint8_t> px;
};
struct SurfaceSide {
    float ux, uy, uz, vx, vy, vz, nx, ny, nz;
    float lowU, highU, lowV, highV;
};
// Three pictures of the same size: colour and cover, normals, occlusion with roughness and metal.
struct SurfaceSheet {
    int w;
    std::span<uint8_t> color, normal, packed;
};

// `depth`: size * size numbers, how far out each pixel is, -infinity before. `work` counts pixels tried over all sides. Throws
// std::runtime_error when they are too many.
void drawSurfaceSide(const SurfaceSource& source, const SurfaceSide& side, const SurfaceSheet& sheet, int left, int top, int size,
                     std::span<float> depth, int64_t& work);
void growSurfaceSide(const SurfaceSheet& sheet, int left, int top, int size, int steps); // colours next to what is drawn

} // namespace nemi::fledge
