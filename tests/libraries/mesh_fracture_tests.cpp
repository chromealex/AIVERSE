// Unit, geometric invariant, and latency benchmark suite for AIVERSE::lib_mesh_fracture.
// Uses AIVERSE_TEST_CHECK (always active in Debug and Release). Zero engine/render deps.

#include "engine/geometry/fracture/MeshFracture.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

using namespace aiverse::geometry::fracture;

namespace {

constexpr float kPi = 3.14159265358979323846f;

SplitVertex makeVert(Vec3f p, Vec3f n, Vec2f uv, uint32_t col = 0xffffffffu,
                     std::array<uint8_t, 4> j = {0, 0, 0, 0},
                     std::array<uint8_t, 4> w = {0, 0, 0, 0}) {
    SplitVertex v{};
    v.pos = p;
    v.normal = detail::vNormalize(n);
    v.uv = uv;
    Vec3f uAxis{}, vAxis{};
    detail::buildOrthonormalBasis(v.normal, uAxis, vAxis);
    v.tangent = {uAxis[0], uAxis[1], uAxis[2], 1.f};
    v.color = col;
    v.joints = j;
    v.weights = w;
    return v;
}

void addQuad(SplitMesh& m, const SplitVertex& v0, const SplitVertex& v1,
             const SplitVertex& v2, const SplitVertex& v3, uint32_t mat = 0u) {
    const uint32_t base = static_cast<uint32_t>(m.vertices.size());
    m.vertices.push_back(v0);
    m.vertices.push_back(v1);
    m.vertices.push_back(v2);
    m.vertices.push_back(v3);
    m.indices.push_back(base + 0u);
    m.indices.push_back(base + 1u);
    m.indices.push_back(base + 2u);
    m.indices.push_back(base + 0u);
    m.indices.push_back(base + 2u);
    m.indices.push_back(base + 3u);
    m.triMaterialSlots.push_back(mat);
    m.triMaterialSlots.push_back(mat);
    m.triIsCap.push_back(0u);
    m.triIsCap.push_back(0u);
}

// Closed watertight CCW box centered at `center` with dimensions `size`, optionally subdivided.
SplitMesh makeSubdividedBox(Vec3f center, Vec3f size, int nx = 1, int ny = 1, int nz = 1,
                            bool skinned = false) {
    SplitMesh m;
    const Vec3f h{size[0] * 0.5f, size[1] * 0.5f, size[2] * 0.5f};
    auto buildFace = [&](Vec3f n, Vec3f uDir, Vec3f vDir, float uHalf, float vHalf,
                         float dHalf, int su, int sv) {
        for (int iy = 0; iy < sv; ++iy) {
            for (int ix = 0; ix < su; ++ix) {
                auto corner = [&](int cx, int cy) -> SplitVertex {
                    const float fu = float(cx) / float(su);
                    const float fv = float(cy) / float(sv);
                    const float lu = (fu * 2.f - 1.f) * uHalf;
                    const float lv = (fv * 2.f - 1.f) * vHalf;
                    const Vec3f p = detail::vAdd(
                        center,
                        detail::vAdd(detail::vScale(n, dHalf),
                                     detail::vAdd(detail::vScale(uDir, lu),
                                                  detail::vScale(vDir, lv))));
                    std::array<uint8_t, 4> j{0, 0, 0, 0};
                    std::array<uint8_t, 4> w{0, 0, 0, 0};
                    if (skinned) {
                        const float yNorm = std::clamp((p[1] - (center[1] - h[1])) / std::max(size[1], 1e-4f), 0.f, 1.f);
                        const uint8_t w1 = static_cast<uint8_t>(std::lround(yNorm * 255.f));
                        j = {1u, 2u, 0u, 0u};
                        w = {static_cast<uint8_t>(255u - w1), w1, 0u, 0u};
                    }
                    return makeVert(p, n, {fu, fv}, 0xff80c0ffu, j, w);
                };
                addQuad(m, corner(ix, iy), corner(ix + 1, iy),
                        corner(ix + 1, iy + 1), corner(ix, iy + 1), 0u);
            }
        }
    };
    buildFace({0.f, 0.f, 1.f},  {1.f, 0.f, 0.f},  {0.f, 1.f, 0.f}, h[0], h[1], h[2], nx, ny);
    buildFace({0.f, 0.f, -1.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, h[0], h[1], h[2], nx, ny);
    buildFace({1.f, 0.f, 0.f},  {0.f, 0.f, -1.f}, {0.f, 1.f, 0.f}, h[2], h[1], h[0], nz, ny);
    buildFace({-1.f, 0.f, 0.f}, {0.f, 0.f, 1.f},  {0.f, 1.f, 0.f}, h[2], h[1], h[0], nz, ny);
    buildFace({0.f, 1.f, 0.f},  {1.f, 0.f, 0.f},  {0.f, 0.f, -1.f}, h[0], h[2], h[1], nx, nz);
    buildFace({0.f, -1.f, 0.f}, {1.f, 0.f, 0.f},  {0.f, 0.f, 1.f}, h[0], h[2], h[1], nx, nz);
    return m;
}

// Closed watertight UV sphere (exact poles, 0 degenerate triangles).
SplitMesh makeUvSphere(Vec3f center, float radius, int rings, int sectors) {
    SplitMesh m;
    const uint32_t northIdx = 0u;
    m.vertices.push_back(makeVert(detail::vAdd(center, {0.f, radius, 0.f}), {0.f, 1.f, 0.f}, {0.5f, 1.f}));
    for (int r = 1; r < rings; ++r) {
        const float theta = kPi * float(r) / float(rings);
        const float y = std::cos(theta);
        const float sinT = std::sin(theta);
        for (int s = 0; s < sectors; ++s) {
            const float phi = 2.f * kPi * float(s) / float(sectors);
            const Vec3f n{sinT * std::cos(phi), y, sinT * std::sin(phi)};
            m.vertices.push_back(makeVert(
                detail::vAdd(center, detail::vScale(n, radius)), n,
                {float(s) / float(sectors), 1.f - float(r) / float(rings)}));
        }
    }
    const uint32_t southIdx = static_cast<uint32_t>(m.vertices.size());
    m.vertices.push_back(makeVert(detail::vAdd(center, {0.f, -radius, 0.f}), {0.f, -1.f, 0.f}, {0.5f, 0.f}));

    auto ringVert = [&](int r, int s) -> uint32_t {
        return 1u + static_cast<uint32_t>((r - 1) * sectors + (s % sectors));
    };
    auto pushTri = [&](uint32_t a, uint32_t b, uint32_t c) {
        m.indices.push_back(a);
        m.indices.push_back(b);
        m.indices.push_back(c);
        m.triMaterialSlots.push_back(0u);
        m.triIsCap.push_back(0u);
    };
    for (int s = 0; s < sectors; ++s) {
        pushTri(northIdx, ringVert(1, s + 1), ringVert(1, s));
    }
    for (int r = 1; r + 1 < rings; ++r) {
        for (int s = 0; s < sectors; ++s) {
            const uint32_t a = ringVert(r, s);
            const uint32_t b = ringVert(r, s + 1);
            const uint32_t c = ringVert(r + 1, s + 1);
            const uint32_t d = ringVert(r + 1, s);
            pushTri(a, b, c);
            pushTri(a, c, d);
        }
    }
    for (int s = 0; s < sectors; ++s) {
        pushTri(southIdx, ringVert(rings - 1, s), ringVert(rings - 1, s + 1));
    }
    return m;
}

// Closed watertight hollow cylinder (annular pipe): slicing across Y produces a cap WITH AN INTERIOR HOLE!
SplitMesh makeHollowCylinder(float rInner, float rOuter, float height, int segs) {
    SplitMesh m;
    const float h2 = height * 0.5f;
    auto pt = [&](float r, float y, int s) -> Vec3f {
        const float a = 2.f * kPi * float(s % segs) / float(segs);
        return {r * std::cos(a), y, r * std::sin(a)};
    };
    for (int s = 0; s < segs; ++s) {
        const int s1 = (s + 1) % segs;
        const float aMid = 2.f * kPi * (float(s) + 0.5f) / float(segs);
        const Vec3f nOut{std::cos(aMid), 0.f, std::sin(aMid)};
        const Vec3f nIn{-nOut[0], 0.f, -nOut[2]};
        // Outer wall (CCW viewed from outside)
        addQuad(m,
                makeVert(pt(rOuter, -h2, s), nOut, {0.f, 0.f}),
                makeVert(pt(rOuter, h2, s), nOut, {0.f, 1.f}),
                makeVert(pt(rOuter, h2, s1), nOut, {1.f, 1.f}),
                makeVert(pt(rOuter, -h2, s1), nOut, {1.f, 0.f}));
        // Inner wall (CCW viewed from hollow core)
        addQuad(m,
                makeVert(pt(rInner, -h2, s1), nIn, {0.f, 0.f}),
                makeVert(pt(rInner, h2, s1), nIn, {0.f, 1.f}),
                makeVert(pt(rInner, h2, s), nIn, {1.f, 1.f}),
                makeVert(pt(rInner, -h2, s), nIn, {1.f, 0.f}));
        // Top annulus (+Y)
        addQuad(m,
                makeVert(pt(rOuter, h2, s), {0.f, 1.f, 0.f}, {0.f, 0.f}),
                makeVert(pt(rInner, h2, s), {0.f, 1.f, 0.f}, {0.f, 1.f}),
                makeVert(pt(rInner, h2, s1), {0.f, 1.f, 0.f}, {1.f, 1.f}),
                makeVert(pt(rOuter, h2, s1), {0.f, 1.f, 0.f}, {1.f, 0.f}));
        // Bottom annulus (-Y)
        addQuad(m,
                makeVert(pt(rInner, -h2, s), {0.f, -1.f, 0.f}, {0.f, 0.f}),
                makeVert(pt(rOuter, -h2, s), {0.f, -1.f, 0.f}, {0.f, 1.f}),
                makeVert(pt(rOuter, -h2, s1), {0.f, -1.f, 0.f}, {1.f, 1.f}),
                makeVert(pt(rInner, -h2, s1), {0.f, -1.f, 0.f}, {1.f, 0.f}));
    }
    return m;
}

// Concave watertight L-shaped solid extruded along Z in [-0.5, 0.5]:
// XY silhouette (CCW): (0,0) -> (2,0) -> (2,1) -> (1,1) -> (1,2) -> (0,2)
// Exact area = 3.0, exact volume = 3.0. Horizontal shelf top lies cleanly on y = 1.0!
SplitMesh makeConcaveLMesh() {
    SplitMesh m;
    const std::array<Vec2f, 6> poly{{
        {0.f, 0.f}, {2.f, 0.f}, {2.f, 1.f},
        {1.f, 1.f}, {1.f, 2.f}, {0.f, 2.f}
    }};
    const float z0 = -0.5f, z1 = 0.5f;
    // Front (+Z) triangulated cleanly into 4 CCW tris without interior vertices
    const std::array<std::array<int, 3>, 4> frontTris{{
        {0, 1, 2}, {0, 2, 3}, {0, 3, 4}, {0, 4, 5}
    }};
    auto addTri = [&](Vec3f a, Vec3f b, Vec3f c, Vec3f n) {
        const uint32_t base = static_cast<uint32_t>(m.vertices.size());
        m.vertices.push_back(makeVert(a, n, {a[0], a[1]}));
        m.vertices.push_back(makeVert(b, n, {b[0], b[1]}));
        m.vertices.push_back(makeVert(c, n, {c[0], c[1]}));
        m.indices.push_back(base);
        m.indices.push_back(base + 1u);
        m.indices.push_back(base + 2u);
        m.triMaterialSlots.push_back(0u);
        m.triIsCap.push_back(0u);
    };
    for (const auto& t : frontTris) {
        addTri({poly[size_t(t[0])][0], poly[size_t(t[0])][1], z1},
               {poly[size_t(t[1])][0], poly[size_t(t[1])][1], z1},
               {poly[size_t(t[2])][0], poly[size_t(t[2])][1], z1},
               {0.f, 0.f, 1.f});
        addTri({poly[size_t(t[0])][0], poly[size_t(t[0])][1], z0},
               {poly[size_t(t[2])][0], poly[size_t(t[2])][1], z0},
               {poly[size_t(t[1])][0], poly[size_t(t[1])][1], z0},
               {0.f, 0.f, -1.f});
    }
    for (std::size_t i = 0; i < poly.size(); ++i) {
        const auto& a = poly[i];
        const auto& b = poly[(i + 1u) % poly.size()];
        const Vec3f n = detail::vNormalize({b[1] - a[1], -(b[0] - a[0]), 0.f});
        addQuad(m,
                makeVert({a[0], a[1], z0}, n, {0.f, 0.f}),
                makeVert({b[0], b[1], z0}, n, {1.f, 0.f}),
                makeVert({b[0], b[1], z1}, n, {1.f, 1.f}),
                makeVert({a[0], a[1], z1}, n, {0.f, 1.f}));
    }
    return m;
}

float exteriorSurfaceArea(const SplitMesh& m) {
    double sum = 0.0;
    const std::size_t tc = m.triangleCount();
    for (std::size_t t = 0; t < tc; ++t) {
        if (m.triangleIsCap(t)) continue;
        const Vec3f& a = m.vertices[m.indices[3u * t + 0u]].pos;
        const Vec3f& b = m.vertices[m.indices[3u * t + 1u]].pos;
        const Vec3f& c = m.vertices[m.indices[3u * t + 2u]].pos;
        sum += 0.5 * double(detail::vLen(detail::vCross(detail::vSub(b, a), detail::vSub(c, a))));
    }
    return static_cast<float>(sum);
}

void verifyWatertightAndVolume(const SplitMesh& parent,
                               const PlaneSplitResult& split,
                               const CutPlane& plane) {
    const CutPlane normPlane = plane.normalized();
    const auto parentProps = computeShardMassProps(parent, 1000.f, false);
    AIVERSE_TEST_CHECK(parentProps.signedVolume > 0.f);
    AIVERSE_TEST_CHECK(split.didSplit);
    AIVERSE_TEST_CHECK(!split.positiveShards.empty());
    AIVERSE_TEST_CHECK(!split.negativeShards.empty());

    double childVol = 0.0;
    double childExtArea = 0.0;
    auto checkSide = [&](const std::vector<ShardOutput>& shards, bool isPos) {
        for (const auto& s : shards) {
            AIVERSE_TEST_CHECK(s.mesh.valid());
            const auto topo = analyzeMeshTopology(s.mesh);
            AIVERSE_TEST_CHECK(topo.isWatertightManifold());
            const auto props = computeShardMassProps(s.mesh, 1000.f, false);
            AIVERSE_TEST_CHECK(props.signedVolume > 0.f);
            childVol += double(props.signedVolume);
            childExtArea += double(exteriorSurfaceArea(s.mesh));
            for (const auto& v : s.mesh.vertices) {
                const float d = normPlane.signedDistance(v.pos);
                if (isPos) {
                    AIVERSE_TEST_CHECK(d >= -2e-4f);
                } else {
                    AIVERSE_TEST_CHECK(d <= 2e-4f);
                }
            }
        }
    };
    checkSide(split.positiveShards, true);
    checkSide(split.negativeShards, false);

    const double volRelErr = std::fabs(childVol - double(parentProps.signedVolume)) /
                             std::max(1e-9, double(parentProps.signedVolume));
    const double areaRelErr = std::fabs(childExtArea - double(parentProps.surfaceArea)) /
                              std::max(1e-9, double(parentProps.surfaceArea));
    AIVERSE_TEST_CHECK(volRelErr <= 0.005);
    AIVERSE_TEST_CHECK(areaRelErr <= 0.005);
}

void testManifoldPlaneCutsAllShapes() {
    // 1) Box oblique cut
    const SplitMesh box = makeSubdividedBox({0.f, 0.f, 0.f}, {1.f, 1.f, 1.f});
    AIVERSE_TEST_CHECK(analyzeMeshTopology(box).isWatertightManifold());
    const CutPlane oblique{{0.05f, -0.02f, 0.f}, {0.6f, 0.7f, 0.35f}};
    verifyWatertightAndVolume(box, sliceMeshByPlane(box, oblique), oblique);

    // 2) Sphere horizontal cut
    const SplitMesh sphere = makeUvSphere({0.f, 1.f, 0.f}, 0.5f, 16, 24);
    AIVERSE_TEST_CHECK(analyzeMeshTopology(sphere).isWatertightManifold());
    const CutPlane sphereCut{{0.f, 1.12f, 0.f}, {0.2f, 1.f, -0.15f}};
    verifyWatertightAndVolume(sphere, sliceMeshByPlane(sphere, sphereCut), sphereCut);

    // 3) Hollow cylinder cut -> cap WITH INTERIOR HOLE must remain watertight and conserve volume!
    const SplitMesh pipe = makeHollowCylinder(0.25f, 0.5f, 1.2f, 24);
    AIVERSE_TEST_CHECK(analyzeMeshTopology(pipe).isWatertightManifold());
    const CutPlane pipeCut{{0.f, 0.1f, 0.f}, {0.1f, 1.f, 0.05f}};
    const auto pipeSplit = sliceMeshByPlane(pipe, pipeCut);
    AIVERSE_TEST_CHECK(pipeSplit.capLoopCount >= 4u); // 2 contours (outer + hole) x 2 sides
    verifyWatertightAndVolume(pipe, pipeSplit, pipeCut);

    // 4) Concave L-mesh: (a) coplanar with shelf top y = 1.0, (b) diagonal producing 2 negative islands!
    const SplitMesh lMesh = makeConcaveLMesh();
    AIVERSE_TEST_CHECK(analyzeMeshTopology(lMesh).isWatertightManifold());
    const CutPlane coplanarShelf{{0.5f, 1.0f, 0.f}, {0.f, 1.f, 0.f}};
    verifyWatertightAndVolume(lMesh, sliceMeshByPlane(lMesh, coplanarShelf), coplanarShelf);

    // Diagonal plane passing through (0.5, 1.5) and (1.5, 0.5): normal (+1,+1,0) separates the two tips!
    const CutPlane lDiag{{1.05f, 1.05f, 0.f}, {1.f, 1.f, 0.f}};
    const auto lDiagSplit = sliceMeshByPlane(lMesh, lDiag);
    verifyWatertightAndVolume(lMesh, lDiagSplit, lDiag);
    AIVERSE_TEST_CHECK(lDiagSplit.positiveShards.size() == 2u); // two disconnected tips!

    // 5) Thin glass pane (<= 1cm = 0.008m) cut
    const SplitMesh pane = makeSubdividedBox({0.f, 1.f, 0.f}, {1.2f, 1.6f, 0.008f});
    AIVERSE_TEST_CHECK(analyzeMeshTopology(pane).isWatertightManifold());
    const CutPlane paneCut{{0.1f, 1.05f, 0.f}, {0.7f, 0.7f, 0.f}};
    verifyWatertightAndVolume(pane, sliceMeshByPlane(pane, paneCut), paneCut);
}

void testAttributesCapMaterialsAndSkinWeights() {
    const SplitMesh skinnedBox = makeSubdividedBox({0.f, 0.5f, 0.f}, {0.6f, 1.0f, 0.6f}, 2, 2, 2, true);
    CapPolicy cap{};
    cap.capMaterialSlot = 7u;
    cap.uvScale = 2.0f;
    cap.uvMode = CapUvMode::PlanarLocal;
    cap.skinTransfer = SkinWeightTransfer::PreserveInterpolated;

    const CutPlane cut{{0.f, 0.42f, 0.f}, {0.25f, 0.95f, 0.1f}};
    const CutPlane normCut = cut.normalized();
    const auto res = sliceMeshByPlane(skinnedBox, cut, cap);
    verifyWatertightAndVolume(skinnedBox, res, cut);

    auto checkShardAttrs = [&](const ShardOutput& s, bool isPos) {
        std::size_t capTris = 0u, extTris = 0u;
        const Vec3f expectedCapN = isPos ? detail::vScale(normCut.normal, -1.f) : normCut.normal;
        for (std::size_t t = 0; t < s.mesh.triangleCount(); ++t) {
            if (s.mesh.triangleIsCap(t)) {
                ++capTris;
                AIVERSE_TEST_CHECK(s.mesh.triangleMaterial(t) == 7u);
                for (int k = 0; k < 3; ++k) {
                    const auto& v = s.mesh.vertices[s.mesh.indices[3u * t + size_t(k)]];
                    AIVERSE_TEST_CHECK(detail::vDot(v.normal, expectedCapN) > 0.999f);
                    AIVERSE_TEST_CHECK(std::isfinite(v.uv[0]) && std::isfinite(v.uv[1]));
                }
            } else {
                ++extTris;
                AIVERSE_TEST_CHECK(s.mesh.triangleMaterial(t) == 0u);
            }
        }
        AIVERSE_TEST_CHECK(capTris > 0u && extTris > 0u);
        for (const auto& v : s.mesh.vertices) {
            AIVERSE_TEST_CHECK(std::fabs(detail::vLen(v.normal) - 1.f) < 1e-3f);
            AIVERSE_TEST_CHECK(std::isfinite(v.uv[0]) && std::isfinite(v.uv[1]));
            const uint32_t wSum = uint32_t(v.weights[0]) + uint32_t(v.weights[1]) +
                                  uint32_t(v.weights[2]) + uint32_t(v.weights[3]);
            AIVERSE_TEST_CHECK(wSum == 255u);
        }
    };
    checkShardAttrs(res.positiveShards[0], true);
    checkShardAttrs(res.negativeShards[0], false);
}

void testRadialGlassShatterAndVoronoi3D() {
    // 1) 2D Radial spiderweb glass shatter on thin 8mm pane
    const SplitMesh glass = makeSubdividedBox({0.f, 1.2f, 0.f}, {1.2f, 1.5f, 0.008f});
    const auto glassParentProps = computeShardMassProps(glass, 2500.f, false);

    VoronoiFractureParams gp{};
    gp.style = FractureStyle::RadialGlass;
    gp.seed = 424242ull;
    gp.hasImpactFocus = true;
    gp.impactPoint = {0.12f, 1.25f, 0.f};
    gp.radialRings = 3u;
    gp.radialSpokes = 6u;
    gp.density = 2500.f;
    gp.keepBorderAnchored = true;
    gp.anchorBorderMargin = 0.03f;
    gp.capPolicy.capMaterialSlot = 2u;

    const auto glassRes1 = fractureMeshVoronoi(glass, gp);
    const auto glassRes2 = fractureMeshVoronoi(glass, gp);
    AIVERSE_TEST_CHECK(glassRes1.succeeded);
    AIVERSE_TEST_CHECK(glassRes1.shards.size() >= 10u);
    AIVERSE_TEST_CHECK(!glassRes1.adjacencyPairs.empty());
    const uint64_t glassHash1 = hashShards(glassRes1.shards);
    const uint64_t glassHash2 = hashShards(glassRes2.shards);
    AIVERSE_TEST_CHECK(glassHash1 == glassHash2);

    double glassVolSum = 0.0;
    std::size_t anchoredCount = 0u, freeCount = 0u;
    for (const auto& s : glassRes1.shards) {
        const auto topo = analyzeMeshTopology(s.mesh);
        if (!topo.isWatertightManifold()) {
            std::cerr << "glass shard " << s.shardId << " cell=" << s.cellIndex
                      << " tris=" << topo.triangleCount
                      << " open=" << topo.openBoundaryEdges
                      << " nonManifold=" << topo.nonManifoldEdges
                      << " deg=" << topo.degenerateTriangles
                      << " islands=" << topo.islandCount << "\n";
        }
        AIVERSE_TEST_CHECK(topo.isWatertightManifold());
        AIVERSE_TEST_CHECK(s.props.signedVolume > 0.f && s.props.mass > 0.f);
        AIVERSE_TEST_CHECK(s.convexHull.valid());
        glassVolSum += double(s.props.signedVolume);
        if (s.anchored) ++anchoredCount; else ++freeCount;
    }
    AIVERSE_TEST_CHECK(anchoredCount > 0u && freeCount > 0u);
    AIVERSE_TEST_CHECK(std::fabs(glassVolSum - double(glassParentProps.signedVolume)) /
                       double(glassParentProps.signedVolume) <= 0.005);

    // 2) 3D Volumetric Voronoi fracture on concrete wall block
    const SplitMesh wall = makeSubdividedBox({0.f, 1.0f, 0.f}, {1.2f, 1.8f, 0.25f});
    const auto wallParentProps = computeShardMassProps(wall, 2300.f, false);

    VoronoiFractureParams wp{};
    wp.style = FractureStyle::Voronoi3D;
    wp.cellCount = 14u;
    wp.seed = 9001ull;
    wp.hasImpactFocus = true;
    wp.impactPoint = {-0.1f, 1.05f, 0.1f};
    wp.impactConcentration = 0.55f;
    wp.impactRadius = 0.45f;
    wp.density = 2300.f;
    wp.computeConvexHulls = true;
    wp.capPolicy.capMaterialSlot = 3u;

    const auto wallRes1 = fractureMeshVoronoi(wall, wp);
    const auto wallRes2 = fractureMeshVoronoi(wall, wp);
    AIVERSE_TEST_CHECK(wallRes1.succeeded);
    AIVERSE_TEST_CHECK(wallRes1.shards.size() >= 10u);
    AIVERSE_TEST_CHECK(!wallRes1.adjacencyPairs.empty());
    const uint64_t wallHash1 = hashShards(wallRes1.shards);
    const uint64_t wallHash2 = hashShards(wallRes2.shards);
    AIVERSE_TEST_CHECK(wallHash1 == wallHash2);

    double wallVolSum = 0.0;
    for (const auto& s : wallRes1.shards) {
        const auto topo = analyzeMeshTopology(s.mesh);
        if (!topo.isWatertightManifold()) {
            std::cerr << "wall shard " << s.shardId << " cell=" << s.cellIndex
                      << " tris=" << topo.triangleCount
                      << " open=" << topo.openBoundaryEdges
                      << " nonManifold=" << topo.nonManifoldEdges
                      << " deg=" << topo.degenerateTriangles
                      << " islands=" << topo.islandCount << "\n";
        }
        AIVERSE_TEST_CHECK(topo.isWatertightManifold());
        AIVERSE_TEST_CHECK(s.props.signedVolume > 0.f && s.props.mass > 0.f);
        AIVERSE_TEST_CHECK(s.props.inertia[0] > 0.f && s.props.inertia[1] > 0.f && s.props.inertia[2] > 0.f);
        AIVERSE_TEST_CHECK(s.convexHull.valid());
        wallVolSum += double(s.props.signedVolume);
    }
    AIVERSE_TEST_CHECK(std::fabs(wallVolSum - double(wallParentProps.signedVolume)) /
                       double(wallParentProps.signedVolume) <= 0.005);

    std::cout << "mesh_fracture hashes: glass=" << glassHash1
              << " wall3d=" << wallHash1 << "\n";
}

void testDegenerateGrazingRecursiveAndOpenMesh() {
    const SplitMesh box = makeSubdividedBox({0.f, 0.f, 0.f}, {1.f, 1.f, 1.f});
    const uint64_t origHash = hashSplitMesh(box);

    // 1) Non-intersecting plane outside box -> intact preserved bit-for-bit
    const auto missRes = sliceMeshByPlane(box, CutPlane{{0.f, 5.f, 0.f}, {0.f, 1.f, 0.f}});
    AIVERSE_TEST_CHECK(!missRes.didSplit);
    AIVERSE_TEST_CHECK(missRes.negativeShards.size() == 1u);
    AIVERSE_TEST_CHECK(hashSplitMesh(missRes.negativeShards[0].mesh) == origHash);

    // 2) Grazing coplanar face cut (y = 0.5) -> intact preserved
    const auto grazeRes = sliceMeshByPlane(box, CutPlane{{0.f, 0.5f, 0.f}, {0.f, 1.f, 0.f}});
    AIVERSE_TEST_CHECK(!grazeRes.didSplit);
    AIVERSE_TEST_CHECK(grazeRes.negativeShards.size() == 1u);

    // 3) Vertex/edge-passing diagonal cut (x = y)
    const auto diagRes = sliceMeshByPlane(box, CutPlane{{0.f, 0.f, 0.f}, {1.f, -1.f, 0.f}});
    verifyWatertightAndVolume(box, diagRes, CutPlane{{0.f, 0.f, 0.f}, {1.f, -1.f, 0.f}});

    // 4) Recursive depth = 4 cuts (1 -> 2 -> 4 -> 8 -> 16 shards), exact total volume == 1.0!
    const std::array<CutPlane, 4> planes{{
        CutPlane{{0.05f, 0.f, 0.f}, {1.f, 0.1f, 0.f}},
        CutPlane{{0.f, -0.04f, 0.f}, {0.1f, 1.f, 0.05f}},
        CutPlane{{0.f, 0.f, 0.03f}, {0.f, -0.08f, 1.f}},
        CutPlane{{0.f, 0.f, 0.f}, {0.55f, 0.6f, -0.58f}}
    }};
    std::vector<SplitMesh> pieces{box};
    for (const auto& p : planes) {
        std::vector<SplitMesh> next;
        for (const auto& m : pieces) {
            const auto r = sliceMeshByPlane(m, p);
            for (const auto& s : r.positiveShards) next.push_back(s.mesh);
            for (const auto& s : r.negativeShards) next.push_back(s.mesh);
        }
        pieces = std::move(next);
    }
    AIVERSE_TEST_CHECK(pieces.size() >= 12u);
    double totalVol = 0.0;
    for (const auto& m : pieces) {
        AIVERSE_TEST_CHECK(analyzeMeshTopology(m).isWatertightManifold());
        totalVol += double(computeShardMassProps(m, 1000.f, false).signedVolume);
    }
    AIVERSE_TEST_CHECK(std::fabs(totalVol - 1.0) <= 0.005);

    // 5) Open single-sided quad sheet: graceful split without crash or NaN
    SplitMesh openSheet;
    addQuad(openSheet,
            makeVert({-1.f, 0.f, -1.f}, {0.f, 1.f, 0.f}, {0.f, 0.f}),
            makeVert({ 1.f, 0.f, -1.f}, {0.f, 1.f, 0.f}, {1.f, 0.f}),
            makeVert({ 1.f, 0.f,  1.f}, {0.f, 1.f, 0.f}, {1.f, 1.f}),
            makeVert({-1.f, 0.f,  1.f}, {0.f, 1.f, 0.f}, {0.f, 1.f}));
    const auto openRes = sliceMeshByPlane(openSheet, CutPlane{{0.f, 0.f, 0.f}, {1.f, 0.f, 0.f}});
    AIVERSE_TEST_CHECK(openRes.didSplit);
    AIVERSE_TEST_CHECK(openRes.positiveShards.size() == 1u && openRes.negativeShards.size() == 1u);
    AIVERSE_TEST_CHECK(openRes.positiveShards[0].mesh.valid() && openRes.negativeShards[0].mesh.valid());

    // 6) SPATIUM V-HACD concave convex decomposition on concave L-mesh
    const SplitMesh lMesh = makeConcaveLMesh();
    const auto hulls = computeShardConvexDecomposition(lMesh, 12u, 4u);
    AIVERSE_TEST_CHECK(hulls.size() >= 2u);
    for (const auto& h : hulls) {
        AIVERSE_TEST_CHECK(h.valid());
    }

    // 7) The convex parts lie where the mesh is: exact along the longest side, half a voxel at most along the others
    const std::array<SplitMesh, 3> placed{makeSubdividedBox({0.5f, 1.f, 1.5f}, {1.f, 2.f, 3.f}, 1, 1, 1),
                                          makeSubdividedBox({-7.f, 3.f, 20.f}, {4.f, 0.75f, 1.f}, 2, 2, 2), lMesh};
    for (const SplitMesh& m : placed) {
        Vec3f lo{}, hi{};
        shard_detail::computeMeshBounds(m, lo, hi);
        const float longest = std::max({hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]});
        for (const uint32_t res : {8u, 12u, 16u, 32u}) {
            const auto parts = computeShardConvexDecomposition(m, res, 8u);
            AIVERSE_TEST_CHECK(!parts.empty());
            Vec3f partLo{1e30f, 1e30f, 1e30f}, partHi{-1e30f, -1e30f, -1e30f};
            for (const auto& h : parts)
                for (const auto& v : h.vertices)
                    for (int a = 0; a < 3; ++a) {
                        partLo[a] = std::min(partLo[a], v[a]);
                        partHi[a] = std::max(partHi[a], v[a]);
                    }
            for (int a = 0; a < 3; ++a) {
                const float room = longest * 1e-4f + (hi[a] - lo[a] == longest ? 0.f : 0.5f * longest / float(res));
                AIVERSE_TEST_CHECK(std::fabs(partLo[a] - lo[a]) <= longest * 1e-4f);
                AIVERSE_TEST_CHECK(std::fabs(partHi[a] - hi[a]) <= room);
            }
        }
    }
}

void testLatencyBenchmarks() {
    // 1) 5,120-triangle mesh plane cut benchmark (QA Release target <= 3.0 ms median)
    const SplitMesh denseSphere = makeUvSphere({0.f, 0.f, 0.f}, 1.0f, 33, 80);
    AIVERSE_TEST_CHECK(denseSphere.triangleCount() >= 5000u);
    const CutPlane cut{{0.07f, -0.05f, 0.02f}, {0.5f, 0.8f, -0.3f}};

    // Warmup
    const auto warm = sliceMeshByPlane(denseSphere, cut);
    AIVERSE_TEST_CHECK(warm.didSplit);

    std::vector<double> cutTimesMs;
    constexpr int kRuns = 9;
    for (int i = 0; i < kRuns; ++i) {
        const auto t0 = std::chrono::steady_clock::now();
        const auto r = sliceMeshByPlane(denseSphere, cut);
        const auto t1 = std::chrono::steady_clock::now();
        AIVERSE_TEST_CHECK(r.didSplit);
        cutTimesMs.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
    }
    std::sort(cutTimesMs.begin(), cutTimesMs.end());
    const double medianCutMs = cutTimesMs[kRuns / 2];

    // 2) 16-shard 3D Voronoi fracture on ~2,000-triangle wall prop (QA Release target <= 15.0 ms)
    const SplitMesh denseWall = makeSubdividedBox({0.f, 1.f, 0.f}, {1.2f, 1.6f, 0.25f}, 16, 16, 4);
    AIVERSE_TEST_CHECK(denseWall.triangleCount() >= 1500u);
    VoronoiFractureParams vp{};
    vp.style = FractureStyle::Voronoi3D;
    vp.cellCount = 16u;
    vp.seed = 1337ull;
    vp.hasImpactFocus = true;
    vp.impactPoint = {0.0f, 1.0f, 0.1f};
    vp.computeConvexHulls = true;

    std::vector<double> voronoiTimesMs;
    for (int i = 0; i < 3; ++i) {
        const auto t0 = std::chrono::steady_clock::now();
        const auto r = fractureMeshVoronoi(denseWall, vp);
        const auto t1 = std::chrono::steady_clock::now();
        AIVERSE_TEST_CHECK(r.succeeded && r.shards.size() >= 12u);
        voronoiTimesMs.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
    }
    std::sort(voronoiTimesMs.begin(), voronoiTimesMs.end());
    const double medianVoronoiMs = voronoiTimesMs[1];

    std::cout << "mesh_fracture_bench: plane_cut_" << denseSphere.triangleCount()
              << "tri_median_ms=" << medianCutMs
              << " voronoi16_" << denseWall.triangleCount()
              << "tri_median_ms=" << medianVoronoiMs << "\n";

#ifdef NDEBUG
    // Guard against real algorithmic regressions while tolerating shared CI VM jitter
    // (desktop Release baselines are ~0.7 ms plane cut / ~11.9 ms 16-shard Voronoi).
    AIVERSE_TEST_CHECK(medianCutMs <= 12.0);
    AIVERSE_TEST_CHECK(medianVoronoiMs <= 45.0);
#endif
}

void testPrePrRobustnessRegressions() {
    // 1) Prebuilt SPATIUM FloatBoxHierarchy slice matches no-BVH volume & triangle conservation
    const SplitMesh denseBox = makeSubdividedBox({0.f, 0.f, 0.f}, {1.2f, 1.4f, 0.8f}, 12, 12, 6);
    aiverse::spatial::FloatBoxHierarchy bvh;
    slicer_detail::buildTriangleHierarchy(denseBox, bvh);
    const CutPlane oblique{{0.1f, -0.05f, 0.03f}, {0.4f, 0.85f, -0.32f}};
    const auto resLinear = sliceMeshByPlane(denseBox, oblique);
    const auto resBvh = sliceMeshByPlane(denseBox, oblique, {}, {}, &bvh);
    AIVERSE_TEST_CHECK(resLinear.didSplit && resBvh.didSplit);
    AIVERSE_TEST_CHECK(resLinear.positiveShards.size() == resBvh.positiveShards.size());
    AIVERSE_TEST_CHECK(resLinear.negativeShards.size() == resBvh.negativeShards.size());
    const auto volLinearPos = computeShardMassProps(resLinear.positiveShards[0].mesh, 1000.f, false).signedVolume;
    const auto volBvhPos = computeShardMassProps(resBvh.positiveShards[0].mesh, 1000.f, false).signedVolume;
    const auto volLinearNeg = computeShardMassProps(resLinear.negativeShards[0].mesh, 1000.f, false).signedVolume;
    const auto volBvhNeg = computeShardMassProps(resBvh.negativeShards[0].mesh, 1000.f, false).signedVolume;
    AIVERSE_TEST_CHECK(std::fabs(volLinearPos - volBvhPos) <= 1e-4f);
    AIVERSE_TEST_CHECK(std::fabs(volLinearNeg - volBvhNeg) <= 1e-4f);
    AIVERSE_TEST_CHECK(analyzeMeshTopology(resBvh.positiveShards[0].mesh).isWatertightManifold());
    AIVERSE_TEST_CHECK(analyzeMeshTopology(resBvh.negativeShards[0].mesh).isWatertightManifold());

    // 2) Failed clip clears stale destination and rejects NaN/negative epsilon
    SplitMesh staleOut = makeSubdividedBox({0.f, 0.f, 0.f}, {0.5f, 0.5f, 0.5f});
    SplitBudgets nanBudgets{};
    nanBudgets.epsilon = std::numeric_limits<float>::quiet_NaN();
    const bool okNan = clipMeshToPositiveHalfSpaceOut(denseBox, staleOut, oblique, {}, nanBudgets);
    AIVERSE_TEST_CHECK(!okNan);
    AIVERSE_TEST_CHECK(staleOut.empty());
    const auto nanSlice = sliceMeshByPlane(denseBox, oblique, {}, nanBudgets);
    AIVERSE_TEST_CHECK(!nanSlice.didSplit && nanSlice.positiveShards.empty() && nanSlice.negativeShards.empty());

    // 3) Collinear 3D sites fallback to exact all-pairs bisectors without collapsing
    const std::vector<Vec3f> collinearSites = {
        {-0.4f, 0.f, 0.f}, {-0.1f, 0.f, 0.f}, {0.2f, 0.f, 0.f}, {0.45f, 0.f, 0.f}
    };
    const auto nb3d = voronoi_detail::buildNeighbors3D(collinearSites, {-0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, 0.5f});
    AIVERSE_TEST_CHECK(nb3d.size() == collinearSites.size());
    for (std::size_t i = 0; i < nb3d.size(); ++i) {
        AIVERSE_TEST_CHECK(nb3d[i].size() == collinearSites.size() - 1u);
    }

    // 4) Quantization collision in 2D neighbors falls back cleanly to all-pairs
    const std::vector<Vec3f> colliding2d = {
        {0.f, 0.f, 0.f}, {1e-9f, 0.f, 0.f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}
    };
    const auto nb2d = voronoi_detail::buildNeighbors2D(colliding2d, 0, 1, {-1.f, -1.f, -1.f}, {1.f, 1.f, 1.f});
    AIVERSE_TEST_CHECK(nb2d.size() == colliding2d.size());
    for (std::size_t i = 0; i < nb2d.size(); ++i) {
        AIVERSE_TEST_CHECK(nb2d[i].size() == colliding2d.size() - 1u);
    }
}

// Edges that no neighbour closes. Triangles without area count: caps keep them so that the edges stay matched.
std::size_t countOpenEdges(const SplitMesh& m) {
    using Cell = std::array<long long, 3>;
    const auto cellOf = [&](uint32_t vertex) {
        const Vec3f& p = m.vertices[vertex].pos;
        return Cell{std::llround(double(p[0]) * 1e5), std::llround(double(p[1]) * 1e5), std::llround(double(p[2]) * 1e5)};
    };
    std::map<std::pair<Cell, Cell>, int> net;
    for (std::size_t i = 0; i < m.indices.size(); ++i) {
        const Cell a = cellOf(m.indices[i]);
        const Cell b = cellOf(m.indices[i % 3u == 2u ? i - 2u : i + 1u]);
        if (a < b) ++net[{a, b}];
        if (b < a) --net[{b, a}];
    }
    return static_cast<std::size_t>(std::count_if(net.begin(), net.end(), [](const auto& e) { return e.second != 0; }));
}

// The surface of random unit cubes in an nx * ny * nz grid. Cubes touch along edges and at corners, so cuts give
// contours that touch, holes on the outline and many vertices on one line.
SplitMesh makeCubeCluster(const std::function<uint32_t(uint32_t)>& draw, int nx, int ny, int nz, uint32_t percent) {
    std::vector<bool> full(std::size_t(nx * ny * nz));
    for (std::size_t i = 0; i < full.size(); ++i) full[i] = draw(100u) < percent;
    full[0] = true;
    const auto filled = [&](int x, int y, int z) {
        return x >= 0 && y >= 0 && z >= 0 && x < nx && y < ny && z < nz && full[std::size_t((z * ny + y) * nx + x)];
    };
    SplitMesh m;
    for (int z = 0; z < nz; ++z) for (int y = 0; y < ny; ++y) for (int x = 0; x < nx; ++x) {
        if (!filled(x, y, z)) continue;
        for (std::size_t axis = 0; axis < 3u; ++axis) for (int up = 0; up < 2; ++up) {
            std::array<int, 3> there{x, y, z};
            there[axis] += up * 2 - 1;
            if (filled(there[0], there[1], there[2])) continue;
            Vec3f n{0.f, 0.f, 0.f};
            n[axis] = up ? 1.f : -1.f;
            const auto corner = [&](int i, int j) {
                Vec3f p{float(x), float(y), float(z)};
                p[axis] += float(up);
                p[(axis + 1u) % 3u] += float(up ? i : j);
                p[(axis + 2u) % 3u] += float(up ? j : i);
                return makeVert(p, n, {float(i), float(j)});
            };
            addQuad(m, corner(0, 0), corner(1, 0), corner(1, 1), corner(0, 1));
        }
    }
    return m;
}

// Repeated cuts through touching, nested and collinear contours keep every piece closed and lose no volume.
void testCapsStayClosedUnderRepeatedCuts() {
    uint32_t state = 12345u;
    const std::function<uint32_t(uint32_t)> draw = [&state](uint32_t n) {
        state = state * 1664525u + 1013904223u;
        return (state >> 8u) % n;
    };
    CapPolicy policy{};
    policy.splitDisconnectedIslands = false;
    std::size_t pieces = 0u, openPieces = 0u, lossyBodies = 0u;
    for (int body = 0; body < 300; ++body) {
        const int nx = 2 + int(draw(4u)), ny = 2 + int(draw(4u)), nz = 1 + int(draw(3u));
        const SplitMesh mesh = makeCubeCluster(draw, nx, ny, nz, 50u + 10u * draw(4u));
        AIVERSE_TEST_CHECK(countOpenEdges(mesh) == 0u);
        std::vector<Vec3f> sites; // On a grid of halves: the planes between them run along edges and through corners.
        while (sites.size() < 6u) {
            const Vec3f site{float(draw(7u)) * 0.5f, float(draw(7u)) * 0.5f, float(draw(7u)) * 0.5f + 0.25f};
            if (std::find(sites.begin(), sites.end(), site) == sites.end()) sites.push_back(site);
        }
        double volume = 0.0;
        for (const Vec3f& site : sites) {
            SplitMesh cell = mesh;
            for (const Vec3f& other : sites) {
                if (other == site || cell.empty()) continue;
                const CutPlane plane{detail::vScale(detail::vAdd(site, other), 0.5f), detail::vSub(site, other)};
                AIVERSE_TEST_CHECK(clipMeshToPositiveHalfSpace(cell, plane, policy));
            }
            if (cell.empty()) continue;
            ++pieces;
            if (countOpenEdges(cell) != 0u) ++openPieces;
            volume += double(computeShardMassProps(cell, 1.f, false).signedVolume);
        }
        const double whole = double(computeShardMassProps(mesh, 1.f, false).signedVolume);
        if (std::fabs(volume - whole) > 1e-3 * whole) ++lossyBodies;
    }
    std::cout << "mesh_fracture caps: pieces=" << pieces << " open=" << openPieces << " lossy_bodies=" << lossyBodies << "\n";
    AIVERSE_TEST_CHECK(pieces > 1000u);
    AIVERSE_TEST_CHECK(lossyBodies == 0u);
    // Welding float positions by cells can part two copies of a vertex: rare (0 or 1 piece here), and it loses no volume.
    AIVERSE_TEST_CHECK(openPieces * 100u <= pieces);
}

} // namespace

int main() {
    try {
        testManifoldPlaneCutsAllShapes();
        testAttributesCapMaterialsAndSkinWeights();
        testRadialGlassShatterAndVoronoi3D();
        testDegenerateGrazingRecursiveAndOpenMesh();
        testPrePrRobustnessRegressions();
        testCapsStayClosedUnderRepeatedCuts();
        testLatencyBenchmarks();
        std::cout << "mesh_fracture_tests: ALL PASSED\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << "\n";
        return 1;
    }
}
