// The descriptions of sounds in audio.json, neural voices and the sound of a physics scene in Fledge (engine/fledge/synth_file.fdg,
// contact_file.fdg, neural_lines.fdg, physics_sound.fdg): random ones, good and broken. The sums come from the C++ that was here before.
#include "engine/audio/Audio.h"
#include "engine/audio/Synth.h"
#include "engine/audio/contact/ContactSound.h"
#if NEMI_CONTACT_SOUND_SCENE
#include "engine/audio/contact/PhysicsSound.h"
#endif
#if NEMI_NEURAL_VOICE
#include "engine/audio/speech/NeuralVoice.h"
#endif
#include "engine/data/Json.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace nemi;
using namespace nemi::audio;
using S = std::string;

static uint64_t seed = 1, sum = 0;
static uint32_t R(uint32_t n) {
    seed = seed * 6364136223846793005ull + 1442695040888963407ull;
    return uint32_t((seed >> 33) % n);
}
static void put(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) sum = (sum ^ static_cast<const unsigned char*>(data)[i]) * 1099511628211ull;
}
static void put(const S& s) { put(s.data(), s.size()); }
template <class T> static void one(T v) { put(&v, sizeof v); }
// Not to the last bit: compilers differ in it.
static void rough(double v) { one(std::lround(v * 1000 + .21317)); }

static S number(double most) {
    char b[40];
    const int places = int(R(5));
    std::snprintf(b, sizeof b, "%.*f", places, most * double(R(10001)) / 10000);
    return b;
}
static S odd() {
    static const char* const list[] = {"-1", "0", "\"x\"", "null", "true", "[]", "{}", "[1,2,3]", "1000000000"};
    return list[R(9)];
}
static S list(int n, double most) {
    S s = "[";
    for (int i = 0; i < n; ++i) s += (i ? "," : "") + number(most);
    return s + "]";
}
static int bad = 60;
static void field(S& s, const char* key, const S& value) {
    s += S(s.size() > 1 ? "," : "") + "\"" + key + "\":" + (R(uint32_t(bad)) ? value : odd());
}

static void synths(int count) {
    for (int i = 0; i < count; ++i) {
        const auto layer = [] {
            static const char* const waves[] = {"\"sine\"", "\"square\"", "\"saw\"", "\"triangle\"", "\"noise\"", "\"banjo\""};
            S s = "{";
            if (R(3)) field(s, "wave", waves[R(R(20) ? 5 : 6)]);
            if (R(3)) field(s, "freq", R(2) ? list(2, 900) : number(2000));
            if (R(2)) field(s, "duration", number(12));
            if (R(3) == 0) field(s, "attack", number(1));
            if (R(3) == 0) field(s, "release", number(1));
            if (R(3) == 0) field(s, "volume", number(5));
            if (R(3) == 0) field(s, "duty", number(1.2));
            if (R(3) == 0) field(s, "vibrato", list(2, 20));
            if (R(3) == 0) field(s, "lowpass", number(9000));
            if (R(3) == 0) field(s, "crush", number(20));
            if (R(3) == 0) field(s, "delay", number(11));
            return s + "}";
        };
        S s = layer();
        if (R(2)) {
            s = "[" + (R(20) ? s : S());
            if (s.size() > 1) for (uint32_t k = R(3); k > 0; --k) s += "," + layer();
            s += "]";
        }
        std::vector<SynthLayer> out;
        S error;
        if (!parseSynth(Json::parse(s), out, error)) { put(error); continue; }
        for (const auto& l : out) {
            for (float f : {l.freqStart, l.freqEnd, l.duration, l.attack, l.release, l.volume, l.duty, l.vibratoRate, l.vibratoDepth, l.lowpass, l.delay}) rough(f);
            one(l.crush);
            one(l.wave);
        }
    }
}

