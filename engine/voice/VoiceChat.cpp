// The session is Fledge (engine/fledge/voice_chat.fdg). Here are the microphone, the link to the relay, the mixer and the settings file.
#include "VoiceChat.h"

#include "engine/fledge/Call.h"
#include "engine/fledge/HeldObject.h"
#include "engine/voice/fledge/VoiceSetup.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>

namespace nemi::voice {
using fledge::HeldObject;
using fledge::sameLayout;
using namespace nemi::fledge::detail;

namespace {
int32_t percent(float x) { return int32_t(std::lround(x * 100)); }

// The numbers of ChatSetup in voice_chat.fdg.
std::array<float, 16> setupOf(const VoiceChatSettings& s) {
    std::array<float, 16> all{};
    std::ranges::copy(talkSetup(s.mode, s.channel, s.capture, s.encoder), all.begin());
    std::ranges::copy(std::array{s.outputVolume, s.duckGame, s.proximityMin, s.proximityMax}, all.begin() + 12);
    return all;
}

using Tell = void (*)(void*, fl_arr_ChatSetup, fl_arr_ChatGain, fl_arr_long, fl_arr_ChatSpeaker);
} // namespace

struct VoiceChat::Object : HeldObject<fl_fn_ChatOp_long_f64_bool_ptr__long> {
    using HeldObject::HeldObject;
    int64_t operator()(ChatOp op, int64_t x = 0, double by = 0, bool on = false, float* p = nullptr) const { return call(op, x, by, on, static_cast<void*>(p)); }

