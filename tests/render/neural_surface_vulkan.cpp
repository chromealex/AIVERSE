// The material shader of a neural surface against neural::decode: the generated GLSL runs for every texel of level 0 in a compute kernel,
// where the two feature textures are buffers read as a sampler does it: a wrapping bilinear filter, farther away the average of a mip texel.
// Then the same for a surface whose texels are half a pixel: colour from level 1, but the normal from level 3, as the renderer filters normal maps.
#include "compute_gpu_common.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/render/neural/NeuralSurface.h"
#include "engine/spatial/GpuComputeKernel.h"

using namespace nemi;
using namespace nemi::computegpu::test;
using namespace nemi::render::neural;

static SurfaceMaps bricks(int w, int h) {
    SurfaceMaps m; m.width = w; m.height = h;
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
        const bool joint = x % 16 < 2 || y % 16 < 2;
        const auto wave = uint8_t(40 + 35 * std::sin(float(x + 2 * y) * 6.2831853f / 64));
        for (uint8_t v : {uint8_t(joint ? 70 : 150 + wave), uint8_t(joint ? 66 : 90 + wave), uint8_t(joint ? 60 : 70), uint8_t(255)}) m.color.push_back(v);
        for (uint8_t v : {uint8_t(x % 16 == 0 ? 80 : x % 16 == 2 ? 176 : 128), uint8_t(128), uint8_t(240), uint8_t(255)}) m.normal.push_back(v);
        for (uint8_t v : {uint8_t(joint ? 120 : 250), uint8_t(joint ? 230 : 90 + wave), uint8_t(wave), uint8_t(255)}) m.orm.push_back(v);
    }
    return m;
}
static std::string kernel(const NeuralSurface& s) {
    std::string code = neuralProgram(s, "a", "b")->glsl;
    // A fragment shader has these from the rasterizer; size.z texels per pixel here.
    const std::string side = std::to_string(s.width) + ".0", up = std::to_string(s.height) + ".0";
    std::string functions = "#define dFdx(v) vec2(float(p.size.z)/" + side + ",0.0)\n#define dFdy(v) vec2(0.0,float(p.size.z)/" + up + ")\n#define v_tan vec4(1.0,0.0,0.0,1.0)\n// @functions\n";
    int first = 0;
    for (int t = 0; t < 2; ++t) {
        const std::string n = std::to_string(t), w = std::to_string(s.featureWidth(t)), h = std::to_string(s.featureHeight(t));
        functions += "vec4 texel" + n + "(ivec2 at){at=ivec2((at.x+" + w + ")%" + w + ",(at.y+" + h + ")%" + h + ");return unpackUnorm4x8(feature[" + std::to_string(first) + "+at.x+at.y*" + w + "]);}\n"
            "vec4 SG_TEXTURE_GRAD" + n + "(vec2 uv,vec2 dx,vec2 dy){int side=1<<max(int(round(log2(dx.x*float(" + w + ")))),0);"
            "if(side>1){ivec2 b=ivec2(uv*vec2(" + w + "," + h + "))/side*side;vec4 sum=vec4(0.0);for(int y=0;y<side;++y)for(int x=0;x<side;++x)sum+=texel" + n + "(b+ivec2(x,y));return sum/float(side*side);}"
            "vec2 q=uv*vec2(" + w + "," + h + ")-0.5;ivec2 b=ivec2(floor(q));vec2 f=q-floor(q);"
            "return mix(mix(texel" + n + "(b),texel" + n + "(b+ivec2(1,0)),f.x),mix(texel" + n + "(b+ivec2(0,1)),texel" + n + "(b+ivec2(1,1)),f.x),f.y);}\n";
        first += s.featureWidth(t) * s.featureHeight(t);
    }
    const std::string body = "vec2 sg_uv=(vec2(float(int(i)%p.size.x),float(int(i)/p.size.x))+0.5)/vec2(p.size.xy);vec4 sg_input=vec4(1.0);vec3 n=vec3(0.0,0.0,1.0);\n" + code +
        "result[i*4u]=ns_y0;result[i*4u+1u]=ns_y1;result[i*4u+2u]=ns_color;result[i*4u+3u]=NS_NORMAL;\n";
    return "#version 450\nlayout(local_size_x=64) in;\nstruct Params { ivec4 size; };\nlayout(std140,binding=8) uniform Uniforms { Params p; };\n"
        "layout(std430,binding=0) readonly buffer B0{uint feature[];};\nlayout(std430,binding=1) buffer B1{vec4 result[];};\n" + functions +
        "void main(){\n    uint i=gl_GlobalInvocationID.x;\n" + body + "}\n";
}

