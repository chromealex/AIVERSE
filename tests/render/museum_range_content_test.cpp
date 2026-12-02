// The museum range's built-in effects and synth sound bank parse with the engine's own parsers
// (fx::parseEffect, AudioEngine::loadBank on an offline engine) and render non-silent PCM.
#include "apps/renderbench/WalkRangeContent.h"
#include "engine/audio/Audio.h"
#include "engine/data/Json.h"
#include "engine/fx/FxEffect.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

using namespace aiverse;
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

int main(int argc, char** argv) {
    if (argc < 2) return 1;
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
    const std::filesystem::path root(argv[1]);
    auto read = [&](const std::string& file, std::string& out) {
        std::ifstream input(root / file, std::ios::binary);
        if (!input) return false;
        out.assign(std::istreambuf_iterator<char>(input), {});
        return true;
    };
    std::string actions;
    if (!read("audio/actions.json", actions)) return 1;
    Json bank = Json::object();
    bank.set("sounds", Json::parse(actions));
    CHECK(engine.loadBank(bank, read, &error));
    CHECK(engine.warnings().empty());
    std::ofstream capture;
    if (argc == 3) capture.open(argv[2], std::ios::binary);
    for (const char* name : {"range_pickup", "range_putdown", "switch_on", "switch_off", "range_shot", "range_shot"}) {
        CHECK(engine.find(name) != audio::kNoSound);
        engine.play(name);
        std::vector<float> pcm(2 * cfg.sampleRate);
        engine.render(pcm.data(), cfg.sampleRate);
        float peak = 0;
        for (float sample : pcm) peak = std::max(peak, std::abs(sample));
        CHECK(peak > 0.01f && peak < 0.85f);
        std::printf("%s peak %.3f\n", name, peak);
        if (capture.is_open()) capture.write(reinterpret_cast<const char*>(pcm.data()), pcm.size() * sizeof(float));
    }
    engine.shutdown();
    if (failures) return 1;
    std::printf("museum_range_content_test: all checks passed\n");
    return 0;
}
