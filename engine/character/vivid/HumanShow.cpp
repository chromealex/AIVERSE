// How a digital person is shown: settings of a preview and of the quality, the way between faces, soft edges of hair cards, memory that waits for
// the GPU. In Fledge: engine/fledge/people_show.fdg.
#include <stdexcept>
#include "HumanHairFringe.h"
#include "HumanPreviewAnimation.h"
#include "HumanResidency.h"
#include "VividPresentationSettings.h"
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
    if (what.starts_with("integer '") || what.starts_with("number '")) RulesDoc::done(failed);
    throw std::invalid_argument(what);
}
std::vector<fl_str> names(const std::vector<render::Material>& materials) {
    std::vector<fl_str> out;
    out.reserve(materials.size());
    for (const auto& m : materials) out.push_back(given(m.name));
    return out;
}
} // namespace

// ---- a preview

int HumanPreviewAnimation::poseIndex() const {
    const SmallMemory memory;
    const int at = nemi_fdg_people_show_pose(given(pose));
    if (at < 0) throw std::invalid_argument("Unknown character pose");
    return at;
}
Json HumanPreviewAnimation::toJson() const {
    const ThreadMemory memory;
    return jsonFrom(nemi_fdg_people_show_write({speed, automaticLod, playing, faceIdle}, given(pose), given(expression), given(clip)));
}
HumanPreviewAnimation HumanPreviewAnimation::fromJson(const Json& j) {
    const RulesDoc doc(j);
    const ThreadMemory memory;
    HumanPreviewAnimation out;
    ShownPerson s{};
    need(nemi_fdg_people_show_read(doc.texts(), doc.spots(), {[](void* user, fl_str pose, fl_str face, fl_str clip) {
        auto& to = *static_cast<HumanPreviewAnimation*>(user);
        to.pose = text(pose), to.expression = text(face), to.clip = text(clip);
    }, &out}, &s));
    out.speed = s.speed, out.automaticLod = s.near_far, out.playing = s.playing, out.faceIdle = s.idle;
    return out;
}

const FaceFrame& HumanExpressionTransition::sample(const HumanPreviewAnimation& settings, float dt) {
    const SmallMemory memory;
    if (nemi_fdg_people_show_turn(given(selected_), given(settings.expression), items(std::span(start_.values)), items(std::span(current_.values)),
                                  items(std::span(times_)), settings.playing, settings.speed, dt) &&
        selected_ != settings.expression)
        selected_ = settings.expression;
    return current_;
}

int applyHumanPreviewExpression(const render::Model& model, render::Pose& pose, const FaceFrame& frame) {
    if (std::none_of(frame.values.begin(), frame.values.end(), [](float x) { return x > 0; })) return 0;
    const ThreadMemory memory;
    int touched = 0;
    std::vector<fl_str> called;
    for (size_t n = 0; n < model.nodes.size() && n < pose.size(); ++n) {
        if (model.nodes[n].mesh < 0) continue;
        const auto& shapes = model.meshes.at(size_t(model.nodes[n].mesh)).morphTargetNames;
        called.clear();
        for (size_t k = 0; k < std::min(shapes.size(), size_t(render::kMaxMorphTargets)); ++k) called.push_back(given(shapes[k]));
        if (!called.empty()) touched += nemi_fdg_people_show_wear(items(std::span(called)), items(std::span(frame.values)), {&pose[n].w[0], int64_t(called.size())});
    }
    return touched;
}

// ---- quality

bool VividPresentationSettings::parseMaterialQuality(const std::string& value, HumanMaterialQuality& output) noexcept {
    const SmallMemory memory;
    const int at = nemi_fdg_people_show_level(given(value));
    if (at >= 0) output = HumanMaterialQuality(at);
    return at >= 0;
}
bool VividPresentationSettings::parseGroomQuality(const std::string& value, GroomQuality& output) noexcept {
    const SmallMemory memory;
    const int at = nemi_fdg_people_show_level(given(value));
    if (at >= 0) output = GroomQuality(at);
    return at >= 0;
}
Json VividPresentationSettings::toJson() const {
    if (!valid()) throw std::invalid_argument("VIVID invalid presentation quality");
    const ThreadMemory memory;
    return jsonFrom(nemi_fdg_people_show_write_quality({int(materialQuality), int(groomQuality)}));
}
VividPresentationSettings VividPresentationSettings::fromJson(const Json& data) {
    const RulesDoc doc(data);
    const ThreadMemory memory;
    ShownQuality q{};
    need(nemi_fdg_people_show_read_quality(doc.texts(), doc.spots(), &q));
    VividPresentationSettings out;
    out.materialQuality = HumanMaterialQuality(q.material), out.groomQuality = GroomQuality(q.hair);
    return out;
}

