#include "engine/audio/speech/NeuralVoice.h"
#include <bit>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <cstring>
using namespace nemi::audio::speech;
std::string slurp(const std::string& p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
int main(int, char** v) {
  uint32_t h = 2166136261u; auto add = [&](float x) { h = (h ^ std::bit_cast<uint32_t>(x)) * 16777619u; };
  std::vector<float> style(256 * 40); for (size_t i = 0; i < style.size(); ++i) style[i] = float(i / 256) * 0.001f;
  for (const char* name : {"toy_piper", "toy_kokoro"}) {
    const std::string f = std::string(v[1]) + "/" + name + ".onnx", b = slurp(f), c = slurp(f + ".json"); std::string err;
    NeuralVoice n; NeuralVoiceOptions o; o.maxIds = 48; o.seed = 5; if (!n.load({(const uint8_t*)b.data(), b.size()}, c, err, o)) { std::printf("%s\n", err.c_str()); return 1; }
    int k = 0;
    for (const char* t : {"Здравствуй, путник.", "Дорога на север закрыта. Иди домой, пока не стемнело, и жди.", "Hello there, the gate is closed.", "ok", "Мне 12 лет"}) {
      Voice a; a.rate = 0.8f + 0.2f * float(k); a.volume = 0.5f; SpeechAudio out;
      if (!n.speak(t, a, {}, k, out, err, style)) { std::printf("%s\n", err.c_str()); return 1; }
      for (float x : out.pcm) add(x); for (auto& p : out.utterance.phones) { add(p.start); add(p.duration); } for (auto& w : out.utterance.words) { add(w.start); add(w.end); } for (auto& m : out.visemes) add(m.time); add(out.seconds());
      std::printf("%zu %zu %u aligned %d missing", out.pcm.size(), out.utterance.phones.size(), h, n.aligned()); for (auto& m : n.missingSymbols()) std::printf(" %s", m.c_str()); std::printf("\n"); ++k;
    }
  }
}
