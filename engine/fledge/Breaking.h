#pragma once
// Breaks and cuts closed meshes for pictures and rigid bodies, with sides where they were cut. Written in Fledge
// (breaking.fdg, package geometry). The numbers are floats: do not give them back to a simulation that has to be the same
// on every machine.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct BreakCorner {
    float position[3]{};
    float normal[3]{};
    float uv[2]{};
    float tangent[4]{1, 0, 0, 1}; // the way along u, then 1 or -1 for the way along v
    uint32_t color = 0xffffffffu; // RGBA, red lowest
    int32_t seam = 0;             // 1 for outer corners at a new side
    uint8_t joints[4]{}, weights[4]{}; // weights are 255 together, or all 0; a mesh hangs on at most 50 joints
};

struct BreakTriangle {
    int32_t corners[3]{};
    int32_t inside = 0; // 1 for the new sides
};

struct BreakMesh {
    std::vector<BreakCorner> corners;
    std::vector<BreakTriangle> triangles; // counterclockwise seen from outside
};

struct Blow {
    uint64_t seed = 1;
    float at[3]{};        // where it was hit
    float share = 0.65f;  // of the pieces, those near the blow
    float reach = 0.35f;  // how far from it they lie
    float jitter = 0.18f; // glass: how uneven, 0 to 0.45
    float rim = -1;       // pieces nearer than this to the outer box are at the border; below 0: none is
    float uv = 1;         // how often a texture repeats in one unit on new sides
    int32_t count = 12;   // pieces, 2 to 256; 0 breaks a pane as glass does: rings of pieces around the blow
    int32_t rings = 3, spokes = 8; // of glass
};

struct BreakPiece {
    BreakMesh mesh;
    float middle[3]{};            // by weight
    float low[3]{}, high[3]{};
    float volume = 0, area = 0;
    float turning[6]{};           // xx, yy, zz, xy, xz, yz about the middle, with density 1
    std::vector<int32_t> beside;  // the pieces of a blow that share a side with it
    int32_t site = 0;             // the point it is nearest to; for a cut 0 in front of the plane and 1 behind it
    bool border = false;
};

// The connected pieces of a closed mesh; none if it is not valid.
std::vector<BreakPiece> breakMesh(const BreakMesh& mesh, const Blow& blow);
// Both sides of a plane, in connected pieces; none if it does not cut the mesh.
std::vector<BreakPiece> cutMesh(const BreakMesh& mesh, const float (&point)[3], const float (&normal)[3], float uv = 1);
// A mesh as one piece.
BreakPiece wholePiece(BreakMesh mesh);

} // namespace nemi::fledge
