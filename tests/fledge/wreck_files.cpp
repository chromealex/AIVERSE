// Files of things that break in Fledge (engine/fledge/wreck_file.fdg) against what the C++ made of them before: all that was read, and the way back.
#include "Spoilt.h"
#include "engine/destruction/Asset.h"
using namespace nemi;
using namespace nemi::destruction;
using namespace spoilt;

namespace {
#ifdef LAB
constexpr bool kTexts = true;
#else
constexpr bool kTexts = false;
#endif
[[noreturn]] void wrong(const std::string& fault) { throw JsonError(kTexts ? fault : "wrong"); }
void asset(const Json& j, told::Told& t) {
    Asset a;
    std::string fault;
    if (!parseAsset(j, a, &fault)) wrong(fault);
    t(a.id), t(a.model), t(a.interiorMaterial), t(a.material), t(assetKey(a.id));
    for (const auto& c : a.chunks) t(c.id), t(c.node), t(c.parent), t(c.anchored), t(c.health), t(c.armor), t(c.mass), t(c.box.min), t(c.box.max);
    for (const auto& b : a.bonds) t(b.a), t(b.b), t(b.strength);
    t(a.runtime.has_value());
    if (a.runtime) t(a.runtime->pieces), t(a.runtime->grid), t(a.runtime->maxLevel), t(a.runtime->minSize), t(a.runtime->bondPerFace);
    t(assetJson(a).dump(0));
}
void settings(const Json& j, told::Told& t) {
    World w;
    std::string fault;
    if (!applySettingsJson(w, j, &fault)) wrong(fault);
    const auto& read = w;
    const auto r = ensureRoot(w);
    const auto s = *read.tryGetConst<Settings>(r);
    const auto d = *read.tryGetConst<DebrisSettings>(r);
    t(s.loadPaths), t(s.sharedLoad), t(s.bendingLoad), t(s.loadPending), t(d.brittle), t(d.splitOnDetach), t(d.scatter), t(d.splitOnImpact);
    t(d.tumble), t(d.topple), t(d.maxBodies), t(d.lifetime);
}
const char* kFiles =
#include "wreck_files.inc"
    ;
const Kind kinds[] = {{"asset", asset}, {"settings", settings}};
} // namespace

#ifndef LAB
int main() {
    auto files = load(kFiles);
    const bool fixed = std::is_same_v<Real, Fixed>;
    const uint64_t expected[] = {fixed ? 0xc7c22f53634e0a94ull : 0x23537d047cd4d05bull, fixed ? 0x3c52d34574dcc297ull : 0x4b459ca1fd749d38ull};
    return run("wrecks", files, kinds, expected);
}
#endif
