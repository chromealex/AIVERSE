// Opt-in authored entity presentation components. Document JSON is canonical.
// Legacy MapDoc pos owns X/Z; Transform owns Y/yaw/uniform scale. No mutable mirror.
#pragma once
#include "apps/editor/core/MapDoc.h"
#include "engine/core/FixedMath.h"
#include "engine/render/SceneHierarchyRender.h"
#include <cmath>
#include <array>
namespace nemi::editor {
inline bool authoredEntity(const DocEntity& e){return e.extra["components"]["Transform"].isObject();}
inline std::string authoredModelAsset(const DocEntity& e){return e.extra["components"]["StaticModel"].getStr("asset");}
// Transform JSON: {"y":n, "rotation":[x,y,z] degrees (Euler, applied Z then X then Y,
// right-handed), "scale": n | [x,y,z]}. Legacy {"yaw":deg} is the Y rotation;
// a uniform numeric "scale" applies to all axes.
std::array<double,3> authoredRotationDegrees(const DocEntity& e);
std::array<double,3> authoredScale3(const DocEntity& e);
namespace authoring_detail {
inline Rotation axisQuat(int axis,Real degrees){
    const Real half=degrees/720_fx;Rotation q;q.w=fxCosTurns(half);
    (axis==0?q.x:axis==1?q.y:q.z)=fxSinTurns(half);return q;
}
inline Rotation mul(const Rotation& a,const Rotation& b){
    Rotation r;
    r.w=a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z;
    r.x=a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y;
    r.y=a.w*b.y-a.x*b.z+a.y*b.w+a.z*b.x;
    r.z=a.w*b.z+a.x*b.y-a.y*b.x+a.z*b.w;
    return r;
}
}
inline LocalTransform authoredLocalTransform(const DocEntity& e){
    const auto& t=e.extra["components"]["Transform"];
    if(!std::isfinite(e.x)||!std::isfinite(e.z)||std::abs(e.x)>1000000||std::abs(e.z)>1000000)throw JsonError("entity position extent");
    LocalTransform out;out.position={fromQ16(int64_t(std::llround(double(e.x)*kQ16One))),{},fromQ16(int64_t(std::llround(double(e.z)*kQ16One)))};
    for(auto key:{"y","yaw"})if(t.has(key)&&!t[key].isNumber())throw JsonError("entity Transform requires numeric fields");
    out.position.y=t.getFx("y");
    if(fxAbs(out.position.y)>1000000_fx)throw JsonError("entity Transform out of range");
    Real rot[3]{};
    if(t.has("rotation")){
        const auto& r=t["rotation"];
        if(!r.isArray()||r.size()!=3)throw JsonError("entity Transform rotation must be [x,y,z] degrees");
        for(size_t i=0;i<3;++i){if(!r[i].isNumber())throw JsonError("entity Transform rotation must be numeric");rot[i]=r[i].fx();}
    } else rot[1]=t.getFx("yaw");
    for(const auto& value:rot)if(fxAbs(value)>360000_fx)throw JsonError("entity Transform out of range");
    using namespace authoring_detail;
    // Unity-style order: Z, then X, then Y.
    out.rotation=mul(axisQuat(1,rot[1]),mul(axisQuat(0,rot[0]),axisQuat(2,rot[2])));
    Real scale[3]{1_fx,1_fx,1_fx};
    if(t.has("scale")){
        const auto& s=t["scale"];
        if(s.isNumber())scale[0]=scale[1]=scale[2]=s.fx();
        else if(s.isArray()&&s.size()==3){for(size_t i=0;i<3;++i){if(!s[i].isNumber())throw JsonError("entity Transform scale must be numeric");scale[i]=s[i].fx();}}
        else throw JsonError("entity Transform scale must be a number or [x,y,z]");
    }
    for(const auto& value:scale)if(value<Real::fromRatio(1,1000)||value>10000_fx)throw JsonError("entity Transform out of range");
    out.scale={scale[0],scale[1],scale[2]};
    return out;
}
inline render::mat4 authoredModelMatrix(const DocEntity& e){return render::hierarchyMatrix(hierarchy_detail::localAffine(authoredLocalTransform(e)));}
// Whether authoredLocalTransform takes an entity at this place with these components.
bool authoredFits(float x,float z,const Json& components);
// Editable keys: y, yaw (legacy), scale (uniform), rotationX/Y/Z, scaleX/Y/Z. The edit throws for a wrong value.
bool authoredTransformKey(const std::string& key);
DocEntity editAuthoredPlacement(const DocEntity& source,const std::string& key,const Json& value);
} // namespace nemi::editor
