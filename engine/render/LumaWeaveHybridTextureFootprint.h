#pragma once
#include <string>
namespace aiverse::render::hybrid {
inline constexpr char hybridTextureFootprintMath[]=R"S(
float hybridTextureMip(float originWidth,float coneSlope,float distance,float uvPerWorld,float grazing,float extent,float bias,float finestResident,float coarsestResident){
 if(!(originWidth>=0.0&&originWidth<=1e20&&coneSlope>=0.0&&coneSlope<=1e6&&distance>=0.0&&distance<=1e20&&uvPerWorld>0.0&&uvPerWorld<=1e20&&grazing>=0.0&&grazing<=1.0&&extent>=1.0&&extent<=65536.0&&abs(bias)<=16.0&&finestResident>=0.0&&coarsestResident>=finestResident&&coarsestResident<=32.0))return -1.0;
 float width=originWidth+coneSlope*distance;
 // Log-space evaluation avoids overflow in the footprint product.
 float mip=log2(max(width,1e-20))+log2(uvPerWorld)+log2(extent)-log2(max(grazing,0.001))+bias;
 return clamp(mip,finestResident,coarsestResident);
}
)S";
inline std::string hybridTextureFootprintGLSL(){return hybridTextureFootprintMath;}
inline std::string hybridTextureFootprintMetal(){return hybridTextureFootprintMath;}
// width and distance are in regional world units; uvPerWorld is a host
// supplied UV stretch bound. Resident interval must be contiguous and
// certified for the current texture generation. VT requires separate page
// residency validation; this function does not certify virtual pages.
// Grazing floor is a quality/performance approximation, not a strict bound.
}
