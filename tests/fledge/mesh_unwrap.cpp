// The Fledge unwrap behind engine/fledge/MeshUnwrap.h. The expected numbers are what xatlas, the library it took the
// place of, gave for the same meshes and options; only at 0, 4 and 8, whose charts are bent, the last bits differ, as
// xatlas itself differed between platforms there. `--print` writes the numbers of this build.
#include "engine/fledge/MeshUnwrap.h"
#include <bit>
#include <cstdio>
#include <cstring>
using namespace nemi;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

struct Mesh {
    std::vector<float> vertices; // position and normal
    std::vector<uint32_t> indices;
};

static float unit(uint32_t& state) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return float(state >> 8) / 16777216.f;
}

// Boxes with hard edges.
static void addBoxes(Mesh& mesh, uint32_t state, int count) {
    for (int i = 0; i < count; ++i) {
        const float at[3] = {unit(state) * 9, unit(state) * 9, unit(state) * 9}, size = 0.3f + unit(state);
        for (int side = 0; side < 6; ++side) {
            const uint32_t first = uint32_t(mesh.vertices.size() / 6);
            const int axis = side / 2;
            const float sign = side % 2 ? 1.f : -1.f;
            for (int corner = 0; corner < 4; ++corner) {
                float p[3], normal[3] = {};
                p[axis] = at[axis] + sign * size;
                p[(axis + 1) % 3] = at[(axis + 1) % 3] + (corner & 1 ? size : -size);
                p[(axis + 2) % 3] = at[(axis + 2) % 3] + (corner & 2 ? size : -size);
                normal[axis] = sign;
                mesh.vertices.insert(mesh.vertices.end(), p, p + 3);
                mesh.vertices.insert(mesh.vertices.end(), normal, normal + 3);
            }
            const int turn = side % 2 ? 0 : 1;
            for (int c : {0, 1 + turn, 2 - turn, 2 - turn, 1 + turn, 3}) mesh.indices.push_back(first + uint32_t(c));
        }
    }
}

// A field with rough heights and one triangle without an area.
static void addField(Mesh& mesh, uint32_t state, uint32_t side, float height) {
    const uint32_t first = uint32_t(mesh.vertices.size() / 6);
    for (uint32_t y = 0; y <= side; ++y)
        for (uint32_t x = 0; x <= side; ++x)
            for (float v : {float(x), unit(state) * height, float(y), 0.f, 1.f, 0.f}) mesh.vertices.push_back(v);
    for (uint32_t y = 0; y < side; ++y)
        for (uint32_t x = 0; x < side; ++x) {
            const uint32_t a = first + y * (side + 1) + x, b = a + 1, c = a + side + 1, d = c + 1;
            for (uint32_t i : {a, c, b, b, c, d}) mesh.indices.push_back(i);
        }
    for (uint32_t i : {first, first, first + 1}) mesh.indices.push_back(i);
}

static uint64_t hash(uint64_t h, uint32_t value) {
    for (int i = 0; i < 4; ++i) h = (h ^ ((value >> (i * 8)) & 255)) * 1099511628211ull;
    return h;
}

struct Expected {
    int width, height;
    size_t vertices;
    uint64_t hash;
};
// clang-format off
static const Expected kExpected[] = {
    {5, 5, 38, 0x5dc2fc1d55a6ea89ull},
    {22, 14, 24, 0x0cd31734bc8e9e05ull},
    {70, 33, 132, 0x2c5338c5215c3a0dull},
    {64, 64, 48, 0x224672a64203b671ull},
    {97, 93, 102, 0x3b4442ff2713f46dull},
    {130, 125, 144, 0x2a19b64a76d1616dull},
    {225, 225, 146, 0x6e75fdde1e701892ull},
    {501, 542, 96, 0xa2882816d395697dull},
    {106, 62, 407, 0xfd059c9916e33831ull},
    {167, 157, 347, 0xac529258612ba0b2ull},
    {223, 223, 258, 0xe01d829267587008ull},
    {464, 526, 870, 0x4b5063984efc637full},
};
// clang-format on

int main(int argc, char** argv) {
    const bool print = argc > 1 && !std::strcmp(argv[1], "--print");
    for (uint32_t i = 0; i < 12; ++i) {
        std::vector<Mesh> meshes(1 + i % 3 / 2);
        for (size_t m = 0; m < meshes.size(); ++m) {
            const uint32_t state = (i * 7 + uint32_t(m)) * 2654435761u + 1;
            if (i % 2) addBoxes(meshes[m], state, 1 + int(i) / 2);
            if (i % 2 == 0 || i > 8) addField(meshes[m], state, 5 + i, i % 4 ? 0.3f : 1.5f);
        }
        const bool normals = i % 4 < 2;
        std::vector<fledge::UnwrapInput> input;
        for (const Mesh& mesh : meshes)
            input.push_back({.indices = mesh.indices,
                             .positions = mesh.vertices.data(),
                             .normals = normals ? mesh.vertices.data() + 3 : nullptr,
                             .vertexCount = mesh.vertices.size() / 6,
                             .stride = 6 * sizeof(float)});
        fledge::UnwrapOptions options;
        options.padding = int(i % 5);
        options.iterations = 1 + int(i % 2);
        if (i < 6)
            options.texelsPerUnit = 0.5f + float(i) * 2;
        else
            options.resolution = 64 << (i % 4);
        const auto result = fledge::unwrapMeshes(input, options);
        check(result.failure.empty(), result.failure);
        check(result.parts.size() == meshes.size(), "a mesh got lost");
        Expected got{result.width, result.height, 0, 14695981039346656037ull};
        for (const auto& part : result.parts) {
            got.vertices += part.vertices.size();
            for (const auto& v : part.vertices)
                for (uint32_t word : {v.source, uint32_t(v.sheet), std::bit_cast<uint32_t>(v.x), std::bit_cast<uint32_t>(v.y)})
                    got.hash = hash(got.hash, word);
            for (uint32_t index : part.indices) got.hash = hash(got.hash, index);
        }
        if (print)
            std::printf("    {%d, %d, %zu, 0x%016llxull},\n", got.width, got.height, got.vertices, (unsigned long long)got.hash);
        else
            check(i < std::size(kExpected) && got.width == kExpected[i].width && got.height == kExpected[i].height &&
                      got.vertices == kExpected[i].vertices && got.hash == kExpected[i].hash,
                  "mesh " + std::to_string(i) + " is not laid out as before");
    }

    const float corner[9] = {0, 0, 0, 1, 0, 0, 0, 0, 1};
    const uint32_t wrong[3] = {0, 1, 7}, right[3] = {0, 1, 2};
    fledge::UnwrapInput input{.indices = wrong, .positions = corner, .vertexCount = 3};
    check(!fledge::unwrapMeshes({&input, 1}, {}).failure.empty(), "wrong index accepted");
    input.indices = right;
    check(!fledge::unwrapMeshes({&input, 1}, {.padding = -1}).failure.empty(), "wrong padding accepted");
    check(fledge::unwrapMeshes({&input, 1}, {.texelsPerUnit = 8}).parts.at(0).vertices.size() == 3, "a triangle got lost");
    if (!failures && !print) std::puts("mesh_unwrap ok");
    return failures ? 1 : 0;
}