    // What the object shows at LOOK and SPEAKERS.
    fl_arr_ChatSetup setup{};
    fl_arr_ChatGain gains{};
    fl_arr_long muted{};
    fl_arr_ChatSpeaker speakers{};
    const Object& look(ChatOp op) { (*this)(op); return *this; }
};

VoiceChat::VoiceChat(audio::AudioEngine* engine, VoiceLink link, VoiceChatSettings s, uint32_t localId)
    : engine_(engine), link_(std::move(link)), inputDevice_(s.inputDevice) {
    object_ = std::make_unique<Object>(65536, [&] {
        const auto ask = [](void* self, ChatAsk what, int64_t x, void* p) -> int64_t {
            const InMemory outside(nullptr);   // what the host calls may use Fledge too
            return static_cast<VoiceChat*>(self)->ask(what, x, p);
        };
        const Tell tell = [](void* self, fl_arr_ChatSetup setup, fl_arr_ChatGain gains, fl_arr_long muted, fl_arr_ChatSpeaker speakers) {
            Object& o = *static_cast<VoiceChat*>(self)->object_;
            o.setup = setup;
            o.gains = gains;
            o.muted = muted;
            o.speakers = speakers;
        };
        return nemi_fdg_voice_chat({opusCodec(), nullptr}, {ask, this}, {tell, this}, sameLayout<fl_arr_ChatNow>(now_), view(setupOf(s)), localId, engine != nullptr);
    });
    all(s);
}

VoiceChat::~VoiceChat() {
    (*object_)(ChatOp_CLOSE);
    capture_.close();
}

std::shared_ptr<audio::PcmFeed>& VoiceChat::feed(uint32_t speaker) {
    auto& f = feeds_[speaker];
    if (!f) f = std::make_shared<audio::PcmFeed>(kVoiceSampleRate, 8192);
    return f;
}

int64_t VoiceChat::ask(int what, int64_t x, void* p) {
    const auto* numbers = static_cast<const float*>(p);
    const auto who = uint32_t(x);
    switch (what) {
    case ChatAsk_MIC: return capture_.ok();
    case ChatAsk_LISTEN: return int64_t(capture_.read(static_cast<float*>(p), size_t(x)));
    case ChatAsk_SEND: {
        const auto* bytes = static_cast<const uint8_t*>(p);
        packet_.assign(bytes, bytes + x);
        return link_.send && link_.send(packet_);
    }
    case ChatAsk_RECEIVE:
        if (!link_.recv || !link_.recv(packet_)) return -1;
        std::copy_n(packet_.data(), std::min(packet_.size(), size_t(x)), static_cast<uint8_t*>(p));
        return int64_t(packet_.size());
    case ChatAsk_STORED: return int64_t(feed(who)->available());
    case ChatAsk_FEED: return int64_t(feed(who)->write(numbers, size_t(kVoiceFrameSamples)));
    case ChatAsk_HEARD: if (sink_) sink_(who, {numbers, size_t(kVoiceFrameSamples)}); break;
    case ChatAsk_START: return start(who, numbers);
    case ChatAsk_STOP: engine_->stop(who, 0.05f); break;
    case ChatAsk_VOLUME: {
        audio::VoiceParams v;
        v.volume = numbers[0];
        engine_->setVoice(who, v);
        break;
    }
    case ChatAsk_MOVE: engine_->setVoicePosition(who, numbers[0], numbers[1], numbers[2]); break;
    case ChatAsk_QUIET:
    case ChatAsk_AUDIBLE: if (link_.control.mute) link_.control.mute(who, what == ChatAsk_QUIET); break;
    case ChatAsk_BLOCKED:
    case ChatAsk_UNBLOCKED: if (link_.control.block) link_.control.block(who, what == ChatAsk_BLOCKED); break;
    case ChatAsk_TO_ONE: if (link_.control.whisper) link_.control.whisper(who); break;
    case ChatAsk_STANDS: if (link_.control.pose) link_.control.pose(numbers[0], numbers[1], numbers[2]); break;
    default: break;
    }
    return 0;
}

// `how`: the numbers of START in voice_chat.fdg.
int64_t VoiceChat::start(uint32_t speaker, const float* how) {
    audio::PlayParams p;
    p.volume = how[0];
    p.positional = how[1] != 0.f;
    if (p.positional) { p.x = how[2]; p.y = how[3]; p.z = how[4]; }
    audio::DistanceDef d;
    d.model = audio::Rolloff::Linear;
    d.minDistance = how[5];
    d.maxDistance = how[6];
    d.reverb = 0.5f;
    feed(speaker)->drain();
    return engine_->playFeed(feed(speaker), audio::Bus::Voice, p, p.positional ? &d : nullptr, 100, how[7]);
}

bool VoiceChat::startCapture(bool nullBackend) {
    (*object_)(ChatOp_FRESH);
    return capture_.open({.sampleRate = kVoiceSampleRate, .device = inputDevice_, .nullBackend = nullBackend});
}

void VoiceChat::stopCapture() { capture_.close(); (*object_)(ChatOp_FRESH); }
void VoiceChat::setTalkHeld(bool held) { (*object_)(ChatOp_HOLD, 0, 0, held); }
void VoiceChat::setMode(TalkMode m) { (*object_)(ChatOp_MODE, int(m)); }
void VoiceChat::setChannel(uint8_t c) { (*object_)(ChatOp_CHANNEL, c); }
void VoiceChat::setWhisperTarget(uint32_t target) { (*object_)(ChatOp_ONLY_TO, target); }
void VoiceChat::setLocalId(uint32_t id) { (*object_)(ChatOp_OWN, id); }
void VoiceChat::setSpeakerPosition(uint32_t id, float x, float y, float z) {
    std::array at{x, y, z};
    (*object_)(ChatOp_PLACE, id, 0, false, at.data());
}
void VoiceChat::clearSpeakerPosition(uint32_t id) { (*object_)(ChatOp_NO_PLACE, id); }
void VoiceChat::setListenerPose(float x, float y, float z) {
    std::array at{x, y, z};
    (*object_)(ChatOp_POSE, 0, 0, false, at.data());
}
void VoiceChat::setMuted(uint32_t id, bool muted) { (*object_)(ChatOp_MUTE, id, 0, muted); }
void VoiceChat::setBlocked(uint32_t id, bool blocked) { (*object_)(ChatOp_BLOCK, id, 0, blocked); }
void VoiceChat::setSpeakerVolume(uint32_t id, float v) { (*object_)(ChatOp_GAIN, id, v); }
void VoiceChat::setOutputVolume(float v) { (*object_)(ChatOp_OUTPUT, 0, v); }
void VoiceChat::update(double dt, uint64_t nowMs) { (*object_)(ChatOp_UPDATE, int64_t(nowMs), dt); }

void VoiceChat::setPaused(bool paused) {
    capture_.setPaused(paused);
    (*object_)(ChatOp_PAUSE, 0, 0, paused);
}

void VoiceChat::all(const VoiceChatSettings& s) {
    const Object& to = *object_;
    auto setup = setupOf(s);
    to(ChatOp_SET_CHAT, 0, 0, false, setup.data());
    for (const auto& [id, gain] : s.speakerVolume) to(ChatOp_ADD_GAIN, id, gain);
    for (const uint32_t id : s.muted) to(ChatOp_ADD_MUTED, id);
    to(ChatOp_START_CHAT);
}

void VoiceChat::apply(const VoiceChatSettings& s) {
    const bool deviceChanged = s.inputDevice != inputDevice_;
    inputDevice_ = s.inputDevice;
    if (deviceChanged && capture_.isDevice()) startCapture();
    all(s);
}

VoiceChatSettings VoiceChat::settings() const {
    const Object& now = object_->look(ChatOp_LOOK);
    const ChatSetup& c = *now.setup.ptr;
    VoiceChatSettings s;
    s.mode = TalkMode(c.talk.mode);
    s.channel = uint8_t(c.talk.channel);
    s.capture = {c.talk.high_pass, c.talk.denoise, c.talk.quieter, c.talk.loudness, c.talk.above};
    s.encoder = {c.talk.bits, c.talk.effort, c.talk.loss, c.talk.repair, c.talk.pauses};
    s.inputDevice = inputDevice_;
    s.outputVolume = c.volume;
    s.duckGame = c.duck;
    s.proximityMin = c.full;
    s.proximityMax = c.silent;
    for (int64_t i = 0; i < now.gains.len; ++i) s.speakerVolume[uint32_t(now.gains.ptr[i].id)] = now.gains.ptr[i].gain;
    for (int64_t i = 0; i < now.muted.len; ++i) s.muted.insert(uint32_t(now.muted.ptr[i]));
    return s;
}

std::vector<SpeakerInfo> VoiceChat::speakers() const {
    const auto all = object_->look(ChatOp_SPEAKERS).speakers;
    std::vector<SpeakerInfo> out;
    for (ChatSpeaker& s : std::span(all.ptr, size_t(all.len)))
        out.push_back({s.id, s.speaking, s.level, uint8_t(s.channel), s.muted, s.volume, s.placed, std::bit_cast<JitterStats>(s.net)});
    return out;
}

// The text is written and read by engine/fledge/voice_settings.fdg. It holds whole numbers (percent, dB), the same on every system.
std::string VoiceChat::saveSettings() const {
    const VoiceChatSettings now = settings();
    const ChatSettings s{.mode = int32_t(now.mode),
                         .channel = now.channel,
                         .volume = percent(now.outputVolume),
                         .denoise_db = int32_t(std::lround(now.capture.denoiseDb)),
                         .sensitivity = int32_t(std::lround(now.capture.vadThresholdDb)),
                         .bitrate = now.encoder.bitrate,
                         .duck = percent(now.duckGame),
                         .denoise = now.capture.denoise,
                         .loudness = now.capture.agc};
    std::vector<ChatVolume> volumes;
    for (const auto& [id, v] : now.speakerVolume) volumes.push_back({id, percent(v)});
    const std::vector<int64_t> muted(now.muted.begin(), now.muted.end());
    const ThreadMemory memory;
    return text(nemi_fdg_voice_settings_write(s, given(now.inputDevice), items(std::span(volumes)), items(std::span(muted))));
}

bool VoiceChat::loadSettings(const std::string& from) {
    ChatSettings read{};
    read.channel = channel();
    std::vector<ChatVolume> volumes(from.size() / 2 + 1);
    std::vector<int64_t> muted(volumes.size());
    int32_t count[2]{};
    const ThreadMemory memory;
    const fl_str device = nemi_fdg_voice_settings_read(given(from), {&read, 1}, {volumes.data(), int64_t(volumes.size())}, {muted.data(), int64_t(muted.size())}, {count, 2});
    if (count[0] < 0) return false;
    VoiceChatSettings s = settings();
    s.mode = TalkMode(read.mode);
    s.channel = uint8_t(read.channel);
    s.outputVolume = float(read.volume) / 100.f;
    s.capture.denoise = read.denoise;
    s.capture.denoiseDb = float(read.denoise_db);
    s.capture.agc = read.loudness;
    s.capture.vadThresholdDb = float(read.sensitivity);
    s.encoder.bitrate = read.bitrate;
    s.duckGame = float(read.duck) / 100.f;
    s.inputDevice = text(device);
    s.speakerVolume.clear();
    for (int i = 0; i < count[0]; ++i) s.speakerVolume[uint32_t(volumes[size_t(i)].id)] = float(volumes[size_t(i)].percent) / 100.f;
    s.muted.clear();
    for (int i = 0; i < count[1]; ++i) s.muted.insert(uint32_t(muted[size_t(i)]));
    apply(s);
    return true;
}

} // namespace nemi::voice
