#pragma once
#include "Patient.h"
#include "tools/modeling/Modeling.h"
#include <cmath>
namespace aiverse::medical::fields {
using modeling::require;
inline int integer(const Json& v,int low,int high){
    double n=v.toDouble();
    require(v.isNumber()&&n>=low&&n<=high&&std::floor(n)==n,"Invalid integer or out of bounds in patient case");
    return int(n);
}
inline Json num(int64_t n){return Json::number(n);}
inline std::string label(const Json& v,size_t max=256){
    require(v.isString()&&!v.str().empty()&&v.str().size()<=max,"Missing or overlong case text");
    return v.str();
}
inline int count(const Json& a,int lo,int hi){
    require(a.isArray()&&int(a.size())>=lo&&int(a.size())<=hi,"Invalid case list size");
    return int(a.size());
}
}
