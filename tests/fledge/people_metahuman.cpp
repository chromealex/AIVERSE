// People from MetaHuman exports (engine/fledge/metahuman.fdg, dressed_body.fdg, skin_repair.fdg, card_ways.fdg behind MetaHumanAdapter.cpp
// of engine/character/vivid). The digests are those of the C++ before. Prints times with an argument.
#include "engine/character/vivid/Face.h"
#include "engine/character/vivid/HumanAppearance.h"
#include "engine/character/vivid/MetaHumanAdapter.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cmath>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
using render::float3;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(float x) {
        x += 0.0f;
        h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h);
    }
    void add(int x) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h); }
    void add(const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(int(s.size())); }
    void add(const std::vector<std::uint8_t>& s) { h = fnv1a64(s.data(), s.size(), h); }
    void add(const render::Model& m) {
        for (const auto& v : m.vertices) {
            add(v.pos.x), add(v.pos.y), add(v.pos.z), add(v.tangent.x), add(v.tangent.y), add(v.tangent.z), add(v.tangent.w);
            for (int k = 0; k < 4; ++k) add(int(v.joints[k])), add(int(v.weights[k]));
        }
        for (auto i : m.indices) add(int(i));
        for (const auto& mesh : m.meshes)
            for (const auto& p : mesh.primitives) add(int(p.indexCount));
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

struct Tube {
    const char* name;
    const char* material;
    float radius, low, high, bumps;
    int around, rings;
    bool wild; // weights that jump
    int parts = 1;
};
// A person of tubes on a row of joints, `parts` primitives with palettes of their own each.
render::Model person(const std::vector<Tube>& tubes, uint32_t seed) {
    using namespace render;
    Random r(seed);
    Model m;
    m.nodes.resize(7);
    for (int j = 0; j < 7; ++j) {
        m.nodes[size_t(j)].name = "j" + std::to_string(j);
        m.nodes[size_t(j)].parent = j - 1;
        m.nodes[size_t(j)].t = {0.01f * float(j % 3), j ? 0.2f : -0.3f, 0};
    }
    m.nodes[3].r = quat::axisAngle({0.3f, 1, 0}, 0.1f);
    m.finalize();
    m.skins.resize(1);
    for (int j = 0; j < 7; ++j) {
        m.skins[0].joints.push_back(j);
        m.skins[0].inverseBind.push_back(m.bindWorld[size_t(j)].inverse());
    }
    for (const auto& t : tubes) {
        MeshDef mesh;
        mesh.name = t.name;
        Material mat;
        mat.name = t.material;
        m.materials.push_back(mat);
        for (int part = 0; part < t.parts; ++part) {
            Primitive p;
            p.material = int(m.materials.size()) - 1;
            p.firstVertex = uint32_t(m.vertices.size()), p.firstIndex = uint32_t(m.indices.size());
            for (int j = 0; j < 7; ++j) p.jointPalette.push_back((j + part * 3) % 7);
            const int from = t.rings * part / t.parts, to = t.rings * (part + 1) / t.parts;
            Random same(seed + 11); // the same at the seam
            for (int y = from; y <= to; ++y)
                for (int x = 0; x <= t.around; ++x) {
                    const float a = float(x % t.around) / float(t.around) * 6.2831853f, h = float(y) / float(t.rings);
                    const float wide = t.radius + t.bumps * std::sin(5 * a + 9 * h) + t.bumps * std::cos(17 * h);
                    ModelVertex v;
                    v.pos = {wide * std::cos(a), t.low + (t.high - t.low) * h, wide * std::sin(a)};
                    v.nrm = normalize(float3{std::cos(a), number(r, 0.1f), std::sin(a)});
                    const float spot = std::max(0.0f, std::min(5.99f, (v.pos.y + 0.3f) / 0.2f));
                    int low = int(spot), up = low + 1;
                    if (t.wild && r.below(100) < 45) low = int(r.below(7)), up = (low + 1 + int(r.below(5))) % 7;
                    const auto slot = [&](int joint) { return uint8_t(std::find(p.jointPalette.begin(), p.jointPalette.end(), joint) - p.jointPalette.begin()); };
                    v.joints[0] = slot(low), v.joints[1] = slot(up);
                    v.weights[1] = uint8_t(255 * (spot - float(int(spot)))), v.weights[0] = uint8_t(255 - v.weights[1]);
                    m.vertices.push_back(v);
                }
            const uint32_t row = uint32_t(t.around) + 1;
            for (int y = 0; y < to - from; ++y)
                for (int x = 0; x < t.around; ++x) {
                    const uint32_t i = p.firstVertex + uint32_t(y) * row + uint32_t(x);
                    for (uint32_t c : {i, i + row, i + 1, i + 1, i + row, i + row + 1}) m.indices.push_back(c);
                }
            p.vertexCount = uint32_t(m.vertices.size()) - p.firstVertex, p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            mesh.primitives.push_back(p);
        }
        m.meshes.push_back(mesh);
        Node n;
        n.name = t.name;
        n.parent = 0;
        n.mesh = int(m.meshes.size()) - 1, n.skin = 0;
        m.nodes.push_back(n);
    }
    m.finalize();
    return m;
}
std::vector<Tube> clothes(int fine, bool wild) {
    return {{"f_body", "f_med_nrw_body_MI_BodySynthesized", 0.10f, -0.3f, 0.6f, 0.003f, 8 * fine, 11 * fine, false, 2},
            {"Ada_FaceMesh_LOD0", "ada_head_shader", 0.08f, 0.5f, 0.9f, 0.004f, 6 * fine, 6 * fine, false},
            {"shirt", "top_shirt", 0.115f, -0.1f, 0.62f, 0.004f, 7 * fine, 9 * fine, wild, 3},
            {"skirt", "skirt", 0.13f, -0.35f, 0.0f, 0.012f, 5 * fine, 4 * fine, wild},
            {"Hair_S_CardsMesh", "Hair_S", 0.09f, 0.6f, 0.8f, 0.0f, 12, 6, false}};
}
// Hair of many strips; some hang together, some have a turned triangle.
render::Model cards(int many, uint32_t seed) {
    using namespace render;
    Random r(seed);
    Model m;
    m.nodes.resize(2);
    m.nodes[0].name = "head", m.nodes[0].t = {0, 1.6f, 0};
    m.nodes[1].name = "Hair_CardsMesh", m.nodes[1].mesh = 0, m.nodes[1].parent = 0;
    m.meshes.resize(1);
    m.meshes[0].name = "Hair_CardsMesh";
    Primitive p;
    for (int c = 0; c < many; ++c) {
        const float3 at = normalize(float3{number(r, 1), number(r, 1) + 0.2f, number(r, 1)}) * 0.1f, down{number(r, 0.03f), -0.02f, number(r, 0.03f)};
        const float3 side = normalize(cross(at, down)) * 0.006f;
        const uint32_t first = uint32_t(m.vertices.size());
        const int rows = 2 + int(r.below(7));
        for (int k = 0; k <= rows; ++k)
            for (int s = 0; s < 2; ++s) {
                ModelVertex v;
                v.pos = at + down * float(k) + side * float(2 * s - 1) + float3{number(r, 0.001f), number(r, 0.001f), number(r, 0.001f)};
                v.nrm = normalize(at + float3{number(r, 0.01f), number(r, 0.01f), 0});
                v.tangent = {1, 0, 0, s ? 1.0f : -1.0f};
                m.vertices.push_back(v);
            }
        for (int k = 0; k < rows; ++k) {
            const uint32_t i = first + 2 * uint32_t(k);
            for (uint32_t x : {i, i + 2, i + 1, i + 1, i + 2, i + 3}) m.indices.push_back(x);
        }
        if (r.below(9) == 0 && first) m.indices.insert(m.indices.end(), {first, first - 1, first + 1});
    }
    p.vertexCount = uint32_t(m.vertices.size()), p.indexCount = uint32_t(m.indices.size());
    m.meshes[0].primitives.push_back(p);
    m.finalize();
    return m;
}
render::Image eye(int size, float iris, uint32_t seed, uint8_t clear) {
    Random r(seed);
    render::Image im;
    im.width = im.height = size;
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) {
            const float d = std::hypot(float(x) / float(size) - 0.5f, float(y) / float(size) - 0.5f);
            const int c = (d < iris ? 60 : 220) + int(r.below(30));
            im.rgba.insert(im.rgba.end(), {uint8_t(c), uint8_t(c / 2 + 40), uint8_t(c), r.below(200) < 2 ? clear : uint8_t(255)});
        }
    return im;
}
render::Model names() {
    render::Model m;
    const auto node = [&](const std::string& name, int parent) {
        render::Node n;
        n.name = name, n.parent = parent;
        n.r = render::quat::axisAngle({0.1f * float(m.nodes.size() % 7), 1, 0.2f}, 0.05f * float(m.nodes.size() % 11));
        m.nodes.push_back(n);
        if (parent >= 0) m.nodes[size_t(parent)].children.push_back(int(m.nodes.size()) - 1);
        return int(m.nodes.size()) - 1;
    };
    const int root = node("root_1", -1);
    int last = root;
    for (const char* n : {"rig/pelvis_2", "spine_01_3", "spine_05_12.001", "neck_01", "neck_02_6", "head_7"}) last = node(n, last);
    node("FACIAL_C_Jaw_9", last), node("FACIAL_L_Eye", last), node("FACIAL_R_Eye_3", last), node("FACIAL_L_12", last);
    for (const std::string side : {"_l", "_r"}) {
        const int arm = node("upperarm" + side + "_4", root), low = node("lowerarm" + side, arm);
        node("upperarm_correctiveRoot" + side, root), node("lowerarm_correctiveRoot" + side + ".002", low), node("lowerarm_half" + side, arm);
        node("hand" + side, low);
        for (const char* k : {"1", "2", "3", "9"}) node(std::string("lowerarm_twist_0") + k + side, low);
        const int leg = node("thigh" + side, root);
        node("calf" + side, leg), node("calf_half" + side + "_33", leg), node("thigh_correctiveRoot" + side, root), node("wrist_half" + side, low);
        node("Calf_Bulge" + side, leg), node("latissimus" + side, root), node("_half" + side, root), node("thigh_Half" + side, leg);
    }
    for (const char* n : {"Ada_FaceMesh_LOD0", "Eyebrows_M_CardsMesh_LOD2", "body_LOD12", "body_lod", "LOD3", "Eyelashes", "x_LOD99999999", "Beard_LOD1"}) {
        render::MeshDef d;
        d.name = n;
        for (size_t i = 0; i < kChannelCount; i += 3) d.morphTargetNames.push_back(std::string(channelName(Channel(i))));
        m.meshes.push_back(d);
    }
    int k = 0;
    for (const char* n :
         {"ada_head_shader", "ada_eyeLeft", "MI_EyeL_Baked", "EyeR_baked", "xeyer_baked", "ada_eyelashes", "ada_eyeShell", "saliva", "TEETH", "tongue_x",
          "Hair_S_Coil", "Hair_Coverage", "Eyebrows_M", "Beard_x", "mustache", "PeachFuzz", "goatee_coverage", "top_x", "Mid_y", "a_mid_y", "techwear",
          "Boots", "plain", "", "MI_Body_Baked", "Stubble_M", "Moustache", "lash_card", "GloveS", "Brow_x", "Hairline", "Face_Skin"}) {
        render::Material mat;
        mat.name = n;
        mat.baseTex = k++ % 5 - 1;
        m.materials.push_back(mat);
    }
    m.images = {eye(96, 0.13f, 1, 255), eye(131, 0.19f, 2, 0), eye(12, 0.1f, 3, 90)};
    return m;
}
template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 7; ++k) {
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / times);
    }
    std::printf("%-34s %10.2f us\n", name, best);
}
}
int main(int argc, char**) {
    if (argc > 1) {
        const auto dressed = person(clothes(12, false), 3), wild = person(clothes(12, true), 3), hair = cards(6000, 4);
        const auto all = names();
        time("copy of a person", 3, [&] { auto m = dressed; });
        time("skin under clothes", 1, [&] { auto m = dressed; cullMetaHumanBodyUnderClothing(m); });
        time("weights that are good", 3, [&] { auto m = dressed; repairMetaHumanSkinWeights(m); });
        time("weights that jump", 1, [&] { auto m = wild; repairMetaHumanSkinWeights(m); });
        time("6000 cards", 3, [&] { auto m = hair; orientMetaHumanCardTangents(m); });
        time("what names tell", 20, [&] { adaptMetaHuman(all); });
        time("joints that follow", 20, [&] { buildMetaHumanRig(all); });
        return 0;
    }
    Digest skin, weights, strands, told, dyed;
    for (uint32_t seed = 1; seed <= 6; ++seed) {
        auto m = person(clothes(3 + int(seed), seed & 1), seed);
        if (seed == 3) { // a second place of the body, larger
            auto n = m.nodes[7];
            n.s = {1.05f, 1, 1.02f};
            m.nodes.push_back(n);
            m.finalize();
        }
        if (seed == 4) for (size_t i = 0; i < m.vertices.size(); i += 7) m.vertices[i].weights[0] = m.vertices[i].weights[1] = 0;
        if (seed == 5) m.indices[31] = 0xffffff, m.indices[40] = 0;
        const int repaired = seed == 5 ? 0 : repairMetaHumanSkinWeights(m, 1 + int(seed));
        weights.add(repaired), weights.add(m);
        check(seed == 5 || (repaired > 0) == bool(seed & 1), "wild weights are repaired");
        if (seed == 5) m.indices[31] = m.indices[30];
        const int hidden = cullMetaHumanBodyUnderClothing(m, 0.02f + 0.005f * float(seed), 0.03f * float(seed));
        skin.add(hidden), skin.add(m);
        check(hidden > 100, "skin under the shirt is hidden");
        auto h = cards(40 * int(seed), seed);
        const int many = orientMetaHumanCardTangents(h);
        strands.add(many), strands.add(h);
        check(many > 10, "cards are found");
    }
    const auto m = names();
    const auto r = adaptMetaHuman(m);
    told.add(r.toJson().dump()), told.add(r.look().dump()), told.add(r.face().dump());
    for (const auto& [k, v] : r.lookValues) told.add(k), told.add(v);
    const auto rig = buildMetaHumanRig(m);
    check(rig.drivers.size() > 12, "joints that follow are found");
    for (const auto& d : rig.drivers)
        for (float x : {float(d.node), float(d.base), d.factor, float(d.twist), d.bindNode.x, d.bindNode.w, d.bindBase.y}) told.add(x);
    told.add(rig.jaw), told.add(rig.eyeL), told.add(rig.eyeR);
    for (int k = 0; k < 5; ++k) {
        auto c = m;
        HumanAppearance look;
        const auto spec = Json::parse(
            R"({"materials":[{"material_name":"top_x","kind":"cloth","params":{"diffuse_color_1":[0.2,0.003,1.4,1],"diffuse_color_2":[0.9,0.5,0.001,1],"mask_channel":)" +
            std::to_string(k) + "}}]}");
        c.materials[17].baseTex = 1;
        dyed.add(applyMetaHumanMaterialSpec(c, spec, look));
        for (const auto& im : c.images) dyed.add(im.rgba);
    }
    std::printf("skin %016llx\nweights %016llx\nstrands %016llx\ntold %016llx\ndyed %016llx\n", (unsigned long long)skin.h, (unsigned long long)weights.h,
                (unsigned long long)strands.h, (unsigned long long)told.h, (unsigned long long)dyed.h);
    std::puts(failed ? "FAILED" : "ok");
    return failed != 0;
}
