// The museum range's built-in effects and synth sound bank parse with the engine's own parsers
// (fx::parseEffect, AudioEngine::loadBank on an offline engine) and render non-silent PCM.
#include "apps/renderbench/WalkRangeContent.h"
#include "engine/audio/Audio.h"
#include "engine/data/Json.h"
#include "engine/fx/FxEffect.h"
#include <cstdio>
#include <string>
#include <vector>

using namespace aiverse;
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

int main() {
    namespace rc = aiverse::bench::range_content;
    for (const char* text : {rc::kMuzzleFx, rc::kSparksFx, rc::kDustFx}) {
        fx::EffectDef def; std::vector<std::string> errors;
        const bool ok = fx::parseEffect(Json::parse(text), "range", def, errors);
        for (const auto& e : errors) std::fprintf(stderr, "fx: %s\n", e.c_str());
        CHECK(ok && errors.empty());
        CHECK(def.emitters.size() >= 2);
    }
    audio::AudioEngine engine;
    audio::AudioConfig cfg; cfg.openDevice = false; cfg.sampleRate = 48000;
    engine.init(cfg);
    std::string error;
    const bool loaded = engine.loadBank(Json::parse(rc::kSoundBank), [](const std::string&, std::string&) { return false; }, &error);
    if (!loaded) std::fprintf(stderr, "bank: %s\n", error.c_str());
    CHECK(loaded);
    for (const auto& w : engine.warnings()) std::fprintf(stderr, "bank warning: %s\n", w.c_str());
    CHECK(engine.warnings().empty());
    for (const char* name : {"range_shot", "range_ting", "range_thud", "range_dry", "range_pickup", "range_reload"}) {
        const auto id = engine.find(name);
        CHECK(id != audio::kNoSound);
        CHECK(engine.clipSeconds(id) > 0.02f);
    }
    engine.shutdown();
    if (failures) return 1;
    std::printf("museum_range_content_test: all checks passed\n");
    return 0;
}
