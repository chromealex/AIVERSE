// Strict, versioned authoring codec. No filesystem, editor or RHI ownership.
#pragma once
#include "SpectraFunctionalAssetTypes.h"
#include "engine/data/Json.h"
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <set>
#include <type_traits>
namespace aiverse::spectra::functional {
inline constexpr const char* kFunctionalFormat="aiverse.spectrafx.functional-volume";
namespace asset_codec {
template<class T> struct Schema;
#define FV_FIELD(name) f(#name,a.name);
#define FV_SCHEMA(type,body) template<> struct Schema<type>{template<class A,class F> static void visit(A& a,F f){body}};
FV_SCHEMA(Curve,FV_FIELD(begin) FV_FIELD(peak) FV_FIELD(end) FV_FIELD(peakAt))
FV_SCHEMA(SheetShape,FV_FIELD(yaw) FV_FIELD(thickness) FV_FIELD(folds) FV_FIELD(breakup) FV_FIELD(rise) FV_FIELD(twist))
FV_SCHEMA(Transport,FV_FIELD(amplitude) FV_FIELD(frequency) FV_FIELD(rise) FV_FIELD(coupling) FV_FIELD(transitionHeight) FV_FIELD(transitionWidth) FV_FIELD(sootYield) FV_FIELD(sootAbsorption))
FV_SCHEMA(Mask,FV_FIELD(shape) FV_FIELD(center) FV_FIELD(radius) FV_FIELD(drift) FV_FIELD(start) FV_FIELD(duration) FV_FIELD(period) FV_FIELD(strength) FV_FIELD(feather) FV_FIELD(invert))
FV_SCHEMA(Part,FV_FIELD(shape) FV_FIELD(center) FV_FIELD(radius) FV_FIELD(drift) FV_FIELD(acceleration) FV_FIELD(start) FV_FIELD(duration) FV_FIELD(period) FV_FIELD(strength) FV_FIELD(size) FV_FIELD(density) FV_FIELD(temperature) FV_FIELD(emission) FV_FIELD(noise) FV_FIELD(frequency) FV_FIELD(sheet) FV_FIELD(taper) FV_FIELD(bend) FV_FIELD(warp) FV_FIELD(edgePower) FV_FIELD(cooling) FV_FIELD(thermalKelvin) FV_FIELD(isoNetwork) FV_FIELD(plumeEdge) FV_FIELD(thermalGain) FV_FIELD(reactionContrast) FV_FIELD(rootFade) FV_FIELD(seed) FV_FIELD(minDetail) FV_FIELD(maskBits))
FV_SCHEMA(Definition,FV_FIELD(origin) FV_FIELD(drift) FV_FIELD(scale) FV_FIELD(timeScale) FV_FIELD(timeOffset) FV_FIELD(strength) FV_FIELD(envelopeDuration) FV_FIELD(transport) FV_FIELD(globalMaskBits))
FV_SCHEMA(SceneFunctionalAsset,FV_FIELD(definition) FV_FIELD(priority) FV_FIELD(level) FV_FIELD(filtered))
#undef FV_SCHEMA
#undef FV_FIELD
inline constexpr const char* partShapes[]={"ellipsoid","taperedColumn","sheet","plume","branchSheet","isoFront"};
inline constexpr const char* maskShapes[]={"ellipsoid","box"};
// Json's legacy parser accepts a wider number token grammar. Enforce JSON
// numbers here and parse in the classic locale, without Fixed quantization.
inline bool numeric(const Json& j,double& out){
    if(!j.isNumber())return false;
    const auto& s=j.numberLiteral();size_t i=0;
    const auto digit=[&](){return i<s.size()&&s[i]>='0'&&s[i]<='9';};
    if(i<s.size()&&s[i]=='-')++i;
    if(!digit())return false;
    if(s[i]=='0')++i;else while(digit())++i;
    if(i<s.size()&&s[i]=='.'){++i;if(!digit())return false;while(digit())++i;}
    if(i<s.size()&&(s[i]=='e'||s[i]=='E')){++i;if(i<s.size()&&(s[i]=='+'||s[i]=='-'))++i;if(!digit())return false;while(digit())++i;}
    if(i!=s.size())return false;
    std::istringstream input(s);input.imbue(std::locale::classic());input>>out;
    return bool(input)&&input.eof()&&std::isfinite(out);
}
template<class T> bool read(const Json&,T&,std::string&,const std::string&);
template<class T> Json write(const T&);
inline bool uniqueObject(const Json& j){
    if(!j.isObject())return false;
    std::set<std::string> seen;for(const auto& item:j.members())if(!seen.insert(item.first).second)return false;
    return true;
}
template<class T,size_t N> bool readList(const Json& j,std::array<T,N>& data,size_t& count,std::string& err,const std::string& path){
    if(!j.isArray()||j.size()>N){err=path+": invalid list size";return false;}
    count=j.size();for(size_t i=0;i<count;++i)if(!read(j[i],data[i],err,path+"["+std::to_string(i)+"]"))return false;
    return true;
}
template<class T> bool readRecord(const Json& j,T& a,std::string& err,const std::string& path){
    if(!uniqueObject(j)){err=path+": expected unique object";return false;}
    bool ok=true;size_t known=0;
    Schema<T>::visit(a,[&](const char* name,auto& value){
        if(j.has(name)){++known;if(ok)ok=read(j[name],value,err,path+"."+name);}
    });
    if constexpr(std::is_same_v<T,Definition>){
        if(!j.has("parts")){err=path+".parts: required";return false;}
        if(ok)ok=readList(j["parts"],a.parts,a.count,err,path+".parts");
        ++known;
        if(j.has("masks")){++known;if(ok)ok=readList(j["masks"],a.masks,a.maskCount,err,path+".masks");}
    }
    if constexpr(std::is_same_v<T,SceneFunctionalAsset>){
        if(!j.has("definition")){err=path+".definition: required";return false;}
    }
    if(!ok)return false;
    if(known!=j.size()){err=path+": unknown property";return false;}
    // Definition validates every part, mask reference and combined limits.
    if(!a.valid()){err=path+": out of range or invalid reference";return false;}
    return true;
}
template<class T> bool read(const Json& j,T& a,std::string& err,const std::string& path){
    if constexpr(std::is_same_v<T,float>||std::is_same_v<T,uint32_t>){
        double v=0;
        if(numeric(j,v)){
            if constexpr(std::is_same_v<T,float>){if(std::abs(v)<=std::numeric_limits<float>::max()){a=float(v);return true;}}
            else if(v>=0&&v<=UINT32_MAX&&std::floor(v)==v){a=uint32_t(v);return true;}
        }
    }else if constexpr(std::is_same_v<T,bool>){
        if(j.type()==Json::Type::Bool){a=j.boolean();return true;}
    }else if constexpr(std::is_same_v<T,float3>){
        if(j.isArray()&&j.size()==3)return read(j[0],a.x,err,path+"[0]")&&read(j[1],a.y,err,path+"[1]")&&read(j[2],a.z,err,path+"[2]");
    }else if constexpr(std::is_same_v<T,PartShape>||std::is_same_v<T,MaskShape>){
        if(j.isString()){
            if constexpr(std::is_same_v<T,PartShape>){for(unsigned i=0;i<6;++i)if(j.str()==partShapes[i]){a=PartShape(i);return true;}}
            else{for(unsigned i=0;i<2;++i)if(j.str()==maskShapes[i]){a=MaskShape(i);return true;}}
        }
    }else return readRecord(j,a,err,path);
    err=path+": invalid value type or number";return false;
}
template<class T> Json write(const T& a){
    if constexpr(std::is_same_v<T,float>){
        std::ostringstream s;s.imbue(std::locale::classic());s<<std::setprecision(std::numeric_limits<float>::max_digits10)<<a;
        return Json::numberText(s.str());
    }else if constexpr(std::is_same_v<T,uint32_t>)return Json::number(int64_t(a));
    else if constexpr(std::is_same_v<T,bool>)return Json::fromBool(a);
    else if constexpr(std::is_same_v<T,float3>){auto j=Json::array();j.push(write(a.x));j.push(write(a.y));j.push(write(a.z));return j;}
    else if constexpr(std::is_same_v<T,PartShape>)return Json::string(partShapes[unsigned(a)]);
    else if constexpr(std::is_same_v<T,MaskShape>)return Json::string(maskShapes[unsigned(a)]);
    else{
        Json j=Json::object();Schema<T>::visit(a,[&](const char* name,const auto& value){j.set(name,write(value));});
        if constexpr(std::is_same_v<T,Definition>){
            auto parts=Json::array(),masks=Json::array();
            for(size_t i=0;i<a.count;++i)parts.push(write(a.parts[i]));
            for(size_t i=0;i<a.maskCount;++i)masks.push(write(a.masks[i]));
            j.set("parts",std::move(parts));j.set("masks",std::move(masks));
        }
        return j;
    }
}
}
inline bool readFunctionalAsset(const Json& root,SceneFunctionalAsset& out,std::string& error){
    double version=0;
    if(!asset_codec::uniqueObject(root)||root.size()!=3||root.getStr("format")!=kFunctionalFormat||
       !asset_codec::numeric(root["version"],version)||version!=1||!root.has("asset")){
        error="Expected functional-volume asset v1";return false;
    }
    SceneFunctionalAsset next;
    if(!asset_codec::read(root["asset"],next,error,"asset"))return false;
    out=next;error.clear();return true;
}
inline bool writeFunctionalAsset(const SceneFunctionalAsset& asset,Json& out,std::string& error){
    if(!asset.valid()){error="Invalid functional asset";return false;}
    Json root=Json::object();root.set("format",Json::string(kFunctionalFormat));root.set("version",Json::number(int64_t(1)));root.set("asset",asset_codec::write(asset));
    out=std::move(root);error.clear();return true;
}
} // namespace aiverse::spectra::functional
