// GPU-TWIN: exempt — shapes and modifiers are Fledge code (engine/fledge/shapes.fdg): import-time construction, run once
// per edit.
#include "FledgeMesh.h"
#include <nemilib/modeling/Generators.h>
#include <nemilib/modeling/Outline.h>
#include <nemilib/modeling/SculptDocument.h>
#include <algorithm>
#include <cmath>
#include <numeric>
namespace nemi::modeling {
namespace {
void budget(const Mesh &m) {
    require(m.vertices.size() <= 500000 && m.indices.size() <= 1500000, "geometry budget exceeded");
}
void finiteMesh(const Mesh &m) {
    for (const auto &v : m.vertices)
        for (float f : {v.pos.x, v.pos.y, v.pos.z, v.nrm.x, v.nrm.y, v.nrm.z, v.uv.x, v.uv.y})
            require(std::isfinite(f) && std::abs(f) <= 1e9f, "geometry contains nonfinite or out-of-range coordinates");
}
} // namespace
Mesh geometry(const Json &s, const std::atomic<bool> *cancel) {
    require(s.isObject(), "geometry must be an object");
    if (cancel && cancel->load())
        throw std::runtime_error("build cancelled");
    Mesh m;
    auto kind = s.getStr("kind", "box");
    auto count = [&](const char *k, int d, int lo, int hi) {
        auto n = s.getInt(k, d);
        require(n >= lo && n <= hi, std::string(k) + " outside limits");
        return int(n);
    };
    int seg = kind == "cable" ? 24 : count("segments", 24, 3, 128);
    float r = number(s["radius"], .5f, "radius"), h = number(s["height"], 1, "height");
    require(r > 0 && h > 0, "radius and height must be positive");
    if (generatorGeometry(s, m)) {   // boxes / skeleton / foliage (Generators.h)
    } else if (kind == "volumeCsg") {
        m = volumeCsgGeometry(s, cancel);
    } else if (kind == "cable") {
        m = cableGeometry(s, cancel);
    } else if (kind == "box" || kind == "bevelBox") {
        auto size = vector3(s["size"], {1, 1, 1}, "size");
        require(size.x > 0 && size.y > 0 && size.z > 0, "size must be positive");
        float bevel = kind == "bevelBox" ? number(s["bevel"], .1f, "bevel") : 0;
        require(bevel >= 0 && bevel < std::min({size.x, size.y, size.z}) * .5f, "bevel exceeds half size");
        int steps = bevel > 0 ? count("steps", 4, 2, 16) : 1;
        m = meshOf(fledge::makeBox(place(size), bevel, steps));
    } else if (kind == "sphere") {
        m = meshOf(fledge::makeBall(r, count("rings", 12, 3, 128), seg));
    } else if (kind == "cylinder" || kind == "cone") {
        const float top = kind == "cone" ? 0 : number(s["topRadius"], r, "topRadius");
        require(top >= 0, "negative top radius");
        m = meshOf(fledge::makeDrum(r, top, h, seg));
    } else if (kind == "lathe") {
        m = latheGeometry(s);
    } else if (kind == "loft") {
        m = loftGeometry(s);
    } else if (kind == "sweep") {
        m = sweepGeometry(s);
    } else if (kind == "extrude") {
        const std::vector<float3> path{{0, 0, -h * .5f}, {0, 0, h * .5f}};
        m = sweepGeometry(s, &path);
    } else if (kind == "mesh" && s.has("q16")) {
        // Indexed local coordinates in [-1,1]. Little-endian xyz then triangle indices.
        auto data=s["q16"].str();
        auto n=s.getInt("vertexCount");
        require(n>0 && n<=65535 && data.size()>size_t(n)*12 && data.size()<=12*size_t(n+500000)
                && data.size()%12==0,"invalid quantized mesh size");
        size_t cursor=0;
        auto nibble=[&]() -> unsigned {
            char c=data[cursor++];
            if (c>='0' && c<='9') return unsigned(c-'0');
            require(c>='a' && c<='f',"invalid quantized mesh digit");
            return unsigned(c-'a'+10);
        };
        auto word=[&](){
            unsigned a=nibble(),b=nibble(),c=nibble(),d=nibble();
            return (a<<4)|b|(c<<12)|(d<<8);
        };
        auto axis=[&](){return float(word())*(2.f/65535.f)-1.f;};
        m.vertices.resize(size_t(n));
        for (auto& v:m.vertices) v.pos={axis(),axis(),axis()};
        while (cursor<data.size()) {
            auto i=word();
            require(i<unsigned(n),"quantized mesh index out of bounds");
            m.indices.push_back(i);
        }
        fledge::shadeMesh(full(m.vertices), m.indices);
    } else if (kind == "mesh") {
        require(s["vertices"].isArray() && s["vertices"].size() <= 500000, "mesh vertices missing or oversized");
        for (auto &p : s["vertices"].items()) {
            ModelVertex v{};
            v.pos = vector3(p, {}, "vertices");
            m.vertices.push_back(v);
        }
        require(s["indices"].isArray() && s["indices"].size() % 3 == 0 && s["indices"].size() <= 1500000,
                "invalid triangle indices");
        for (auto &v : s["indices"].items()) {
            auto i = v.integer(-1);
            require(i >= 0 && size_t(i) < m.vertices.size(), "vertex index out of range");
            m.indices.push_back(uint32_t(i));
        }
        // Preserve attributes across UV cuts of an authored mesh. All
        // arrays use the position index, including any seam duplicates.
        for (const char* name : {"normals", "uvs", "colors"})
            if (s.has(name))
                require(s[name].isArray() && s[name].size() == m.vertices.size(),
                        std::string(name) + " must have one item per vertex");
        if (!s.has("normals")) fledge::shadeMesh(full(m.vertices), m.indices);
        for (size_t i = 0; i < m.vertices.size(); ++i) {
            auto& v = m.vertices[i];
            if (s.has("normals")) {
                const auto n = vector3(s["normals"][i], {}, "mesh normal");
                require(length(n) > 1e-6f && std::isfinite(length(n)), "invalid mesh normal");
                v.nrm = normalize(n);
            }
            if (s.has("uvs")) {
                const auto& uv = s["uvs"][i];
                require(uv.isArray() && uv.size() == 2 && uv[0].isNumber() && uv[1].isNumber(),
                        "mesh uv must be [u,v]");
                v.uv = {number(uv[0],0,"mesh u"), number(uv[1],0,"mesh v")};
            }
            if (s.has("colors")) {
                const auto& rgb = s["colors"][i];
                require(rgb.isArray() && rgb.size() == 3, "mesh color must be linear RGB");
                v.color = 0xff000000u;
                for (int c = 0; c < 3; ++c) {
                    const float value = number(rgb[c], -1, "mesh color");
                    require(value >= 0 && value <= 1, "mesh color must be in [0,1]");
                    v.color |= uint32_t(value*255+.5f) << (8*c);
                }
            }
        }
    } else if (kind == "text" || kind == "svg" || kind == "outline") {
        m = outlineGeometry(s, cancel); // 3D text and logos (Outline.cpp)
    } else
        throw std::runtime_error("unknown geometry kind '" + kind + "'");
    require(!m.indices.empty(), "geometry is empty");
    for (auto &op : s["modifiers"].items()) {
        if (cancel && cancel->load())
            throw std::runtime_error("build cancelled");
        modifier(m, op);
    }
    budget(m);
    finiteMesh(m);
    return m;
}
void modifier(Mesh &m, const Json &op) {
    auto kind = op.getStr("kind");
    if (kind == "bevel") {
        bevelConvex(m, number(op["amount"], .05f, "bevel amount"));
    } else if (kind == "bevelEdges" || kind == "fillet") {
        Json o = op;
        if (kind == "fillet" && !o.has("segments")) o.set("segments", Json::number(int64_t(4)));
        bevelEdges(m, o);
    } else if (kind == "symmetrize") {
        symmetrize(m, op);
    } else if (kind == "reflect") {
        reflect(m, op);
    } else if (kind == "smoothSubdivision") {
        smoothSubdivision(m, int(op.getInt("levels", 1)));
    } else if (kind == "transform") {
        auto t = vector3(op["translation"], {}, "geometry translation"),
             s = vector3(op["scale"], {1, 1, 1}, "geometry scale"),
             r = vector3(op["rotation"], {}, "geometry Euler rotation");
        require(s.x > 0 && s.y > 0 && s.z > 0, "geometry scale must be positive");
        fledge::moveMesh(full(m.vertices), place(t), place(r), place(s));
    } else if (kind == "mirror" || kind == "array") {
        int copies = kind == "mirror" ? 1 : int(op.getInt("count", 2)) - 1;
        require(copies >= 0 && copies <= 63, "array count must be 1..64");
        require(m.vertices.size() * size_t(copies + 1) <= 500000, "array exceeds vertex budget");
        auto offset = vector3(op["offset"], {1, 0, 0}, "offset");
        auto axis = op.getStr("axis", "x");
        require(axis == "x" || axis == "y" || axis == "z", "mirror axis must be x/y/z");
        const size_t vertices = m.vertices.size(), indices = m.indices.size();
        m.vertices.resize(vertices * size_t(copies + 1));
        m.indices.resize(indices * size_t(copies + 1));
        fledge::repeatMesh(full(m.vertices), m.indices, vertices, indices, {place(offset), kind == "mirror" ? axis[0] - 'x' + 1 : 0});
    } else if (kind == "subdivide") {
        int levels = int(op.getInt("levels", 1));
        require(levels >= 1 && levels <= 4, "subdivide levels must be 1..4");
        m = meshOf(fledge::divideMesh(places(m), m.indices, levels));
    } else if (kind == "simplify") {
        float cell = number(op["cell"], .05f, "cell");
        require(cell >= 1e-5f, "simplification cell must be at least 0.00001");
        auto merged = fledge::coarsenMesh(places(m), m.indices, cell);
        require(!merged.indices.empty(), "simplification removed all faces");
        std::vector<ModelVertex> kept;
        kept.reserve(merged.kept.size());
        for (uint32_t i : merged.kept) kept.push_back(m.vertices[i]);
        m.vertices = std::move(kept);
        m.indices = std::move(merged.indices);
        fledge::shadeMesh(full(m.vertices), m.indices);
    } else if (kind == "normals") {
        fledge::shadeMesh(full(m.vertices), m.indices);
    } else if (kind == "uvAtlas") {
        // One chart per triangle. This deliberately favors predictable non-overlap over seam minimization.
        float gap = number(op["padding"], .04f, "atlas padding");
        require(gap >= 0 && gap < .25f, "padding must be 0..0.25");
        std::vector<ModelVertex> out(m.indices.size());
        fledge::atlasMesh(full(m.vertices), m.indices, gap, full(out));
        m.vertices = std::move(out);
        std::iota(m.indices.begin(), m.indices.end(), 0u);
    } else if (kind == "uv") {
        auto mode = op.getStr("mode", "box");
        require(mode == "box" || mode == "planar" || mode == "cylindrical", "unknown UV projection");
        float scale = number(op["scale"], 1, "uv scale");
        using fledge::Projection;
        const auto way = mode == "box" ? Projection::Box : mode == "planar" ? Projection::Plane : Projection::Round;
        fledge::projectMesh(full(m.vertices), way, scale);
    } else if (!meshOperation(m, op) && !sculptOperation(m, op))
        throw std::runtime_error("unknown modifier '" + kind + "'");
    budget(m);
    finiteMesh(m);
}
} // namespace nemi::modeling
