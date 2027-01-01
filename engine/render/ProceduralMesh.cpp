// Calls body_shapes.fdg and mannequin.fdg for ProceduralMesh.h and ProceduralHumanoid.h.
#include "ProceduralHumanoid.h"
#include "PoseCalls.h"
#include <algorithm>
#include <cstdio>
#include <stdexcept>

namespace nemi::render {
static_assert(sizeof(ModelVertex) == sizeof(BodyPoint) && offsetof(ModelVertex, nrm) == offsetof(BodyPoint, normal) && offsetof(ModelVertex, uv) == offsetof(BodyPoint, u) &&
              offsetof(ModelVertex, tangent) == offsetof(BodyPoint, tangent) && offsetof(ModelVertex, color) == offsetof(BodyPoint, colour) &&
              offsetof(ModelVertex, joints) == offsetof(BodyPoint, joints) && offsetof(ModelVertex, weights) == offsetof(BodyPoint, weights));

int addProceduralMaterial(Model& model, const ProceduralMaterial& spec) {
    Material m;
    m.name = spec.name;
    m.baseColor = spec.baseColor;
    m.metallic = spec.metallic, m.roughness = spec.roughness;
    m.emissive = spec.emissive, m.emissiveStrength = spec.emissiveStrength;
    m.castShadow = spec.castShadow;
    m.vertexColors = false;
    model.materials.push_back(m);
    return int(model.materials.size()) - 1;
}

struct ProceduralShapes {
    static void add(ProceduralMeshWriter& w, const BodyShape& s) {
        if (!w.open_) throw std::logic_error("procedural mesh: setMaterial before adding shapes");
        auto& vertices = w.m_.vertices;
        auto& indices = w.m_.indices;
        const BodySize size = nemi_fdg_body_size(s);
        const size_t first = vertices.size(), corners = indices.size();
        vertices.resize(first + size_t(size.points)), indices.resize(corners + size_t(size.corners));
        nemi_fdg_body_make(s, int32_t(first), {reinterpret_cast<BodyPoint*>(vertices.data() + first), size.points}, {indices.data() + corners, size.corners});
    }
};
static vec4 turn(quat q) { return {q.x, q.y, q.z, q.w}; }

ProceduralMeshWriter::ProceduralMeshWriter(Model& model, int node, std::string name) : m_(model), node_(node) {
    if (node < 0 || size_t(node) >= model.nodes.size()) throw std::invalid_argument("procedural mesh: invalid node");
    if (model.nodes[size_t(node)].mesh >= 0) throw std::invalid_argument("procedural mesh: node already has a mesh");
    mesh_.name = std::move(name);
}

void ProceduralMeshWriter::setMaterial(int material) {
    if (material < 0 || size_t(material) >= m_.materials.size()) throw std::invalid_argument("procedural mesh: invalid material");
    close();
    open_ = true;
    current_ = Primitive{};
    current_.material = material;
    current_.firstIndex = uint32_t(m_.indices.size());
    current_.firstVertex = uint32_t(m_.vertices.size());
}

void ProceduralMeshWriter::box(float3 center, float3 half, quat orientation) {
    ProceduralShapes::add(*this, {given(center), given(half), turn(orientation), 0, 0, 0, 0, BodyKind_Box, false});
}

void ProceduralMeshWriter::ellipsoid(float3 center, float3 radii, quat orientation, int rings, int segments) {
    ProceduralShapes::add(*this, {given(center), given(radii), turn(orientation), 0, 0, rings, segments, BodyKind_Ball, false});
}

void ProceduralMeshWriter::frustum(float3 a, float3 b, float ra, float rb, int segments, bool caps) {
    ProceduralShapes::add(*this, {given(a), given(b), turn({}), ra, rb, 0, segments, BodyKind_Cone, caps});
}

void ProceduralMeshWriter::disc(float3 center, float3 normal, float radius, int segments) {
    ProceduralShapes::add(*this, {given(center), given(normal), turn({}), radius, 0, 0, segments, BodyKind_Disc, false});
}

int ProceduralMeshWriter::finish() {
    close();
    if (mesh_.primitives.empty()) throw std::logic_error("procedural mesh: no shapes");
    m_.meshes.push_back(std::move(mesh_));
    const int index = int(m_.meshes.size()) - 1;
    m_.nodes[size_t(node_)].mesh = index;
    return index;
}

void ProceduralMeshWriter::close() {
    if (!open_) return;
    open_ = false;
    current_.indexCount = uint32_t(m_.indices.size()) - current_.firstIndex;
    current_.vertexCount = uint32_t(m_.vertices.size()) - current_.firstVertex;
    if (current_.indexCount) mesh_.primitives.push_back(current_);
}

namespace humanoid {

// The bones in the order of mannequin.fdg.
static std::vector<int*> slots(HumanoidBones& b) {
    std::vector<int*> all{&b.root, &b.hips, &b.spine, &b.chest, &b.upperChest, &b.neck, &b.head};
    b.fingers.resize(30, -1);
    for (int s = 0; s < 2; ++s) all.insert(all.end(), {&b.thigh[s], &b.shin[s], &b.foot[s], &b.toe[s]});
    for (int s = 0; s < 2; ++s) {
        all.insert(all.end(), {&b.clavicle[s], &b.upperArm[s], &b.foreArm[s], &b.hand[s]});
        for (int f = 0; f < 15; ++f) all.push_back(&b.fingers[size_t(s * 15 + f)]);
    }
    return all;
}

static std::vector<int> nodesOf(const Model& m, HumanoidBones b) {
    std::vector<int> all;
    for (const int* node : slots(b)) {
        if (*node < 0 || size_t(*node) >= m.nodes.size()) throw std::invalid_argument("mannequin: missing humanoid bones");
        all.push_back(*node);
    }
    return all;
}

Model makeHumanoidSkeleton(HumanoidBones* out) {
    Model m;
    const SmallMemory memory;
    nemi_fdg_mannequin_bones({[](void* to, fl_str name, int32_t up, vec3 place) {
        Model& model = *static_cast<Model*>(to);
        Node n;
        n.name = text(name), n.parent = up, n.t = {place.x, place.y, place.z};
        const int id = int(model.nodes.size());
        model.nodes.push_back(n);
        model.order.push_back(id);
        if (up >= 0) model.nodes[size_t(up)].children.push_back(id);
    }, &m});
    packClips(m);
    if (out) {
        int id = 0;
        for (int* node : slots(*out)) *node = id++;
    }
    return m;
}

static AnimClip clip(const Model& m, const std::vector<int>& bones, const std::string& name, const BodyGait& gait) {
    const size_t keys = size_t(nemi_fdg_mannequin_rows(gait.seconds)), nodes = m.nodes.size();
    std::vector<float> times(keys);
    std::vector<vec4> turns(keys * nodes);
    std::vector<vec3> places(keys * 2);
    std::vector<int> parents;
    for (const Node& n : m.nodes) parents.push_back(n.parent);
    Pose bind;
    bindPose(m, bind);
    const ThreadMemory memory;
    nemi_fdg_mannequin_move(rows(bind), whole(parents), whole(m.order), whole(bones), gait, {times.data(), int64_t(keys)}, {turns.data(), int64_t(turns.size())},
                            {places.data(), int64_t(places.size())});
    AnimClip out;
    out.name = name, out.duration = gait.seconds;
    for (size_t node = 0; node < nodes; ++node) {
        AnimChannel r;
        r.node = int(node), r.path = AnimChannel::Rotation, r.comps = 4, r.times = times;
        for (size_t k = 0; k < keys; ++k) {
            const vec4& q = turns[k * nodes + node];
            r.values.insert(r.values.end(), {q.x, q.y, q.z, q.w});
        }
        out.channels.push_back(std::move(r));
        if (int(node) != bones[0] && int(node) != bones[1]) continue;
        AnimChannel t;
        t.node = int(node), t.path = AnimChannel::Translation, t.comps = 3, t.times = times;
        for (size_t k = 0; k < keys; ++k) {
            const vec3& p = places[k * 2 + (int(node) == bones[1])];
            t.values.insert(t.values.end(), {p.x, p.y, p.z});
        }
        out.channels.push_back(std::move(t));
    }
    return out;
}

AnimClip stripRootMotion(const AnimClip& clip, int root, const std::string& name) {
    AnimClip out = clip;
    out.name = name;
    std::erase_if(out.channels, [&](const AnimChannel& c) { return c.node == root; });
    return out;
}

Model makeHumanoid(HumanoidBones* out) {
    HumanoidBones b;
    Model m = makeHumanoidSkeleton(&b);
    std::vector<std::pair<std::string, BodyGait>> moves;
    {
        const SmallMemory memory;
        nemi_fdg_mannequin_moves({[](void* to, fl_str name, BodyGait g) { static_cast<decltype(moves)*>(to)->emplace_back(text(name), g); }, &moves});
    }
    const std::vector<int> bones = nodesOf(m, b);
    for (const auto& [name, gait] : moves) m.clips.push_back(clip(m, bones, name, gait));
    for (size_t i = 1; i < moves.size(); ++i) m.clips.push_back(stripRootMotion(m.clips[i], b.root, m.clips[i].name + "_IP"));
    if (out) *out = b;
    return m;
}

void addGaitVariants(Model& m, const HumanoidBones& b, int count) {
    const std::vector<int> bones = nodesOf(m, b);
    for (int i = 0; i < count; ++i) {
        char name[16];
        std::snprintf(name, sizeof name, "Gait%02d", i);
        m.clips.push_back(clip(m, bones, name, nemi_fdg_mannequin_between(i, count)));
        packClip(m.clips.back());
    }
}

int addMannequinMeshes(Model& m, const HumanoidBones& b, const MannequinStyle& style) {
    const std::vector<int> bones = nodesOf(m, b);
    ProceduralMaterial body, joint;
    body.name = "MannequinBody", body.baseColor = style.body, body.roughness = style.bodyRoughness;
    joint.name = "MannequinJoint", joint.baseColor = style.joint, joint.roughness = style.jointRoughness, joint.metallic = style.jointMetallic;
    const int materials[2]{addProceduralMaterial(m, body), addProceduralMaterial(m, joint)};
    std::vector<vec3> places;
    for (int node : bones) places.push_back(given(m.nodes[size_t(node)].t));
    // The parts are made after the call: a fault of the writer must not leave through Fledge.
    struct Asked { int bone; std::string name; std::vector<std::pair<bool, BodyShape>> shapes; };
    std::vector<Asked> asked;
    {
        const ThreadMemory memory;
        nemi_fdg_mannequin_body({places.data(), int64_t(places.size())}, style.segments,
                                {[](void* to, int32_t bone, fl_str name) { static_cast<decltype(asked)*>(to)->push_back({bone, "Mannequin" + text(name), {}}); }, &asked},
                                {[](void* to, bool isJoint, BodyShape s) { static_cast<decltype(asked)*>(to)->back().shapes.emplace_back(isJoint, s); }, &asked});
    }
    for (const Asked& a : asked) {
        ProceduralMeshWriter w(m, bones[size_t(a.bone)], a.name);
        int last = -1;
        for (const auto& [isJoint, shape] : a.shapes) {
            if (last != int(isJoint)) w.setMaterial(materials[last = int(isJoint)]);
            ProceduralShapes::add(w, shape);
        }
        w.finish();
    }
    m.finalize();
    return int(asked.size());
}
} // namespace humanoid
} // namespace nemi::render
