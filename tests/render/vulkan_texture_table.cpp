// Bindless texture tables on the Vulkan RHI (VkTextureTable.cpp): caps, nonuniform sampling from a
// compute shader, incremental entry rewrite, missing-table rejection and the forced-unavailable path
// (AIVERSE_VK_NO_BINDLESS=1). Real GPU work on whatever driver is present (CI: Mesa lavapipe);
// skips without a driver. Metal argument buffers are checked on the Mac (metal_texture_table_gpu).
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/render/Model.h"
#include "engine/render/RtMaterials.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>

using namespace aiverse::gfx;

namespace {
int g_errors = 0;
#define CHECK(c) do { if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

const char* kSampleTable = R"(
#extension GL_EXT_nonuniform_qualifier : require
layout(set = 0, binding = 12) buffer Out { vec4 values[]; };
layout(set = 0, binding = 13) readonly buffer Indices { uint indices[]; };
layout(set = 1, binding = 0) uniform sampler2D aiverseTextureTable[256];
void main() {
    uint i = gl_GlobalInvocationID.x;
    if (i >= 4u) return;
    values[i] = textureLod(aiverseTextureTable[nonuniformEXT(indices[i])], vec2(0.5), 0.0);
}
)";

TextureHandle solid(Device& d, uint8_t r, uint8_t g, uint8_t b) {
    std::vector<uint8_t> px(16);
    for (int i = 0; i < 4; ++i) { px[size_t(i) * 4] = r; px[size_t(i) * 4 + 1] = g; px[size_t(i) * 4 + 2] = b; px[size_t(i) * 4 + 3] = 255; }
    TextureDesc td;
    td.width = td.height = 2;
    td.filter = Filter::Nearest;
    td.data = px.data();
    td.label = "texture table entry";
    return d.createTexture(td);
}

// One dispatch reading entries `indices`; returns 4 RGBA float results (empty on failure).
std::vector<float> run(Device& d, ComputeHandle program, TextureTableHandle table, BufferHandle out,
                       BufferHandle indices, bool bindTable, bool* dispatched = nullptr) {
    auto result = std::make_shared<std::vector<uint8_t>>();
    auto done = std::make_shared<bool>(false);
    d.beginFrame(8, 8);
    bool ok = d.beginCompute(program);
    d.setComputeBuffer(0, out);
    d.setComputeBuffer(1, indices);
    if (bindTable) ok = d.bindComputeTextureTable(table) && ok;
    ok = d.dispatchChecked(4, 1) && ok;
    d.endCompute();
    if (dispatched) *dispatched = ok;
    bool queued = false;
    if (ok) queued = d.readBufferAsync(out, 64, [result, done](std::vector<uint8_t> bytes) { *result = std::move(bytes); *done = true; });
    d.endFrame();
    for (int wait = 0; wait < 12 && queued && !*done; ++wait) { d.beginFrame(8, 8); d.endFrame(); }
    std::vector<float> values;
    if (*done && result->size() == 64) { values.resize(16); std::memcpy(values.data(), result->data(), 64); }
    return values;
}

bool rgb(const std::vector<float>& v, int i, float r, float g, float b) {
    return v.size() == 16 && std::fabs(v[size_t(i) * 4] - r) < 0.02f && std::fabs(v[size_t(i) * 4 + 1] - g) < 0.02f &&
           std::fabs(v[size_t(i) * 4 + 2] - b) < 0.02f;
}
} // namespace

