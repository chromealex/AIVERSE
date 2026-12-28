#include "Synth.h"
#include <algorithm>
#include <cmath>
#include "../data/Json.h"

namespace nemi::audio {

namespace {

float num(const Json& j, float def) { return j.isNumber() ? float(j.fx().toDouble()) : def; }

bool parseLayer(const Json& j, SynthLayer& l, std::string& error) {
    if (!j.isObject()) { error = "synth layer must be an object"; return false; }
    std::string w = j.getStr("wave", "sine");
    if (w == "sine") l.wave = Wave::Sine;
    else if (w == "square") l.wave = Wave::Square;
    else if (w == "saw") l.wave = Wave::Saw;
    else if (w == "triangle") l.wave = Wave::Triangle;
    else if (w == "noise") l.wave = Wave::Noise;
    else { error = "unknown synth wave '" + w + "' (sine, square, saw, triangle, noise)"; return false; }
    const Json& f = j["freq"];
    if (f.isArray() && f.size() >= 2) { l.freqStart = num(f[0], 440); l.freqEnd = num(f[1], l.freqStart); }
    else { l.freqStart = l.freqEnd = num(f, 440); }
    l.duration = std::clamp(num(j["duration"], 0.2f), 0.001f, 10.0f);
    l.attack = std::max(0.0f, num(j["attack"], 0.005f));
    l.release = std::max(0.0f, num(j["release"], std::min(0.1f, l.duration)));
    l.volume = std::clamp(num(j["volume"], 1.0f), 0.0f, 4.0f);
    l.duty = std::clamp(num(j["duty"], 0.5f), 0.02f, 0.98f);
    const Json& v = j["vibrato"];
    if (v.isArray() && v.size() >= 2) { l.vibratoRate = num(v[0], 0); l.vibratoDepth = num(v[1], 0); }
    l.lowpass = std::max(0.0f, num(j["lowpass"], 0));
    l.crush = int(std::clamp<int64_t>(j.getInt("crush", 0), 0, 15));
    l.delay = std::clamp(num(j["delay"], 0), 0.0f, 10.0f);
    if (l.freqStart <= 0 || l.freqEnd <= 0) { error = "synth freq must be > 0"; return false; }
    return true;
}

} // namespace

bool parseSynth(const Json& j, std::vector<SynthLayer>& out, std::string& error) {
    out.clear();
    if (j.isArray()) {
        for (auto& item : j.items()) {
            SynthLayer l;
            if (!parseLayer(item, l, error)) return false;
            out.push_back(l);
        }
    } else {
        SynthLayer l;
        if (!parseLayer(j, l, error)) return false;
        out.push_back(l);
    }
    if (out.empty()) { error = "synth has no layers"; return false; }
    return true;
}

} // namespace nemi::audio
