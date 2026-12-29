#include "Growth.h"
#include "BigAccess.h"
#include <algorithm>
#include <iterator>
#include <span>

namespace nemi::fledge {
using namespace detail;

namespace {

constexpr size_t kMostKinds = 16;

// Many numbers after one another, and where each one ends.
struct Numbers {
    std::vector<uint32_t> limbs;
    std::vector<int32_t> ends;
    void add(const BigNumber& x) {
        const auto& from = BigNumberAccess::limbs(x);
        limbs.insert(limbs.end(), from.begin(), from.end());
        ends.push_back(int32_t(limbs.size()));
    }
};

bool named(const std::string& s) { return nemi_fdg_prestige_name(given(s)); }

} // namespace

bool valid(const ProductionLaw& law) {
    const size_t n = law.constant.size();
    return n >= 1 && n <= kMostKinds && law.matrix.size() == n &&
           std::ranges::all_of(law.matrix, [&](const auto& row) { return row.size() == n; });
}

bool valid(const OfflineState& s) { return !s.amounts.empty() && s.amounts.size() <= kMostKinds; }

bool advanceOffline(const ProductionLaw& law, OfflineState& state, uint64_t now, uint64_t maxTicks) {
    if (!valid(law) || !valid(state) || state.amounts.size() != law.constant.size() || now < state.tick || now - state.tick > maxTicks) return false;
    if (now == state.tick) return true;
    const size_t n = state.amounts.size();
    Numbers all;
    all.ends.reserve(n * (n + 2));
    for (const auto& row : law.matrix) for (const auto& x : row) all.add(x);
    for (const auto& x : law.constant) all.add(x);
    for (const auto& x : state.amounts) all.add(x);
    const ThreadMemory memory;
    const auto out = nemi_fdg_growth_after(view(all.limbs), items(std::span(all.ends)), int32_t(n), now - state.tick);
    if (out.len < int64_t(n) || out.ptr[0] < 0) return false;
    size_t from = n;
    for (size_t i = 0; i < n; ++i) {
        const size_t end = size_t(out.ptr[i]);
        BigNumberAccess::limbs(state.amounts[i]).assign(out.ptr + from, out.ptr + end);
        from = end;
    }
    state.tick = now;
    return true;
}

std::optional<PrestigeGraph> PrestigeGraph::make(std::vector<PrestigeLayerDef> layers, std::string* error) {
    GivenTexts names, resets, keeps;
    std::vector<int32_t> counts;
    std::vector<Huge> numbers;
    for (const auto& d : layers) {
        for (const std::string* s : {&d.id, &d.currency, &d.sourceLayer, &d.sourceValue}) names.list.push_back(given(*s));
        for (const auto& r : d.resets) resets.list.push_back(given(r));
        for (const auto& k : d.keep) for (const std::string* s : {&k.layer, &k.value}) keeps.list.push_back(given(*s));
        const int32_t root = d.root > 64 ? 65 : int32_t(d.root);
        counts.insert(counts.end(), {int32_t(d.gain), root, int32_t(d.resets.size()), int32_t(d.keep.size())});
        for (const BigFloat* x : {&d.threshold, &d.scale}) numbers.push_back(BigFloatAccess::given(*x));
    }
    const ThreadMemory memory;
    const std::string wrong = text(nemi_fdg_prestige_fault(names, items(std::span(counts)), items(std::span(numbers)), resets, keeps));
    if (!wrong.empty()) {
        if (error) *error = wrong;
        return {};
    }
    PrestigeGraph out;
    out.layers_ = std::move(layers);
    for (size_t i = 0; i < out.layers_.size(); ++i) out.index_[out.layers_[i].id] = i;
    return out;
}

std::optional<size_t> PrestigeGraph::find(const std::string& id) const {
    const auto it = index_.find(id);
    if (it == index_.end()) return {};
    return it->second;
}

PrestigeState PrestigeGraph::initial() const {
    PrestigeState s;
    s.layers.resize(layers_.size());
    return s;
}

bool PrestigeGraph::valid(const PrestigeState& s) const {
    if (s.layers.size() != layers_.size()) return false;
    size_t many = 0;
    for (const auto& layer : s.layers) many += layer.values.size();
    std::string all;
    std::vector<int32_t> ends;
    all.reserve(many * 16);
    ends.reserve(many);
    for (const auto& layer : s.layers) {
        if (layer.values.size() > maxValues) return false;
        for (const auto& [key, unused] : layer.values) {
            if (key.size() > maxName) return false;
            all += key;
            ends.push_back(int32_t(all.size()));
        }
    }
    return nemi_fdg_prestige_names(given(all), items(std::span(ends)));
}

BigFloat PrestigeGraph::value(const PrestigeState& s, const std::string& layer, const std::string& key) const {
    const auto i = find(layer);
    if (!i || *i >= s.layers.size()) return {};
    const auto it = s.layers[*i].values.find(key);
    return it == s.layers[*i].values.end() ? BigFloat{} : it->second;
}

bool PrestigeGraph::add(PrestigeState& s, const std::string& layer, const std::string& key, const BigFloat& amount) const {
    const auto next = value(s, layer, key).plus(amount);
    return next && set(s, layer, key, *next);
}

bool PrestigeGraph::set(PrestigeState& s, const std::string& layer, const std::string& key, const BigFloat& v) const {
    const auto i = find(layer);
    if (!i || !valid(s) || !named(key) || v.negative()) return false;
    auto& values = s.layers[*i].values;
    const auto it = values.find(key);
    if (it != values.end()) it->second = v;
    else if (values.size() < maxValues) values.emplace(key, v);
    else return false;
    return true;
}

std::optional<BigFloat> PrestigeGraph::gain(const PrestigeState& s, size_t layer) const {
    const auto& d = layers_[layer];
    const ThreadMemory memory;
    return BigFloatAccess::result(nemi_fdg_prestige_gain(BigFloatAccess::given(value(s, d.sourceLayer, d.sourceValue)),
        BigFloatAccess::given(d.threshold), BigFloatAccess::given(d.scale), d.gain == PrestigeGain::Root ? int32_t(d.root) : 0));
}

std::optional<BigFloat> PrestigeGraph::pending(const PrestigeState& s, const std::string& layer) const {
    const auto i = find(layer);
    if (!i || !*i || !valid(s)) return {};
    return gain(s, *i);
}

PrestigeResult PrestigeGraph::prestige(PrestigeState& s, const std::string& layer) const {
    PrestigeResult r;
    const auto failed = [&](const char* why) {
        r.error = why;
        return r;
    };
    const auto i = find(layer);
    if (!i) return failed("unknown layer");
    if (!*i) return failed("layer 0 cannot prestige");
    if (!valid(s)) return failed("state does not match the graph");
    const auto more = gain(s, *i);
    if (!more) return failed("below threshold");
    if (more->zero()) return failed("no gain");
    const auto& d = layers_[*i];
    auto& own = s.layers[*i];
    const auto held = own.values.find(d.currency);
    const auto total = held == own.values.end() ? BigFloat{}.plus(*more) : held->second.plus(*more);
    if (!total) return failed("currency overflow");
    if (held == own.values.end() && own.values.size() >= maxValues) return failed("too many values");

    GivenTexts keeps;
    std::vector<uint64_t> from;
    for (const auto& k : d.keep) {
        keeps.list.push_back(given(k.layer));
        keeps.list.push_back(given(k.value));
        from.push_back(k.after);
    }
    for (const auto& target : d.resets) {
        auto& lower = s.layers[index_.at(target)];
        GivenTexts names;
        for (const auto& [key, unused] : lower.values) names.list.push_back(given(key));
        std::vector<int32_t> stays(lower.values.size());
        const ThreadMemory memory;
        const int kept = nemi_fdg_prestige_kept(given(target), names, keeps, items(std::span(from)), own.resets + 1, items(std::span(stays)));
        if (kept & 1) continue;
        size_t v = 0;
        for (auto it = lower.values.begin(); it != lower.values.end(); ++v) it = stays[v] ? std::next(it) : lower.values.erase(it);
        if (!(kept & 2)) lower.resets = 0;
        r.dropped.push_back(target);
    }
    own.values[d.currency] = *total;
    ++own.resets;
    r.ok = true;
    r.gained = *more;
    return r;
}

} // namespace nemi::fledge
