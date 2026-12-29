// Current-submission provenance is independent of persistent content identity.
// An owner can reproduce identical deformation bytes on subsequent frames;
// those frames must still publish their own valid fence before using VSM.
#pragma once
#include "Renderer3D.h"
#include <span>

namespace nemi::render {
bool sunVsmSamePose(std::span<const mat4> a,std::span<const mat4> b) noexcept;
inline bool sunVsmVertexStreamFrameCurrent(const gfx::Device& dev,const ModelDraw& d,
        bool requireOwner=false){
    if(!d.sunVsmVertexStreamFrame&&!d.sunVsmVertexStreamFence)return !requireOwner;
    if(!d.model||d.sunVsmVertexStreamGeometryRevision!=d.model->geometryRevision)return false;
    if(d.sunVsmAnimationRevision){
        if(!d.nodeWorld||!d.sunVsmVertexStreamSkinPose||
           d.nodeWorld->size()!=d.sunVsmVertexStreamSkinPose->size())return false;
        if(!sunVsmSamePose(*d.nodeWorld,*d.sunVsmVertexStreamSkinPose))return false;
    }else if(d.sunVsmVertexStreamSkinPose)return false;
    return d.sunVsmVertexStreamFrame&&d.sunVsmVertexStreamFence&&dev.gpuHealthy()&&
        d.sunVsmVertexStreamFrame==dev.frameSerial()&&
        d.sunVsmVertexStreamFence==dev.gpuSubmissionFence();
}
} // namespace nemi::render
