// The Fledge simplifier and triangle order behind engine/fledge/MeshReduce.h. The expected numbers are what meshoptimizer
// 1.3, the library it took the place of, gave for the same meshes: a level of detail must not change with the platform
// or the compiler. `--print` writes the numbers of this build.
#include "engine/fledge/MeshReduce.h"
#include <bit>
#include <cstdio>
#include <cstring>
#include <limits>
using namespace nemi;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Random {
    uint32_t state;
    uint32_t next() {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return state;
    }
    float unit() { return float(next() >> 8) / 16777216.f; }
};

struct Mesh {
    std::vector<float> vertices; // x, y, z and three more values
    std::vector<uint32_t> indices;
};

// A bumpy field with holes and, on request, a second set of vertices along the middle: a seam of the attributes.
static Mesh field(uint32_t seed, uint32_t side, bool seam) {
    Random random{seed * 2654435761u + 1};
    Mesh mesh;
    const auto add = [&](uint32_t x, uint32_t y, float height, float side) {
        for (float v : {float(x), height, float(y), random.unit() * 0.1f, 1.f, side}) mesh.vertices.push_back(v);
    };
    std::vector<float> heights((side + 1) * (side + 1));
    for (float& h : heights) h = random.unit() * (seed % 3 ? 0.2f : 1.5f);
    for (uint32_t y = 0; y <= side; ++y)
        for (uint32_t x = 0; x <= side; ++x) add(x, y, heights[y * (side + 1) + x], 0.f);
    const uint32_t middle = side / 2, second = uint32_t(heights.size());
    if (seam)
        for (uint32_t y = 0; y <= side; ++y) add(middle, y, heights[y * (side + 1) + middle], 1.f);
    for (uint32_t y = 0; y < side; ++y)
        for (uint32_t x = 0; x < side; ++x) {
            if (random.next() % 40 == 0) continue;
            uint32_t a = y * (side + 1) + x, c = a + side + 1;
            const uint32_t b = a + 1, d = c + 1;
            if (seam && x == middle) a = second + y, c = second + y + 1;
            for (uint32_t i : {a, c, b, b, c, d}) mesh.indices.push_back(i);
        }
    return mesh;
}

static uint64_t hash(uint64_t h, uint32_t value) {
    for (int i = 0; i < 4; ++i) h = (h ^ ((value >> (i * 8)) & 255)) * 1099511628211ull;
    return h;
}

struct Expected {
    size_t indices;
    uint32_t errorBits;
    uint64_t hash;
};
// clang-format off
static const Expected kExpected[] = {
    {666, 0x3ca3543a, 0x3d24063528b2f445ull},
    {378, 0x3c247658, 0x68eb1f868d2df829ull},
    {576, 0x3c1db482, 0xc34a5bac7ef67ec9ull},
    {1530, 0x3ca2bfa9, 0x70c672da048ba241ull},
    {1140, 0x3b9f08a0, 0x00a5fdde68aa5205ull},
    {1497, 0x3bab4044, 0xbd817a5cafd9aa19ull},
    {2064, 0x3ca3b160, 0x788b2d6e448dee6dull},
    {2340, 0x3ba42f0a, 0x3f0526efa79196d1ull},
    {2832, 0x3e0a3b7c, 0x498044474700221dull},
    {5424, 0x3efdf034, 0xc59329fbfc256235ull},
    {3960, 0x3e1fe189, 0xeb4be261e27a1f51ull},
    {4566, 0x3e41d25a, 0xf88d8e24ff00f0b5ull},
    {8148, 0x3efe65e4, 0x24d6a68a5d63d57dull},
    {5982, 0x3e2c502b, 0x95006ba277b6fdb5ull},
    {6756, 0x3e140c7b, 0x5193ea77b7a528ddull},
    {12384, 0x3efe819c, 0x027b5e6e8ad2c0c1ull},
};
// clang-format on

int main(int argc, char** argv) {
    const bool print = argc > 1 && !std::strcmp(argv[1], "--print");
    const float weights[] = {0.5f, 0.25f, 1.f};
    for (uint32_t i = 0; i < 16; ++i) {
        const Mesh mesh = field(i, 12 + i * 4, i & 4);
        fledge::MeshReduceInput input;
        input.indices = mesh.indices;
        input.positions = mesh.vertices.data();
        input.vertexCount = mesh.vertices.size() / 6;
        input.positionStride = 6 * sizeof(float);
        if (i & 1) {
            input.attributes = mesh.vertices.data() + 3;
            input.attributeStride = 6 * sizeof(float);
            input.weights = weights;
        }
        const bool absolute = i & 8;
        const auto result = fledge::reduceMesh(input, {.targetIndexCount = mesh.indices.size() / 12 * 3,
                                                       .maxError = absolute ? 0.5f : 0.02f,
                                                       .lockBorder = bool(i & 2),
                                                       .absoluteError = absolute});
        check(result.failure.empty(), result.failure.c_str());
        check(!result.indices.empty() && result.indices.size() < mesh.indices.size(), "a mesh did not get coarser");
        uint64_t h = 14695981039346656037ull;
        for (uint32_t v : result.indices) h = hash(h, v);
        for (uint32_t v : fledge::orderTriangles(result.indices, input.vertexCount)) h = hash(h, v);
        const Expected got{result.indices.size(), std::bit_cast<uint32_t>(result.error), h};
        if (print)
            std::printf("    {%zu, 0x%08x, 0x%016llxull},\n", got.indices, got.errorBits, (unsigned long long)got.hash);
        else
            check(i < std::size(kExpected) && got.indices == kExpected[i].indices &&
                      got.errorBits == kExpected[i].errorBits && got.hash == kExpected[i].hash,
                  ("mesh " + std::to_string(i) + " differs from meshoptimizer").c_str());
    }

    const float corner[9] = {0, 0, 0, 1, 0, 0, 0, 0, 1};
    const uint32_t wrong[3] = {0, 1, 7}, right[3] = {0, 1, 2};
    fledge::MeshReduceInput input;
    input.indices = wrong;
    input.positions = corner;
    input.vertexCount = 3;
    check(!fledge::reduceMesh(input, {.targetIndexCount = 3, .maxError = 0.1f}).failure.empty(), "wrong index accepted");
    input.indices = std::span(right).first(2);
    check(!fledge::reduceMesh(input, {.targetIndexCount = 3, .maxError = 0.1f}).failure.empty(), "half a triangle accepted");
    input.indices = right;
    check(fledge::reduceMesh(input, {.targetIndexCount = 3, .maxError = 0.1f}).indices.size() == 3, "a triangle got lost");
    check(fledge::orderTriangles(wrong, 3) == std::vector<uint32_t>(wrong, wrong + 3), "wrong index not kept as it was");
    if (!failures && !print) std::puts("mesh_reduce ok");
    return failures ? 1 : 0;
}
