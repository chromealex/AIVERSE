// Runs the voice chat of voice_simulate (apps/editor/fledge/voice_ops.fdg, docs/voice-chat.md) without microphone or network: a synthetic
// talker in noise through the real capture chain (HPF, denoise, VAD, AGC), Opus, the shared VoiceRelay with simulated peers and a lossy network
// with jitter into the jitter buffer of each listener.
#include "SoundGenOps.h"

#include "engine/voice/JitterBuffer.h"
#include "engine/voice/VoiceRelay.h"
#include "engine/voice/VoiceTransmitter.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <numbers>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::editor {
namespace {
namespace vc = nemi::voice;

// Synthetic voice: harmonic source with a slow pitch contour and a syllable envelope (seeded, deterministic).
struct Talker {
    double phase = 0, t = 0;
    void fill(float* x, int n, bool talking, float level) {
        for (int i = 0; i < n; ++i, t += 1.0 / vc::kVoiceSampleRate) {
            float v = 0.f;
            if (talking) {
                const double f0 = 130.0 + 30.0 * std::sin(2 * std::numbers::pi * 0.5 * t);
                phase += 2 * std::numbers::pi * f0 / vc::kVoiceSampleRate;
                for (int k = 1; k * f0 < 3500; ++k) v += float(std::sin(k * phase) / k);
                v *= level * float(0.6 + 0.4 * std::sin(2 * std::numbers::pi * 4 * t));
            }
            x[i] = v;
        }
    }
};

float rmsDb(const std::vector<float>& x, size_t from, size_t to) {
    double s = 0;
    to = std::min(to, x.size());
    if (to <= from) return -120.f;
    for (size_t i = from; i < to; ++i) s += double(x[i]) * x[i];
    return float(10.0 * std::log10(std::max(1e-12, s / double(to - from))));
}

std::vector<int16_t> pcm16(const std::vector<float>& x) {
    std::vector<int16_t> o(x.size());
    for (size_t i = 0; i < x.size(); ++i) o[i] = int16_t(std::lround(std::clamp(x[i], -1.f, 1.f) * 32767.f));
    return o;
}

uint8_t channelOf(const std::string& c) {
    if (c == "all") return uint8_t(vc::VoiceChannel::All);
    if (c == "proximity") return uint8_t(vc::VoiceChannel::Proximity);
    return uint8_t(vc::VoiceChannel::Team);
}

Json simulate(const Json& p) {
    const auto amount = [&p](const char* key) { return p[key].toDouble(); };
    const double seconds = amount("seconds"), loss = amount("lossPercent");
    const float noiseDb = float(amount("noiseDb"));
    const int jitterMs = int(p.getInt("jitterMs", 0)), latencyMs = int(p.getInt("latencyMs", 0));
    vc::TransmitterSettings ts;
    ts.mode = vc::TalkMode::OpenMic;
    ts.channel = channelOf(p.getStr("channel"));
    ts.capture.denoise = p.getBool("denoise");
    if (p.has("denoiseDb")) ts.capture.denoiseDb = float(amount("denoiseDb"));
    if (p.has("bitrate")) ts.encoder.bitrate = int(p.getInt("bitrate", 0));
    vc::RelaySettings rs;
    if (p.has("proximityRadius")) rs.proximityRadius = float(amount("proximityRadius"));
    rs.maxPacketsPerSec = 200;   // the simulation is not a flood test
    vc::VoiceRelay relay(rs);
    struct Peer { uint32_t id; uint8_t team; float x, y, z; }; // the speaker has the id 1
    std::vector<Peer> peers;
    for (const Json& e : p["peers"].items())
        peers.push_back({uint32_t(peers.size() + 2), uint8_t(e.getInt("team", 1)), float(e["x"].toDouble(0)), float(e["y"].toDouble(0)), float(e["z"].toDouble(0))});
    const uint8_t speakerTeam = uint8_t(p.getInt("speakerTeam", 1));
    relay.addMember(1, 1, speakerTeam);
    relay.setPose(1, 0, 0, 0);
    for (const auto& pr : peers) { relay.addMember(pr.id, 1, pr.team); relay.setPose(pr.id, pr.x, pr.y, pr.z); }

    vc::VoiceTransmitter tx(1, ts);
    std::map<uint32_t, vc::JitterBuffer> jb;
    std::map<uint32_t, std::vector<float>> heardAudio;
    std::map<uint32_t, int> speechFrames;
    struct InFlight { uint64_t at; uint32_t to; std::vector<uint8_t> bytes; };
    std::vector<InFlight> net;
    std::mt19937 rng(uint32_t(p.getInt("seed", 0)));
    std::uniform_real_distribution<double> uni(0.0, 1.0);
    std::normal_distribution<float> gauss(0.f, 1.f);
    const float noiseAmp = std::pow(10.f, noiseDb / 20.f);
    Talker talker;
    const int frames = int(seconds * 50.0);
    std::vector<float> mic, processed;
    std::vector<float> frame(vc::kVoiceFrameSamples), out(vc::kVoiceFrameSamples);
    std::vector<std::vector<uint8_t>> packets;
    uint64_t bytesSent = 0;
    int framesSent = 0, routed = 0;
    for (int f = 0; f < frames; ++f) {
        const double t = f / 50.0;
        const bool talking = t >= 1.0 && std::fmod(t - 1.0, 1.8) < 1.2;
        talker.fill(frame.data(), int(frame.size()), talking, 0.12f);
        for (auto& v : frame) v += noiseAmp * 1.7320508f * gauss(rng) * 0.577f;
        mic.insert(mic.end(), frame.begin(), frame.end());
        packets.clear();
        tx.process(frame, packets);
        processed.insert(processed.end(), frame.begin(), frame.end());
        const uint64_t now = uint64_t(f) * 20;
        for (const auto& pk : packets) {
            if (pk.size() > 12) { bytesSent += pk.size() - 12; ++framesSent; }
            relay.route(1, pk, now, [&](uint32_t l, std::span<const uint8_t> b) {
                ++routed;
                if (uni(rng) * 100.0 < loss) return;
                const uint64_t at = now + uint64_t(latencyMs) + uint64_t(uni(rng) * jitterMs);
                net.push_back({at, l, std::vector<uint8_t>(b.begin(), b.end())});
            });
        }
        for (auto it = net.begin(); it != net.end();) {
            if (it->at <= now) {
                if (auto vp = vc::decodeVoicePacket(it->bytes.data(), it->bytes.size())) jb[it->to].push(*vp, it->at);
                it = net.erase(it);
            } else ++it;
        }
        for (const auto& pr : peers) {
            auto& b = jb[pr.id];
            const auto kind = b.pull(out);
            if (kind == vc::FrameKind::Decoded || kind == vc::FrameKind::Fec) ++speechFrames[pr.id];
            auto& a = heardAudio[pr.id];
            a.insert(a.end(), out.begin(), out.end());
        }
    }
    // Noise reduction: first second is noise only (the suppressor converges in the first half).
    const size_t s0 = vc::kVoiceSampleRate / 2, s1 = vc::kVoiceSampleRate;
    const float before = rmsDb(mic, s0, s1), after = rmsDb(processed, s0, s1);
    Json r = Json::object(), heard = Json::array(), list = Json::array();
    for (uint32_t id : relay.listeners(1, ts.channel)) heard.push(Json::number(int64_t(id)));
    for (const auto& pr : peers) {
        const auto& st = jb[pr.id].stats();
        Json o = Json::object();
        o.set("distance", exactNumber(std::sqrt(pr.x * pr.x + pr.y * pr.y + pr.z * pr.z)));
        const std::pair<const char*, int64_t> counts[] = {{"framesHeard", speechFrames[pr.id]}, {"decoded", int64_t(st.decoded)}, {"fec", int64_t(st.fec)},
            {"concealed", int64_t(st.concealed)}, {"bufferFrames", int64_t(st.targetFrames)}};
        for (const auto& [key, value] : counts) o.set(key, Json::number(value));
        o.set("jitterMs", exactNumber(st.jitterMs));
        list.push(std::move(o));
    }
    r.set("frames", Json::number(int64_t(framesSent)));
    r.set("bytes", Json::number(int64_t(bytesSent)));
    r.set("before", exactNumber(before));
    r.set("after", exactNumber(after));
    r.set("heard", std::move(heard));
    r.set("listeners", std::move(list));
    if (p.getBool("audio")) {
        const auto wav = [](const std::vector<float>& x) { return Json::string(wavBase64(pcm16(x), 1, vc::kVoiceSampleRate)); };
        Json kept = Json::object();
        kept.set("micWav_base64", wav(mic));
        kept.set("sentWav_base64", wav(processed));
        if (!peers.empty()) kept.set("heardWav_base64", wav(heardAudio[peers.front().id]));
        r.set("kept", std::move(kept));
    }
    return r;
}
} // namespace

std::optional<Json> voiceAnswer(const std::string& what, const Json& with) {
    if (what != "voice.run") return {};
    return simulate(with);
}

} // namespace nemi::editor
