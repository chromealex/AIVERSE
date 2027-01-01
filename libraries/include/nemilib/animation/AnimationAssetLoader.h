// Pure runtime parser for animation assets authored by Workspace/MCP Editor (engine/fledge/montage_file.fdg).
// Shared by native game projects and the standalone model viewer.
#pragma once
#include "engine/animation/AnimationMontage.h"
#include "GenericRetarget.h"
#include "engine/render/ModelClips.h"
#include "engine/data/Json.h"
#include <utility>
namespace nemi::lib::animation {
inline std::shared_ptr<const MontageDefinition> compileMontageAsset(
        const render::Model& model,const Json& document) {
    auto file=fledge::readMontage(model,document);
    MontageDefinition def;
    def.model=&model;
    def.slot=std::move(file.slot);
    def.maskRoot=file.mask;
    def.blendIn=file.blendIn;
    def.blendOut=file.blendOut;
    for(auto& s:file.sections) {
        def.sections.push_back({std::move(s.name),s.clip,s.begin,s.end,s.next,{}});
        for(auto& m:s.marks)def.sections.back().notifies.push_back({m.time,std::move(m.name)});
    }
    return MontageDefinition::compile(std::move(def));
}
} // namespace nemi::lib::animation
