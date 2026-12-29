// Files and lists of what somebody changed on a digital person by hand. In Fledge: engine/fledge/people_edits.fdg.
#include <stdexcept>
#include "HumanCreatorWorkbench.h"
#include "MorphAuthoring.h"
#include "engine/fledge/JsonOut.h"
#include "engine/fledge/RulesDoc.h"

namespace nemi::vivid {
using namespace fledge::detail;
using fledge::RulesDoc;
using fledge::jsonFrom;
namespace {
void need(int32_t failed) {
    if (!failed) return;
    const std::string what = nemi_fdg_error();
    if (what.starts_with("VIVID") || what.starts_with("Invalid")) throw std::invalid_argument(what);
    RulesDoc::done(failed);
}
} // namespace

// ---- skin

bool SkinWeightAuthoring::valid(const std::string& joint, float weight) {
    const SmallMemory memory;
    return nemi_fdg_people_edits_weight(given(joint), weight);
}
Json SkinWeightAuthoring::toJson() const {
    std::vector<int64_t> vertices;
    std::vector<fl_str> joints;
    std::vector<float> shares;
    for (const auto& [id, edit] : edits_) {
        vertices.push_back(id);
        joints.push_back(given(edit.joint));
        shares.push_back(edit.weight);
    }
    const ThreadMemory memory;
    return jsonFrom(nemi_fdg_people_edits_write_weights(items(std::span(vertices)), items(std::span(joints)), items(std::span(shares))));
}
SkinWeightAuthoring SkinWeightAuthoring::fromJson(const Json& root) {
    const RulesDoc doc(root);
    const ThreadMemory memory;
    SkinWeightAuthoring out;
    need(nemi_fdg_people_edits_read_weights(doc.texts(), doc.spots(), {[](void* user, int64_t vertex, fl_str joint, float weight) {
        const auto id = std::uint32_t(vertex);
        static_cast<SkinWeightAuthoring*>(user)->edits_.emplace(id, Edit{id, text(joint), weight});
    }, &out}));
    return out;
}

// ---- joints

bool RigAuthoring::valid(const std::string& name, render::float3 by) {
    const SmallMemory memory;
    return nemi_fdg_people_edits_move(given(name), by.x, by.y, by.z);
}
Json RigAuthoring::toJson() const {
    std::vector<fl_str> names;
    std::vector<float> by;
    for (const auto& [name, d] : edits_) {
        names.push_back(given(name));
        by.insert(by.end(), {d.x, d.y, d.z});
    }
    const ThreadMemory memory;
    return jsonFrom(nemi_fdg_people_edits_write_joints(items(std::span(names)), items(std::span(by))));
}
RigAuthoring RigAuthoring::fromJson(const Json& data) {
    const RulesDoc doc(data);
    const ThreadMemory memory;
    RigAuthoring out;
    need(nemi_fdg_people_edits_read_joints(doc.texts(), doc.spots(), {[](void* user, fl_str name, float x, float y, float z) {
        static_cast<RigAuthoring*>(user)->edits_[text(name)] = {x, y, z};
    }, &out}));
    return out;
}

// ---- shapes

Json MorphAuthoring::toJson(std::size_t originalVertexCount) const {
    (void)compile();
    if (originalVertexCount == 0 || originalVertexCount > vertices_) throw std::invalid_argument("VIVID morph export: invalid source vertex count");
    std::vector<fl_str> names;
    std::vector<int32_t> counts;
    std::vector<MorphDelta> rows;
    for (const auto& t : targets_) {
        names.push_back(given(t.name));
        counts.push_back(int32_t(t.deltas.size()));
        rows.insert(rows.end(), t.deltas.begin(), t.deltas.end());
    }
    const ThreadMemory memory;
    fl_arr_int out{};
    need(nemi_fdg_people_edits_write_shapes(int64_t(originalVertexCount), items(std::span(names)), items(std::span(counts)), items(std::span(rows)), &out));
    return jsonFrom(out);
}

// ---- the workshop

Json HumanCreatorWorkbench::schema() {
    const ThreadMemory memory;
    return jsonFrom(nemi_fdg_people_edits_schema());
}
bool HumanCreatorWorkbench::knownKey(const std::string& key) {
    const SmallMemory memory;
    return nemi_fdg_people_edits_field(given(key));
}
int HumanCreatorWorkbench::routeFault(const std::string& target, double gain) {
    const SmallMemory memory;
    return nemi_fdg_people_edits_way(given(target), gain);
}
Json HumanCreatorWorkbench::routesJson() const {
    std::vector<fl_str> channels, shapes;
    std::vector<float> gains;
    for (const auto& r : routes_) {
        channels.push_back(given(channelName(r.channel)));
        shapes.push_back(given(r.targetName));
        gains.push_back(r.gain);
    }
    const ThreadMemory memory;
    return jsonFrom(nemi_fdg_people_edits_write_ways(items(std::span(channels)), items(std::span(shapes)), items(std::span(gains))));
}
std::vector<ShapeRoute> HumanCreatorWorkbench::routesFrom(const Json& list) {
    const RulesDoc doc(list);
    const ThreadMemory memory;
    std::vector<ShapeRoute> out;
    need(nemi_fdg_people_edits_read_ways(doc.texts(), doc.spots(), {[](void* user, fl_str channel, fl_str shape, float gain) {
        Channel c{};
        if (!channelFromName({channel.ptr, size_t(channel.len)}, c)) return false;
        static_cast<std::vector<ShapeRoute>*>(user)->push_back({c, text(shape), gain});
        return true;
    }, &out}));
    return out;
}

int applyHumanCreatorEdit(HumanCreatorWorkbench& human, const Json& p) {
    enum { Preset, Set, NoRoutes, Route, Joint, Weight, NoWeight }; // as in people_edits.fdg
    struct Work {
        HumanCreatorWorkbench& human;
        const RulesDoc doc;
        std::string error;
        bool change(int what, const std::string& a, const std::string& b, double x, double y, double z) {
            switch (what) {
            case Preset: return human.preset(a, &error);
            case Set: return human.set(a, doc.at(int64_t(x)), &error);
            case NoRoutes:
                while (!human.routes().empty()) human.removeRoute(human.routes().size() - 1);
                return true;
            case Route: return human.setRoute(std::size_t(x), a, b, y, &error);
            case Joint: return human.setRig(a, {float(x), float(y), float(z)}, &error);
            case Weight: return human.setSkin(std::uint32_t(x), a, y, &error);
            default: return human.eraseSkin(std::uint32_t(x));
            }
        }
    } work{human, RulesDoc(p), {}};
    const ThreadMemory memory;
    int32_t done = 0;
    if (nemi_fdg_people_edits_apply(work.doc.texts(), work.doc.spots(), {[](void* user, int32_t what, fl_str a, fl_str b, double x, double y, double z) {
            return static_cast<Work*>(user)->change(what, text(a), text(b), x, y, z);
        }, &work}, &done)) {
        std::string what = nemi_fdg_error();
        if (what.starts_with("number '") || what.starts_with("integer '")) throw JsonError(what);
        throw std::invalid_argument(what + (work.error.empty() ? "" : ": " + work.error));
    }
    return done;
}

bool validHumanCreatorName(const std::string& name) {
    const SmallMemory memory;
    return nemi_fdg_people_edits_file(given(name));
}
} // namespace nemi::vivid