static S material() {
    static const char* const names[] = {"\"steel\"", "\"glass\"", "\"wood\"", "\"rubber\"", "\"cheese\""};
    const S name = names[R(R(30) ? 4 : 5)];
    if (R(2)) return name;
    S s = "{";
    if (R(30)) field(s, "base", name);
    if (R(3) == 0) field(s, "name", "\"mine\"");
    if (R(3) == 0) field(s, "density", number(9000));
    if (R(3) == 0) field(s, "poisson", number(.45));
    if (R(3) == 0) field(s, "loss", number(.5));
    if (R(3) == 0) field(s, "rough", number(1));
    if (R(3) == 0) field(s, "friction", number(2));
    if (!R(40)) field(s, "colour", "1");
    return s + "}";
}
static S shape() {
    S s = "{";
    switch (R(4)) {
    case 0: field(s, "box", list(R(40) ? 3 : 2, 1)); break;
    case 1: field(s, "sphere", number(.5)); break;
    case 2: field(s, "capsule", list(2, .5)); break;
    default: field(s, "cylinder", list(2, .5));
    }
    if (R(3) == 0) field(s, "wall", number(.01));
    if (!R(40)) field(s, s[2] == 'b' ? "sphere" : "box", "1");
    if (!R(60)) field(s, "cone", number(1));
    return s + "}";
}
static void contacts(int count) {
    using namespace contact;
    for (int i = 0; i < count; ++i) {
        try {
            const Material m = materialFromJson(Json::parse(material()), "a");
            put(m.name);
            for (float f : {m.density, m.young, m.poisson, m.loss, m.grain, m.rough, m.friction}) one(f);
        } catch (const std::exception& e) { put(S(e.what())); }
        try {
            const Shape s = shapeFromJson(Json::parse(shape()), "b.c");
            for (float f : {s.size[0], s.size[1], s.size[2], s.radius, s.height, s.wall}) one(f);
            one(s.kind);
        } catch (const std::exception& e) { put(S(e.what())); }
    }
}
static void blows(int count) {
    for (int i = 0; i < count; ++i) {
        S s = "{";
        field(s, "material", material());
        field(s, "shape", R(4) ? S(R(2) ? "{\"box\":[0.2,0.1,0.3]}" : "{\"sphere\":0.1}") : S("{\"cylinder\":[0.05,0.2]}"));
        if (R(3) == 0) field(s, "against", material());
        if (R(4) == 0) field(s, "againstShape", "{\"box\":[1,0.1,1]}");
        if (R(2)) field(s, "speed", R(2) ? "[0.5,8]" : number(9));
        if (R(3) == 0) field(s, "variations", number(4));
        if (R(3) == 0) field(s, "held", number(1));
        if (R(3) == 0) field(s, "seed", std::to_string(R(4000000000u)));
        field(s, "seconds", "0.06");
        if (R(3) == 0) field(s, "at", list(3, 1));
        if (R(2)) field(s, "motion", R(2) ? "\"scrape\"" : R(20) ? "\"roll\"" : "\"fly\"");
        if (R(4) == 0) field(s, "force", number(50));
        if (!R(50)) field(s, "colour", "1");
        try {
            for (const auto& sound : contact::contactFromJson(Json::parse(s + "}"), "contact", 8000)) {
                one(sound.pressure.size());
                one(std::lround(std::log2(sound.peak + 1e-9) * 8));
            }
        } catch (const std::exception& e) { put(S(e.what())); }
    }
}

#if NEMI_NEURAL_VOICE
static const char* const kLetters[] = {"_", "^", "$", " ", ",", ".", "!", "?", ":", ";", "a", "o", "e", "i", "u", "t", "d", "r", "l", "ʊ", "ɪ", "ɔ", "ʃ", "ʒ", "ː", "ɵ", "ɭ", "ɚ", "ə", "ɹ",
                                       "O", "A", "I", "W", "Y", "ʧ", "ʤ", "ˈ", "ʲ", "s", "k"};
static void voices(int count) {
    using namespace speech;
    for (int round = 0; round < count; ++round) {
        const bool kokoro = R(2);
        S map = "{";
        for (const char* l : kLetters) if (R(8)) field(map, l, kokoro ? std::to_string(R(200)) : R(9) ? "[" + std::to_string(R(200)) + "]" : R(2) ? std::to_string(R(99)) : "[4,5]");
        S s = "{";
        field(s, kokoro ? "vocab" : "phoneme_id_map", map + "}");
        if (R(2)) field(s, kokoro ? "sample_rate" : "audio", kokoro ? "16000" : "{\"sample_rate\":" + number(48000) + "}");
        if (R(2)) field(s, "hop_length", number(600));
        if (R(2)) field(s, "num_speakers", number(20));
        S how = "{";
        field(how, "noise_scale", number(1));
        field(how, "length_scale", number(2));
        field(how, "noise_w", number(1));
        how += "}";
        if (R(2)) field(s, "inference", how);
        if (R(2)) field(s, "espeak", "{\"voice\":\"ru\"}");
        PiperConfig cfg;
        S error;
        if (!parsePiperConfig(s + "}", cfg, error)) { put(error); continue; }
        for (int i : {cfg.sampleRate, cfg.hop, cfg.speakers, int(cfg.kokoro)}) one(i);
        for (float f : {cfg.noiseScale, cfg.lengthScale, cfg.noiseW}) one(f);
        put(cfg.espeakVoice);
        for (int k = 0; k < 6; ++k) {
            // a plan and its letters
            Utterance u;
            std::vector<IpaToken> line;
            std::vector<double> begin, end;
            double at = R(900);
            for (uint32_t w = R(9); w > 0; --w) {
                while (R(4) == 0) u.phones.push_back({});
                const int word = int(u.words.size());
                const Lang lang = R(2) ? Lang::En : Lang::Ru;
                u.words.push_back({"w", 0, 0, -3, -3, lang});
                for (uint32_t p = 1 + R(6); p > 0; --p) {
                    Phone phone;
                    phone.ph = Ph(1 + R(kPhonemes - 1));
                    phone.word = word;
                    u.phones.push_back(phone);
                    for (uint32_t n = R(4); n > 0; --n) line.push_back({kLetters[R(std::size(kLetters))], int(u.phones.size()) - 1});
                }
                line.push_back({kLetters[3 + R(7)], -1});
            }
            if (R(3) == 0) u.phones.push_back({});
            for (size_t i = 0; i < line.size(); ++i) {
                const bool said = R(9);
                begin.push_back(said ? at : -1);
                end.push_back(said ? at + double(R(2000)) : -1);
                at += R(2400);
            }
            std::vector<int> owner, partner;
            std::vector<S> missing;
            for (int64_t id : cfg.kokoro ? kokoroIds(line, u, cfg, &owner, &partner, &missing) : piperIds(line, cfg, &owner, &missing)) one(id);
            for (int i : owner) one(i);
            for (int i : partner) one(i);
            for (const S& m : missing) put(m);
            retimePlan(u, line, begin, end, at + 100, 16000);
            for (const auto& p : u.phones) { one(p.start); one(p.duration); }
            for (const auto& w : u.words) { one(w.start); one(w.end); }
            one(u.seconds);
        }
    }
}

