#include "SoundDescribe.h"
#include "../../data/Json.h"

namespace nemi::audio::gen {

Json synthToJson(const std::vector<SynthLayer>& layers) {
    static const char* kWaves[] = {"sine", "square", "saw", "triangle", "noise"};
    Json arr = Json::array();
    for (const auto& l : layers) {
        Json o = Json::object();
        o.set("wave", Json::string(kWaves[size_t(l.wave)]));
        if (l.freqStart == l.freqEnd) o.set("freq", Json::number(double(l.freqStart), 2));
        else { Json f = Json::array(); f.push(Json::number(double(l.freqStart), 2)); f.push(Json::number(double(l.freqEnd), 2)); o.set("freq", std::move(f)); }
        o.set("duration", Json::number(double(l.duration), 4));
        o.set("attack", Json::number(double(l.attack), 4));
        o.set("release", Json::number(double(l.release), 4));
        o.set("volume", Json::number(double(l.volume), 3));
        if (l.wave == Wave::Square && l.duty != 0.5f) o.set("duty", Json::number(double(l.duty), 3));
        if (l.vibratoRate > 0) { Json v = Json::array(); v.push(Json::number(double(l.vibratoRate), 3)); v.push(Json::number(double(l.vibratoDepth), 4)); o.set("vibrato", std::move(v)); }
        if (l.lowpass > 0) o.set("lowpass", Json::number(double(l.lowpass), 1));
        if (l.crush > 0) o.set("crush", Json::number(int64_t(l.crush)));
        if (l.delay > 0) o.set("delay", Json::number(double(l.delay), 4));
        arr.push(std::move(o));
    }
    return arr;
}

} // namespace nemi::audio::gen
