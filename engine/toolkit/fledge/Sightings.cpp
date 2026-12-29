#include "engine/toolkit/fledge/Sightings.h"
#include "engine/fledge/Call.h"
#include <memory>

namespace nemi::fledge {

using namespace detail;

namespace {

std::vector<SeenThing> row(const SeenThings& known) {
    static_assert(sizeof(SeenThing) == sizeof(::Sighting));
    std::vector<SeenThing> out;
    out.reserve(known.size());
    for (const auto& [who, thing] : known) out.push_back(thing);
    return out;
}

} // namespace

bool noteSighting(SeenThings& known, uint64_t most, const SeenThing& one) {
    const SmallMemory memory;
    const auto list = row(known);
    const int64_t place = nemi_fdg_sighting_noted(items(std::span(list)), most, value(one));
    if (place < -1) return false;
    if (place >= 0) known.erase(std::next(known.begin(), place));
    known[one.entity] = one;
    return true;
}

bool forgetSightings(SeenThings& known, uint64_t now, uint64_t life) {
    const SmallMemory memory;
    const auto list = row(known);
    const auto gone = std::make_unique<bool[]>(list.size());
    if (!nemi_fdg_sighting_faded(items(std::span(list)), now, life, items(std::span(gone.get(), list.size())))) return false;
    size_t i = 0;
    std::erase_if(known, [&](const auto&) { return gone[i++]; });
    return true;
}

std::optional<SeenThing> worstSighting(const SeenThings& known, uint64_t now, uint64_t life) {
    const SmallMemory memory;
    const auto list = row(known);
    const int32_t place = nemi_fdg_sighting_worst(items(std::span(list)), now, life);
    if (place < 0) return {};
    return list[size_t(place)];
}

std::vector<int32_t> tellBot(std::span<const AwareOf> list, int64_t watcher, int32_t remember, int32_t engage, bool (*told)(void*, int32_t), void* owner) {
    static_assert(sizeof(AwareOf) == sizeof(::Aware));
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_sighting_for_bot(items(list), watcher, remember, engage, {told, owner}));
}

} // namespace nemi::fledge
