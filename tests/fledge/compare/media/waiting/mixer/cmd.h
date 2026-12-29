#pragma once
#include "engine/audio/AudioMixer.h"
#ifdef NEWMIX
namespace nemi::audio {
using VoiceStatus = MixSeen;
struct MixCmd {
    enum Kind : uint8_t { Play, Stop, StopAll, SetPos, SetListener, SetEnv, SetGains, Music, StopMusic, SetIntensity, SetGroups,
                        SetVoice, PauseVoice, SeekVoice, MusicGain, SetField };
    enum Role : uint8_t { Single, Near, Far };   // near/far: the two halves of a "far" pair
    Kind kind = Play;
    VoiceId id = kNoVoice;
    SoundId sound = kNoSound;
    std::shared_ptr<const Clip> clip;
    std::shared_ptr<PcmFeed> feed;          // Play: a live stream instead of a clip (AudioEngine::playFeed)
    std::shared_ptr<const Playlist> playlist;
    std::shared_ptr<const SoundField> field; // SetField: how sound travels through the level
    float volume = 1, pitch = 1, x = 0, y = 0, z = 0, fade = 0;
    Bus bus = Bus::Sfx;
    int priority = 0, maxInstances = 0;
    Steal steal = Steal::Farthest;
    int8_t groups[kMaxSoundGroups] = {-1, -1, -1, -1};
    std::shared_ptr<const std::vector<SoundGroupDef>> groupDefs;   // SetGroups
    bool loop = false, spatial = false;
    DistanceDef distance;
    Role role = Single;
    DistanceDef pairDistance;   // distances of the near sound: they drive the crossfade of both
    float pairFrom = 0.3f;
    uint32_t delayFrames = 0;   // speed of sound
    float duck = 0;             // music is lowered by this fraction while the voice plays
    Quantize sync = Quantize::Now;  // stingers: start on the music's next beat / bar
    float intensity = 0;
    float soundVolume = 1;        // Play: the sound's own volume (part of `volume`)
    float pan = 0, startAt = 0;   // Play / SetVoice: stereo balance; Play / SeekVoice: seconds into the clip
    uint8_t setMask = 0;          // SetVoice: 1 volume, 2 pan, 4 pitch
    bool paused = false;          // PauseVoice
    uint32_t busMask = ~0u;       // StopAll
    uint64_t seq = 0;             // set by Mixer::push
    ListenerPose listener;
    Environment env;
    float gains[size_t(Bus::Count)] = {};
    float master = 1;
};
inline MixDistance row_(const DistanceDef& d) { return {d.minDistance, d.maxDistance, d.rolloff, d.air, d.reverb, int32_t(d.model)}; }
struct TestMixer : Mixer {
    void push(MixCmd&& c) {
        MixOrder o{}; MixPlay& p = o.play; p.id = c.id; p.volume = c.volume; p.pitch = c.pitch; p.x = c.x; p.y = c.y; p.z = c.z; p.fade = c.fade; p.pan = c.pan; p.start = c.startAt; o.on = c.paused;
        switch (c.kind) {
        case MixCmd::Play: p.delay = c.delayFrames; p.sound = c.sound; p.bus = int(c.bus); p.priority = c.priority; p.most = c.maxInstances; p.steal = int(c.steal);
            p.g0 = c.groups[0], p.g1 = c.groups[1], p.g2 = c.groups[2], p.g3 = c.groups[3]; p.role = int(c.role); p.sync = int(c.sync); p.pair_from = c.pairFrom; p.duck = c.duck; p.own = c.soundVolume;
            p.distance = row_(c.distance); p.pair = row_(c.pairDistance); p.loop = c.loop; p.spatial = c.spatial; play(c.clip, c.feed, [&](MixPlay& x) { const auto had = x; x = p; x.frames = had.frames; x.rate = had.rate; x.rms = had.rms; x.stereo = had.stereo; x.fed = had.fed; }); return;
        case MixCmd::Stop: o.what = SoundOrder_STOP; break;
        case MixCmd::StopAll: o.what = SoundOrder_STOP_ALL; p.frames = c.busMask; break;
        case MixCmd::SetPos: o.what = SoundOrder_MOVE; break;
        case MixCmd::SetListener: o.what = SoundOrder_EAR; o.ear = earRow(c.listener); break;
        case MixCmd::SetEnv: o.what = SoundOrder_AIR; o.air = airRow(c.env); break;
        case MixCmd::SetGains: o.what = SoundOrder_GAINS; o.gains = {c.gains[0], c.gains[1], c.gains[2], c.gains[3], c.gains[4], c.master}; break;
        case MixCmd::Music: music(c.playlist, c.fade); return;
        case MixCmd::StopMusic: o.what = SoundOrder_STOP_MUSIC; break;
        case MixCmd::SetIntensity: o.what = SoundOrder_INTENSITY; o.value = c.intensity; break;
        case MixCmd::SetGroups: o.what = SoundOrder_NO_GROUPS; Mixer::push(o.what, [&](MixOrder&) {}); if (c.groupDefs) for (auto& g : *c.groupDefs) { Mixer::push(SoundOrder_GROUP, [&](MixOrder& x) { x.play.most = g.max; x.play.steal = int(g.steal); }); } return;
        case MixCmd::SetVoice: o.what = SoundOrder_CHANGE; p.sound = c.setMask; break;
        case MixCmd::PauseVoice: o.what = SoundOrder_PAUSE; break;
        case MixCmd::SeekVoice: o.what = SoundOrder_SEEK; break;
        case MixCmd::MusicGain: o.what = SoundOrder_MUSIC_GAIN; o.value = c.volume; break;
        case MixCmd::SetField: field(c.field); return;
        }
        Mixer::push(o.what, [&](MixOrder& x) { const auto n = x.number; x = o; x.number = n; });
    }
};
}
#define Mixer TestMixer
#endif