#endif

#if NEMI_CONTACT_SOUND_SCENE
// Bodies that fall, roll and slide on a floor.
static void scenes(int count) {
    using namespace contact;
    for (int round = 0; round < count; ++round) {
        S bodies;
        static const char* const stuff[] = {"steel", "wood", "glass", "stone", "rubber"};
        for (int i = 0; i < 12; ++i) {
            const S size = "0." + std::to_string(2 + R(6));
            const S shape = R(2) ? "\"size\":[" + size + ",0.3,0.4]" : "\"shape\":\"sphere\",\"radius\":" + size;
            const S sound = R(3) ? "\"" + S(stuff[R(5)]) + "\"" : "{\"material\":\"steel\",\"wall\":0.01}";
            double n[5];
            for (double& x : n) x = double(R(40)) / 10 - 2;
            char b[400];
            std::snprintf(b, sizeof b, ",{\"id\":\"b%d\",%s,\"position\":[%g,%g,%g],\"velocity\":[%g,0,%g],\"sound\":%s}", i, shape.c_str(), n[0], n[1] + 3, n[2], n[3], n[4], sound.c_str());
            bodies += b;
        }
        const Json j = Json::parse("{\"tickRate\":60,\"bodies\":[{\"id\":\"floor\",\"motion\":\"static\",\"size\":[40,1,40],\"position\":[0,-0.5,0],\"sound\":\"concrete\"}" + bodies + "]}");
        const auto scene = physics::Scene::fromJson(j);
        AudioEngine e;
        AudioConfig c;
        c.openDevice = false;
        c.sampleRate = 8000;
        e.init(c);
        PhysicsSoundConfig pc;
        pc.rate = 8000;
        pc.impactsPerTick = 2 + int(R(4));
        pc.streams = 1 + int(R(5));
        PhysicsSound sound(e, pc);
        one(sound.bind(*scene, j));
        std::vector<float> out(268);
        for (int tick = 0; tick < 150; ++tick) {
            scene->step();
            sound.update(*scene);
            for (const auto& p : sound.played()) { one(p.body); one(p.other); one(std::lround(p.decibels * 4)); }
            const auto& st = sound.stats();
            for (size_t n : {st.impacts, st.skipped, st.computed, st.cached, st.streams}) one(n);
            e.update(1 / 60.);
            e.render(out.data(), 133);
            double energy = 0;
            for (float x : out) energy += double(x) * double(x);
            one(std::lround(std::sqrt(energy) * 50));
        }
    }
}

#endif

int main(int argc, char** argv) {
    const bool show = argc > 1;
    int wrong = 0;
    const auto run = [&](const char* name, auto&& what, int count, uint64_t expected) {
        seed = 77;
        sum = 1469598103934665603ull;
        what(count);
        const bool same = sum == expected;
        wrong += !same;
        if (show || !same) std::printf("%s %#llx%s\n", name, static_cast<unsigned long long>(sum), same ? "" : " DIFFERS");
    };
    run("synths", synths, 20000, 0x6597a439c14aaf39);
    run("contacts", contacts, 20000, 0x92ad55cefd532421);
    run("blows", blows, 150, 0x9bbc2f1481f01182);
#if NEMI_NEURAL_VOICE
    run("voices", voices, 3000, 0x36842d5f0a74daa);
#endif
#if NEMI_CONTACT_SOUND_SCENE
    run("scenes", scenes, 6, 0x5e3911b6e7668961);
#endif
    std::puts(wrong ? "sound files: FAILED" : "sound files: OK");
    return wrong;
}
