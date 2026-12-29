// A face that a real Vulkan device moves (GpuActorStream, GpuMorphDeformer, GpuMorphMeshStream) against the same face moved by the processor.
// Exit 77 when there is no device; CTest marks SKIP.
#include "engine/character/vivid/GpuActorStream.h"
#include "engine/character/vivid/GpuMorphMeshStream.h"
#include "engine/core/Random.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "tests/AlwaysCheck.h"
#include <cmath>
#include <iostream>

using namespace nemi;
using namespace nemi::vivid;
int main() {
    std::string error;
    const auto device = gfx::createVulkanDevice({}, &error);
    if (!device || !device->supportsCompute()) {
        std::cout << "SKIP no Vulkan device: " << error << "\n";
        return 77;
    }
    Random r(4);
    const auto some = [&](float most) { return (float(r.below(2001)) / 1000 - 1) * most; };
    const uint32_t count = 3000;
    render::Model model;
    std::vector<MorphVertex> rest;
    for (uint32_t i = 0; i < count; ++i) {
        render::ModelVertex v;
        v.pos = {some(1), some(1), some(1)}, v.nrm = {some(.3f), 1, 0}, v.tangent = {1, some(.3f), 0, -1}, v.color = i, v.joints[1] = uint8_t(i), v.weights[1] = 255;
        model.vertices.push_back(v);
        rest.push_back({{v.pos.x, v.pos.y, v.pos.z}, {v.nrm.x, v.nrm.y, v.nrm.z}, {v.tangent.x, v.tangent.y, v.tangent.z}});
    }
    std::vector<MorphTargetInput> shapes;
    std::vector<ShapeRoute> routes;
    for (int s = 0; s < 20; ++s) {
        MorphTargetInput t;
        t.name = "shape" + std::to_string(s);
        for (uint32_t v = r.below(9); v < count; v += 1 + r.below(9)) t.deltas.push_back({v, {some(.1f), some(.1f), some(.1f)}, {some(.1f), 0, 0}, {0, 0, some(.1f)}});
        shapes.push_back(t), routes.push_back({Channel(s), t.name, 1.0f});
    }
    const auto library = SparseMorphLibrary::compile(count, shapes);
    const auto mapping = FaceShapeBinding::compile(library, routes);
    const uint32_t triangle[3] = {0, 1, 2};
    model.vb = device->createBuffer({.size = count * sizeof(render::ModelVertex), .data = model.vertices.data()});
    model.ib = device->createBuffer({.type = gfx::BufferType::Index, .size = sizeof triangle, .data = triangle});
    render::Primitive part;
    part.vertexCount = count, part.indexCount = 3, part.boundsMin = {-1, -1, -1}, part.boundsMax = {1, 1, 1};
    model.meshes.resize(1), model.nodes.resize(1), model.nodes[0].mesh = 0, model.geometryRevision = 1;
    model.meshes[0].primitives.push_back(part);
    GpuActorStream actor;
    GpuMorphDeformer deform;
    GpuMorphMeshStream mesh;
    NEMI_TEST_CHECK(actor.initialize(*device, model, library, model.vertices));
    NEMI_TEST_CHECK(deform.initialize(*device, library, rest) && mesh.initialize(*device, model.vertices));
    float worst = 0;
    for (int step = 0; step < 4; ++step) {
        FaceFrame face;
        for (int s = 0; s < 20; ++s) face.values[size_t(s)] = float(r.below(11)) / 10;
        std::vector<float> weights(library.targets());
        std::vector<MorphVertex> wanted(count), alone(count);
        std::vector<render::ModelVertex> moved(count), packed(count);
        NEMI_TEST_CHECK(mapping.evaluate(face, weights) && library.evaluate(rest, weights, wanted));
        device->beginFrame(16, 16);
        NEMI_TEST_CHECK(actor.dispatch(face, mapping) && deform.dispatch(weights) && mesh.dispatch(deform.outputBuffer(), count));
        render::ModelDraw draw;
        draw.model = &model;
        NEMI_TEST_CHECK(actor.attach(draw) && draw.vertexOverride == actor.vertexBuffer());
        device->endFrame();
        NEMI_TEST_CHECK(actor.download(moved) && deform.download(alone) && mesh.download(packed));
        for (uint32_t i = 0; i < count; ++i) {
            const auto& v = moved[i];
            const auto& o = model.vertices[i];
            const float got[9] = {v.pos.x, v.pos.y, v.pos.z, v.nrm.x, v.nrm.y, v.nrm.z, v.tangent.x, v.tangent.y, v.tangent.z};
            for (int k = 0; k < 3; ++k)
                worst = std::max({worst, std::fabs(got[k] - wanted[i].position[k]), std::fabs(got[3 + k] - wanted[i].normal[k]),
                                  std::fabs(got[6 + k] - wanted[i].tangent[k]), std::fabs(alone[i].position[k] - wanted[i].position[k])});
            NEMI_TEST_CHECK(v.color == i && v.tangent.w == o.tangent.w && v.joints[1] == o.joints[1] && v.weights[1] == 255);
            NEMI_TEST_CHECK(std::memcmp(&packed[i], &v, sizeof v) == 0);
        }
    }
    std::cout << "a face on the card is within " << worst << " of the processor\n";
    NEMI_TEST_CHECK(worst < 1e-5f);
    NEMI_TEST_CHECK(actor.shutdownAfterIdle());
    deform.release(), mesh.release();
    return 0;
}
