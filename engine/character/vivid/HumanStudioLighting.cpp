#include "HumanStudioRig.h"

#include "HumanHairFringe.h"
#include <vector>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
using render::float3;
using studio::Rig;

[[noreturn]] void unknown() { throw std::invalid_argument("Unknown studio light preset"); }
} // namespace

const std::array<HumanStudioPreset, 8>& humanStudioPresets() {
    static const std::array<HumanStudioPreset, 8> presets = [] {
        static std::vector<std::string> ids, labels;
        const ThreadMemory memory;
        ids = texts(nemi_fdg_people_studio_ids()), labels = texts(nemi_fdg_people_studio_labels());
        std::array<HumanStudioPreset, 8> out{};
        for (std::size_t i = 0; i < out.size(); ++i) {
            Rig r;
            nemi_fdg_people_studio_rig(given(ids.at(i)), r.list());
            out[i] = {ids[i].c_str(), labels.at(i).c_str(), r.three(0), r.three(3), r.n[6], r.three(7), r.three(10), {r.lamp(0), r.lamp(1), r.lamp(2)}};
        }
        return out;
    }();
    return presets;
}

std::array<HumanStudioPointLight, 4> humanStudioPointLights(const HumanStudioLighting& settings, float3 foot, float height, float yawRadians,
                                                            float keyDistance) {
    std::array<HallLamp, 4> lamps{};
    if (!nemi_fdg_people_studio_in_hall(given(settings.preset), settings.rotation, settings.gain, render::given(foot), height, yawRadians, keyDistance,
                                        items(std::span(lamps)))) unknown();
    std::array<HumanStudioPointLight, 4> out;
    for (std::size_t i = 0; i < 4; ++i) {
        const HallLamp& l = lamps[i];
        out[i] = {{l.place.x, l.place.y, l.place.z}, {l.colour.x, l.colour.y, l.colour.z}, l.power, l.reach, l.size};
    }
    return out;
}

render::MeshBuilder humanStudioCyclorama(float3 foot, float height) {
    std::array<float, 67 * 2 * 6> numbers;
    std::array<int, 66 * 6> corners;
    nemi_fdg_people_studio_wall(render::given(foot), height, items(std::span(numbers)), items(std::span(corners)));
    render::MeshBuilder b;
    for (std::size_t i = 0; i < numbers.size(); i += 6) {
        b.addVertex({numbers[i], numbers[i + 1], numbers[i + 2]}, {numbers[i + 3], numbers[i + 4], numbers[i + 5]}, 0xffffffffu);
    }
    for (std::size_t i = 0; i < corners.size(); i += 3) {
        b.addTriangle(std::uint32_t(corners[i]), std::uint32_t(corners[i + 1]), std::uint32_t(corners[i + 2]));
    }
    return b;
}

HumanCardTexture inspectHumanCardTexture(const render::Model& m, const render::Material& mat) {
    HumanCardTexture r;
    if (mat.baseTex < 0 || std::size_t(mat.baseTex) >= m.images.size()) return r;
    const auto& im = m.images[std::size_t(mat.baseTex)];
    const std::vector<std::uint8_t>* px = !im.rgba.empty() ? &im.rgba : im.sharedRgba.get();
    if (!px || px->size() < 4) return r;
    const int kind = nemi_fdg_people_card_picture(items(std::span(*px)));
    r.known = true, r.opaque = kind == 1, r.attributeAtlas = kind == 2;
    return r;
}
} // namespace nemi::vivid
