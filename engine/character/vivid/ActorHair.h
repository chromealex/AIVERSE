#pragma once
#include "HumanGroom.h"
#include <array>
#include <string>

namespace nemi::vivid {
// The optional VividActors skin contains eight bundles with six head-local
// samples. Only the private presentation pose is changed, never animation ECS.
class ActorHair {
    static constexpr size_t bundles=8, samples=6;
    std::array<size_t,bundles*samples> nodes_{};
    std::array<size_t,4> shoulders_{};
    HumanGroomRuntime runtime_;
    bool enabled_=false;
public:
    bool bind(const render::Model& model) {
        enabled_=false;
        runtime_=HumanGroomRuntime{};
        auto index=[&](const std::string& name) {
            for(size_t i=0;i<model.nodes.size();++i)if(model.nodes[i].name==name)return i;
            return model.nodes.size();
        };
        const auto head=index("head");
        if(head==model.nodes.size())return false;
        for(size_t i=0;i<nodes_.size();++i) {
            const auto id=index("VividLock_"+std::to_string(i));
            if(id==model.nodes.size()||model.nodes[id].parent!=int(head))return false;
            nodes_[i]=id;
        }
        shoulders_={index("clavicle_l"),index("upperarm_l"),index("clavicle_r"),index("upperarm_r")};
        for(auto id:shoulders_)if(id>=model.nodes.size())return false;
        enabled_=true;
        return true;
    }

    bool apply(std::span<render::mat4> world,float dt,render::float3 wind={}) {
        if(!enabled_)return true;
        using namespace render;
        const auto point=[&](size_t i){return world[i].transformPoint({0,0,0});};
        std::array<float3,bundles*samples> rest;
        for(size_t i=0;i<nodes_.size();++i) {
            if(nodes_[i]>=world.size())return false;
            rest[i]=point(nodes_[i]);
        }
        for(auto id:shoulders_)if(id>=world.size())return false;
        const std::array<GroomCapsule,2> contacts{{
            {point(shoulders_[0]),point(shoulders_[1]),.074f},
            {point(shoulders_[2]),point(shoulders_[3]),.074f}}};
        if(!runtime_.stepAttached(dt,rest,samples,contacts,wind))return false;
        for(size_t i=0;i<nodes_.size();++i) {
            const auto delta=runtime_.guides()[i/samples].position[i%samples]-rest[i];
            world[nodes_[i]]=mat4::translate(delta)*world[nodes_[i]];
        }
        return true;
    }
};
} // namespace nemi::vivid
