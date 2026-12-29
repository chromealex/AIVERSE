// Modeling library: parametric object generators (docs/modeling.md, "Generators", 4.1.0).
//
// A generator turns a kind (building, room, stairs, fence, tree, bush, rock), a few parameters and a 64-bit seed
// into an ordinary model document. Parameters left out are drawn from their variation range by the seed, so one
// description gives many different objects; the same kind + parameters + seed always gives the same document
// (integer SplitMix64 stream, no platform random). Generators are authoring: they write documents, not simulation
// state, so they use float and need no Real.
//
// A document node {"id":"house","generator":{"kind":"building","seed":7,"parameters":{...}}} is expanded before
// parts and parameters (expandGenerators, called by expandParts), so the document stays small and parametric.
//
// The bulk meshes generators emit use three element geometry kinds, meshed by the CPU reference in
// Fledge (engine/fledge/element_mesh.fdg); GpuGenerators.h is their GPU twin (catalog modeling.generator_mesh, Tolerance):
//   boxes    {"kind":"boxes","boxes":[[cx,cy,cz, sx,sy,sz, rx,ry,rz, taperX,taperZ, shiftX,shiftZ], ...]}  oriented
//            boxes (6, 9, 11 or 13 numbers), full sizes, Euler XYZ radians (R = Rz Ry Rx, like the transform
//            modifier); the top face is scaled by taperX / taperZ (1 = box, 0 = wedge or pyramid: hip roofs, gable
//            ends) and then moved by shiftX / shiftZ half sizes (-1..1; taperZ 0 + shiftZ -1 = right-angled wedge)
//   skeleton {"kind":"skeleton","sides":3..16,"segments":[[ax,ay,az, bx,by,bz, ra,rb], ...]}  open tapered tubes
//            (branches, posts, railings, handrails); joints overlap, ends are open (tips taper to ~0)
//   foliage  {"kind":"foliage","cards":[[cx,cy,cz, nx,ny,nz, size, angle], ...]}  three crossed double-sided
//            cards per cluster around axis n, turned by angle (leaf clusters, grass tufts)
#pragma once
#include "engine/data/Json.h"
#include "engine/render/fledge/ElementMesh.h"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::modeling {

// ---- element meshing (CPU reference of GpuGenerators.h)
using GenVertex = fledge::ElementPoint;
using GenBox = std::array<float, 13>;
using GenTube = std::array<float, 8>;
using GenCard = std::array<float, 8>;
inline constexpr uint32_t kGenBoxVertices = 24, kGenBoxIndices = 36;
inline constexpr uint32_t kGenCardVertices = 24, kGenCardIndices = 36;
inline uint32_t genTubeVertices(uint32_t sides) { return 2 * (sides + 1); }
inline uint32_t genTubeIndices(uint32_t sides) { return 6 * sides; }

// Vertex k (0..23) of a box element: face k / 4, corner k % 4; normal from the face diagonals (wedge faces stay valid).
inline GenVertex genBoxVertex(const GenBox& e, uint32_t k) { return fledge::elementPoints(fledge::ElementKind::Box, e)[k]; }
// Vertex k (0..2 (sides + 1) - 1) of a tube: ring k / (sides + 1) (0 at a, 1 at b), column k % (sides + 1).
inline GenVertex genTubeVertex(const GenTube& e, uint32_t k, uint32_t sides) { return fledge::elementPoints(fledge::ElementKind::Tube, e, sides)[k]; }
// Vertex k (0..23) of a card cluster: card k / 8 (turned by pi/3 each), side (k / 4) % 2, corner k % 4.
inline GenVertex genCardVertex(const GenCard& e, uint32_t k) { return fledge::elementPoints(fledge::ElementKind::Leaves, e)[k]; }

// ---- generators (Generators.cpp)
// {kinds:[{id, description, styles, parameters:[{name, default, min, max, vary:[lo,hi]?, integer?, description}]}]}
Json generatorCatalog();
// Document for one generator. options: {"vary": true (default; unspecified parameters drawn from their range by the
// seed), "expanded": true (default; nodes, else one generator node)}. The object rests on y = 0, centred on x/z.
Json generateDocument(const std::string& kind, const Json& parameters, uint64_t seed, const Json& options = Json());
// count (1..64) variants: seeds derived from `seed`; each entry {seed, parameters (resolved), document}.
Json generatorVariants(const std::string& kind, const Json& parameters, uint64_t seed, int count, const Json& options = Json());
// Expands document nodes that carry "generator" into ordinary nodes ("<id>.<name>", parented under the node) and
// adds the generator materials ("<id>.<material>") unless the generator maps them ("materials":{name: id}).
Json expandGenerators(const Json& document);

} // namespace nemi::modeling
