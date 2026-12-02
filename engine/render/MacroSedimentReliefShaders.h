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
// Stationary height and analytic slope. All four corners belong to the
// chart, so crests may continue through as many cells as the bank occupies.
SR3 macroSedimentHeight(SR2 lattice,uint seed){
    SRI cell=SRI(floor(lattice));
    uint corner=uint(cell.x)*0x9e3779b9u+uint(cell.y)*0x85ebca6bu;
    float a=float(macroMix32(seed^corner)>>16u)/65535.0;
    float b=float(macroMix32(seed^(corner+0x9e3779b9u))>>16u)/65535.0;
    float c=float(macroMix32(seed^(corner+0x85ebca6bu))>>16u)/65535.0;
    float d=float(macroMix32(seed^(corner+0x9e3779b9u+0x85ebca6bu))>>16u)/65535.0;
    SR2 f=lattice-floor(lattice),t=f*f*(3.0-2.0*f);
    SR2 slope=6.0*f*(1.0-f)*SR2(mix(b-a,d-c,t.y),mix(c-a,d-b,t.x));
    return SR3(mix(mix(a,b,t.x),mix(c,d,t.x),t.y),slope);
}
SR2 macroSedimentBedform(SR2 chart,float scale,float footprint,uint seed,bool dark){
    float ratio=footprint/scale;
    if(ratio>=0.075)return SR2(0.0);
    SR2 p=chart/scale;
    if(max(abs(p.x),abs(p.y))>=1048576.0)return SR2(0.0);
    // Loose banks fill decimetre patches. Pressure-compacted areas retain
    // the smaller isolated impressions. A shear curves the ridges through
    // cell boundaries; the second oblique height field splits their ends.
    SR3 bank=macroSedimentHeight(p*0.68,seed);
    float t=clamp((bank.x-0.30)*2.5,0.0,1.0);
    float mask=t*t*(3.0-2.0*t);
    // Compacted banks still retain a shallow relief floor.
    mask=0.20+0.80*mask;
    SR2 drift=SR2(0.87,-0.83),shear=bank.yz*0.68;
    SR2 offset=p+drift*bank.x;
    SR2 u=SR2(1.48,0.63),v=SR2(-2.87,6.52);
    SR3 longField=macroSedimentHeight(SR2(dot(offset,u),dot(offset,v)),seed^0x39ee8c09u);
    SR2 u2=SR2(2.56,-0.60),v2=SR2(1.97,5.45);
    SR3 crossField=macroSedimentHeight(SR2(dot(offset,u2),dot(offset,v2)),seed^0xb65129eau);
    float h=(longField.x-0.5)+0.4*(crossField.x-0.5);
    SR2 gradient=longField.y*u+longField.z*v+0.4*(crossField.y*u2+crossField.z*v2);
    // Short, oblique cuts break the smooth faces. Their physical spacing
    // is finer, so attenuate this band before the wider banks disappear.
    float fineWeight=0.26*(1.0-smoothstep(0.009,0.041,ratio));
    if(fineWeight>0.0){
        SR2 u3=SR2(5.2,2.1),v3=SR2(-3.9,14.4);
        SR3 cuts=macroSedimentHeight(SR2(dot(offset,u3),dot(offset,v3)),seed^0xfa619567u);
        h+=fineWeight*(cuts.x-0.5);
        gradient+=fineWeight*(cuts.y*u3+cuts.z*v3);
    }
    gradient+=dot(gradient,drift)*shear;
    float amplitude=dark?0.049:0.40;
    return amplitude*(1.0-smoothstep(0.018,0.075,ratio))*
           (mask*gradient+h*(12.0*t*(1.0-t))*shear);
}
SR3 macroSedimentNormal(SR3 n,SR2 uv,SR2 du,SR2 dv,SR3 dx,SR3 dy,
                        SR4 metric,SR4 detail,SRU keys){
    uint pattern=(keys.y>>8u)&255u;
    if((pattern!=5u&&pattern!=6u)||detail.x<=0.0||detail.w<=0.0||metric.z<=0.0)return n;
    SR2 chart=uv*metric.xy;
    du*=metric.xy;dv*=metric.xy;
    float footprint=max(max(length(du),length(dv)),max(abs(chart.x),abs(chart.y))*0.00000024);
    if(footprint>=metric.z*0.19||footprint<=metric.z*0.00055)return n;
    float meso=smoothstep(0.00055,0.0025,footprint/metric.z);
    bool dark=pattern==6u;
    SR2 slope;
    if(dark){
        slope=macroSedimentSlope(chart,metric.z,footprint,keys.x,dark);
        SR2 rotated=SR2(0.8*chart.x+0.6*chart.y,-0.6*chart.x+0.8*chart.y);
        SR2 fine=macroSedimentSlope(rotated+SR2(0.31,0.57)*metric.z,metric.z*0.49,
                                   footprint,keys.x^0x73a92f5du,dark);
        slope+=0.7*SR2(0.8*fine.x-0.6*fine.y,0.6*fine.x+0.8*fine.y);
        slope+=macroSedimentBedform(chart,metric.z*2.5,footprint,keys.x^0x2479ccafu,dark);
    }else{
        // Sand is compacted in irregular patches. Two near-isotropic fields
        // give it rounded hollows without a common ridge direction.
        SR2 p=chart/metric.z;
        if(max(abs(p.x),abs(p.y))>=262144.0)return n;
        SR2 u=SR2(0.94,0.38),v=SR2(-0.41,1.02);
        SR3 hollows=macroSedimentHeight(SR2(dot(p,u),dot(p,v)),keys.x);
        slope=0.22*(hollows.y*u+hollows.z*v);
        float fine=1.0-smoothstep(0.028,0.11,footprint/metric.z);
        if(fine>0.0){
            SR2 a=SR2(4.67,-3.22),b=SR2(3.41,4.80);
            SR3 grit=macroSedimentHeight(SR2(dot(p,a),dot(p,b)),keys.x^0xfa619567u);
            slope+=fine*0.066*(grit.y*a+grit.z*b);
        }
        slope*=1.0-smoothstep(0.10,0.19,footprint/metric.z);
    }
    SR3 area=cross(dx,dy);
    float area2=dot(area,area);
    if(area2<=1e-32)return n;
    SR3 gradient=(dot(slope,du)*cross(dy,area)+dot(slope,dv)*cross(area,dx))/area2;
    return normalize(n-gradient*(meso*clamp(detail.x,0.0,1.0)));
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
