// Plans, stories and prestige from files: whole examples and examples with one
// thing spoilt, 400 for each of the readers. What was read and what the faults
// say; the digests are those of the C++ before the move.
#include "Spoilt.h"
#include "nemilib/BehaviorData.h"
#include "nemilib/mechanics/NarrativeSceneData.h"
#include "nemilib/mechanics/prestige/PrestigeData.h"
using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
using namespace spoilt;
namespace {
const char kFiles[] =
#include "rule_minds_files.inc"
    ;
#define R(x) [](const Json &j, told::Told &t) { t(x); }
AiFrozenPolicy model() {
  AiFrozenPolicy m;
  for (uint32_t i : {1u, 2u, 5u}) {
    m.actions.push_back({i, {}});
  }
  return m;
}
NarrativeConfig feelings() {
  NarrativeConfig c;
  c.meter = {-50, 70, 5};
  return c;
}
void layers(const Json &j, told::Told &t) {
  std::string e;
  auto g = prestigeFromJson(j, &e);
  if (!g)
    throw JsonError(e);
  for (auto &l : g->layers()) {
    t(l.id);
    t(l.currency);
    t(l.sourceLayer);
    t(l.sourceValue);
    t(l.threshold.text());
    t(l.scale.text());
    t(l.gain);
    t(l.root);
    t(l.resets);
    t(l.keep);
  }
}
} // namespace
int main() {
  auto files = load(kFiles);
  static const AiFrozenPolicy known = model();
  const Kind kinds[] = {{"plans", R(readAiPlanning(j))},
                        {"plan", R(readAiDefinition(j, "edit.value"))},
                        {"profile", R(readAiLivingProfile(j, "p[1]"))},
                        {"weights", R(readAiModel(j))},
                        {"samples", R(readAiDataset(j, known))},
                        {"pace", R(readAiDirectorConfig(j))},
                        {"places", R(readAiQueryConfig(j))},
                        {"tale", R(readNarrativeWorld(j))},
                        {"tale2", R(readNarrativeWorld(j, feelings()))},
                        {"prestige", layers}};
  const uint64_t expected[] = {0x66a880cd722d6258ull, 0x18e7495d565a3761ull,
                               0x2130007fb224d25dull, 0xdee37c3e4c083a04ull,
                               0x9decff11fb6aa181ull, 0xdcf1b80b252772a7ull,
                               0x1de379ada8ab3813ull, 0x0a0aaf0902ce9d4aull,
                               0x6a08134ac336bf34ull, 0xe237ca2a94d4c7e6ull};
  static_assert(std::size(kinds) == std::size(expected));
  return run("rule_minds", files, kinds, expected);
}
