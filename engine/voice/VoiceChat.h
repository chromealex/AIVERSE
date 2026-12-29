// Nemi VOICE · client session: microphone -> transmitter -> network, network -> jitter buffers -> mixer voices.
//
//   VoiceChat chat(&audioEngine, voiceLinkFor(netClient));   // VoiceNetLink.h; any send/recv pair works
//   chat.startCapture();                                     // after the player agreed to use the microphone
//   each frame: VoiceChatInput::apply(flow, chat) (PTT / mute / channel actions), chat.setSpeakerPosition(...) for
//               speakers whose characters are visible, chat.setListenerPose(...) when proximity voice is used,
//               chat.update(dt, nowMs).
//
// Remote speakers are identified by the server's client id (the relay rewrites the speaker field). Team / All /
// Direct / custom channels play in 2D on the Voice bus; Proximity plays in 3D at the speaker's position (the game maps
// client ids to its entities and calls setSpeakerPosition), with the proximity distance curve. Game audio ducks
// while someone talks. Local mutes stop decoding that speaker; VoiceNetLink also tells the relay so the packets
// stop coming. Without an AudioEngine (headless, tests) decoded frames go to the frame sink.
//
// Presentation only: never touches the simulation, saves or replays. Settings persist through saveSettings()/
// loadSettings() in the player's user data, next to the audio settings.
//
// The session is Fledge (engine/fledge/voice_chat.fdg); this class lends it the microphone, the link and the mixer.
#pragma once
#include "JitterBuffer.h"
#include "VoiceLink.h"
#include "VoiceTransmitter.h"
#include "engine/audio/Audio.h"
#include "engine/audio/AudioCapture.h"
#include "engine/audio/AudioFeed.h"

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <span>
#include <string>
#include <vector>

namespace nemi::voice {

struct VoiceChatSettings {
    TalkMode mode = TalkMode::PushToTalk;
    uint8_t channel = uint8_t(VoiceChannel::Team);
    CaptureSettings capture;
    EncoderSettings encoder;
    std::string inputDevice;            // empty = system default
    float outputVolume = 1.f;           // all remote voices
    float duckGame = 0.3f;              // music lowered by this fraction while someone talks
    float proximityMin = 2.f, proximityMax = 30.f;   // world units: full volume / silent
    std::map<uint32_t, float> speakerVolume;         // per remote speaker, 0..2
    std::set<uint32_t> muted;                        // local mutes (kept across sessions only for stable ids)
};

struct SpeakerInfo {
    uint32_t id = 0;
    bool speaking = false;      // decoded audio in the last ~300 ms
    float levelDb = -120.f;
    uint8_t channel = 0;
    bool muted = false;
    float volume = 1.f;
    bool positional = false;
    JitterStats net;
};

class VoiceChat {
public:
    using FrameSink = std::function<void(uint32_t speaker, std::span<const float> frame)>;

    // engine may be null (headless). localId: this client's id as the server knows it (filters echoes, may be 0).
    VoiceChat(audio::AudioEngine* engine, VoiceLink link, VoiceChatSettings s = {}, uint32_t localId = 0);
    ~VoiceChat();
    VoiceChat(const VoiceChat&) = delete;
    VoiceChat& operator=(const VoiceChat&) = delete;

    // Microphone. startCapture opens the device (permission prompt on mobile/web); false with captureError().
    bool startCapture(bool nullBackend = false);
    void stopCapture();
    audio::AudioCapture& capture() { return capture_; }   // capture().openSource() + push() in tests
    const std::string& captureError() const { return capture_.error(); }

    void setTalkHeld(bool held);
    void setMode(TalkMode m);
    TalkMode mode() const { return TalkMode(now_.mode); }
    void setChannel(uint8_t c);
    uint8_t channel() const { return uint8_t(now_.channel); }
    void setWhisperTarget(uint32_t target);          // and switches to the Direct channel when target != 0
    void setLocalId(uint32_t id);

    void setSpeakerPosition(uint32_t speaker, float x, float y, float z);
    void clearSpeakerPosition(uint32_t speaker);
    void setListenerPose(float x, float y, float z); // tells the relay (proximity) at most 5 times per second
    void setMuted(uint32_t speaker, bool muted);
    void setBlocked(uint32_t speaker, bool blocked);
    void setSpeakerVolume(uint32_t speaker, float v);
    void setOutputVolume(float v);
    void apply(const VoiceChatSettings& s);
    VoiceChatSettings settings() const;

    void update(double dt, uint64_t nowMs);
    void setPaused(bool paused);                     // app in the background: stop capture and playback

    bool talking() const { return now_.talking; }
    bool micSpeech() const { return now_.speech; }
    float micLevelDb() const { return now_.levelDb; }
    std::vector<SpeakerInfo> speakers() const;
    void setFrameSink(FrameSink sink) { sink_ = std::move(sink); }

    std::string saveSettings() const;
    bool loadSettings(const std::string& text);

    struct Stats { uint64_t framesCaptured = 0, packetsSent = 0, packetsReceived = 0, packetsDropped = 0; };
    const Stats& stats() const { return now_.stats; }

private:
    struct Object;
    // How things are; the object writes it (ChatNow in voice_chat.fdg).
    struct Now {
        Stats stats;
        float levelDb = -120.f;
        int32_t mode = 0, channel = 0;
        bool talking = false, speech = false;
    };
    int64_t ask(int what, int64_t x, void* p);
    int64_t start(uint32_t speaker, const float* how);
    std::shared_ptr<audio::PcmFeed>& feed(uint32_t speaker);
    void all(const VoiceChatSettings& s);

    audio::AudioEngine* engine_;
    VoiceLink link_;
    std::string inputDevice_;
    audio::AudioCapture capture_;
    std::map<uint32_t, std::shared_ptr<audio::PcmFeed>> feeds_;   // what the mixer plays of each speaker
    std::vector<uint8_t> packet_;
    FrameSink sink_;
    Now now_;
    std::unique_ptr<Object> object_;
};

} // namespace nemi::voice
