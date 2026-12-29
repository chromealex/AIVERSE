#include "cmd.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
using namespace nemi::audio;
// a decoder of texts "length seed" instead of files
namespace nemi::audio {
struct StreamDecoder::Impl { int64_t at = 0, length = 0; uint32_t seed = 0; bool open = false; };
StreamDecoder::StreamDecoder() : impl_(std::make_unique<Impl>()) {}
StreamDecoder::~StreamDecoder() {}
bool StreamDecoder::open(std::shared_ptr<const std::string> b, int) { bytes_ = b; long n = 0; unsigned s = 0; impl_->open = sscanf(b->c_str(), "%ld %u", &n, &s) == 2; impl_->length = n; impl_->seed = s; impl_->at = 0; return impl_->open; }
int StreamDecoder::read(float* o, int n) { auto& i = *impl_; int k = 0; for (; k < n && i.at < i.length; ++k, ++i.at) { const uint32_t h = (uint32_t(i.at) * 2654435761u) ^ i.seed; o[k * 2] = float(int(h >> 16) - 32768) / 60000; o[k * 2 + 1] = float(int(h & 0xffff) - 32768) / 60000; } return k; }
bool StreamDecoder::seek(int64_t f) { if (f > impl_->length || impl_->seed % 7 == 6) return false; impl_->at = f; return true; }
}
static std::mt19937 rng;
static unsigned R(unsigned n) { return rng() % n; }
static float u(float a, float b) { const float k = float(rng() & 0xffffff) / 16777216.f; return a + (b - a) * k; }
static FILE* out;
template <class T> void w(const T& v) { fwrite(&v, sizeof v, 1, out); }
static std::shared_ptr<const Clip> clip(int frames, int ch, int rate) { auto c = std::make_shared<Clip>(); c->channels = ch; c->sampleRate = rate; c->rms = u(0, 1); for (int i = 0; i < frames * ch; ++i) c->pcm.push_back(int16_t(rng())); return c; }
static DistanceDef dist() { DistanceDef d; d.model = Rolloff(R(3)); d.minDistance = u(0, 10); d.maxDistance = u(5, 60); d.rolloff = u(0, 2); d.air = R(3) ? 1 : 0; d.reverb = R(3) ? u(0, 2) : 0; return d; }
static void game(int seed) {
    rng.seed(unsigned(seed)); Mixer m; const int rate = R(3) ? 48000 : R(2) ? 44100 : 22050; m.configure(rate, 1 + int(R(12)), R(4) != 0);
    std::vector<std::shared_ptr<const Clip>> clips; for (int i = 0; i < 6; ++i) { int f = int(R(6) ? R(6000) : R(3)); int c = 1 + int(R(2)); clips.push_back(clip(f, c, R(2) ? rate : 11025 + int(R(40000)))); }
    std::vector<std::shared_ptr<PcmFeed>> feeds; for (int i = 0; i < 2; ++i) feeds.push_back(std::make_shared<PcmFeed>(R(2) ? 48000 : 24000, 1024));
    std::vector<std::shared_ptr<const Playlist>> lists;
    for (int i = 0; i < 4; ++i) { auto p = std::make_shared<Playlist>(); p->name = std::string(1, char('a' + R(3)));
        const auto track = [&] { MusicTrack t; t.bytes = std::make_shared<std::string>(R(8) ? std::to_string(R(5) ? R(9000) : 0) + " " + std::to_string(rng()) : "broken"); if (R(9) == 0) t.bytes = nullptr; if (R(3) == 0) { t.loopStart = u(0, .1f); t.loopEnd = R(2) ? u(0, .15f) : 0; } t.intensity = R(2) ? u(0, 1) : 0; return t; };
        for (int k = int(R(5)); k > 0; --k) p->tracks.push_back(track()); if (R(3) == 0) for (int k = 1 + int(R(4)); k > 0; --k) p->layers.push_back(track());
        p->layerLoopStart = u(0, .05f); p->layerLoopEnd = R(2) ? u(0, .15f) : 0; p->shuffle = R(2); p->loop = R(4); p->volume = u(0, 1); p->bpm = R(2) ? u(60, 900) : 0; p->beatsPerBar = int(R(5)); p->offset = R(2) ? u(0, .2f) : 0; p->transition = Quantize(R(3)); lists.push_back(p); }
    SoundFieldSolver solver; SoundSpace space({-20, 0, -20}, 1, 40, 4, 40); for (int i = 0; i < 8; ++i) { SoundPoint at{u(-20, 20), 1, u(-20, 20)}; SoundPoint z{u(1, 12), 4, .4f}; space.box(at, z, u(0, 3), "brick"); }
    const bool binaural = R(3) == 0, fields = R(3) == 0; std::vector<float> buf(2 * 2048); unsigned id = 0; const float speed = R(2) ? 1.f : .01f;
    for (int t = 0; t < 40; ++t) {
        for (auto& f : feeds) { float x[700]; const unsigned n = R(700); for (unsigned i = 0; i < n; ++i) x[i] = u(-1, 1); w(f->write(x, n)); }
        for (int k = int(R(6)); k > 0; --k) { MixCmd c; const unsigned kind = R(30);
            const auto place = [&] { c.x = u(-20, 20); c.y = u(0, 3); c.z = u(-20, 20); };
            c.id = id ? 1 + R(id) : 0;
            if (kind < 11) { c.kind = MixCmd::Play; c.id = ++id; c.sound = int(R(5)); if (R(7)) c.clip = clips[R(6)]; else c.feed = feeds[R(2)]; c.volume = u(0, 1.5f); c.soundVolume = u(0, 1); c.pitch = u(.3f, 2.5f); place(); c.fade = R(3) ? 0 : u(0, .1f); c.bus = Bus(R(5)); c.priority = int(R(3)); c.maxInstances = int(R(5)); c.steal = Steal(R(4)); for (auto& g : c.groups) g = int8_t(int(R(6)) - 1); c.loop = R(4) == 0; c.spatial = R(4) != 0; c.distance = dist(); c.pairDistance = c.distance; c.pairFrom = u(0, 1); c.duck = R(3) ? 0 : u(0, 1); c.sync = Quantize(R(3) ? 0 : R(3)); c.delayFrames = R(3) ? 0 : R(2000); c.pan = R(2) ? 0 : u(-1.5f, 1.5f); c.startAt = R(3) ? 0 : u(0, .2f);
                if (R(4) == 0 && c.clip) { c.role = MixCmd::Near; MixCmd f = c; f.role = MixCmd::Far; f.clip = clips[R(6)]; f.distance = dist(); m.push(std::move(c)); m.push(std::move(f)); continue; } }
            else if (kind < 13) { c.kind = MixCmd::Stop; c.fade = u(0, .05f); }
            else if (kind == 13) { c.kind = MixCmd::StopAll; c.busMask = R(32); c.fade = u(0, .05f); }
            else if (kind < 17) { c.kind = MixCmd::SetPos; place(); }
            else if (kind < 20) { c.kind = MixCmd::SetListener; for (auto& v : c.listener.pos) v = u(-15, 15) * speed; c.listener.pos[1] = 1.5f; if (R(4)) for (auto& v : c.listener.forward) v = u(-1, 1); if (R(4) == 0) for (auto& v : c.listener.up) v = u(-1, 1); c.listener.hearing = u(.5f, 1.5f); }
            else if (kind == 20) { c.kind = MixCmd::SetEnv; c.env.airCutoff = R(3) ? u(50, 9000) : 0; c.env.rear = R(2) ? u(0, 1.2f) : 0; c.env.speedOfSound = R(2) ? u(20, 400) : 0; c.env.reverb = R(3); c.env.reverbSize = R(2) ? .5f : u(0, 1); c.env.reverbDamping = R(2) ? .5f : u(0, 1); c.env.binaural = binaural; c.env.doppler = R(2) ? u(0, 2) : 0; }
            else if (kind == 21) { c.kind = MixCmd::SetGains; for (auto& g : c.gains) g = u(0, 1); c.master = R(4) ? u(0, 1) : 0; }
            else if (kind < 24) { c.kind = MixCmd::Music; if (R(9)) c.playlist = lists[R(4)]; c.fade = u(0, .1f); }
            else if (kind == 24) { c.kind = R(2) ? MixCmd::StopMusic : MixCmd::MusicGain; c.fade = u(0, .1f); }
            else if (kind == 25) { c.kind = MixCmd::SetIntensity; c.intensity = u(0, 1); }
            else if (kind == 26) { c.kind = MixCmd::SetGroups; auto g = std::make_shared<std::vector<SoundGroupDef>>(); for (int q = int(R(5)); q > 0; --q) { SoundGroupDef d; d.max = int(R(4)); d.steal = Steal(R(4)); g->push_back(d); } if (R(5)) c.groupDefs = g; }
            else if (kind == 27) { c.kind = MixCmd::SetVoice; c.setMask = uint8_t(R(8)); c.volume = u(0, 1); c.pan = u(-1, 1); c.pitch = u(0, 3); }
            else if (kind == 28) { c.kind = R(2) ? MixCmd::PauseVoice : MixCmd::SeekVoice; c.paused = R(2); c.startAt = u(0, .2f); }
            else { c.kind = MixCmd::SetField; if (fields && R(4)) { SoundPoint e{u(-10, 10), 1.5f, u(-10, 10)}; solver.begin(space, e); while (!solver.advance(1 << 30)) {} c.field = solver.field(); } }
            m.push(std::move(c)); }
        const int n = R(3) ? 1 + int(R(2047)) : 256; m.render(buf.data(), n); fwrite(buf.data(), 8, size_t(n), out);
        std::vector<VoiceStatus> st; uint64_t a = 0; m.status(st, a); w(m.activeVoices()); for (auto& s : st) { w(s.id); w(s.time); w(int(s.paused)); } for (auto& f : feeds) { w(f->available()); w(f->underruns()); }
    }
}
int main(int argc, char** argv) {
    const int n = atoi(argv[1]); out = fopen(argv[2], "wb"); const int from = argc > 3 ? atoi(argv[3]) : 0;
    for (int i = 0; i < n; ++i) { game(from + i); if (argc > 5) { fflush(out); printf("%d %ld\n", from + i, ftell(out)); } }
    if (argc <= 4) return 0;
    using C = std::chrono::steady_clock;
    const auto run = [](const char* name, auto set) { double best = 1e9; for (int r = 0; r < 9; ++r) { rng.seed(4); Mixer m; m.configure(48000, 32, true); set(m); std::vector<float> b(1024); m.render(b.data(), 512); auto t = C::now(); for (int i = 0; i < 100; ++i) m.render(b.data(), 512); best = std::min(best, std::chrono::duration<double, std::micro>(C::now() - t).count() / 200); } printf("%s %.2f us  ", name, best); };
    const auto c1 = [] { static auto c = clip(48000, 1, 44100); return c; }; const auto c2 = [] { static auto c = clip(48000, 2, 48000); return c; };
    const auto voices = [&](int n, bool stereo, bool spatial, bool feed) { return [=](Mixer& m) { for (int i = 0; i < n; ++i) { MixCmd c; c.id = unsigned(i + 1); c.sound = i; if (feed) c.feed = std::make_shared<PcmFeed>(); else c.clip = stereo ? c2() : c1(); c.loop = true; c.spatial = spatial; c.x = float(i); c.z = 9; m.push(std::move(c)); } }; };
    const auto env = [](bool reverb, bool bin, float dop) { return [=](Mixer& m) { MixCmd c; c.kind = MixCmd::SetEnv; c.env.reverb = reverb; c.env.binaural = bin; c.env.doppler = dop; m.push(std::move(c)); }; };
    run("empty", [&](Mixer& m) { env(false, false, 0)(m); }); run("reverb", [&](Mixer& m) { env(true, false, 0)(m); });
    run("1 flat", [&](Mixer& m) { env(false, false, 0)(m); voices(1, false, false, false)(m); });
    run("32 flat", [&](Mixer& m) { env(false, false, 0)(m); voices(32, false, false, false)(m); });
    run("32 stereo", [&](Mixer& m) { env(false, false, 0)(m); voices(32, true, false, false)(m); });
    run("32 placed", [&](Mixer& m) { env(true, false, 1)(m); voices(32, false, true, false)(m); });
    run("32 head", [&](Mixer& m) { env(true, true, 1)(m); voices(32, false, true, false)(m); });
    run("32 feeds", [&](Mixer& m) { env(false, false, 0)(m); voices(32, false, true, true)(m); });
    run("music", [&](Mixer& m) { env(false, false, 0)(m); MixCmd c; c.kind = MixCmd::Music; auto p = std::make_shared<Playlist>(); for (int i = 0; i < 4; ++i) { MusicTrack t; t.bytes = std::make_shared<std::string>("99999999 5"); p->layers.push_back(t); } c.playlist = p; m.push(std::move(c)); });
    puts("");
}
