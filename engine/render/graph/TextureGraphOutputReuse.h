// Exact per-output dependency keys; no GPU resource ownership.
#pragma once
#include "TextureGraphLiveness.h"
#include <map>
#include <string>
#include <string_view>

namespace nemi::render::texture_graph::gpu {
using OutputKeys=std::map<std::string,std::string>;
inline constexpr size_t outputKeyBudget=1024u*1024u;
inline bool appendOutputField(std::string& dst,std::string_view value,size_t limit){
    const auto length=std::to_string(value.size());
    if(dst.size()>limit||length.size()+1>limit-dst.size()||
       value.size()>limit-dst.size()-length.size()-1)return false;
    dst+=length;dst+=':';dst+=value;return true;
}
// Exact resolved node identity plus ordered input edges. Empty map means
// conservative full regeneration, not a cache hit.
OutputKeys outputDependencyKeys(const std::vector<std::vector<size_t>>& inputs,
        const std::vector<size_t>& order,const std::vector<std::string>& nodeKeys,
        const std::map<std::string,size_t>& outputs,std::string_view configuration); // engine/fledge/graph_plan.fdg
inline bool unchangedOutput(const OutputKeys& previous,const OutputKeys& next,const std::string& name){
    const auto a=previous.find(name),b=next.find(name);
    return a!=previous.end()&&b!=next.end()&&a->second==b->second;
}
} // namespace nemi::render::texture_graph::gpu
