// Shared by the tests of model readers: random numbers, bytes of files, and one number for all that a Model holds after loading.
#pragma once
#include "engine/render/Model.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace modeldigest {
using namespace nemi::render;

inline uint64_t state = 1;
inline uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
inline int below(int n) { return int(next() % uint64_t(n)); }
inline float unit() { return float(next() % 2001) / 1000.f - 1.f; }

template <class T> void put(std::string& to, T v) { to.append(reinterpret_cast<const char*>(&v), sizeof v); }
template <class T> void putHighFirst(std::string& to, T v) {
    char bytes[sizeof v];
    std::memcpy(bytes, &v, sizeof v);
    for (size_t i = sizeof v; i-- > 0;) to += bytes[i];
}
// Texts one after another. The parts are made in this order with every compiler, which `+` does not promise.
inline std::string joined(std::initializer_list<std::string> parts) {
    std::string out;
    for (const std::string& part : parts) out += part;
    return out;
}
inline std::string number(float v) {
    char text[32];
    std::snprintf(text, sizeof text, below(4) ? "%.3f" : "%.7g", double(v));
    return text;
}

inline uint32_t hash = 2166136261u;
// What sine, cosine and powers of the C library decide may differ in the last bit from one platform to another: not checked.
inline uint32_t loose = 2166136261u;
inline void add(const void* data, size_t size, uint32_t& to = hash) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) to = (to ^ bytes[i]) * 16777619u;
}
inline void add(int64_t v) { add(&v, sizeof v); }
inline void add(float v, uint32_t& to = hash) {
    if (v == 0 || (&to == &loose && std::fabs(v) < 1e-30f)) v = 0; // no difference between 0 and -0
    uint32_t bits = 0x7fc00000u;
    if (v == v) std::memcpy(&bits, &v, 4);
    add(&bits, 4, to);
}
inline void add(const std::string& s) {
    add(int64_t(s.size()));
    add(s.data(), s.size());
}
inline uint32_t* moving = &hash; // set to &loose where places of nodes and movements come from sines
inline void add(float3 v, uint32_t& to = hash) { add(v.x, to); add(v.y, to); add(v.z, to); }
inline void add(quat q) { add(q.x, loose); add(q.y, loose); add(q.z, loose); add(q.w, loose); }

