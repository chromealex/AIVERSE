// Current-submission provenance is independent of persistent content identity.
// An owner can reproduce identical deformation bytes on subsequent frames;
// those frames must still publish their own valid fence before using VSM.
#pragma once
#include "Renderer3D.h"

namespace aiverse::render {
inline bool sunVsmVertexStreamFrameCurrent(const gfx::Device& dev,const ModelDraw& d,
        bool requireOwner=false){
    if(!d.sunVsmVertexStreamFrame&&!d.sunVsmVertexStreamFence)return !requireOwner;
    return d.sunVsmVertexStreamFrame&&d.sunVsmVertexStreamFence&&dev.gpuHealthy()&&
        d.sunVsmVertexStreamFrame==dev.frameSerial()&&
        d.sunVsmVertexStreamFence==dev.gpuSubmissionFence();
}
} // namespace aiverse::render
