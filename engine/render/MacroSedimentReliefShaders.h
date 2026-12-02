#pragma once

#include <string>

namespace aiverse::render::macro {

// Analytic derivatives of compact curved depressions in a metric material chart.
// The two staggered populations have independent orientations, sizes and seeds.
inline std::string sedimentReliefSource(bool metal) {
    std::string source = metal
        ? "#define SR2 float2\n#define SR3 float3\n#define SR4 float4\n#define SRI int2\n#define SRU uint4\n"
        : "#define SR2 vec2\n#define SR3 vec3\n#define SR4 vec4\n#define SRI ivec2\n#define SRU uvec4\n";
    source += R"SHADER(
SR2 macroSedimentSlope(SR2 chart,float scale,float footprint,uint seed,bool dark){
    float ratio=footprint/scale;
    if(ratio>=0.15)return SR2(0.0);
    SR2 lattice=chart/scale;
    if(max(abs(lattice.x),abs(lattice.y))>=1048576.0)return SR2(0.0);
    SRI cell=SRI(floor(lattice));
    uint hash=macroMix32(seed^(uint(cell.x)*0x9e3779b9u)^(uint(cell.y)*0x85ebca6bu));
    SR4 randoms=SR4(float(hash&255u),float((hash>>8u)&255u),
                    float((hash>>16u)&255u),float(hash>>24u))/255.0;
    SR2 offset=lattice-floor(lattice)-0.5-(randoms.xy-0.5)*0.22;
    SR2 axis=normalize(SR2(1.0,(randoms.z-0.5)*(dark?4.0:2.1)));
    SR2 across=SR2(-axis.y,axis.x);
    float along=dot(offset,axis),bend=(randoms.y-0.5)*2.8;
    float crosswise=dot(offset,across)-bend*along*along;
    float lengthRadius=mix(0.21,0.36,randoms.w);
    float widthRadius=mix(0.075,dark?0.17:0.14,randoms.x);
    float u=along/lengthRadius,v=crosswise/widthRadius;
    float bell=max(1.0-u*u-v*v,0.0);
    float amplitude=mix(0.012,0.038,randoms.z)*(dark?0.66:1.0);
    // h = -scale*amplitude*bell^3. Zero height and slope at the edge.
    float dv=v/widthRadius;
    SR2 gradient=(u/lengthRadius-2.0*bend*along*dv)*axis+dv*across;
    return gradient*(6.0*amplitude*bell*bell*(1.0-smoothstep(0.025,0.15,ratio)));
}
// A finite bedform patch carries two to five curved crests. The envelope
// and its first derivative vanish before each jittered site's boundary.
SR2 macroSedimentBedform(SR2 chart,float scale,float footprint,uint seed,bool dark){
    float ratio=footprint/scale;
    if(ratio>=0.075)return SR2(0.0);
    SR2 lattice=chart/scale;
    if(max(abs(lattice.x),abs(lattice.y))>=1048576.0)return SR2(0.0);
    // A slowly varying material-space shear breaks up rows of patches;
    // its exact Jacobian also transforms their lighting gradients.
    SR2 broad=lattice*0.68;
    SRI broadCell=SRI(floor(broad));
    SR2 t=broad-floor(broad),blend=t*t*(3.0-2.0*t);
    uint corner=uint(broadCell.x)*0x9e3779b9u+uint(broadCell.y)*0x85ebca6bu;
    float a=float(macroMix32(seed^corner)>>16u)/65535.0;
    float b=float(macroMix32(seed^(corner+0x9e3779b9u))>>16u)/65535.0;
    float c=float(macroMix32(seed^(corner+0x85ebca6bu))>>16u)/65535.0;
    float d=float(macroMix32(seed^(corner+0x9e3779b9u+0x85ebca6bu))>>16u)/65535.0;
    SR2 drift=SR2(0.94,-0.83);
    lattice+=drift*mix(mix(a,b,blend.x),mix(c,d,blend.x),blend.y);
    SR2 shear=0.68*6.0*t*(1.0-t)*SR2(mix(b-a,d-c,blend.y),mix(c-a,d-b,blend.x));
    SRI cell=SRI(floor(lattice));
    uint hash=macroMix32(seed^(uint(cell.x)*0x9e3779b9u)^(uint(cell.y)*0x85ebca6bu));
    SR4 r=SR4(float(hash&255u),float((hash>>8u)&255u),
              float((hash>>16u)&255u),float(hash>>24u))/255.0;
    SR2 offset=lattice-floor(lattice)-0.5-(r.xy-0.5)*0.065;
    SR2 axis=normalize(SR2(0.83,(r.z-0.5)*2.1+0.28));
    SR2 across=SR2(-axis.y,axis.x);
    float u=dot(offset,axis),v=dot(offset,across);
    float rx=mix(0.38,0.46,r.y), ry=mix(0.27,0.39,r.w);
    float mask=max(1.0-u*u/(rx*rx)-v*v/(ry*ry),0.0);
    if(mask<=0.0)return SR2(0.0);
    float waveNumber=mix(30.0,45.0,r.x);
    float bend=(r.y-0.5)*2.1;
    float phase=waveNumber*(v+u*u*bend+u*v*(r.w-0.5))+6.28*r.z;
    float wave=sin(phase),quadrature=cos(phase);
    // Asymmetry exposes a steeper light-facing or shaded face per crest.
    float height=wave+0.22*(2.0*wave*quadrature);
    float derivative=quadrature+0.44*(quadrature*quadrature-wave*wave);
    SR2 envelopeGradient=-2.0*(u*axis/(rx*rx)+v*across/(ry*ry));
    SR2 phaseGradient=waveNumber*((2.0*u*bend+v*(r.w-0.5))*axis+(1.0+u*(r.w-0.5))*across);
    float amplitude=mix(0.018,0.054,r.w)*(dark?0.19:1.0);
    SR2 gradient=2.0*height*envelopeGradient+mask*derivative*phaseGradient;
    gradient+=dot(gradient,drift)*shear;
    return amplitude*(1.0-smoothstep(0.018,0.075,ratio))*mask*gradient;
}
SR3 macroSedimentNormal(SR3 n,SR2 uv,SR2 du,SR2 dv,SR3 dx,SR3 dy,
                        SR4 metric,SR4 detail,SRU keys){
    uint pattern=(keys.y>>8u)&255u;
    if((pattern!=5u&&pattern!=6u)||detail.x<=0.0||detail.w<=0.0||metric.z<=0.0)return n;
    SR2 chart=uv*metric.xy;
    du*=metric.xy;dv*=metric.xy;
    float footprint=max(max(length(du),length(dv)),max(abs(chart.x),abs(chart.y))*0.00000024);
    if(footprint>=metric.z*0.19)return n;
    bool dark=pattern==6u;
    SR2 slope=macroSedimentSlope(chart,metric.z,footprint,keys.x,dark);
    SR2 rotated=SR2(0.8*chart.x+0.6*chart.y,-0.6*chart.x+0.8*chart.y);
    SR2 fine=macroSedimentSlope(rotated+SR2(0.31,0.57)*metric.z,metric.z*0.49,
                               footprint,keys.x^0x73a92f5du,dark);
    slope+=0.7*SR2(0.8*fine.x-0.6*fine.y,0.6*fine.x+0.8*fine.y);
    slope+=macroSedimentBedform(chart,metric.z*2.5,footprint,keys.x^0x2479ccafu,dark);
    SR3 area=cross(dx,dy);
    float area2=dot(area,area);
    if(area2<=1e-32)return n;
    SR3 gradient=(dot(slope,du)*cross(dy,area)+dot(slope,dv)*cross(area,dx))/area2;
    return normalize(n-gradient*clamp(detail.x,0.0,1.0));
}
#undef SR2
#undef SR3
#undef SR4
#undef SRI
#undef SRU
)SHADER";
    return source;
}

} // namespace aiverse::render::macro