inline void add(const Model& m) {
    add(int64_t(m.vertices.size()));
    for (const auto& v : m.vertices) {
        add(v.pos);
        add(v.nrm);
        for (const float f : {v.uv.x, v.uv.y, v.tangent.x, v.tangent.y, v.tangent.z, v.tangent.w}) add(f);
        add(&v.color, 12);
    }
    add(int64_t(m.indices.size()));
    add(m.indices.data(), m.indices.size() * 4);
    for (const auto& mesh : m.meshes) {
        add(mesh.name);
        for (const auto& p : mesh.primitives) {
            for (const uint32_t v : {p.firstIndex, p.indexCount, p.firstVertex, p.vertexCount, uint32_t(p.material)}) add(int64_t(v));
            add(p.jointPalette.data(), p.jointPalette.size() * 2);
            if (p.lightmapUv) add(int64_t(1));
            for (const int v : p.variantMaterial) add(int64_t(v));
            if (p.morphTargets) add(int64_t(p.morphTargets));
            for (const float v : p.morphDeltas) add(v);
        }
        for (const float v : mesh.weights) add(v);
        for (const auto& name : mesh.morphTargetNames) add(name);
        for (const auto& l : mesh.lods) {
            add(int64_t(l.mesh));
            add(l.maxPixels);
            for (const int v : l.morphSourceForTarget) add(int64_t(v));
        }
    }
    for (const auto& n : m.nodes) {
        add(n.name);
        add(int64_t(n.parent));
        add(int64_t(n.mesh));
        add(int64_t(n.skin));
        add(n.t, *moving);
        add(n.r);
        add(n.s, *moving);
        if (n.light >= 0) add(int64_t(n.light));
        for (const float v : n.weights) if (v != 0) add(v);
    }
    for (const auto& t : m.materials) {
        add(t.name);
        for (const float f : {t.baseColor.x, t.baseColor.y, t.baseColor.z, t.emissive.x, t.emissive.y, t.emissive.z}) add(f, loose);
        for (const float f : {t.baseColor.w, t.metallic, t.roughness, t.emissiveStrength, t.alphaCutoff, t.normalScale, t.occlusionStrength,
                              t.uvOffset.x, t.uvOffset.y, t.uvScale.x, t.uvScale.y, t.uvRotation, t.teamStrength})
            add(f);
        for (const int v : {int(t.alpha), int(t.doubleSided), int(t.shading), int(t.team), int(t.vertexColors), int(t.transparent), t.baseTex,
                            t.mrTex, t.normalTex, t.occlusionTex, t.emissiveTex, t.teamTex})
            add(int64_t(v));
        if (!t.castShadow) add(int64_t(1));
        if (t.shadowDiffusion != 0) add(t.shadowDiffusion);
        if (t.thinTransmission != 0) add(t.thinTransmission);
        if (t.shading == ShadingModel::Eye) for (const float v : {t.eyeOptics.x, t.eyeOptics.y, t.eyeOptics.z, t.eyeOptics.w, t.humanProfile.x, t.humanProfile.y}) add(v);
        if (const auto& x = t.macroParticleMix; x.material >= 0) {
            for (const int64_t v : {int64_t(x.material), int64_t(x.seed), int64_t(x.vertexAlpha)}) add(v);
            add(x.fraction);
            add(x.cellMetres);
        }
        if (const auto& s = t.subsurface; s.mode != SubsurfaceMode::None) {
            for (const float v : {s.color.x, s.color.y, s.color.z, s.mfp.x, s.mfp.y, s.mfp.z}) add(v, loose);
            for (const float v : {float(s.mode), s.strength, s.wrap, s.backlight, s.thinTransmission, s.thickness, float(s.thicknessTex), float(s.thicknessChannel)}) add(v);
            add(s.transmissionTint);
        }
        if (t.macro.mode != macro::MaterialMode::Off) for (const float v : {float(t.macro.mode), t.macro.tileMetresU, float(t.macro.heightTex), float(t.macroDerivedHeightTex)}) add(v);
    }
    for (const auto& i : m.images) {
        add(i.name);
        add(int64_t(i.width));
        add(int64_t(i.height));
        add(i.rgba.data(), i.rgba.size());
        if (!i.repeat) add(int64_t(1));
        if (i.nearest) add(int64_t(2));
    }
    for (const auto& s : m.skins) {
        add(s.name);
        add(s.joints.data(), s.joints.size() * 4);
        for (const auto& b : s.inverseBind)
            for (const float f : b.m) add(f, loose);
    }
    for (const auto& [name, image] : m.imageAliases) {
        add(name);
        add(int64_t(image));
    }
    for (const auto& name : m.variants) add(name);
    for (const auto& l : m.lights) {
        add(l.name);
        for (const float v : {float(l.type), l.color.x, l.color.y, l.color.z, l.intensity, l.range, l.innerCone, l.outerCone}) add(v);
    }
    for (const auto& c : m.clips) {
        add(c.name);
        add(c.duration);
        for (const auto& h : c.channels) {
            for (const int v : {h.node, int(h.path), int(h.interp), int(h.comps)}) add(int64_t(v));
            for (const float f : h.times) add(f);
            for (const float f : h.values) add(f, h.path == AnimChannel::Rotation ? loose : *moving);
        }
    }
}

using Loader = std::unique_ptr<Model> (*)(const std::string&, const std::string&, const FileReader&, std::vector<std::string>*);
struct Counts { int read = 0, refused = 0; };

// Loads a file and adds the model, or the message, and the warnings.
inline void load(Loader loader, const std::string& path, const std::string& bytes, const FileReader& read, Counts& counts) {
    std::vector<std::string> warnings;
    try {
        add(*loader(path, bytes, read, &warnings));
        ++counts.read;
    } catch (const std::runtime_error& e) {
        add(std::string(e.what()));
        ++counts.refused;
    }
    for (const auto& w : warnings) add(w);
}

inline std::string picture(char last = '\x80') { // TGA, 2 x 1; last: alpha of the second
    std::string t(18, '\0');
    t[2] = 2;
    t[12] = 2;
    t[14] = 1;
    t[16] = 32;
    t[17] = 0x28;
    return t + std::string("\x10\x20\x30\xff\x40\x50\x60", 7) + last;
}

inline void spoil(std::string& file) {
    if (below(3) == 0) file.resize(next() % (file.size() + 1));
    for (int i = below(4); i > 0 && !file.empty(); --i) {
        const char c = char(next() >> 11u);
        file[next() % file.size()] = c == 'x' || c == 'X' ? 'y' : c; // the C library knows 0x10 in text, the readers do not
    }
}
} // namespace modeldigest
