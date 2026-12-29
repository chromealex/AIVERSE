#include "engine/audio/Audio.h"
#include "engine/audio/AudioFeed.h"
#include "engine/audio/AudioMixer.h"
#include "engine/audio/propagation/SoundPropagation.h"
#include "engine/data/Json.h"
#include <bit>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
using namespace nemi; using namespace nemi::audio;
std::string slurp(const std::string& p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
int main(int argc, char** argv) {
  std::string dir = argv[1], tone = slurp(argv[2]);
  AudioEngine e; AudioConfig c; c.openDevice = false; c.maxVoices = 12; e.init(c);
  const Json bank = Json::parse(slurp(dir + "/sound_bank.json"));
  FileReader read = [&](const std::string& p, std::string& out) { if (p == "tone.ogg") { out = tone; return true; } if (p == "bad.wav") { out = "RIFFnothing"; return true; } return false; };
  SoundSpaceConfig sc; sc.corner = {-20, 0, -20}; sc.cell = 1; sc.size = {40, 4, 40}; sc.reach = 60; sc.slice = 300;
  SoundPropagation travel(e, sc);
  travel.space().box({0, 2, 3}, {30, 4, .3f}, .2f, "brick"); travel.space().box({5, 2, -8}, {.3f, 4, 14}, 0, "glass"); travel.space().open({-4, 1, 3}, {2, 2, 2}, .2f);
  bool field = false;
  auto feed = std::make_shared<PcmFeed>(22050, 8000);
  auto wave = [](int i) { return int((long(i) * i * 7 + i * 131L) % 20001) - 10000; };
  auto clip = std::make_shared<Clip>(); clip->sampleRate = 22050; for (int i = 0; i < 8820; ++i) clip->pcm.push_back(int16_t(wave(i))); clip->rms = measureRms(*clip);
  int written = 0;
  std::string kept = "master 0.7\nsfx 0.9\nmuted 0\nheadphones 1\n";
  std::vector<VoiceId> v;
  auto bits = [](float x) { return std::bit_cast<uint32_t>(x); };
  std::ifstream script(dir + "/sound_script.txt"); std::string line; 
  uint32_t loud = 0;
  while (std::getline(script, line)) {
    std::istringstream s(line); std::string k; s >> k; std::vector<std::string> w; for (std::string x; s >> x;) w.push_back(x);
    auto F = [&](size_t i) { return float(std::strtod(w[i].c_str(), nullptr)); }; auto I = [&](size_t i) { return std::atoi(w[i].c_str()); };
    auto V = [&](size_t i) { return v.empty() ? kNoVoice : v[v.size() - 1 - size_t(I(i)) % v.size()]; };
    auto say = [&](const std::string& t) { std::printf("%s %s\n", k.c_str(), t.c_str()); };
    if (k == "load") { std::string err; bool ok = e.loadBank(bank, read, &err); say(std::to_string(ok) + " " + std::to_string(e.soundCount()) + " " + std::to_string(e.warnings().size()) + " " + err); for (auto& x : e.warnings()) std::printf("  %s\n", x.c_str()); }
    else if (k == "play") { PlayParams p; p.volume = F(1); p.pitch = F(2); p.positional = I(3); p.x = F(4); p.y = F(5); p.z = F(6); p.pan = F(7); p.variant = I(8); p.startAt = F(9); p.loop = I(10); if (w[0] == "speech") p.clip = clip; auto id = e.play(w[0], p); say(std::to_string(id)); if (id) v.push_back(id); }
    else if (k == "render") { std::vector<float> out(size_t(I(0)) * 2); e.render(out.data(), I(0)); uint32_t h = 2166136261u; float peak = 0; for (float x : out) { peak = std::max(peak, std::abs(x)); uint32_t b = bits(x); for (int i = 0; i < 4; ++i) { h ^= b >> (i * 8) & 255; h *= 16777619u; } } loud += peak > 0; say(std::to_string(h) + " " + std::to_string(e.activeVoices()) + " " + std::to_string(bits(peak))); }
    else if (k == "update") { e.update(std::strtod(w[0].c_str(), nullptr)); if (field) say(std::to_string(travel.update())); }
    else if (k == "state") { auto st = e.voiceState(V(0)); say(std::to_string(st.playing) + " " + std::to_string(st.paused) + " " + std::to_string(bits(st.time))); }
    else if (k == "stop") e.stop(V(0), F(1));
    else if (k == "stopall") e.stopAll(F(0), uint32_t(I(1)));
    else if (k == "change") { VoiceParams p; if (w[1] != "-") p.volume = F(1); if (w[2] != "-") p.pan = F(2); if (w[3] != "-") p.pitch = F(3); e.setVoice(V(0), p); }
    else if (k == "hold") e.pauseVoice(V(0), I(1));
    else if (k == "seek") e.seekVoice(V(0), F(1));
    else if (k == "move") e.setVoicePosition(V(0), F(1), F(2), F(3));
    else if (k == "listen") { ListenerPose p; p.pos[0] = F(0); p.pos[1] = F(1); p.pos[2] = F(2); p.forward[0] = F(3); p.forward[1] = 0; p.forward[2] = F(4); p.hearing = F(5); e.setListener(p); }
    else if (k == "above") e.setListener(F(0), F(1), F(2), F(3));
    else if (k == "field") { field = I(0); if (field) { travel.space().box({float(v.size() % 9), 2, 9}, {1, 4, 1}, 0, "metal"); travel.finish(); } else e.setSoundField(nullptr); say(std::to_string(bits(e.soundField() ? e.soundField()->room().seconds : 0))); }
    else if (k == "audible") say(std::to_string(bits(e.audibility(e.find(w[0]), F(1), F(2), F(3)))));
    else if (k == "music") say(std::to_string(e.playMusic(w[0], F(1))) + " " + e.currentMusic());
    else if (k == "quiet") e.stopMusic(F(0));
    else if (k == "intensity") e.setMusicIntensity(F(0));
    else if (k == "gain") e.setMusicGain(F(0));
    else if (k == "master") e.setMasterVolume(F(0));
    else if (k == "volume") e.setVolume(Bus(I(0)), F(1));
    else if (k == "on") e.setBusEnabled(Bus(I(0)), I(1));
    else if (k == "mute") e.setMuted(I(0));
    else if (k == "head") e.setHeadphones(I(0));
    else if (k == "save") { std::string t = e.saveSettings(); for (char& ch : t) if (ch == '\n') ch = ';'; say(t); }
    else if (k == "settings") e.loadSettings(kept);
    else if (k == "clip") { PlayParams p; p.volume = F(0); p.pitch = F(1); p.positional = I(2); p.x = F(3); p.z = F(4); p.loop = I(5); auto id = e.playClip(clip, p, Bus::Ui, {}); v.push_back(id); say(std::to_string(id)); }
    else if (k == "feed") { PlayParams p; p.volume = F(0); p.positional = I(1); p.x = F(2); p.z = F(3); auto id = e.playFeed(feed, Bus::Voice, p, nullptr, 100, F(4)); v.push_back(id); say(std::to_string(id)); }
    else if (k == "write") { std::vector<float> x; for (int i = 0; i < I(0); ++i) x.push_back(float(wave(written++)) / 10000.f); say(std::to_string(feed->write(x.data(), x.size())) + " " + std::to_string(feed->underruns())); }
    else if (k == "swap") say(std::to_string(e.replaceSoundClips(e.find("sword"), {clip, clip})));
    else if (k == "build") { std::string err; auto m = e.buildMusic("files", Json::parse(R"({"layers": [{"file": "tone.ogg"}, {"file": "tone.ogg", "intensity": 0.5}], "loopEnd": 0.5, "bpm": 120})"), read, &err); say(std::to_string(m && e.replaceMusic("files", m, .1f)) + " " + err); }
    else if (k == "again") { std::string err; auto m = e.buildMusic("files", Json::parse(R"({"file": "lost.ogg"})"), read, &err); say(std::to_string(bool(m)) + " " + err); }
    else if (k == "seconds") say(std::to_string(bits(e.clipSeconds(e.find(w[0]), 0))));
  }
  std::fprintf(stderr, "loud %u\n", loud);
}
