// Save records for the prestige-layers package (NativeState bytes). BigFloat values are stored
// as their canonical text and must parse back to the same text; anything else fails the load.
#pragma once
#include "PrestigeLayers.h"
#include "engine/core/Archive.h"
#include "engine/core/NativeBytes.h"

namespace aiverse::lib::mechanics {
namespace prestige_detail {
inline void io(Archive& a, BigFloat& n) {
    auto text = n.text(); a(text);
    if(!a.writing()) { auto v = BigFloat::parse(text); if(!v || v->text() != text) { a.fail(); return; } n = *v; }
}
inline void io(Archive& a, PrestigeLayerState& s) {
    a(s.resets);
    uint32_t n = a.count(s.values.size());
    if(a.writing()) { for(auto& [k, v] : s.values) { auto key = k; auto value = v; a(key); io(a, value); } return; }
    s.values.clear();
    for(uint32_t i = 0; i < n && a.ok(); ++i) {
        std::string key; BigFloat value; a(key); io(a, value);
        if(!s.values.emplace(std::move(key), value).second) a.fail();
    }
}
constexpr uint32_t magic = 0x50525354; // "PRST"
constexpr uint16_t version = 1;
} // namespace prestige_detail

// The revision must change whenever the layer definitions change.
inline std::string savePrestige(const PrestigeGraph& g, PrestigeState state, uint64_t revision = 1) {
    if(!revision || !g.valid(state)) return {};
    std::string bytes; Archive a(&bytes);
    uint32_t magic = prestige_detail::magic; uint16_t version = prestige_detail::version;
    uint32_t layers = uint32_t(state.layers.size());
    a(magic, version, revision, layers);
    for(auto& l : state.layers) prestige_detail::io(a, l);
    return bytes.size() > 2 * 1024 * 1024 ? std::string{} : bytes;
}
inline bool loadPrestige(const PrestigeGraph& g, const std::string& bytes, PrestigeState& state, uint64_t expectedRevision = 1) {
    if(!expectedRevision || bytes.size() > 2 * 1024 * 1024) return false;
    Archive a(bytes); uint32_t magic = 0, layers = 0; uint16_t version = 0; uint64_t revision = 0;
    a(magic, version, revision, layers);
    if(!a.ok() || magic != prestige_detail::magic || version != prestige_detail::version || revision != expectedRevision || layers != g.layers().size()) return false;
    PrestigeState copy; copy.layers.resize(layers);
    for(auto& l : copy.layers) prestige_detail::io(a, l);
    if(!a.ok() || a.remaining() || !g.valid(copy) || savePrestige(g, copy, revision) != bytes) return false;
    state = std::move(copy); return true;
}
template<class NativeState> bool storePrestige(NativeState& s, const std::string& key, const PrestigeGraph& g, const PrestigeState& v, uint64_t revision = 1) {
    auto bytes = savePrestige(g, v, revision);
    return !key.empty() && !bytes.empty() && runtime::storeBytes(s, key, bytes);
}
template<class NativeState> bool restorePrestige(const NativeState& s, const std::string& key, const PrestigeGraph& g, PrestigeState& v, uint64_t revision = 1) {
    auto bytes = runtime::loadBytes(s, key); return bytes && loadPrestige(g, *bytes, v, revision);
}
} // namespace aiverse::lib::mechanics