// ---- hair cards

bool isHumanHairFringe(const render::Material& m) {
    const SmallMemory memory;
    return nemi_fdg_people_show_soft(given(m.name));
}

int addHumanHairFringes(render::Model& m, const std::function<bool(const render::Material&)>& isCard) {
    std::vector<HairPart> parts;
    for (size_t i = 0; i < m.meshes.size(); ++i)
        for (size_t k = 0; k < m.meshes[i].primitives.size(); ++k) {
            const auto& p = m.meshes[i].primitives[k];
            parts.push_back({int(i), int(k), p.material, int(p.indexCount), p.morphAliasMesh});
        }
    const auto called = names(m.materials);
    struct Asked {
        const std::vector<render::Material>& materials;
        const std::function<bool(const render::Material&)>& isCard;
    } asked{m.materials, isCard};
    const ThreadMemory memory;
    const auto made = nemi_fdg_people_show_twins(items(std::span(called)), items(std::span(parts)), {[](void* user, int32_t material) {
        const auto& a = *static_cast<Asked*>(user);
        return a.isCard(a.materials[size_t(material)]);
    }, &asked});
    const int32_t* at = made.ptr;
    for (int n = *at++; n > 0; --n) {
        render::Material f = m.materials[size_t(*at++)];
        f.name += kHumanHairFringeSuffix;
        f.alpha = render::AlphaMode::Blend;
        f.coverageFringe = false;   // armed by syncHumanHairFringes once the look is known
        f.transparent = true;
        f.castShadow = false;
        f.baseColor.w = 0;
        m.materials.push_back(std::move(f));
    }
    int added = 0;
    for (; at != made.ptr + made.len; at += 3, ++added) {
        auto& all = m.meshes[size_t(at[0])].primitives;
        render::Primitive twin = all[size_t(at[1])];
        if (twin.morphTargets > 0) {   // same vertex span: borrow the source's morph texels
            twin.morphDeltas.clear();
            twin.morphAliasMesh = at[0];
            twin.morphAliasPrimitive = at[1];
        }
        twin.material = at[2];
        twin.variantMaterial.clear();
        twin.shadowBatched = false;
        all.push_back(std::move(twin));
    }
    return added;
}

int syncHumanHairFringes(std::vector<render::Material>& materials, HairCardLayout layout) {
    const auto called = names(materials);
    std::vector<HairLook> looks;
    looks.reserve(materials.size());
    for (const auto& m : materials)
        looks.push_back({-2, m.alphaCutoff, m.baseColor.w, m.humanProfile.x, m.alpha == render::AlphaMode::Mask, m.shading == render::ShadingModel::Hair, false});
    const ThreadMemory memory;
    const int armed = nemi_fdg_people_show_follow(items(std::span(called)), items(std::span(looks)), layout == HairCardLayout::FittedQuarterAtlas);
    for (size_t i = 0; i < looks.size(); ++i) {
        const HairLook& l = looks[i];
        if (l.from == -2) {
            materials[i].humanProfile.x = l.profile;
            continue;
        }
        if (l.from >= 0) {
            render::Material next = materials[size_t(l.from)];
            next.name = std::move(materials[i].name);
            next.transparent = true;
            next.castShadow = false;
            next.alpha = render::AlphaMode::Blend;
            next.humanProfile.x = l.profile;
            materials[i] = std::move(next);
        }
        materials[i].coverageFringe = l.soft;
        materials[i].baseColor.w = l.cover;
    }
    return armed;
}

// ---- memory that waits for the GPU

std::uint64_t humanBytes(std::span<const std::uint64_t> pairs) noexcept {
    return nemi_fdg_people_show_bytes(items(pairs));
}
bool humanRoom(std::uint64_t waiting, std::uint64_t most, std::uint64_t held, std::uint64_t next, std::uint64_t limit) noexcept {
    return nemi_fdg_people_show_room(waiting, most, held, next, limit);
}
} // namespace nemi::vivid
