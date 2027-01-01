#pragma once
#include "engine/data/Json.h"
#include <cstdint>

namespace nemi::physics {
// None denotes no override or no exhaustion on an event, never a body policy.
enum class MeshImpactPolicy : uint8_t { None=0, Hold=1, Stop=2, Continue=3 };
inline constexpr bool validMeshImpactPolicy(MeshImpactPolicy policy){
    return policy==MeshImpactPolicy::Hold||policy==MeshImpactPolicy::Stop||policy==MeshImpactPolicy::Continue;
}
// The rules of both are in engine/fledge/body_scene_file.fdg.
MeshImpactPolicy meshImpactPolicyNamed(const std::string& name);   // None: no such policy
int meshImpactLimitOf(double number);                              // 0: not a whole number from 1 to 256
inline MeshImpactPolicy readMeshImpactPolicy(const Json& source,const char* key){
    return source.has(key)?meshImpactPolicyNamed(source.getStr(key)):MeshImpactPolicy::Hold;
}

inline constexpr int kDefaultMeshImpactLimit=16;
inline constexpr int kMaxMeshImpactLimit=256;
inline constexpr bool validMeshImpactLimit(int value){
    return value>=1 && value<=kMaxMeshImpactLimit;
}
// Zero signals invalid input. Missing fields preserve the original CCD budget.
inline int readMeshImpactLimit(const Json& source,const char* key){
    if(!source.has(key))return kDefaultMeshImpactLimit;
    return source[key].isNumber()?meshImpactLimitOf(source[key].toDouble(0)):0;
}
}
