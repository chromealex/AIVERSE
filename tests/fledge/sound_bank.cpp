// audio.json and the choice of sounds (engine/fledge/sound_bank.fdg, sound_choice.fdg): what random files mean, what is said about mistakes, and
// which sounds play, in which variation and where, give the digest of the C++ that the Fledge code took the place of.
#include "engine/audio/Audio.h"
#include "engine/audio/AudioMixer.h"
#include "engine/data/Json.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
using namespace nemi;
using namespace nemi::audio;
using S = std::string;

static uint64_t seed;
// Unlike with +, the parts are made from left to right by every compiler, so that the files are the same.
static S cat(std::initializer_list<S> parts) {
    S s;
    for (const S& p : parts) s += p;
    return s;
}
static uint64_t R(uint64_t n) {
    uint64_t z = (seed += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return (z ^ (z >> 31)) % n;
}
static int bad;  // 1 of `bad` values is a wrong one
template <size_t N> static S pick(const char* const (&l)[N]) { return l[R(N)]; }
static S junk() {
    static const char* const l[] = {"null", "true", "false", "-1", "0", "1.5", "[]", "{}", "\"\"", "\"x\"", "[1,2]", "[2,1]", "99999", "-0.5", "{\"file\":1}", "[3]"};
    return pick(l);
}
static S v(S good) { return R(uint64_t(bad)) ? good : junk(); }
static S q(S s) { return cat({"\"", s, "\""}); }
// Parts of 64: the C++ kept them as numbers with 16 bits after the point.
static S num(int most) {
    char b[32];
    std::snprintf(b, sizeof b, "%g", double(R(uint64_t(most) * 64 + 1)) / 64);
    return b;
}
struct Object {
    S s;
    void add(const char* key, S value) { s += cat({s.empty() ? "" : ",", q(key), ":", value}); }
    void maybe(uint64_t n, const char* key, S value) { if (!R(n)) add(key, value); }
    S end() { return cat({"{", s, "}"}); }
};
static S bus() { static const char* const l[] = {"sfx", "ui", "voice", "music", "ambient"}; return q(pick(l)); }
static S steal() { static const char* const l[] = {"oldest", "farthest", "quietest", "none"}; return q(pick(l)); }
static S file() { static const char* const l[] = {"a.wav", "b.wav", "c.wav", "d.wav", "none.wav", "bad.wav", ""}; return q(l[R(R(3) ? 4 : 7)]); }
static S quantum() { static const char* const l[] = {"now", "beat", "bar"}; return q(pick(l)); }
static S name() { static const char* const l[] = {"hit", "shot", "step", "wind", "\\u00e9", "boom", "speech", "x y"}; return pick(l); }
static S crowd() { static const char* const l[] = {"g1", "g2", "g3", "g4", "g5", "g6"}; return pick(l); }

static void far(Object& o) {
    static const char* const m[] = {"inverse", "linear", "exponential"};
    const S model = v(q(pick(m)));
    o.maybe(3, "model", model);
    const S low = num(9), high = num(200);
    if (!R(2)) { o.add("minDistance", v(cat({"1", low.substr(0, 1)}))); o.add("maxDistance", v(cat({"3", high}))); }
    const S rolloff = v(num(3)), air = v(num(3));
    o.maybe(3, "rolloff", rolloff);
    o.maybe(4, "air", air);
}
static S space() {
    Object o, r;
    far(o);
    for (const char* k : {"size", "damping", "wet", "near", "far"}) { const S x = v(num(1)); r.maybe(2, k, x); }
    if (!R(2)) o.add("reverb", v(R(2) ? r.end() : S("false")));
    const S air = v(num(9000)), rear = v(num(1)), speed = v(num(300)), way = v("true"), doppler = v(num(2));
    o.maybe(3, "airAbsorption", air);
    o.maybe(3, "rear", rear);
    o.maybe(2, "speedOfSound", speed);
    o.maybe(4, "binaural", way);
    o.maybe(4, "doppler", doppler);
    o.maybe(uint64_t(bad), "zz", "1");
    return o.end();
}
static S files(S (*one)(), uint64_t most) {
    S s = "[";
    for (uint64_t i = 0, n = 1 + R(most); i < n; ++i) { if (i) s += ","; s += v(one()); }
    return cat({s, "]"});
}
static S sound() {
    Object o;
    static const char* const synth[] = {"{\"wave\":\"square\",\"freq\":[880,440],\"duration\":0.0625}", "{\"wave\":\"sine\",\"freq\":220,\"duration\":0.125}", "{\"wave\":\"what\"}"};
    const uint64_t way = R(8);
    if (way < 5) o.add("files", v(files(file, 4)));
    else if (way < 7) o.add("file", v(file()));
    else o.add("synth", v(synth[R(40) ? R(2) : 2]));
    if (!R(uint64_t(bad))) o.add(way < 5 ? "file" : "files", v(files(file, 2)));
    const S b = v(bus()), low = num(1), volume = v(num(3)), most = v(std::to_string(R(6))), who = v(steal()), one = v(q(crowd())), all = v(files(+[] { return q(crowd()); }, 5));
    o.maybe(2, "bus", b);
    o.maybe(2, "volume", volume);
    if (!R(2)) o.add("pitch", v(R(2) ? cat({"[0.", R(2) ? "5" : "25", ",1", low.substr(1), "]"}) : S("1.25")));
    o.maybe(2, "maxInstances", most);
    o.maybe(3, "steal", who);
    if (!R(2)) o.add("group", R(2) ? one : all);
    const S rest = v(num(1)), chance = v(num(1)), first = v(std::to_string(int(R(9)) - 4)), loop = v(R(4) ? "false" : "true"), placed = v(R(3) ? "true" : "false");
    o.maybe(4, "cooldown", rest);
    o.maybe(3, "chance", chance);
    o.maybe(3, "priority", first);
    o.maybe(4, "loop", loop);
    o.maybe(4, "spatial", placed);
    const S duck = v(num(1)), sync = v(quantum()), other = v(q(name())), from = v(num(1));
    o.maybe(4, "duckMusic", duck);
    o.maybe(5, "sync", sync);
    far(o);
    if (!R(3)) o.add("far", v(R(2) ? other : cat({"{\"sound\":", other, ",\"from\":", from, "}"})));
    o.maybe(uint64_t(bad) * 2, "zz", "1");
    return o.end();
}
static S group() {
    Object o;
    const S most = v(std::to_string(R(5))), rest = v(num(1)), who = v(steal()), b = v(bus());
    o.maybe(2, "max", most);
    o.maybe(3, "cooldown", rest);
    o.maybe(3, "steal", who);
    o.maybe(5, "bus", b);
    o.maybe(uint64_t(bad) * 2, "zz", "1");
    return o.end();
}
static S track() {
    if (R(2)) return file();
    Object o;
    const S from = v(num(2)), to = v(num(4)), level = v(num(1));
    o.add("file", v(file()));
    o.maybe(2, "loopStart", from);
    o.maybe(2, "loopEnd", to);
    o.maybe(2, "intensity", level);
    return o.end();
}
static S music() {
    if (!R(3)) return R(2) ? track() : files(track, 3);
    Object o;
    const S list = v(files(track, 3)), bpm = v(num(300)), beats = v(std::to_string(R(9))), loud = v(num(2)), sync = v(quantum()), from = v(num(3)), to = v(num(9)), way = v("true"), late = v(num(1));
    o.add(R(3) ? "files" : "layers", list);
    o.maybe(uint64_t(bad) * 2, "layers", list);
    o.maybe(2, "bpm", bpm);
    o.maybe(3, "beatsPerBar", beats);
    o.maybe(3, "volume", loud);
    o.maybe(4, "transition", sync);
    o.maybe(4, "loopStart", from);
    o.maybe(4, "loopEnd", to);
    o.maybe(4, "shuffle", way);
    o.maybe(4, "loop", way);
    o.maybe(4, "offset", late);
    o.maybe(uint64_t(bad) * 2, "zz", "1");
    return o.end();
}
template <class F> static S several(uint64_t most, S (*key)(), F value) {
    Object o;
    S seen = "|";
    for (uint64_t i = 0, n = R(most + 1); i < n; ++i) {
        const S k = key(), x = v(value());
        if (seen.find(cat({"|", k, "|"})) != S::npos) continue;
        seen += cat({k, "|"});
        o.add(k.c_str(), x);
    }
    return o.end();
}
static S bank() {
    Object o;
    static const char* const buses[] = {"sfx", "ui", "voice", "music", "ambient", "master"};
    const S volume = several(5, +[] { return pick(buses); }, [] { return num(3); }), all = several(5, crowd, group), list = several(8, name, sound), tunes = several(3, name, music), where = space();
    if (!R(2)) o.add("volume", v(volume));
    if (!R(2)) o.add("spatial", v(where));
    if (R(3)) o.add("groups", v(all));
    if (R(30)) o.add("sounds", v(list));
    if (!R(3)) o.add("music", v(tunes));
    o.maybe(4, "scripted", "true");
    o.maybe(4, "speech", "{}");
    o.maybe(uint64_t(bad) * 2, "zz", "1");
    return R(uint64_t(bad) * 30) ? o.end() : junk();
}

static uint64_t digest = 1469598103934665603ull;
static void put(const S& s) { for (unsigned char c : s) digest = (digest ^ c) * 1099511628211ull; }
static void put(double x) { char b[40]; std::snprintf(b, sizeof b, "%.3f;", x + 0.0 == 0 ? 0 : x); put(S(b)); }

static S wave(int frames, int half) {   // a square wave, mono, 8000 samples a second
    S s = "RIFF";
    const auto w = [&](uint32_t n, int bytes) { while (bytes--) { s += char(n & 255); n >>= 8; } };
    w(uint32_t(36 + frames * 2), 4); s += "WAVEfmt "; w(16, 4); w(1, 2); w(1, 2); w(8000, 4); w(16000, 4); w(2, 2); w(16, 2); s += "data"; w(uint32_t(frames * 2), 4);
    for (int i = 0; i < frames; ++i) w(uint32_t(i / half % 2 ? 9000 : -9000), 2);
    return s;
}
static bool open(const S& path, S& out) {
    if (path == "bad.wav") out = "no sound";
    else if (path.size() == 5) out = wave(400 + 100 * (path[0] - 'a'), 4 + path[0] - 'a');
    else return false;
    return true;
}
static void put(const DistanceDef& d) { for (double x : {double(int(d.model)), double(d.minDistance), double(d.maxDistance), double(d.rolloff), double(d.air), double(d.reverb)}) put(x); }

static void look(const AudioEngine& a) {
    for (const S& w : a.warnings()) put(w);
    const Environment& e = a.environment();
    put(e.defaults);
    for (float x : {e.airCutoff, e.rear, e.speedOfSound, e.reverbSize, e.reverbDamping, e.reverbWet, e.reverbNear, e.reverbFar, e.doppler, float(e.reverb), float(e.binaural), float(a.scripted())}) put(double(x));
    for (int i = 0; i < int(a.groupCount()); ++i) {
        const SoundGroupDef& g = *a.group(i);
        put(g.name);
        for (float x : {float(g.max), g.cooldown, float(int(g.steal)), float(g.wholeBus), float(int(g.bus)), float(a.findGroup(g.name))}) put(double(x));
    }
    for (int i = 0; i < int(a.soundCount()); ++i) {
        const SoundDef& d = *a.sound(i);
        put(d.name);
        for (float x : {d.volume, d.pitchMin, d.pitchMax, float(int(d.bus)), float(d.maxInstances), float(int(d.steal)), d.cooldown, d.chance, float(d.priority), float(d.loop), float(d.spatial), float(d.far),
                        d.duckMusic, float(d.sync), d.farFrom, float(a.find(d.name))}) put(double(x));
        put(d.distance);
        for (int g : d.groups) put(double(g));
        for (const auto& c : d.clips) { put(double(c->frames())); put(double(c->rms)); }
    }
    for (const char* n : {"hit", "shot", "step", "wind", "\xc3\xa9", "boom", "speech", "x y"}) {
        const auto m = a.musicPlaylist(n);
        if (!m) continue;
        put(m->name);
        for (float x : {float(m->shuffle), float(m->loop), m->volume, m->bpm, float(m->beatsPerBar), m->offset, float(int(m->transition)), m->layerLoopStart, m->layerLoopEnd}) put(double(x));
        for (const auto* list : {&m->tracks, &m->layers})
            for (const auto& t : *list) for (float x : {t.loopStart, t.loopEnd, t.intensity, float(t.bytes->size())}) put(double(x));
    }
}

int main(int argc, char** argv) {
    int good = 0, plays = 0, asked = 0;
    const bool sums = argc > 1 && !std::strcmp(argv[1], "--sums");   // the samples too: they depend on the C library
    double total = 0;
    for (int round = 0; round < 1500; ++round) {
        seed = uint64_t(round) * 7919;
        bad = round % 3 ? 100000 : 60;
        AudioEngine a;
        AudioConfig c;
        c.openDevice = false;
        c.sampleRate = 8000;
        a.init(c);
        S error;
        const S text = bank();
        const Json j = Json::parse(text);
        const bool ok = a.loadBank(j, open, &error);
        put(ok ? S("ok") : error);
        if (!ok) continue;
        ++good;
        look(a);
        std::vector<float> out(512);
        for (int step = 0; step < 40 && a.soundCount(); ++step) {
            if (!R(4)) { ListenerPose l; l.pos[0] = float(R(400)) / 4 - 50; l.pos[2] = float(R(400)) / 4 - 50; l.hearing = float(1 + R(8)) / 4; a.setListener(l); }
            const int id = int(R(a.soundCount() + 1)) - (R(20) ? 0 : 1);
            PlayParams p;
            p.positional = R(3) != 0;
            p.x = float(R(1600)) / 4 - 200; p.y = float(R(80)) / 4; p.z = float(R(1600)) / 4 - 200;
            if (!R(5)) p.variant = int(R(5));
            if (!R(5)) p.pitch = float(1 + R(8)) / 4;
            if (!R(9)) p.loop = int(R(2));
            if (!R(12)) { auto clip = std::make_shared<Clip>(); clip->pcm.assign(300, 9000); clip->sampleRate = 8000; p.clip = clip; }
            put(double(std::lround(a.audibility(id, p.x, p.y, p.z) * 100)));
            const VoiceId voice = a.play(id, p);
            ++asked;
            plays += voice != kNoVoice;
            put(double(voice));
            if (R(3)) {
                a.render(out.data(), 256);
                a.update(double(R(32)) / 64);
                for (float x : out) total += double(x) * double(x);
                const VoiceState s = a.voiceState(voice);
                put(double(s.playing));
                put(double(std::lround(s.time * 200)));
                put(double(a.activeVoices()));
            }
        }
    }
    // the settings of a player
    AudioEngine a, b;
    a.setVolume(Bus::Music, 0.25f);
    a.setMasterVolume(0.7f);
    a.setBusEnabled(Bus::Voice, false);
    a.setHeadphones(1);
    a.setMuted(true);
    b.loadSettings(a.saveSettings());
    bool same = b.saveSettings() == a.saveSettings() && b.volume(Bus::Music) == 0.25f && std::abs(b.masterVolume() - 0.7f) < 1e-5f && !b.busEnabled(Bus::Voice) && b.busEnabled(Bus::Ui) && b.headphones() == 1 && b.muted();
    b.loadSettings("sfx 0.5\r\n\n what 3\nmuted 0\noff.voice 0\nmaster 9\nheadphones -1\nui x\nui 0.1\n");
    same = same && b.volume(Bus::Sfx) == 0.5f && !b.muted() && b.busEnabled(Bus::Voice) && b.masterVolume() == 1 && b.headphones() == -1 && b.volume(Bus::Ui) == 1;
    if (sums) std::printf("sum of squares %.9g\n", total);
    constexpr uint64_t kDigest = 0x2cc3d7d9b9ec7fe4;
    std::printf("%d good files, %d of %d sounds play, digest %#llx, settings %s\n", good, plays, asked, static_cast<unsigned long long>(digest), same ? "same" : "DIFFER");
    return digest == kDigest && same ? 0 : 1;
}
