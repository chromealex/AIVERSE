#pragma once
#include <algorithm>
#include <cmath>
#include <optional>
namespace aiverse::render::hybrid {
// Negative inside solid, positive outside. Interval encloses a certified
// signed field; unknown is represented by nullopt, never by zero.
struct SdfSignedInterval {
 double lo{},hi{};
 bool valid()const{return std::isfinite(lo)&&std::isfinite(hi)&&lo<=hi;}
};
enum class SdfSolidClassification {Inside,Outside,Uncertain};
inline std::optional<SdfSolidClassification> classifySdfSigned(SdfSignedInterval d){
 if(!d.valid())return std::nullopt;
 if(d.hi<0)return SdfSolidClassification::Inside;
 if(d.lo>0)return SdfSolidClassification::Outside;
 return SdfSolidClassification::Uncertain;
}
// Sign must be independently certified for the actual surface.
inline std::optional<SdfSignedInterval> makeSdfSigned(double lower,double upper,
 std::optional<bool> inside){
 if(!std::isfinite(lower)||!std::isfinite(upper)||lower<0||upper<lower)return std::nullopt;
 if(!inside)return SdfSignedInterval{-upper,upper};
 return *inside?SdfSignedInterval{-upper,-lower}:SdfSignedInterval{lower,upper};
}
// Safe only for a field with certified Lipschitz bound and correct zero set.
inline std::optional<double> sdfSignedSafeStep(SdfSignedInterval d,double lipschitz,double error){
 if(!d.valid()||!std::isfinite(lipschitz)||lipschitz<=0||!std::isfinite(error)||error<0)return std::nullopt;
 double magnitude=d.lo>0?d.lo:d.hi<0?-d.hi:0;
 return std::max(0.0,magnitude-error)/lipschitz;
}
inline std::optional<SdfSignedInterval> truncateSdfSigned(SdfSignedInterval d,double radius){
 if(!d.valid()||!std::isfinite(radius)||radius<=0)return std::nullopt;
 return SdfSignedInterval{std::clamp(d.lo,-radius,radius),std::clamp(d.hi,-radius,radius)};
}
}
