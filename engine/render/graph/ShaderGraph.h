#pragma once
#include "engine/data/Json.h"
#include <array>
#include <map>
#include <string>
#include <vector>

namespace nemi::render::graph {
// Presentation-only, bounded DAG. Every port carries RGBA in the host domain colour space;
// scalar constants are splatted, scalar material outputs use the red channel.
struct Op { const char* id; int inputs; unsigned domains = 7; bool vertex = true; };
bool supports(const Op& op, const std::string& domain);
const std::vector<Op>& catalog();
struct Program {
    std::string domain;
    std::string vertexGlsl, vertexMsl;
    std::vector<std::string> textures;
    unsigned linearRadianceSlots=0; // explicit HDR file or session source, never sRGB decode
    std::string glsl, msl; // statements inside a fragment function
    std::map<std::string, std::string> outputs;
    int nodes = 0, samples = 0;
    // Material fragment graphs can sample the scene's current virtual
    // base-colour atlas via SG_SAMPLE_VIRTUAL(uv). Requires two free RHI
    // fragment slots; the renderer checks that at compilation time.
    bool usesVirtualTexture = false;
    int minQuality = 0; // material tier; particles use emitter.minQuality, postfx uses effect tiers
    // Functions from Fledge that the statements of a graph of the engine call (`// shaders.py: functions`). Texture n of the graph is
    // SG_PICTURE<n> for them. Equal statements call the same functions, so keys of shaders need the statements only.
    const char* glslFunctions = "";
    const char* mslFunctions = "";
};
// Host context: sg_uv/sg_screen (vec2), sg_input/sg_color/sg_particle (vec4),
// sg_world/sg_object/sg_normal/sg_view (vec3), sg_time (float). Domains expose
// only their supported data. Particle data = age, lifetime, stable random, unused.
// Samplers: SG_SAMPLE(uv), SG_TEXTURE<n>(uv), SG_TEXTURE_LOD<n>(uv,lod); SG_TEXTURE_GRAD<n>(uv,dx,dy) in the surface shader only.
// Material sampleRadiance/sampleRadianceLod use these same slots; @radiance is an explicit session source.
// vertexGlsl/vertexMsl contain only ancestors of vertexOffset/vertexNormal.
// No user source strings are copied into shader code (the expression node is parsed and re-emitted).
// Source selection does not change validation, dependency discovery or output IDs.
// GLSL is always emitted; native default also emits MSL. Explicit Both is
// available to offline exporters and cross-backend contract validators.
enum class SourceTarget { GlslOnly, Both };
Program compile(const Json& graph, const std::string& expectedDomain, SourceTarget target);
Program compile(const Json& graph, const std::string& expectedDomain = {});
Json makeDefault(const std::string& domain);
std::string statements(const Program& p, bool metal);
// A shader of particles from Fledge with a graph in it (engine/render/shaders/graph_hole.fdg). `regions` are the parts of the
// textures that the graph samples, u0 v0 u1 v1, in the order of Program::textures: they can be pictures in an atlas.
std::string fill(const char* shader, const Program& p, bool metal, const std::vector<std::array<float, 4>>& regions = {});
}
