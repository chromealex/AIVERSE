// The mixing, the moods and the shapes of speech are engine/fledge/face_mix.fdg.
#include "Face.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
const std::vector<std::string>& names() {
    static const std::vector<std::string> list = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_face_names());
    }();
    return list;
}
constexpr std::size_t index(Channel c) noexcept { return static_cast<std::size_t>(c); }
constexpr std::size_t index(Layer layer) noexcept { return static_cast<std::size_t>(layer); }
float unit(float value) noexcept { return std::clamp(value, 0.0f, 1.0f); }
}

std::string_view channelName(Channel channel) noexcept {
    const std::size_t i = index(channel);
    return i < kChannelCount ? std::string_view(names()[i]) : std::string_view{};
}
bool channelFromName(std::string_view name, Channel& out) noexcept {
    static const auto places = [] {
        std::unordered_map<std::string_view, Channel> map;
        for (std::size_t i = 0; i < kChannelCount; ++i) map.emplace(names()[i], static_cast<Channel>(i));
        return map;
    }();
    const auto found = places.find(name);
    if (found == places.end()) return false;
    out = found->second;
    return true;
}

FaceController::FaceController(float seconds) noexcept { setResponseSeconds(seconds); }
bool FaceController::set(Layer layer, Channel channel, float value) noexcept {
    const auto li = index(layer), ci = index(channel);
    if (li >= kLayerCount || ci >= kChannelCount || !std::isfinite(value)) return false;
    wishes_[li * kChannelCount + ci] = unit(value);
    wished_[li * kChannelCount + ci] = 1;
    return true;
}
bool FaceController::set(Layer layer, std::string_view name, float value) noexcept {
    Channel channel{};
    return channelFromName(name, channel) && set(layer, channel, value);
}
bool FaceController::setLayerWeight(Layer layer, float weight) noexcept {
    const auto li = index(layer);
    if (li >= kLayerCount || !std::isfinite(weight)) return false;
    layerWeights_[li] = unit(weight);
    return true;
}
bool FaceController::setResponseSeconds(float seconds) noexcept {
    if (!std::isfinite(seconds) || seconds < 0.0f) return false;
    responseSeconds_ = seconds;
    return true;
}
void FaceController::clear(Layer layer) noexcept {
    const auto li = index(layer);
    if (li >= kLayerCount) return;
    std::fill_n(wishes_.begin() + std::ptrdiff_t(li * kChannelCount), kChannelCount, 0.0f);
    std::fill_n(wished_.begin() + std::ptrdiff_t(li * kChannelCount), kChannelCount, std::uint8_t(0));
}
void FaceController::reset() noexcept {
    wishes_.fill(0.0f);
    wished_.fill(0);
    layerWeights_.fill(1.0f);
    frame_ = {};
}
bool FaceController::setEmotion(Emotion emotion, float intensity) noexcept {
    if (!std::isfinite(intensity) || emotion > Emotion::Fear) return false;
    const SmallMemory memory;
    nemi_fdg_face_show(items(wishes()), items(wished()), int(Layer::Emotion), int(emotion), intensity);
    return true;
}
bool FaceController::setViseme(Viseme viseme, float intensity) noexcept {
    if (!std::isfinite(intensity) || viseme > Viseme::Mbp) return false;
    const SmallMemory memory;
    nemi_fdg_face_show(items(wishes()), items(wished()), int(Layer::Speech), int(viseme), intensity);
    return true;
}
bool FaceController::setVisemeWeights(const std::array<float, kVisemeCount>& weights, float intensity) noexcept {
    if (!std::isfinite(intensity)) return false;
    for (float x : weights) if (!std::isfinite(x)) return false;
    const SmallMemory memory;
    nemi_fdg_face_speak(items(wishes()), items(wished()), view(weights), intensity);
    return true;
}
bool FaceController::advance(float dt) noexcept {
    if (!std::isfinite(dt) || dt < 0.0f) return false;
    if (dt == 0.0f) return true;
    const SmallMemory memory;
    nemi_fdg_face_mix(items(wishes()), items(wished()), view(layerWeights_), dt, responseSeconds_, view(frame_.values));
    return true;
}
void FaceController::snap() noexcept {
    const SmallMemory memory;
    nemi_fdg_face_mix(items(wishes()), items(wished()), view(layerWeights_), -1.0f, responseSeconds_, view(frame_.values));
}

} // namespace nemi::vivid