int main() {
    std::string error;
    auto d = gfx::createVulkanDevice(gfx::VulkanWindow{}, &error);
    if (!d || !spatial::gpuKernelSupported(*d, 2)) { std::cout << "SKIP Vulkan unavailable: " << error << '\n'; return 77; }
    try {
        for (const Tier tier : {Tier::Detail, Tier::Small}) {
            CompressOptions o; o.tier = tier; o.steps = 800;
            const auto s = compress(bricks(128, 64), o);
            const auto cpu = decode(s);
            std::vector<uint32_t> features;
            for (const auto& f : s.features) for (size_t i = 0; i < f.size(); i += 4) features.push_back(uint32_t(f[i]) | uint32_t(f[i + 1]) << 8 | uint32_t(f[i + 2]) << 16 | uint32_t(f[i + 3]) << 24);
            spatial::GpuKernelSet set;
            require(set.initialize(*d, {{"", kernel(s), 2}}, "Neural surface"), "the shader does not compile", *d);
            const uint32_t n = 128 * 64;
            Buffers b(*d);
            const auto in = b.upload(features), out = b.make(n * 64);
            const std::array<int32_t, 4> size{128, 64, 1, 0};
            submit(*d, [&] { return set.encode(*d, 0, {in, out}, &size, sizeof size, n); });
            const auto gpu = b.read<std::array<float, 4>>(out, n * 4);
            float worst = 0;
            const auto close = [&](float a, float expected, float most) { worst = std::max(worst, std::abs(a - expected) * 255); return std::abs(a - expected) <= most; };
            for (uint32_t i = 0; i < n; ++i) {
                const auto &y0 = gpu[i * 4], &y1 = gpu[i * 4 + 1], &color = gpu[i * 4 + 2], &normal = gpu[i * 4 + 3];
                const auto is = [&](const std::vector<uint8_t>& map, int c) { return float(map[i * 4 + size_t(c)]) / 255; };
                bool good = close(y0[3], is(cpu.normal, 0), 1 / 255.f) && close(y1[0], is(cpu.normal, 1), 1 / 255.f) && close(y1[1], is(cpu.orm, 1), 1 / 255.f) && close(y1[2], is(cpu.orm, 2), 1 / 255.f) && close(y1[3], is(cpu.orm, 0), 1 / 255.f);
                for (int c = 0; c < 3; ++c) {
                    good &= close(y0[size_t(c)], is(cpu.color, c), 1 / 255.f);
                    const float v = y0[size_t(c)], linear = v <= .04045f ? v / 12.92f : std::pow((v + .055f) / 1.055f, 2.4f);
                    good &= std::abs(color[size_t(c)] * s.average[size_t(c)] - linear) < 2e-3f;
                }
                good &= std::abs(normal[0] - (y0[3] * 2 - 1)) < .01f && std::abs(normal[1] - (y1[0] * 2 - 1)) < .01f && normal[2] > 0;
                require(good, "texel " + std::to_string(i) + " differs from the decoder", *d);
            }
            const std::array<int32_t, 4> half{16, 8, 2, 0};      // the centres of the texels of level 3
            const uint32_t few = 16 * 8;
            submit(*d, [&] { return set.encode(*d, 0, {in, out}, &half, sizeof half, few); });
            const auto away = b.read<std::array<float, 4>>(out, few * 4);
            const auto wide = decode(s, 3);
            float apart = 0;
            for (uint32_t i = 0; i < few; ++i) {
                for (size_t c = 0; c < 2; ++c) require(std::abs(away[i * 4 + 3][c] - (float(wide.normal[i * 4 + c]) / 127.5f - 1)) < .012f, "the normal is not filtered as the renderer filters normal maps: texel " + std::to_string(i), *d);
                apart = std::max(apart, std::abs(away[i * 4 + 3][0] - (away[i * 4][3] * 2 - 1)));
            }
            require(apart > .05f, "the surface does not tell the two filters apart", *d);
            set.shutdown(*d);
            std::cout << (tier == Tier::Small ? "small" : "detail") << ": " << n << " texels, at most " << worst << "/255 from the decoder\n";
        }
    } catch (const std::exception& e) { std::cout << "neural surface shader: FAIL " << e.what() << '\n'; return 1; }
    std::cout << "neural surface shader: OK\n";
}
