// VOICE stage V3: client sessions end to end. Capture source -> VoiceChat -> (direct link | real lobby server over
// loopback) -> VoiceChat -> frame sink / offline AudioEngine mix; InputFlow push-to-talk, mute and channel actions;
// 3D placement of proximity voices; settings round trip. Headless: no audio device, no microphone.
#include "engine/audio/Audio.h"
#include "engine/net/server/Server.h"
#include "engine/platform/Microphone.h"
#include "voice/VoiceChat.h"
#include "voice/VoiceChatInput.h"
#include "voice/VoiceNetLink.h"

#include <cmath>
#include <cstdio>
#include <deque>
#include <map>
#include <numbers>
#include <random>

using namespace aiverse;
using namespace aiverse::voice;
namespace in = aiverse::lib::gameplay::inputflow;

namespace {
int g_failed = 0;
#define CHECK(cond)                                                                       \
    do {                                                                                  \
        if (!(cond)) { ++g_failed; std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); } \
    } while (0)

constexpr int F = kVoiceFrameSamples;

// Harmonic "voice" at about -20 dBFS with a 4 Hz syllable envelope, plus faint noise.
struct Talker {
    double phase = 0, t = 0;
    std::mt19937 rng{5};
    std::normal_distribution<float> g{0.f, 1.f};
    void fill(float* x, int n, bool talking) {
        for (int i = 0; i < n; ++i, t += 1.0 / kVoiceSampleRate) {
            float v = 0.f;
            if (talking) {
                const double f0 = 130.0 + 30.0 * std::sin(2 * std::numbers::pi * 0.5 * t);
                phase += 2 * std::numbers::pi * f0 / kVoiceSampleRate;
                for (int k = 1; k * f0 < 3500; ++k) v += float(std::sin(k * phase) / k);
                v *= 0.12f * float(0.6 + 0.4 * std::sin(2 * std::numbers::pi * 4 * t));
            }
            x[i] = v + 0.0005f * g(rng);
        }
    }
};

// A direct "relay": packets of A reach B with A's id written in (as the server does).
struct Pipe {
    std::deque<std::vector<uint8_t>> q;
    uint32_t speaker = 0;
    VoiceLink sender() {
        VoiceLink l;
        l.send = [this](const std::vector<uint8_t>& b) {
            auto c = b;
            for (int i = 0; i < 4; ++i) c[2 + size_t(i)] = uint8_t(speaker >> (8 * i));
            q.push_back(std::move(c));
            return true;
        };
        l.recv = [](std::vector<uint8_t>&) { return false; };
        return l;
    }
    VoiceLink receiver() {
        VoiceLink l;
        l.send = [](const std::vector<uint8_t>&) { return true; };
        l.recv = [this](std::vector<uint8_t>& b) { if (q.empty()) return false; b = std::move(q.front()); q.pop_front(); return true; };
        return l;
    }
};

void testHeadlessOpenMic() {
    Pipe pipe; pipe.speaker = 7;
    VoiceChatSettings sa; sa.mode = TalkMode::OpenMic; sa.channel = uint8_t(VoiceChannel::All);
    VoiceChat a(nullptr, pipe.sender(), sa, 7);
    VoiceChat b(nullptr, pipe.receiver(), {}, 9);
    a.capture().openSource();
    std::map<uint32_t, int> frames;
    double energy = 0;
    b.setFrameSink([&](uint32_t id, std::span<const float> f) { ++frames[id]; for (float v : f) energy += double(v) * v; });
    Talker talker;
    std::vector<float> chunk(480);
    uint64_t now = 0;
    bool sawSpeaking = false;
    // 1 s silence, 3 s talking, 1 s silence; 10 ms updates.
    for (int step = 0; step < 500; ++step, now += 10) {
        talker.fill(chunk.data(), 480, step >= 100 && step < 400);
        a.capture().push(chunk.data(), chunk.size());
        a.update(0.01, now);
        b.update(0.01, now);
        for (auto& s : b.speakers()) sawSpeaking |= s.id == 7 && s.speaking;
    }
    std::printf("open mic: A captured %llu frames, sent %llu packets; B decoded %d frames from speaker 7, rms %.4f\n",
                (unsigned long long)a.stats().framesCaptured, (unsigned long long)a.stats().packetsSent, frames[7],
                std::sqrt(energy / std::max(1, frames[7] * F)));
    CHECK(a.stats().framesCaptured >= 245);
    CHECK(a.stats().packetsSent >= 130 && a.stats().packetsSent <= 175);   // ~150 talk frames + end marker, not the silence
    CHECK(frames[7] >= 130);
    CHECK(sawSpeaking);
    CHECK(b.speakers().size() == 1 && !b.speakers()[0].speaking);          // quiet again at the end
}

