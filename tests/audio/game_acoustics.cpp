// The buildings of a match are walls for the sound: heard around, through, and freely again once the wall is gone.
#include "engine/audio/GameAudio.h"
#include "engine/game/GameCore.h"
#include "engine/view/game/GameAcoustics.h"
#include "tests/AlwaysCheck.h"
#include <iostream>

using namespace aiverse;
int main() {
    audio::AudioEngine audio;
    audio::AudioConfig config;
    config.openDevice = false;
    audio.init(config);
    audio.setListener(audio::ListenerPose{{4, 1, 10}, {0, 0, 1}, {0, 1, 0}, 1});
    std::string rows, walls;
    for (int y = 0; y < 20; ++y) rows += std::string(y ? "," : "") + "\"" + std::string(24, '.') + "\"";
    for (int y = 4; y < 16; y += 2) walls += std::string(walls.empty() ? "" : ",") + "{\"type\":\"wall\",\"owner\":1,\"pos\":[11," + std::to_string(y) + "]}";
    const Json map = Json::parse(R"({"size":[24,20],"players":[{"name":"A","team":1}],"terrain":{"rows":[)" + rows + R"(]},"entities":[)" + walls + "]}");
    const Json rules = Json::parse(R"({"victory":{"mode":"score","seconds":1000000,"keyLoses":false},"types":{"wall":{"health":{"max":50},"structure":{"footprint":[2,2]}},"unit":{}}})");
    const auto start = [&] {
        auto sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
        sim->setup(rules, map);
        return sim;
    };
    auto sim = start(), silent = start();
    const auto& loaded = sim->module().getIf<game::GameCore>()->rules();
    const Json bank = Json::parse(R"({"sounds":{},"propagation":{"cell":0.5,"height":4,"structures":"stone","types":{"wall":{"height":3}},
        "maps":{"yard":{"boxes":[{"at":[4,1.5,2],"size":[8,3,0.5],"surface":"wood"}]}}}})");
    std::string error;
    AIVERSE_TEST_CHECK(audio.loadBank(bank, {}, &error) && audio.warnings().empty());
    game::GameAudio sound;
    AIVERSE_TEST_CHECK(sound.init(audio, loaded, bank, &error));
    AIVERSE_TEST_CHECK(sound.acoustics() && !audio.soundField());
    sound.attach(*sim, 0, "maps/yard.json");
    const auto field = [&] { auto f = audio.soundField(); AIVERSE_TEST_CHECK(f != nullptr); return f; };
    const auto behind = field()->path({18, 1, 10});
    AIVERSE_TEST_CHECK(behind.hidden > .3f && behind.gain < .5f && behind.distance > 14.5f);
    AIVERSE_TEST_CHECK(field()->path({4, 1, 16}).hidden == 0);          // same side
    AIVERSE_TEST_CHECK(field()->path({4, 1, 1}).gain < .9f);            // behind the box of the map

    // the wall falls: heard freely again, and the simulation never noticed
    for (Simulation* s : {sim.get(), silent.get()})
        s->world().each<game::Unit>([&](Entity, game::Unit& u) { u.hp = Real{}; });
    for (int i = 0; i < 30; ++i) {
        sim->step(); silent->step();
        sound.update(*sim, .05);
    }
    const auto open = field()->path({18, 1, 10});
    AIVERSE_TEST_CHECK(open.hidden == 0 && open.gain > .99f);
    AIVERSE_TEST_CHECK(sim->checksum() == silent->checksum());
    sound.detach();
    AIVERSE_TEST_CHECK(!audio.soundField());

    // bad values name their place; no section, straight lines
    const auto refuses = [&](const char* json, const char* where) {
        std::string why;
        const bool ok = sound.init(audio, loaded, Json::parse(json), &why);
        if (ok || why.find(where) == std::string::npos) std::cerr << where << " <- " << why << "\n";
        AIVERSE_TEST_CHECK(!ok && why.find(where) != std::string::npos);
    };
    refuses(R"({"propagation":{"cell":0}})", "propagation.cell");
    refuses(R"({"propagation":{"walls":1}})", "propagation.walls");
    refuses(R"({"propagation":{"types":{"wal":"brick"}}})", "propagation.types.wal");
    refuses(R"({"propagation":{"types":{"wall":"cheese"}}})", "brick");
    refuses(R"({"propagation":{"maps":{"yard":{"boxes":[{"at":[0,0,0],"size":[1,1,1],"surface":"cheese"}]}}}})", "propagation.maps.yard.boxes[0]");
    AIVERSE_TEST_CHECK(sound.init(audio, loaded, Json::object(), &error) && !sound.acoustics());
    std::cout << "game acoustics: OK\n";
}
