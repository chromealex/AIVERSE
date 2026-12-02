#pragma once
namespace aiverse::render::hybrid {
// Shader arithmetic shared by Metal and Vulkan. Interpolate the certified
// interval at the hit, not the triangle centroid. Keep unknown on an
// uncertain texel footprint, malformed metadata, or uncertain cutoff.
inline constexpr char hybridAoAlphaTraceMath[]=R"S(
int alphaAddress(int p,int size,bool repeat){
 if(!repeat)return clamp(p,0,size-1);
 int v=p%size;return v<0?v+size:v;
}
vec2 alphaInterval(uint bits){
 uint lo=bits&255u,hi=(bits>>8u)&255u;
 if((bits>>16u)!=0u||lo>hi)return vec2(-1.0);
 return vec2(float(lo),float(hi))/255.0;
}
vec2 alphaLinear(vec2 a,vec2 b,vec2 c,vec2 d,float x,float y){
 return mix(mix(a,b,x),mix(c,d,x),y);
}
)S";
inline constexpr char hybridAoAlphaTraceHit[]=R"S(
   if(tri.c.w!=1.0){
    if(!(tri.c.w<=-1.0&&tri.c.w>=-4000000.0&&floor(tri.c.w)==tri.c.w))return;
    uint meta=uint(-tri.c.w-1.0);
    if(meta>=counts.y)return;
    AlphaTriangle am=alphaTriangles[meta];
    uint page=am.page.x,aw=am.page.y,ah=am.page.z,af=am.page.w;
    if(aw==0u||ah==0u||aw>4096u||ah>4096u||(af&~31u)!=0u||((af&16u)!=0u&&((af&1u)==0u||aw>64u||ah>64u))||
       page>=traversal.z||aw*ah>traversal.z-page)return;
    bool fractional=(af&8u)!=0u;
#ifndef AO_TRANSMISSION
    if(fractional)return;
#endif
    vec2 uv0=am.uv01.xy,uv1=am.uv01.zw,uv2=am.uv2Alpha01.xy;
    if(!(abs(uv0.x)<=1e6&&abs(uv0.y)<=1e6&&abs(uv1.x)<=1e6&&abs(uv1.y)<=1e6&&
         abs(uv2.x)<=1e6&&abs(uv2.y)<=1e6))return;
    float a0=am.uv2Alpha01.z,a1=am.uv2Alpha01.w,a2=am.alpha2CutoffError.x;
    float cut=am.alpha2CutoffError.y,uvError=am.alpha2CutoffError.z,alphaError=am.alpha2CutoffError.w;
    if(!(a0>=0.0&&a0<=1.0&&a1>=0.0&&a1<=1.0&&a2>=0.0&&a2<=1.0&&
         cut>=0.0&&cut<=1.0&&(!fractional||cut==0.0)&&uvError>=0.0&&uvError<=0.25&&alphaError>=0.0&&alphaError<=1.0))return;
    // A one-texel interval is invariant under every supported address
    // and filter mode. No UV seam can change this coverage.
    vec2 interval;
    if(aw==1u&&ah==1u){
     interval=alphaInterval(alphaTexels[page]);
     if(interval.x<0.0)return;
    }else{
    vec2 uv=uv0*w+uv1*u+uv2*v;
    // g bounds the barycentric error; the producer's UV error also covers
    // vertex transform/interpolation and sampler-coordinate arithmetic.
    vec2 guard=vec2(uvError)+g*(abs(uv1-uv0)+abs(uv2-uv0));
    vec2 dim=vec2(float(aw),float(ah));
    bool nearest=(af&1u)!=0u;
    vec2 bias=vec2(nearest?0.0:0.5);
    vec2 pLo=(uv-guard)*dim-bias,pHi=(uv+guard)*dim-bias;
    // Bound integer conversion and reject footprints crossing a cell edge.
    // These are unknown, not transparent; no false miss at wrap seams.
    if(!(abs(pLo.x)<=8e6&&abs(pLo.y)<=8e6&&abs(pHi.x)<=8e6&&abs(pHi.y)<=8e6&&
         pLo.x<=pHi.x&&pLo.y<=pHi.y))return;
    vec2 cell=floor(pLo),cellHi=floor(pHi);
    if((af&16u)!=0u){
     if(cellHi.x-cell.x>1.0||cellHi.y-cell.y>1.0){uncertain=true;continue;}
     // The stored cell hull already includes every possible source
     // filter tap/mip for the closed cell. Union neighbouring cells
     // when a bounded UV guard straddles a cell edge or repeat seam.
     interval=vec2(1.0,0.0);
     for(int sy=int(cell.y);sy<=int(cellHi.y);++sy)
      for(int sx=int(cell.x);sx<=int(cellHi.x);++sx){
       int ax=alphaAddress(sx,int(aw),(af&2u)!=0u);
       int ay=alphaAddress(sy,int(ah),(af&4u)!=0u);
       vec2 q=alphaInterval(alphaTexels[page+uint(ay)*aw+uint(ax)]);
       if(q.x<0.0)return;
       interval=vec2(min(interval.x,q.x),max(interval.y,q.y));
      }
    }else{
    if(cell.x!=cellHi.x||cell.y!=cellHi.y){uncertain=true;continue;}
    int ix=int(cell.x),iy=int(cell.y);
    int x0=alphaAddress(ix,int(aw),(af&2u)!=0u);
    int y0=alphaAddress(iy,int(ah),(af&4u)!=0u);
    interval=alphaInterval(alphaTexels[page+uint(y0)*aw+uint(x0)]);
    if(interval.x<0.0)return;
    if(!nearest){
     int x1=alphaAddress(ix+1,int(aw),(af&2u)!=0u);
     int y1=alphaAddress(iy+1,int(ah),(af&4u)!=0u);
     vec2 b1=alphaInterval(alphaTexels[page+uint(y0)*aw+uint(x1)]);
     vec2 c1=alphaInterval(alphaTexels[page+uint(y1)*aw+uint(x0)]);
     vec2 d1=alphaInterval(alphaTexels[page+uint(y1)*aw+uint(x1)]);
     if(b1.x<0.0||c1.x<0.0||d1.x<0.0)return;
     // Bilinear extrema over a rectangular subcell occur at its corners.
     vec2 fLo=clamp(pLo-cell,vec2(0.0),vec2(1.0));
     vec2 fHi=clamp(pHi-cell,vec2(0.0),vec2(1.0));
     vec2 s0=alphaLinear(interval,b1,c1,d1,fLo.x,fLo.y);
     vec2 s1=alphaLinear(interval,b1,c1,d1,fHi.x,fLo.y);
     vec2 s2=alphaLinear(interval,b1,c1,d1,fLo.x,fHi.y);
     vec2 s3=alphaLinear(interval,b1,c1,d1,fHi.x,fHi.y);
     interval=vec2(min(min(s0.x,s1.x),min(s2.x,s3.x)),max(max(s0.y,s1.y),max(s2.y,s3.y)));
    }
    }
    }
    float va=a0*w+a1*u+a2*v,vaGuard=g*(abs(a1-a0)+abs(a2-a0));
    float low=max(0.0,interval.x*clamp(va-vaGuard,0.0,1.0)-alphaError);
    float high=min(1.0,interval.y*clamp(va+vaGuard,0.0,1.0)+alphaError);
    if(!(low>=0.0&&low<=high&&high<=1.0))return;
#ifdef AO_TRANSMISSION
    if(fractional){
     // Each certified sheet intersection contributes once. Straight-ray
     // scalar throughput is order-independent; no refraction or volume.
     if(++layers>32u)return;
     // Distance weighted AO attenuation remains consistent with the opaque
     // smoothstep falloff. The nearest binary blocker is applied separately.
     vec2 falloff=vec2(clamp((t-err)/end,0.0,1.0),clamp((t+err)/end,0.0,1.0));
     falloff=falloff*falloff*(vec2(3.0)-2.0*falloff);
     vec2 stepVisibility=vec2(1.0-high*(1.0-falloff.x),1.0-low*(1.0-falloff.y));
     visibilityInterval=clamp(visibilityInterval*stepVisibility+vec2(-1e-5,1e-5),vec2(0.0),vec2(1.0));
     throughputInterval=clamp(throughputInterval*vec2(1.0-high,1.0-low)+vec2(-1e-5,1e-5),vec2(0.0),vec2(1.0));
     continue;
    }
#endif
    if(high<cut)continue; // certified transparent: continue to geometry behind
    if(low<cut){uncertain=true;continue;}
    // Surviving cutout is a two-sided opaque blocker at the same ray t.
   }
)S";
}