void testInputFlowPushToTalk() {
    Pipe pipe; pipe.speaker = 3;
    VoiceChat a(nullptr, pipe.sender(), {}, 3);   // PushToTalk by default
    a.capture().openSource();
    in::InputFlow flow;
    CHECK(installVoiceChatInput(flow));
    CHECK(activateVoiceChatInput(flow));
    VoiceChatInput input;
    Talker talker;
    std::vector<float> chunk(960);
    uint64_t now = 0;
    auto frame = [&](bool talk) {
        talker.fill(chunk.data(), 960, talk);
        a.capture().push(chunk.data(), chunk.size());
        const auto events = flow.update(0.02f);
        input.apply(flow, events, a);
        a.update(0.02, now);
        now += 20;
    };
    for (int i = 0; i < 20; ++i) frame(true);
    CHECK(pipe.q.empty());                        // talking without the key sends nothing
    flow.setControl({in::Device::Keyboard, int(platform::Key::V), 0}, 1.f);
    for (int i = 0; i < 25; ++i) frame(true);
    const size_t held = pipe.q.size();
    CHECK(held >= 20 && a.talking());
    flow.cancelAll();                             // focus lost: the action is canceled, push-to-talk released
    frame(true);
    frame(true);
    CHECK(!a.talking());
    const auto last = decodeVoicePacket(pipe.q.back().data(), pipe.q.back().size());
    CHECK(last && (last->flags & VoiceFlagEndOfTalk));
    // A gamepad binding drives the same action.
    pipe.q.clear();
    flow.setControl({in::Device::GamepadButton, int(platform::PadButton::Down), 0}, 1.f);
    for (int i = 0; i < 5; ++i) frame(true);
    CHECK(a.talking() && !pipe.q.empty());
    flow.setControl({in::Device::GamepadButton, int(platform::PadButton::Down), 0}, 0.f);
    frame(false);
    // Mute toggle and channel cycling are triggered actions.
    auto tap = [&](platform::Key k) {
        flow.setControl({in::Device::Keyboard, int(k), 0}, 1.f); frame(false);
        flow.setControl({in::Device::Keyboard, int(k), 0}, 0.f); frame(false);
    };
    tap(platform::Key::F7);
    CHECK(a.mode() == TalkMode::Muted);
    tap(platform::Key::F7);
    CHECK(a.mode() == TalkMode::PushToTalk);
    CHECK(a.channel() == uint8_t(VoiceChannel::Team));
    tap(platform::Key::F8);
    CHECK(a.channel() == uint8_t(VoiceChannel::All));
    tap(platform::Key::F8);
    CHECK(a.channel() == uint8_t(VoiceChannel::Proximity));
    tap(platform::Key::F8);
    CHECK(a.channel() == uint8_t(VoiceChannel::Team));
    // Rebinding: PTT moved to B.
    std::printf("input: PTT sent %zu packets while held; focus loss released it with an end marker; mute/channel actions OK\n", held);
}

// Mixes `seconds` of the offline engine and returns (left, right) energy.
std::pair<double, double> mix(audio::AudioEngine& eng, VoiceChat& b, Pipe& pipe, VoiceChat& a, Talker& talker, double seconds, uint64_t& now) {
    std::vector<float> chunk(480), out(480 * 2);
    double el = 0, er = 0;
    for (int step = 0; step < int(seconds * 100); ++step, now += 10) {
        talker.fill(chunk.data(), 480, true);
        a.capture().push(chunk.data(), chunk.size());
        a.update(0.01, now);
        b.update(0.01, now);
        eng.update(0.01);
        eng.render(out.data(), 480);
        for (int i = 0; i < 480; ++i) { el += double(out[size_t(2 * i)]) * out[size_t(2 * i)]; er += double(out[size_t(2 * i + 1)]) * out[size_t(2 * i + 1)]; }
    }
    (void)pipe;
    return {el, er};
}

