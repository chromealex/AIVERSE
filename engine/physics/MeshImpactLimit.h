#pragma once
#include "engine/data/Json.h"
#include <cmath>

namespace aiverse::physics {
inline constexpr int kDefaultMeshImpactLimit=16;
inline constexpr int kMaxMeshImpactLimit=256;
inline constexpr bool validMeshImpactLimit(int value){
    return value>=1 && value<=kMaxMeshImpactLimit;
}
// Zero signals invalid input. Missing fields preserve the original CCD budget.
inline int readMeshImpactLimit(const Json& source,const char* key){
    if(!source.has(key))return kDefaultMeshImpactLimit;
    const auto& field=source[key];
    const double n=field.toDouble(0);
    return field.isNumber()&&n>=1&&n<=kMaxMeshImpactLimit&&n==std::floor(n)?int(n):0;
}
}
