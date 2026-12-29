// Sectioned overlay animation, reusable across any game and cinematics. The rules are in engine/fledge/montage.fdg.
// Local animation tracks only: never authoritatively commits damage/movement.
#pragma once
#include "AnimationPlayback.h"
#include "engine/animation/fledge/Sections.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::lib::animation {
struct MontageSection {
    std::string name;
    int clip=-1;
    float begin=0, end=0; // source-clip seconds
    int next=-1; // -1: stop; >=0: section index (may loop)
    std::vector<AnimationNotifyKey> notifies; // source-clip seconds
};
struct MontageDefinition {
    const render::Model* model=nullptr; // host guarantees lifetime
    std::string slot;
    int maskRoot=-1; // -1 full body, otherwise subtree mask
    float blendIn=0.1f, blendOut=0.1f;
    std::vector<MontageSection> sections;
    std::vector<uint8_t> mask;
    std::vector<fledge::MontagePart> parts; // what compile() makes of the sections, with the times of all notifies
    std::vector<float> times;

    static std::shared_ptr<const MontageDefinition> compile(MontageDefinition d) {
        if (!d.model || d.slot.empty() || d.slot.size()>128 ||
            d.sections.empty() || d.sections.size()>128 ||
            d.blendIn<0 || d.blendOut<0 ||
            !std::isfinite(d.blendIn) || !std::isfinite(d.blendOut))
            throw std::invalid_argument("montage: invalid definition");
        std::vector<std::string> names;
        std::vector<float> clips;
        std::vector<uint8_t> named;
        d.parts.clear();
        d.times.clear();
        for (const auto& sec:d.sections) {
            const bool known=sec.clip>=0 && size_t(sec.clip)<d.model->clips.size();
            names.push_back(sec.name);
            clips.push_back(known?d.model->clips[size_t(sec.clip)].duration:-1.f);
            d.parts.push_back({sec.begin,sec.end,clips.back(),sec.next,int(d.times.size()),int(sec.notifies.size())});
            for (const auto& key:sec.notifies) {
                d.times.push_back(key.time);
                named.push_back(!key.name.empty());
            }
        }
        if (const auto fault=fledge::montageFault(names,d.parts,clips,d.times,named); !fault.empty())
            throw std::invalid_argument(fault);
        if (d.maskRoot>=int(d.model->nodes.size()))
            throw std::invalid_argument("montage: invalid bone mask");
        if (d.maskRoot>=0) d.mask=render::subtreeMask(*d.model,d.maskRoot);
        return std::make_shared<const MontageDefinition>(std::move(d));
    }
};
struct MontagePlayback {
    std::shared_ptr<const MontageDefinition> definition_;
    int section_=-1;
    float time_=0,speed_=1;
    bool enter_=false,active_=false;
    std::vector<AnimationNotifyEvent> events_;
    std::string error_;
};

class MontagePlayer {
    MontagePlayback playback_;
public:
    bool play(std::shared_ptr<const MontageDefinition> definition, int section=0, float speed=1.f) {
        return play(playback_, std::move(definition), section, speed);
    }
    void stop() { stop(playback_); }
    bool active() const { return active(playback_); }
    int section() const { return section(playback_); }
    float time() const { return time(playback_); }
    const std::string& slot() const { return slot(playback_); }
    const std::string& error() const { return error(playback_); }
    const std::vector<AnimationNotifyEvent>& events() const { return events(playback_); }
    void update(float dt) { update(playback_, dt); }
    bool apply(const render::Model& model,render::Pose& pose) const { return apply(playback_, model, pose); }

    // Reusing the same slot should be enforced by the owning ECS adapter.
    static bool play(MontagePlayback& data, std::shared_ptr<const MontageDefinition> definition,
              int section=0, float speed=1.f) {
        if (!definition || section<0 ||
            section>=int(definition->parts.size()) ||
            !(speed>0) || !std::isfinite(speed)) return false;
        data.definition_=std::move(definition);
        data.section_=section;
        data.time_=data.definition_->sections[size_t(section)].begin;
        data.speed_=speed;
        data.enter_=true;
        data.active_=true;
        data.events_.clear();
        data.error_.clear();
        return true;
    }
    static void stop(MontagePlayback& data) {data.active_=false;data.events_.clear();}
    static bool active(const MontagePlayback& data) {return data.active_;}
    static int section(const MontagePlayback& data) {return data.active_?data.section_:-1;}
    static float time(const MontagePlayback& data) {return data.time_;}
    static const std::string& slot(const MontagePlayback& data) {
        static const std::string empty;
        return data.definition_?data.definition_->slot:empty;
    }
    static const std::string& error(const MontagePlayback& data) {return data.error_;}
    static const std::vector<AnimationNotifyEvent>& events(const MontagePlayback& data) {return data.events_;}
    static void update(MontagePlayback& data, float dt) {
        data.events_.clear();
        if (!data.active_) return;
        const auto& d=*data.definition_;
        thread_local std::vector<fledge::MontageMark> passed;
        fledge::MontageNow now{data.section_,data.time_,data.speed_,data.enter_,data.active_};
        switch (fledge::goMontage(d.parts,d.times,now,dt,passed)) {
            case fledge::MontageFault::NoTime: data.error_="invalid playback time"; break;
            case fledge::MontageFault::TooFar: data.error_="section transition budget exceeded"; break;
            case fledge::MontageFault::TooMany: data.error_="notify overflow"; break;
            default: break;
        }
        for (const auto& m:passed)
            data.events_.push_back({d.sections[size_t(m.section)].notifies[size_t(m.key)].name,m.time,m.cycle,size_t(m.key)});
        data.section_=now.section;
        data.time_=now.time;
        data.enter_=now.enters;
        data.active_=now.active;
    }
    // Override blending of the played clip's channels into the graph pose.
    // Skipped if clip finished/asset incompatible. Must execute after graph
    // evaluation and BEFORE skeletal palette preparation.
    static bool apply(const MontagePlayback& data, const render::Model& model,render::Pose& pose) {
        if (!data.active_ || !data.definition_ || data.definition_->model!=&model ||
            pose.size()!=model.nodes.size()) return false;
        const auto& sec=data.definition_->sections[size_t(data.section_)];
        const float weight=fledge::montageWeight(data.definition_->parts[size_t(data.section_)],data.time_,data.definition_->blendIn,data.definition_->blendOut);
        if (weight<=0) return false;
        const auto* mask=data.definition_->mask.empty()?nullptr:&data.definition_->mask;
        render::sampleClip(model.clips[size_t(sec.clip)],data.time_,pose,weight,mask);
        return true;
    }
};
} // namespace nemi::lib::animation