void testEngineProximity() {
    audio::AudioEngine eng;
    audio::AudioConfig cfg; cfg.openDevice = false; cfg.sampleRate = 48000; cfg.reverb = false;
    eng.init(cfg);
    audio::ListenerPose lp;   // at the origin, looking down -z, right = +x
    eng.setListener(lp);
    Pipe pipe; pipe.speaker = 5;
    VoiceChatSettings sa; sa.mode = TalkMode::OpenMic; sa.channel = uint8_t(VoiceChannel::Proximity);
    VoiceChat a(nullptr, pipe.sender(), sa, 5);
    a.capture().openSource();
    VoiceChat b(&eng, pipe.receiver(), {}, 6);
    b.setSpeakerPosition(5, 6.f, 0.f, 0.f);       // to the right, 6 m
    Talker talker;
    uint64_t now = 0;
    mix(eng, b, pipe, a, talker, 0.6, now);       // VAD attack, jitter buffer fill
    auto [l, r] = mix(eng, b, pipe, a, talker, 1.0, now);
    std::printf("proximity: speaker at +x -> left %.3f right %.3f (ratio %.1f)\n", l, r, r / std::max(l, 1e-12));
    CHECK(r > 0.01 && r > 2.0 * l);
    CHECK(b.speakers().size() == 1 && b.speakers()[0].positional && b.speakers()[0].speaking);
    // Far beyond proximityMax: silent.
    b.setSpeakerPosition(5, 200.f, 0.f, 0.f);
    auto [l2, r2] = mix(eng, b, pipe, a, talker, 0.5, now);
    std::printf("proximity: speaker at 200 m -> left %.5f right %.5f\n", l2, r2);
    CHECK(r2 < r * 0.01);
    // Team channel: 2D, centred.
    a.setChannel(uint8_t(VoiceChannel::Team));
    talker.t += 0; // keep talking; the talk spurt continues, so the voice keeps its mode until it goes idle
    VoiceChat c(&eng, pipe.receiver(), {}, 6);    // a fresh listener session starts its voice in Team mode
    std::vector<float> chunk(480), out(960);
    double cl = 0, cr = 0;
    for (int step = 0; step < 100; ++step, now += 10) {
        talker.fill(chunk.data(), 480, true);
        a.capture().push(chunk.data(), chunk.size());
        a.update(0.01, now);
        c.update(0.01, now);
        eng.update(0.01);
        eng.render(out.data(), 480);
        if (step > 40) for (int i = 0; i < 480; ++i) { cl += double(out[size_t(2 * i)]) * out[size_t(2 * i)]; cr += double(out[size_t(2 * i + 1)]) * out[size_t(2 * i + 1)]; }
    }
    std::printf("team channel: left %.3f right %.3f\n", cl, cr);
    CHECK(cl > 0.01 && std::fabs(cl - cr) < 0.05 * (cl + cr));
    // Local mute: nothing more is decoded for that speaker.
    c.setMuted(5, true);
    const auto before = c.speakers()[0].net.decoded;
    for (int step = 0; step < 30; ++step, now += 10) {
        talker.fill(chunk.data(), 480, true);
        a.capture().push(chunk.data(), chunk.size());
        a.update(0.01, now);
        c.update(0.01, now);
    }
    CHECK(c.speakers()[0].muted && c.speakers()[0].net.decoded == before);
    eng.shutdown();
}

void testSettings() {
    Pipe p;
    VoiceChatSettings s; s.mode = TalkMode::OpenMic; s.channel = 2; s.outputVolume = 0.75f; s.capture.denoiseDb = 18; s.inputDevice = "USB Mic";
    s.speakerVolume[12] = 1.5f; s.muted = {4, 9};
    VoiceChat a(nullptr, p.receiver(), s);
    const std::string text = a.saveSettings();
    VoiceChat b(nullptr, p.receiver());
    CHECK(b.loadSettings(text));
    const auto& t = b.settings();
    CHECK(t.mode == TalkMode::OpenMic && t.channel == 2 && std::fabs(t.outputVolume - 0.75f) < 1e-6f && t.capture.denoiseDb == 18.f);
    CHECK(t.inputDevice == "USB Mic" && std::fabs(t.speakerVolume.at(12) - 1.5f) < 1e-6f && t.muted == std::set<uint32_t>({4, 9}));
    CHECK(b.saveSettings() == text);
    CHECK(!b.loadSettings("not json"));
    CHECK(b.loadSettings(R"({"speakerVolume": {"x": 50}, "volume": 999})") && b.settings().speakerVolume.empty() && b.settings().outputVolume == 2.f);
    std::printf("settings: %s\n", text.c_str());
}

