#pragma once
namespace aiverse::cloth {
inline float multiplier(float error,float complianceOverDt2,float weight,float previous){
    return (-error-complianceOverDt2*previous)/(weight+complianceOverDt2);
}
}
