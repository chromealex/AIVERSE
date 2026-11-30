// Binds WalkSwitches (WalkSwitches.h) to the models that hold their glowing nodes and rockers
// (presentation only). A model can join after startup and leave again: content streaming
// (BenchStreaming.h) publishes a hall's model when it comes near and releases it later, and a
// re-published model is a fresh copy. bind() gives the model its per-switch material copies, the
// rocker binding and the switches' current levels; unbind() drops every reference to it.
//
// A reference with a "model" matches a target by id, path or file name; without one it matches
// every model. Missing references are reported once each (stderr, `warnings`):
//   - a reference naming a model: when that model is bound and lacks the node / material;
//   - a reference naming no known model at all: at finish();
//   - a reference without a model, and a rocker named explicitly: once every declared streamed
//     model has been bound at least once (or at finish() without streamed models) and it matched
//     nothing anywhere.
// CPU only: the host uploads (Model::markMaterialChanged) and draws rockers through `world`.
#pragma once
#include "WalkSwitches.h"
#include "engine/render/Model.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>

namespace aiverse::bench {
struct WalkSwitchBindings {
    struct Target { render::Model* model = nullptr; std::vector<render::mat4>* world = nullptr; std::string path, id; };
    struct MaterialRef { render::Model* model; size_t index; float base; size_t owner; };
    struct RockerRef { render::Model* model; std::vector<render::mat4>* world; int node; render::mat4 base; size_t owner; };
    std::vector<MaterialRef> materials;
    std::vector<RockerRef> rockers;
    std::vector<std::string> warnings;
    size_t clones = 0;

    static std::string base(const std::string& p) { const auto k = p.find_last_of("/\\"); return k == std::string::npos ? p : p.substr(k + 1); }
    static bool matches(const std::string& id, const std::string& path, const std::string& ref) {
        return ref.empty() || ref == id || ref == path || (!path.empty() && base(ref) == base(path));
    }

    // Streamed models not resident yet (id, path): references naming them wait for their bind().
    void declareStreamed(std::string id, std::string path) { streamed.push_back({std::move(id), std::move(path)}); }
    void reset(const WalkSwitches& s) {
        materials.clear(); rockers.clear(); warnings.clear(); clones = 0; seenStreamed.clear(); finished = false;
        resolved.assign(s.items.size(), {});
        for(size_t k = 0; k < s.items.size(); ++k) resolved[k].assign(s.items[k].emissive.size(), false);
        rockerResolved.assign(s.items.size(), false);
        reported.clear();
    }

