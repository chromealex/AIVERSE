#include "engine/audio/Audio.h"
#include "engine/audio/AudioFeed.h"
#include "engine/data/Json.h"
#include <thread>
#include <chrono>
#include <cstdio>
#include <malloc.h>
using namespace nemi::audio;
static std::shared_ptr<const Clip> clip(int n) { auto c = std::make_shared<Clip>(); c->sampleRate = 48000; c->pcm.assign(size_t(n), 1000); return c; }
static long rss() { long a = 0, b = 0; FILE* f = fopen("/proc/self/statm", "r"); if (fscanf(f, "%ld %ld", &a, &b)) {} fclose(f); return b * 4; }
int main(int argc, char**) {
    if (argc > 2) { AudioEngine e; e.init({.openDevice = false, .sampleRate = 48000}); std::vector<float> b(1024); const auto c = clip(48000);
        const auto run = [&](const char* name, int n, auto what) { double best = 1e9; for (int r = 0; r < 3000; ++r) { auto t = std::chrono::steady_clock::now(); for (int i = 0; i < n; ++i) what(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count() / n); e.render(b.data(), 512); e.update(.01); } printf("%s %.0f ns  ", name, best); };
        run("playClip", 20, [&](int) { e.playClip(c); }); run("listener", 20, [&](int i) { e.setListener(float(i), 0, 0, 20); }); run("move", 20, [&](int i) { e.setVoicePosition(3, float(i), 0, 0); });
        run("state", 20, [&](int) { e.voiceState(7); }); run("update", 1, [&](int) { e.update(.001); }); const long a = rss(); for (int i = 0; i < 300000; ++i) { e.playClip(c); e.setListener(float(i % 9), 0, 0, 20); e.render(b.data(), 64); e.update(.001); } printf("grew %ld KB\n", rss() - a); return 0; }
    if (argc > 1) { AudioEngine e; e.init({.openDevice = false, .sampleRate = 48000}); std::vector<float> b(1024); std::weak_ptr<const Clip> w;
        for (int i = 0; i < 2000000; ++i) { auto c = clip(200 + i % 300); w = c; const auto v = e.playClip(std::move(c)); e.update(.005); if (i % 3 == 0) e.setVoice(v, {.volume = .5f}); e.setListener(float(i % 9), 0, 0, 20); e.render(b.data(), 256); if (i % 400000 == 0) printf("%d %ld KB voices %d\n", i, rss(), e.activeVoices()); }
        for (int i = 0; i < 9; ++i) { e.render(b.data(), 512); e.update(.1); } printf("last clip gone %d\n", w.expired());
        const auto c = clip(48000); double best = 1e9; for (int r = 0; r < 20; ++r) { auto t = std::chrono::steady_clock::now(); for (int i = 0; i < 1000; ++i) e.playClip(c); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count() / 1000); e.render(b.data(), 512); e.update(.01); } printf("playClip %.0f ns\n", best); return 0; }
    AudioEngine e; e.init({.nullBackend = true}); printf("open %d\n", e.deviceOpen()); auto f = std::make_shared<PcmFeed>(); e.playFeed(f, Bus::Voice); VoiceId last = 0; int playing = 0; const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; std::chrono::steady_clock::now() - t0 < std::chrono::seconds(8); ++i) { const auto v = e.playClip(clip(400 + i % 4000)); if (i % 3 == 0) e.stop(last); last = v; float x[200] = {}; f->write(x, 200); e.setListener(float(i % 7), 0, 0, 20); playing += e.voiceState(last).playing; e.update(.002); if (i % 500 == 499) { e.setPaused(true); e.setPaused(false); } std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
    printf("playing seen %d active %d\n", playing, e.activeVoices()); }
