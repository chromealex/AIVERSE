#include "engine/audio/SpeechPlayer.h"
#include "engine/data/Json.h"
#include <bit>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
using namespace nemi; using namespace nemi::audio;
std::string slurp(const std::string& p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
int main(int, char** argv) {
  std::string dir = argv[1], err; const Json bank = Json::parse(slurp(dir + "/speech_bank.json"));
  AudioEngine e; AudioConfig c; c.openDevice = false; c.sampleRate = 48000; c.maxVoices = 32; e.init(c); e.loadBank(bank, [](const std::string&, std::string&) { return false; }, &err);
  SpeechPlayer sp(e); sp.setReader([](const std::string&, std::string&) { return false; });
  auto bits = [](float x) { return std::to_string(std::bit_cast<uint32_t>(x)); };
  std::vector<VoiceId> v; std::ifstream in(dir + "/speech_script.txt"); std::string line;
  while (std::getline(in, line)) {
    const auto bar = line.find('|'); const std::string text = bar == std::string::npos ? "" : line.substr(bar + 1);
    std::istringstream s(line.substr(0, bar)); std::string k; s >> k; std::vector<std::string> w; for (std::string x; s >> x;) w.push_back(x);
    auto F = [&](size_t i) { return float(std::strtod(w[i].c_str(), nullptr)); }; auto I = [&](size_t i) { return std::atoi(w[i].c_str()); };
    auto V = [&] { return v.empty() ? kNoVoice : v[v.size() - 1 - size_t(I(0)) % v.size()]; };
    std::string out; bool say = true;
    if (k == "load") { sp.load(bank, &err); for (size_t i = 0; i < sp.warnings().size(); ++i) out += (i ? "; " : "") + sp.warnings()[i]; }
    else if (k == "say" || k == "speak") { SpeakOrder o; o.voice = w[0]; o.text = text; o.speaker = uint64_t(I(1)); o.seed = uint32_t(I(2)); o.priority = I(3); o.interrupt = I(4); o.label = "L" + w[1]; o.params.positional = I(5); o.params.x = F(6); o.params.z = F(7);
      auto id = k == "say" ? sp.say(o.voice, text, o.params, o.seed) : sp.speak(o); if (id) v.push_back(id); out = std::to_string(id); }
    else if (k == "line") { auto l = sp.line(w[0], text, uint32_t(I(1))); uint32_t h = 2166136261u; for (int16_t x : l->clip->pcm) h = (h ^ uint16_t(x)) * 16777619u;
      out = std::to_string(h) + " " + std::to_string(l->clip->pcm.size()) + " " + bits(l->clip->rms) + " " + bits(l->seconds()) + " " + std::to_string(l->utterance.phones.size()) + " " + std::to_string(l->visemes.size()) + " "; for (size_t i = 0; i < l->utterance.words.size(); ++i) out += (i ? "_" : "") + l->utterance.words[i].text; }
    else if (k == "render") { std::vector<float> b(size_t(int(48000.0 * std::strtod(w[0].c_str(), nullptr))) * 2); e.render(b.data(), int(b.size() / 2)); double q = 0; for (float x : b) q += double(x) * x; out = bits(float(std::sqrt(q / double(b.size())))); }
    else if (k == "update") { sp.update(); e.update(0.02); out = std::to_string(sp.cached()) + " " + std::to_string(sp.cacheHits()) + " " + std::to_string(sp.cacheMisses()); }
    else if (k == "state") { auto n = sp.state(V()); out = std::string(n.playing ? "1 " : "0 ") + bits(n.time) + " " + std::to_string(n.word); for (float x : n.visemes) out += " " + bits(x); }
    else if (k == "stop") { sp.stop(V(), F(1)); say = false; }
    else if (k == "who") { auto id = sp.speakerVoice(uint64_t(I(0))); if (id) v.push_back(id); out = std::to_string(id) + " " + std::to_string(sp.queued(uint64_t(I(0)))); }
    else if (k == "move") { sp.moveSpeaker(uint64_t(I(0)), F(1), 0, F(2)); say = false; }
    else if (k == "silence") { sp.silence(uint64_t(I(0)), F(1)); say = false; }
    else if (k == "captions") for (auto& c : sp.captions()) out += std::to_string(c.speaker) + " " + std::to_string(c.voice) + " " + c.label + " " + std::to_string(c.word) + " " + std::to_string(c.wordBegin) + " " + std::to_string(c.wordEnd) + " " + bits(c.time) + " " + bits(c.seconds) + "; ";
    if (say) std::printf("%s %s\n", k.c_str(), out.c_str());
  }
}