void testThroughServer() {
    net::ServerConfig cfg; cfg.udpPort = 0; cfg.wsPort = 0; cfg.log = false; cfg.voice = true;
    net::Server srv(cfg);
    auto join = [&](uint64_t key) {
        auto [c, s] = net::makeLoopbackPair({20, 10, key, true, 5});
        srv.addConnection(std::move(s));
        return std::make_unique<net::NetClient>(std::move(c), net::ClientIdentity{"P" + std::to_string(key), "com.aiverse.voicetest", key});
    };
    auto na = join(1), nb = join(2);
    uint64_t now = 1000;
    auto pump = [&](int steps) { for (int i = 0; i < steps; ++i, now += 10) { srv.update(now); na->update(now); nb->update(now); na->takeEvents(); nb->takeEvents(); } };
    pump(20);
    net::MapInfo map{"maps/a.json", "A", 1, {1, 1}};
    na->createRoom("r", map);
    pump(10);
    nb->refreshRooms();
    pump(10);
    if (nb->rooms().empty()) { CHECK(false); return; }
    nb->joinRoom(nb->rooms()[0].id, 1);
    pump(20);
    VoiceChatSettings sa; sa.mode = TalkMode::OpenMic;
    VoiceChat a(nullptr, voiceLinkFor(*na), sa, na->clientId());
    VoiceChat b(nullptr, voiceLinkFor(*nb), {}, nb->clientId());
    a.capture().openSource();
    int got = 0;
    uint32_t from = 0;
    b.setFrameSink([&](uint32_t id, std::span<const float>) { ++got; from = id; });
    Talker talker;
    std::vector<float> chunk(480);
    for (int step = 0; step < 300; ++step, now += 10) {
        talker.fill(chunk.data(), 480, step > 20);
        a.capture().push(chunk.data(), chunk.size());
        srv.update(now);
        na->update(now); nb->update(now);
        na->takeEvents(); nb->takeEvents();
        a.update(0.01, now);
        b.update(0.01, now);
    }
    std::printf("through the server (5%% datagram loss, 20+-10 ms): B decoded %d frames from client %u (A is %u); relay forwarded %llu\n",
                got, from, na->clientId(), (unsigned long long)srv.voiceRelay().stats().forwarded);
    CHECK(got >= 120 && from == na->clientId());
    // Local mute reaches the relay: forwarding stops.
    b.setMuted(na->clientId(), true);
    pump(5);
    const auto fwd = srv.voiceRelay().stats().forwarded;
    for (int step = 0; step < 50; ++step, now += 10) {
        talker.fill(chunk.data(), 480, true);
        a.capture().push(chunk.data(), chunk.size());
        srv.update(now); na->update(now); nb->update(now); na->takeEvents(); nb->takeEvents();
        a.update(0.01, now); b.update(0.01, now);
    }
    CHECK(srv.voiceRelay().stats().forwarded == fwd);
}
} // namespace

void testMicrophonePermission() {
    namespace mic = platform::microphone;
    // Desktop Linux / Windows: no app-level permission; request() is harmless.
    mic::request();
    CHECK(mic::permission() == mic::Permission::Granted);
    CHECK(std::string(mic::permissionName(mic::Permission::Denied)) == "denied");
}

int main() {
    testMicrophonePermission();
    testHeadlessOpenMic();
    testInputFlowPushToTalk();
    testEngineProximity();
    testSettings();
    testThroughServer();
    if (g_failed) { std::printf("voice_chat: %d check(s) failed\n", g_failed); return 1; }
    std::printf("voice_chat: all checks passed\n");
    return 0;
}