    // Binds every switch reference found in `t`. Returns the number of references bound there.
    size_t bind(const Target& t, const WalkSwitches& s) {
        if(!t.model) return 0;
        if(resolved.size() != s.items.size()) reset(s);
        unbind(t.model);
        auto* m = t.model;
        size_t bound = 0;
        bool changedGeometry = false;
        for(size_t k = 0; k < s.items.size(); ++k) {
            const auto& sw = s.items[k];
            for(size_t e = 0; e < sw.emissive.size(); ++e) {
                const auto& ref = sw.emissive[e];
                if(!matches(t.id, t.path, ref.model)) continue;
                bool found = false;
                if(!ref.node.empty()) {
                    // Per-switch copies of the node's materials, so a material shared with other
                    // rooms keeps glowing there. One copy per (switch, model, material).
                    const int node = m->findNode(ref.node);
                    if(node >= 0 && m->nodes[size_t(node)].mesh >= 0) {
                        for(auto& prim : m->meshes[size_t(m->nodes[size_t(node)].mesh)].primitives) {
                            if(prim.material < 0 || size_t(prim.material) >= m->materials.size()) continue;
                            const std::string copy = m->materials[size_t(prim.material)].name + "#switch:" + sw.id;
                            int index = -1;
                            for(size_t i = 0; i < m->materials.size(); ++i) if(m->materials[i].name == copy) index = int(i);
                            if(index < 0) {
                                render::Material clone = m->materials[size_t(prim.material)]; clone.name = copy;
                                m->materials.push_back(clone); index = int(m->materials.size() - 1); ++clones;
                                materials.push_back({m, size_t(index), clone.emissiveStrength, k});
                            }
                            prim.material = index;
                        }
                        changedGeometry = found = true;
                    }
                } else for(size_t i = 0; i < m->materials.size(); ++i) if(m->materials[i].name == ref.material) {
                    materials.push_back({m, i, m->materials[i].emissiveStrength, k}); found = true;
                }
                if(found) { resolved[k][e] = true; ++bound; }
                else if(!ref.model.empty()) report("switch " + sw.id + ": emissive " + ref.model + " " + (ref.node.empty() ? ref.material : ref.node) + " not found");
            }
            if(!sw.rocker.empty()) {
                const int node = m->findNode(sw.rocker);
                if(node >= 0 && size_t(node) < m->bindWorld.size()) {
                    if(t.world) {
                        if(t.world->size() != m->nodes.size()) *t.world = m->bindWorld;
                        rockers.push_back({m, t.world, node, m->bindWorld[size_t(node)], k});
                    }
                    rockerResolved[k] = true; ++bound;
                }
            }
        }
        if(changedGeometry) { m->markMaterialChanged(); m->markGeometryChanged(); }
        for(const auto& d : streamed) if(matches(d.id, d.path, t.id) || (!t.path.empty() && d.path == t.path)) seenStreamed.insert(d.id);
        apply(s);
        if(!streamed.empty() && seenStreamed.size() >= streamed.size()) finish(s, true);
        return bound;
    }
    // The model is released: forget it (its material copies die with it).
    void unbind(const render::Model* model) {
        materials.erase(std::remove_if(materials.begin(), materials.end(), [&](const MaterialRef& r) { return r.model == model; }), materials.end());
        rockers.erase(std::remove_if(rockers.begin(), rockers.end(), [&](const RockerRef& r) { return r.model == model; }), rockers.end());
    }
    // After the startup binds: report references that can never resolve. `all`: every model has been seen.
    void finish(const WalkSwitches& s, bool all = false) {
        if(finished) return;
        if(resolved.size() != s.items.size()) reset(s);
        const bool everything = all || streamed.empty();
        for(size_t k = 0; k < s.items.size(); ++k) {
            const auto& sw = s.items[k];
            for(size_t e = 0; e < sw.emissive.size(); ++e) {
                if(resolved[k][e]) continue;
                const auto& ref = sw.emissive[e];
                bool known = ref.model.empty() || std::any_of(streamed.begin(), streamed.end(), [&](const Declared& d) { return matches(d.id, d.path, ref.model); });
                for(const auto& t : startupTargets) known = known || matches(t.first, t.second, ref.model);
                if(!known || (everything && ref.model.empty()))
                    report("switch " + sw.id + ": emissive " + ref.model + (ref.model.empty() ? "" : " ") + (ref.node.empty() ? ref.material : ref.node) + " not found");
            }
            if(everything && !rockerResolved[k] && sw.rocker != "SwitchRocker_" + sw.id)
                report("switch " + sw.id + ": rocker node " + sw.rocker + " not found");
        }
        finished = everything;
    }
    // Remember a startup target's names (finish() checks explicit model references against them).
    void noteStartup(const Target& t) { startupTargets.push_back({t.id, t.path}); }

    // Pushes the switch levels to the bound materials and rockers; returns the models to re-upload.
    std::vector<render::Model*> apply(const WalkSwitches& s) {
        std::vector<render::Model*> touched;
        for(const auto& m : materials) {
            if(m.owner >= s.items.size() || m.index >= m.model->materials.size()) continue;
            const auto& sw = s.items[m.owner];
            m.model->materials[m.index].emissiveStrength = m.base * (sw.emissiveOff + (1 - sw.emissiveOff) * WalkSwitches::shaped(sw.level));
            touched.push_back(m.model);
        }
        for(const auto& r : rockers) {
            if(r.owner >= s.items.size() || size_t(r.node) >= r.world->size()) continue;
            const auto& sw = s.items[r.owner];
            (*r.world)[size_t(r.node)] = r.base * render::mat4::rotateX(sw.rockerDegrees * (2 * sw.level - 1) * 3.14159265f / 180.f);
        }
        std::sort(touched.begin(), touched.end()); touched.erase(std::unique(touched.begin(), touched.end()), touched.end());
        for(auto* m : touched) m->markMaterialChanged();
        return touched;
    }
    size_t unresolvedEmissive() const {
        size_t n = 0; for(const auto& r : resolved) n += size_t(std::count(r.begin(), r.end(), false)); return n;
    }

private:
    struct Declared { std::string id, path; };
    std::vector<Declared> streamed;
    std::vector<std::pair<std::string, std::string>> startupTargets;
    std::set<std::string> seenStreamed, reported;
    std::vector<std::vector<bool>> resolved;
    std::vector<bool> rockerResolved;
    bool finished = false;
    void report(const std::string& w) {
        if(!reported.insert(w).second) return;
        warnings.push_back(w);
        std::fprintf(stderr, "walk: %s\n", w.c_str());
    }
};
}
