#include "VoiceChat.h"

#include "engine/fledge/Call.h"

#include <algorithm>
#include <cmath>

namespace nemi::voice {
using namespace nemi::fledge::detail;

namespace {
constexpr double kSpeakingHoldSec = 0.3;
constexpr double kVoiceIdleStopSec = 2.0;     // mixer voice released after this much silence
constexpr size_t kFeedTarget = size_t(kVoiceFrameSamples) * 3;   // keep ~60 ms queued for the mixer

int32_t percent(float x) { return int32_t(std::lround(x * 100)); }
} // namespace

VoiceChat::VoiceChat(audio::AudioEngine* engine, VoiceLink link, VoiceChatSettings s, uint32_t localId)
    : engine_(engine), link_(std::move(link)), settings_(std::move(s)), localId_(localId),
      tx_(localId, TransmitterSettings{settings_.mode, settings_.channel, settings_.capture, settings_.encoder}),
      frame_(size_t(kVoiceFrameSamples)) {}

VoiceChat::~VoiceChat() {
    for (auto& [_, s] : speakers_) stopVoice(*s);
    capture_.close();
}

bool VoiceChat::startCapture(bool nullBackend) {
    audio::CaptureConfig c;
    c.sampleRate = kVoiceSampleRate;
    c.device = settings_.inputDevice;
    c.nullBackend = nullBackend;
    pending_.clear();
    return capture_.open(c);
}

void VoiceChat::stopCapture() { capture_.close(); pending_.clear(); }

void VoiceChat::setMode(TalkMode m) {
    settings_.mode = m;
    auto t = tx_.settings();
    t.mode = m;
    tx_.apply(t);
}

void VoiceChat::setChannel(uint8_t c) { settings_.channel = c; tx_.setChannel(c); }

void VoiceChat::setWhisperTarget(uint32_t target) {
    if (link_.control.whisper) link_.control.whisper(target);
    if (target) setChannel(uint8_t(VoiceChannel::Direct));
}

VoiceChat::Speaker& VoiceChat::speaker(uint32_t id) {
    auto& p = speakers_[id];
    if (!p) p = std::make_unique<Speaker>(id);
    return *p;
}

void VoiceChat::setSpeakerPosition(uint32_t id, float x, float y, float z) {
    Speaker& s = speaker(id);
    s.hasPos = true; s.x = x; s.y = y; s.z = z;
    if (engine_ && s.voice != audio::kNoVoice && s.positional) engine_->setVoicePosition(s.voice, x, y, z);
}

void VoiceChat::clearSpeakerPosition(uint32_t id) { if (auto it = speakers_.find(id); it != speakers_.end()) it->second->hasPos = false; }

void VoiceChat::setListenerPose(float x, float y, float z) {
    if (!link_.control.pose || (lastPose_ >= 0 && time_ - lastPose_ < 0.2)) return;
    lastPose_ = time_;
    link_.control.pose(x, y, z);
}

void VoiceChat::setMuted(uint32_t id, bool muted) {
    if (muted) settings_.muted.insert(id); else settings_.muted.erase(id);
    if (link_.control.mute) link_.control.mute(id, muted);
    if (muted) if (auto it = speakers_.find(id); it != speakers_.end()) { stopVoice(*it->second); it->second->jitter.reset(); }
}

void VoiceChat::setBlocked(uint32_t id, bool blocked) {
    if (link_.control.block) link_.control.block(id, blocked);
    if (blocked) setMuted(id, true);
}

float VoiceChat::gainOf(uint32_t id) const {
    const auto it = settings_.speakerVolume.find(id);
    return std::clamp(settings_.outputVolume, 0.f, 2.f) * (it == settings_.speakerVolume.end() ? 1.f : std::clamp(it->second, 0.f, 2.f));
}

void VoiceChat::setSpeakerVolume(uint32_t id, float v) {
    settings_.speakerVolume[id] = std::clamp(v, 0.f, 2.f);
    if (auto it = speakers_.find(id); engine_ && it != speakers_.end() && it->second->voice != audio::kNoVoice) {
        audio::VoiceParams p; p.volume = gainOf(id);
        engine_->setVoice(it->second->voice, p);
    }
}

void VoiceChat::setOutputVolume(float v) {
    settings_.outputVolume = std::clamp(v, 0.f, 2.f);
    for (auto& [id, s] : speakers_) if (engine_ && s->voice != audio::kNoVoice) { audio::VoiceParams p; p.volume = gainOf(id); engine_->setVoice(s->voice, p); }
}

void VoiceChat::apply(const VoiceChatSettings& s) {
    const bool deviceChanged = s.inputDevice != settings_.inputDevice;
    settings_ = s;
    tx_.apply(TransmitterSettings{s.mode, s.channel, s.capture, s.encoder});
    if (deviceChanged && capture_.isDevice()) startCapture();
    setOutputVolume(s.outputVolume);
}

void VoiceChat::startVoice(Speaker& s) {
    if (!engine_ || s.voice != audio::kNoVoice) return;
    audio::PlayParams p;
    p.volume = gainOf(s.id);
    s.positional = s.channel == uint8_t(VoiceChannel::Proximity) && s.hasPos;
    audio::DistanceDef d;
    d.model = audio::Rolloff::Linear;
    d.minDistance = settings_.proximityMin;
    d.maxDistance = std::max(settings_.proximityMax, settings_.proximityMin + 0.1f);
    d.reverb = 0.5f;
    if (s.positional) { p.positional = true; p.x = s.x; p.y = s.y; p.z = s.z; }
    s.feed->drain();
    s.voice = engine_->playFeed(s.feed, audio::Bus::Voice, p, s.positional ? &d : nullptr, 100, settings_.duckGame);
}

void VoiceChat::stopVoice(Speaker& s) {
    if (engine_ && s.voice != audio::kNoVoice) engine_->stop(s.voice, 0.05f);
    s.voice = audio::kNoVoice;
}

void VoiceChat::setPaused(bool paused) {
    paused_ = paused;
    capture_.setPaused(paused);
    if (paused) {
        for (auto& [_, s] : speakers_) { stopVoice(*s); s->jitter.reset(); }
        pending_.clear();
    }
}

void VoiceChat::update(double dt, uint64_t nowMs) {
    const double prev = time_;
    time_ += std::max(0.0, dt);
    if (paused_) {   // keep the network drained so nothing old plays on resume
        std::vector<uint8_t> b;
        while (link_.recv && link_.recv(b)) ++stats_.packetsDropped;
        return;
    }
    // ---- capture -> transmitter -> network
    if (capture_.ok()) {
        float buf[1024];
        size_t n;
        while ((n = capture_.read(buf, 1024)) > 0) pending_.insert(pending_.end(), buf, buf + n);
        size_t off = 0;
        while (pending_.size() - off >= size_t(kVoiceFrameSamples)) {
            std::copy_n(pending_.begin() + long(off), kVoiceFrameSamples, frame_.begin());
            off += size_t(kVoiceFrameSamples);
            ++stats_.framesCaptured;
            out_.clear();
            tx_.process(frame_, out_);
            for (auto& d : out_) if (link_.send && link_.send(d)) ++stats_.packetsSent;
        }
        pending_.erase(pending_.begin(), pending_.begin() + long(off));
        if (pending_.size() > size_t(kVoiceFrameSamples) * 50) pending_.clear();   // a long stall: drop, never lag behind
    }
    // ---- network -> jitter buffers
    std::vector<uint8_t> b;
    for (int k = 0; k < 1024 && link_.recv && link_.recv(b); ++k) {
        auto p = decodeVoicePacket(b.data(), b.size());
        if (!p || (localId_ && p->speaker == localId_) || settings_.muted.count(p->speaker)) { ++stats_.packetsDropped; continue; }
        ++stats_.packetsReceived;
        Speaker& s = speaker(p->speaker);
        s.jitter.push(*p, nowMs);
        s.lastPacket = time_;
        if (!p->payload.empty()) s.channel = p->channel;
    }
    // ---- jitter buffers -> mixer feeds (or the sink when headless)
    const int clockFrames = int(std::floor(time_ * 50.0) - std::floor(prev * 50.0));   // 20 ms ticks this update
    for (auto& [id, sp] : speakers_) {
        Speaker& s = *sp;
        int budget = engine_ ? 16 : std::clamp(clockFrames, 0, 16);
        while (budget-- > 0) {
            if (engine_ && s.voice != audio::kNoVoice && s.feed->available() >= kFeedTarget) break;
            const FrameKind kind = s.jitter.pull(frame_);
            if (kind == FrameKind::Silence && !s.jitter.playing()) break;
            s.levelDb = nemi_fdg_voice_level(view(frame_));
            s.lastAudio = time_;
            if (engine_) {
                // Proximity needs a known position; switch between 2D and 3D only between talk spurts.
                if (s.voice == audio::kNoVoice) startVoice(s);
                s.feed->write(frame_.data(), frame_.size());
            }
            if (sink_) sink_(id, frame_);
        }
        if (s.voice != audio::kNoVoice && s.lastAudio >= 0 && time_ - s.lastAudio > kVoiceIdleStopSec) stopVoice(s);
        if (s.voice != audio::kNoVoice && s.positional && s.hasPos && engine_) engine_->setVoicePosition(s.voice, s.x, s.y, s.z);
    }
}

std::vector<SpeakerInfo> VoiceChat::speakers() const {
    std::vector<SpeakerInfo> out;
    for (const auto& [id, s] : speakers_) {
        SpeakerInfo i;
        i.id = id;
        i.speaking = s->lastAudio >= 0 && time_ - s->lastAudio <= kSpeakingHoldSec && s->levelDb > -60.f;
        i.levelDb = s->levelDb;
        i.channel = s->channel;
        i.muted = settings_.muted.count(id) != 0;
        i.volume = gainOf(id);
        i.positional = s->positional;
        i.net = s->jitter.stats();
        out.push_back(i);
    }
    return out;
}

// The text is written and read by engine/fledge/voice_settings.fdg. It holds whole numbers (percent, dB), the same on every system.
std::string VoiceChat::saveSettings() const {
    const ChatSettings s{.mode = int32_t(settings_.mode),
                         .channel = settings_.channel,
                         .volume = percent(settings_.outputVolume),
                         .denoise_db = int32_t(std::lround(settings_.capture.denoiseDb)),
                         .sensitivity = int32_t(std::lround(settings_.capture.vadThresholdDb)),
                         .bitrate = settings_.encoder.bitrate,
                         .duck = percent(settings_.duckGame),
                         .denoise = settings_.capture.denoise,
                         .loudness = settings_.capture.agc};
    std::vector<ChatVolume> volumes;
    for (const auto& [id, v] : settings_.speakerVolume) volumes.push_back({id, percent(v)});
    const std::vector<int64_t> muted(settings_.muted.begin(), settings_.muted.end());
    const ThreadMemory memory;
    return text(nemi_fdg_voice_settings_write(s, given(settings_.inputDevice), items(std::span(volumes)), items(std::span(muted))));
}

bool VoiceChat::loadSettings(const std::string& from) {
    ChatSettings read{};
    read.channel = settings_.channel;
    std::vector<ChatVolume> volumes(from.size() / 2 + 1);
    std::vector<int64_t> muted(volumes.size());
    int32_t count[2]{};
    const ThreadMemory memory;
    const fl_str device = nemi_fdg_voice_settings_read(given(from), {&read, 1}, {volumes.data(), int64_t(volumes.size())}, {muted.data(), int64_t(muted.size())}, {count, 2});
    if (count[0] < 0) return false;
    VoiceChatSettings s = settings_;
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