int main() {
    std::string err;
    {
        auto dev = createVulkanDevice(VulkanWindow{}, &err);
        if (!dev) { std::printf("vulkan_texture_table: skipped (%s)\n", err.c_str()); return 0; }
        Device& d = *dev;
        const TextureTableCaps caps = d.textureTableCaps();
        std::printf("%s: texture tables %s (max %u%s%s)\n", d.info().name.c_str(), caps.supported ? "supported" : "UNAVAILABLE",
                    caps.maxTextures, caps.supported ? "" : ", ", caps.reason);
        if (!caps.supported) {
            // Unsupported devices must refuse every bindless entry point (no silent fallback).
            CHECK(!d.createTextureTable(16).valid());
            ComputeDesc desc; desc.glsl = kSampleTable; desc.textureTableCapacity = 256;
            CHECK(!d.createCompute(desc).valid());
            std::printf("vulkan_texture_table: %s (device without descriptor indexing)\n", g_errors ? "FAIL" : "PASS");
            return g_errors ? 1 : 0;
        }
        CHECK(caps.maxTextures >= 256);
        CHECK(!d.createTextureTable(caps.maxTextures + 1).valid());
        const TextureHandle red = solid(d, 255, 0, 0), green = solid(d, 0, 255, 0), blue = solid(d, 0, 0, 255);
        const TextureTableHandle table = d.createTextureTable(256, "rt material textures");
        CHECK(table.valid() && red.valid() && green.valid() && blue.valid());
        const TextureHandle entries[4] = {red, green, blue, TextureHandle{}};
        CHECK(d.writeTextureTable(table, 5, entries, 4));
        CHECK(!d.writeTextureTable(table, 254, entries, 4));     // past capacity
        ComputeDesc desc; desc.glsl = kSampleTable; desc.textureTableCapacity = 256; desc.label = "texture table sample";
        const ComputeHandle program = d.createCompute(desc);
        CHECK(program.valid());
        if (!program.valid()) std::printf("%s\n", d.lastError().c_str());
        BufferDesc ob{BufferType::Storage, Usage::Dynamic, 64, nullptr, "table out"};
        const BufferHandle out = d.createBuffer(ob);
        const uint32_t idx[4] = {7, 5, 6, 8};
        BufferDesc ib{BufferType::Storage, Usage::Dynamic, sizeof idx, idx, "table indices"};
        const BufferHandle indices = d.createBuffer(ib);
        if (program.valid()) {
            auto v = run(d, program, table, out, indices, true);
            CHECK(rgb(v, 0, 0, 0, 1) && rgb(v, 1, 1, 0, 0) && rgb(v, 2, 0, 1, 0));
            // Incremental rewrite of one entry between frames (update-after-bind set, same handle).
            const TextureHandle swap[1] = {blue};
            CHECK(d.writeTextureTable(table, 5, swap, 1));
            v = run(d, program, table, out, indices, true);
            CHECK(rgb(v, 0, 0, 0, 1) && rgb(v, 1, 0, 0, 1) && rgb(v, 2, 0, 1, 0));
            // A pipeline that declares a table refuses to dispatch without one.
            bool dispatched = true;
            (void)run(d, program, table, out, indices, false, &dispatched);
            CHECK(!dispatched);
            // Capacity mismatch is rejected at bind.
            const TextureTableHandle small = d.createTextureTable(64);
            d.beginFrame(8, 8);
            CHECK(d.beginCompute(program));
            CHECK(!d.bindComputeTextureTable(small));
            d.endCompute();
            d.endFrame();
            d.destroyTextureTable(small);
            std::printf("sampled: idx7=(%.2f %.2f %.2f) idx5=(%.2f %.2f %.2f) idx6=(%.2f %.2f %.2f)\n",
                        v.size() == 16 ? v[0] : -1.f, v.size() == 16 ? v[1] : -1.f, v.size() == 16 ? v[2] : -1.f,
                        v.size() == 16 ? v[4] : -1.f, v.size() == 16 ? v[5] : -1.f, v.size() == 16 ? v[6] : -1.f,
                        v.size() == 16 ? v[8] : -1.f, v.size() == 16 ? v[9] : -1.f, v.size() == 16 ? v[10] : -1.f);
        }
        {   // RtSceneTables GPU mirror: material/instance storage buffers + table writes, dirty-only uploads.
            using namespace aiverse::render;
            Model model;
            model.images.resize(2);
            model.images[0].tex = red; model.images[1].tex = green;
            model.materials.resize(2);
            model.materials[0].baseTex = 0; model.materials[0].roughness = 0.25f;
            model.materials[1].baseTex = 1; model.materials[1].alpha = AlphaMode::Mask;
            std::vector<rt::RtDrawObject> objects(3);
            for (size_t i = 0; i < objects.size(); ++i) {
                objects[i].objectId = 10 + i; objects[i].model = &model; objects[i].materialIndex = int(i % 2);
                objects[i].material = &model.materials[i % 2]; objects[i].indexCount = 3;
            }
            rt::RtSceneTables tables;
            d.beginFrame(8, 8);
            tables.update(objects, {d.gpuSubmissionFence(), d.gpuCompletedFence()});
            CHECK(tables.upload(d, 256));
            const size_t firstUpload = tables.memory().uploadedBytesLastFrame;
            d.endFrame();
            CHECK(firstUpload >= 2 * sizeof(rt::RtMaterialGpu) + 3 * sizeof(rt::RtInstanceGpu));
            d.beginFrame(8, 8);
            tables.update(objects, {d.gpuSubmissionFence(), d.gpuCompletedFence()});
            CHECK(tables.upload(d, 256));
            CHECK(tables.memory().uploadedBytesLastFrame == 0);          // nothing changed: nothing uploaded
            objects[1].tint = {1, 0.5f, 0.5f, 1};
            tables.update(objects, {d.gpuSubmissionFence(), d.gpuCompletedFence()});
            CHECK(tables.upload(d, 256));
            CHECK(tables.memory().uploadedBytesLastFrame == sizeof(rt::RtInstanceGpu));   // one record
            d.endFrame();
            d.waitIdle();
            std::vector<uint8_t> bytes(2 * sizeof(rt::RtMaterialGpu));
            CHECK(d.readBuffer(tables.materialBuffer(), bytes.data(), bytes.size()));
            rt::RtMaterialGpu m0{};
            std::memcpy(&m0, bytes.data(), sizeof m0);
            CHECK(std::fabs(m0.roughness - 0.25f) < 1e-6f && m0.baseTex != rt::kRtNoTexture);
            std::vector<uint8_t> inst(3 * sizeof(rt::RtInstanceGpu));
            CHECK(d.readBuffer(tables.instanceBuffer(), inst.data(), inst.size()));
            rt::RtInstanceGpu i1{};
            std::memcpy(&i1, inst.data() + sizeof(rt::RtInstanceGpu), sizeof i1);
            CHECK(i1.mask == rt::kRtMaskAlphaTested && std::fabs(i1.tint[1] - 0.5f) < 1e-6f);
            std::printf("RtSceneTables on GPU: %zu material bytes, %zu instance bytes, table %u entries, first upload %zu B\n",
                        tables.memory().materialBytes, tables.memory().instanceBytes, tables.textureTableCapacity(), firstUpload);
            tables.releaseGpu(d);
        }
        // An ordinary compute pipeline (no table) is unaffected.
        ComputeDesc plain; plain.glsl = "layout(set=0,binding=12) buffer Out { vec4 values[]; };\nvoid main(){ values[gl_GlobalInvocationID.x & 3u] = vec4(1.0); }\n";
        const ComputeHandle plainProgram = d.createCompute(plain);
        CHECK(plainProgram.valid());
        if (plainProgram.valid()) d.destroyCompute(plainProgram);
        if (program.valid()) d.destroyCompute(program);
        d.destroyTextureTable(table);
        for (auto t : {red, green, blue}) d.destroyTexture(t);
        d.destroyBuffer(out);
        d.destroyBuffer(indices);
        d.waitIdle();
    }
    {   // Forced-unavailable device: caps false and every entry point refuses.
#ifdef _WIN32
        _putenv_s("AIVERSE_VK_NO_BINDLESS", "1");
#else
        setenv("AIVERSE_VK_NO_BINDLESS", "1", 1);
#endif
        auto dev = createVulkanDevice(VulkanWindow{}, &err);
        CHECK(dev != nullptr);
        if (dev) {
            CHECK(!dev->textureTableCaps().supported);
            CHECK(!dev->createTextureTable(16).valid());
            ComputeDesc desc; desc.glsl = kSampleTable; desc.textureTableCapacity = 256;
            CHECK(!dev->createCompute(desc).valid());
        }
#ifdef _WIN32
        _putenv_s("AIVERSE_VK_NO_BINDLESS", "");   // an empty value removes it on Windows
#else
        unsetenv("AIVERSE_VK_NO_BINDLESS");
#endif
    }
    std::printf("vulkan_texture_table: %s\n", g_errors ? "FAIL" : "PASS");
    return g_errors ? 1 : 0;
}
