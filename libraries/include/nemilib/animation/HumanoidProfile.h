// Which bone of a figure is what: names of the roles, suggestions and the document that keeps them (engine/fledge/figure_roles.fdg).
// This is an authoring helper; ambiguous matches MUST be reviewed by the user.
#pragma once
#include "HumanoidRetarget.h"
#include "engine/data/Json.h"
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
namespace nemi::lib::animation {
inline const std::vector<std::string>& humanoidRoleNames() {return fledge::figureRoleNames();}
inline std::string roleName(HumanoidBone role) {
    if(size_t(role)>=kHumanoidBoneCount)
        throw std::invalid_argument("invalid humanoid role");
    return humanoidRoleNames()[size_t(role)];
}
inline HumanoidBone parseRole(std::string_view name) {
    const auto& all=humanoidRoleNames();
    for(size_t i=0;i<all.size();++i)
        if(name==all[i]) return HumanoidBone(i);
    throw std::invalid_argument("unknown humanoid role "+std::string(name));
}
// Only exact normalized names or rig-prefix suffixes; no fuzzy guessing
// of left/right. If multiple candidates compete, the role is omitted.
inline std::map<HumanoidBone,std::string> suggestHumanoidRoles(const render::Model& model) {
    const auto found=fledge::figureSuggested(model);
    std::map<HumanoidBone,std::string> roles;
    for(size_t role=0;role<found.size();++role)
        if(found[role]>=0)roles[HumanoidBone(role)]=bonePath(model,found[role]);
    return roles;
}
inline Json humanoidProfileJson(const std::string& modelPath,
                    const std::map<HumanoidBone,std::string>& roles) {
    std::vector<std::string> paths(kHumanoidBoneCount);
    for(const auto& [role,path]:roles) {
        (void)roleName(role);
        paths[size_t(role)]=path;
    }
    return fledge::figureProfile(modelPath,paths);
}
inline std::map<HumanoidBone,std::string> readHumanoidProfile(const Json& doc) {
    const auto paths=fledge::figureProfilePaths(doc);
    std::map<HumanoidBone,std::string> roles;
    for(size_t i=0;i<paths.size();++i)
        if(!paths[i].empty())roles.emplace(HumanoidBone(i),paths[i]);
    return roles;
}
} // namespace nemi::lib::animation
