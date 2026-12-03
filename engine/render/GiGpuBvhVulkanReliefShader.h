// Vulkan ALR2 ray helpers, matching GiGpuBvhMetalReliefShader.h.
// Included inside the shared alpha BVH shader; no extra buffer bindings.
#pragma once
#define AIVERSE_GLSL_GI_BVH_RELIEF R"GLSL(
#if defined(LUMAWEAVE_RELIEF_VISIBILITY)
bool lumaReliefFinite(float v){return !isnan(v)&&!isinf(v);}
bvec2 lumaReliefFinite(vec2 v){return bvec2(lumaReliefFinite(v.x),lumaReliefFinite(v.y));}
bvec3 lumaReliefFinite(vec3 v){return bvec3(lumaReliefFinite(v.x),lumaReliefFinite(v.y),lumaReliefFinite(v.z));}
bvec4 lumaReliefFinite(vec4 v){return bvec4(lumaReliefFinite(v.x),lumaReliefFinite(v.y),lumaReliefFinite(v.z),lumaReliefFinite(v.w));}
// Validate the physical SSBO extent as well as relative descriptor offsets.
// ALR2 never borrows a legacy ALPH tail or a missing status service node.
bool lumaReliefHeaderValid(){
    uint h=alphaHeaderNode(),n=uint(nodes.length());
    if(p.control.x==0u||h>=n)return false;
    uvec4 header=nodes[h].meta;
    if(header.x!=0x414c5232u||header.y==0u||header.y>uint(triangles.length())||
       header.y>header.w/12u||header.z>(header.w-header.y*12u)/4u)return false;
    uint tailWords=header.w/4u+(header.w%4u==0u?0u:1u);
    return tailWords<=n-h-1u&&lumaReliefFinite(nodes[h].lo.x)&&
        nodes[h].lo.x>=0.0&&nodes[h].lo.x<=20.0;
}
// ALR2 descriptor: original 12-word coverage row plus a relative source
// descriptor. The immutable host validates every byte and chart. Check
// range/encoding again before interpreting an offset as height data.
struct LumaReliefDesc {
    uint encoding,width,height,data,mode,seed;
    vec2 metric;
    float bound,cell,minDiameter,maxDiameter,grainHeight,aspect,density;
};
bool lumaReliefRange(uint at,uint count,uint words){
    return at<=words&&count<=words-at;
}
bool lumaReliefDescriptor(uint at,out LumaReliefDesc result){
    uint words=nodes[alphaHeaderNode()].meta.w;
    if(!lumaReliefRange(at,16u,words))return false;
    LumaReliefDesc d;
    d.encoding=alphaWord(at);
    d.width=alphaWord(at+1u);d.height=alphaWord(at+2u);
    d.data=alphaWord(at+3u);
    d.metric=vec2(alphaFloat(at+4u),alphaFloat(at+5u));
    d.bound=alphaFloat(at+6u);d.mode=alphaWord(at+7u);
    if(d.encoding>1u||d.mode>1u||d.width<2u||d.height<2u||d.width>512u||d.height>512u||
       !all(lumaReliefFinite(d.metric))||any(lessThan(d.metric,vec2(1e-5)))||any(greaterThan(d.metric,vec2(1e4)))||
       !lumaReliefFinite(d.bound)||!(d.bound>0.0)||d.bound>10.0)return false;
    uint bytes=d.width*d.height*(d.encoding+1u);
    if(alphaWord(at+15u)!=bytes||
       !lumaReliefRange(d.data,(bytes+3u)/4u,words))return false;
    d.seed=alphaWord(at+8u);d.cell=alphaFloat(at+9u);
    d.minDiameter=alphaFloat(at+10u);d.maxDiameter=alphaFloat(at+11u);
    d.grainHeight=alphaFloat(at+12u);d.aspect=alphaFloat(at+13u);
    d.density=alphaFloat(at+14u);
    if(d.mode==1u&&(!all(lumaReliefFinite(vec4(d.cell,d.minDiameter,d.maxDiameter,d.grainHeight)))||
       !lumaReliefFinite(d.aspect)||!lumaReliefFinite(d.density)||d.cell<1e-6||d.cell>1e3||
       !(d.minDiameter>0.0)||d.maxDiameter<d.minDiameter||d.maxDiameter>d.cell||
       !(d.grainHeight>0.0)||min(d.grainHeight,d.bound)>.5*d.cell||
       !(d.aspect>0.0)||d.aspect>1.0||!(d.density>0.0)||d.density>1.0))return false;
    result=d;return true;
}
uint lumaReliefByte(uint base,uint byteIndex){
    return (alphaWord(base+byteIndex/4u)>>(8u*(byteIndex%4u)))&255u;
}
float lumaReliefTexel(LumaReliefDesc d,ivec2 cell){
    uint x=uint(alphaAddress(cell.x,int(d.width),true));
    uint y=uint(alphaAddress(cell.y,int(d.height),true));
    uint i=(y*d.width+x)*(d.encoding+1u);
    uint r=lumaReliefByte(d.data,i);
    if(d.encoding==0u)return clamp((float(r)*(1.0/255.0)*2.0-1.0)*d.bound,-d.bound,d.bound);
    uint g=lumaReliefByte(d.data,i+1u);
    int code=int((r<<8u)|g)-32768;
    return clamp(float(clamp(code,-32767,32767))*(d.bound/32767.0),-d.bound,d.bound);
}
float lumaReliefBilinear(LumaReliefDesc d,vec2 uv){
    vec2 pos=fract(uv)*vec2(d.width,d.height)-.5;
    ivec2 cell=ivec2(floor(pos));vec2 f=pos-vec2(cell);
    float a=mix(lumaReliefTexel(d,cell),
                lumaReliefTexel(d,cell+ivec2(1,0)),f.x);
    float b=mix(lumaReliefTexel(d,cell+ivec2(0,1)),
                lumaReliefTexel(d,cell+ivec2(1,1)),f.x);
    return mix(a,b,f.y);
}
// Stable quadratic root policy from the native MACRO raster height shader.
bool lumaReliefAcceptRoot(float r,float start,float dt,float maxRay) {
    if(!(r>=-1e-5&&r<=1.00001))return false;
    float t=start+clamp(r,0.0,1.0)*dt;
    return t>0.0&&t<maxRay;
}
float lumaReliefLastRoot(float a,float b,float c,float start,float dt,float maxRay) {
    float scale=max(abs(a),max(abs(b),abs(c)));
    if(!(scale>0.0))return -1.0;
    a/=scale;b/=scale;c/=scale;
    // The shader uses float; the CPU oracle uses double. Prefer the
    // stable quadratic form, including the near-linear case.
    if(abs(a)<=1e-7){
        if(abs(b)<=1e-7)return -1.0;
        float r=-c/b;
        return lumaReliefAcceptRoot(r,start,dt,maxRay)?clamp(r,0.0,1.0):-1.0;
    }
    float disc=b*b-4.0*a*c;
    if(disc<0.0)return -1.0;
    float s=sqrt(disc),q=-0.5*(b+(b<0.0?-s:s));
    float r0=q==0.0?-b/(2.0*a):q/a;
    float r1=q==0.0?r0:c/q;
    float best=-1.0;
    if(lumaReliefAcceptRoot(r0,start,dt,maxRay))best=clamp(r0,0.0,1.0);
    if(lumaReliefAcceptRoot(r1,start,dt,maxRay))best=max(best,clamp(r1,0.0,1.0));
    return best;
}
// A miss is complete. An exhausted 64-cell walk is not: discard all
// provisional roots, even if a near ridge was seen in the prefix.
bool lumaReliefSubstrate(LumaReliefDesc d,
        vec2 uv,vec3 dir,float fade,float maxRay,out float best){
    best=0.0;
    if(!(fade>0.0))return true;
    vec2 dim=vec2(d.width,d.height),delta=dim/d.metric*dir.xy;
    vec2 x0=fract(uv)*dim-.5;
    float limit=min(d.bound*fade/dir.z,maxRay);
    if(!(limit>0.0)||!all(lumaReliefFinite(delta)))return false;
    ivec2 cell=ivec2(floor(x0));
    if(delta.x<0.0&&x0.x==float(cell.x))cell.x-=1;
    if(delta.y<0.0&&x0.y==float(cell.y))cell.y-=1;
    float start=0.0,candidate=0.0;
    for(int i=0;i<64;++i){
        float tx=delta.x==0.0?limit:(float(cell.x+(delta.x>0.0?1:0))-x0.x)/delta.x;
        float ty=delta.y==0.0?limit:(float(cell.y+(delta.y>0.0?1:0))-x0.y)/delta.y;
        float end=min(limit,min(tx,ty));
        if(!lumaReliefFinite(end)||end<start)return false;
        float h00=lumaReliefTexel(d,cell);
        float h10=lumaReliefTexel(d,cell+ivec2(1,0));
        float h01=lumaReliefTexel(d,cell+ivec2(0,1));
        float h11=lumaReliefTexel(d,cell+ivec2(1,1));
        float a=h10-h00,b=h01-h00,c=h11-h10-h01+h00,dt=end-start;
        vec2 f0=x0+delta*start-vec2(cell),e=delta*dt;
        if(dt>0.0){
            float r=lumaReliefLastRoot(fade*c*e.x*e.y,
                fade*(a*e.x+b*e.y+c*(f0.x*e.y+f0.y*e.x))-dir.z*dt,
                fade*(h00+a*f0.x+b*f0.y+c*f0.x*f0.y)-dir.z*start,start,dt,maxRay);
            if(r>=0.0){
                float t=start+r*dt;
                if(t>candidate&&t<maxRay)candidate=t;
            }
        }
        if(end>=limit){best=candidate;return true;}
        if(tx<=end)cell.x+=delta.x>0.0?1:-1;
        if(ty<=end)cell.y+=delta.y>0.0?1:-1;
        start=end;
    }
    return false;
}
// Anchored union, not additive depth. Bound the complete swept window
// before evaluating any ellipsoid, and retain only complete substrate on
// incomplete grain coverage. Same hash/jitter as the standalone path.
float lumaReliefComposite(LumaReliefDesc d,
        vec2 uv,vec3 dir,float footprint,float substrateFade,float maxRay,float substrate){
    if(d.mode!=1u)return substrate;
    vec2 lattice=uv*d.metric/d.cell;
    if(!all(lumaReliefFinite(lattice))||max(abs(lattice.x),abs(lattice.y))>=1048576.0)return substrate;
    float fp=max(max(footprint/d.cell,
        max(abs(lattice.x),abs(lattice.y))*0.0000002384185791015625),1e-8);
    float fade=smoothstep(2.0,8.0,d.maxDiameter/d.cell/fp);
    float baseH=min(d.grainHeight,d.bound)/d.cell*fade;
    if(!(baseH>1e-6))return substrate;
    float total=d.bound/d.cell,rayCells=maxRay/d.cell;
    float reach=min(total,total*substrateFade+baseH);
    float travel=min(rayCells,reach/dir.z);
    vec2 sweep=dir.xy*travel;
    if(!all(lumaReliefFinite(sweep))||any(greaterThan(abs(sweep),vec2(64.0))))return substrate;
    vec2 floored=floor(lattice),frac=lattice-floored,end=frac+sweep;
    ivec2 lo=ivec2(floor(min(frac,end)-.5)),hi=ivec2(floor(max(frac,end)+.5));
    ivec2 span=hi-lo+1;
    if(any(lessThanEqual(span,ivec2(0)))||span.x*span.y>64)return substrate;
    ivec2 origin=ivec2(floored);
    float best=substrate/d.cell;
    for(int y=lo.y;y<=hi.y;++y)for(int x=lo.x;x<=hi.x;++x){
        ivec2 key=origin+ivec2(x,y);
        if(d.density<1.0&&lumaGrainRandom(d.seed,key,0u)>=d.density)continue;
        vec2 jitter=vec2(.35)+.3*vec2(lumaGrainRandom(d.seed,key,1u),lumaGrainRandom(d.seed,key,2u));
        float z=0.0;
        if(substrateFade>0.0){
            vec2 anchor=(vec2(key)+jitter)*d.cell/d.metric;
            vec2 texels=anchor*vec2(d.width,d.height);
            if(!all(lumaReliefFinite(texels))||max(abs(texels.x),abs(texels.y))>=1048576.0)return substrate;
            float h=lumaReliefBilinear(d,anchor);
            if(!lumaReliefFinite(h)||abs(h)>d.bound*(1.0+1e-6))return substrate;
            z=clamp(h/d.cell*substrateFade,-total,total);
        }
        float h=min(baseH,total-z);
        if(h<=1e-6||z+h<=0.0)continue;
        float ru=.5*(d.minDiameter+(d.maxDiameter-d.minDiameter)*lumaGrainRandom(d.seed,key,3u))/d.cell;
        float rv=ru*(d.aspect+(1.0-d.aspect)*lumaGrainRandom(d.seed,key,4u));
        if(ru<=1e-6||rv<=1e-6)continue;
        vec2 centre=vec2(x,y)+jitter-frac;
        float originRay=z/dir.z;
        if(originRay>=rayCells)continue;
        vec3 q=vec3((dir.xy*originRay-centre)/vec2(ru,rv),0.0);
        vec3 direction=dir/vec3(ru,rv,h);
        float a=dot(direction,direction),b=dot(q,direction),c=dot(q,q)-1.0,disc=b*b-a*c;
        if(!lumaReliefFinite(disc)||!(disc>=0.0&&a>0.0))continue;
        float localT=(-b+sqrt(disc))/a,t=originRay+localT;
        if(!lumaReliefFinite(t)||t<=best||t>=rayCells||t*dir.z>total*(1.0+1e-6))continue;
        // Upper hemisphere only, matching the anchored CPU oracle.
        if((q+direction*localT).z<0.0)continue;
        best=t;
    }
    return best*d.cell;
}
float lumaReliefDistance(uint triangle,
        float u,float v,float baseHit,float limit,vec2 cone,vec3 e1,vec3 e2,vec3 direction){
    uvec4 header=nodes[alphaHeaderNode()].meta;
#if defined(LUMAWEAVE_TERRAIN_RELIEF_VISIBILITY)
    if(header.x!=0x414c5233u||triangle>=header.y)return baseHit;
#else
    if(header.x!=0x414c5232u||triangle>=header.y)return baseHit;
#endif
    uint at=triangle*12u;
    if(!lumaReliefRange(at,12u,header.w)||alphaWord(at)!=0xfffffffdu)return baseHit;
    LumaReliefDesc d;
    if(!lumaReliefDescriptor(alphaWord(at+7u),d))return baseHit;
    vec2 a=vec2(alphaFloat(at+1u),alphaFloat(at+2u));
    vec2 b=vec2(alphaFloat(at+3u),alphaFloat(at+4u));
    vec2 c=vec2(alphaFloat(at+5u),alphaFloat(at+6u));
    vec2 du=(b-a)*d.metric,dv=(c-a)*d.metric;
    float jac=du.x*dv.y-du.y*dv.x;
    if(!lumaReliefFinite(jac)||abs(jac)<max(length(du)*length(dv),1e-30)*1e-4)return baseHit;
    vec3 U=(e1*dv.y-e2*du.y)/jac,V=(e2*du.x-e1*dv.x)/jac;
    if(!all(lumaReliefFinite(U))||!all(lumaReliefFinite(V))||
       abs(dot(U,U)-1.0)>.02||abs(dot(V,V)-1.0)>.02||abs(dot(U,V))>.02)return baseHit;
    U=normalize(U);V=normalize(V-U*dot(U,V));
    vec3 face=cross(e1,e2);float n2=dot(face,face);
    if(!lumaReliefFinite(n2)||!(n2>1e-20))return baseHit;
    vec3 N=face/sqrt(n2);
    if(abs(dot(normalize(cross(U,V)),N))<.995)return baseHit;
    vec3 dir=vec3(dot(-direction,U),dot(-direction,V),dot(-direction,N));
    if(!all(lumaReliefFinite(dir))||dir.z<.6||abs(dot(dir,dir)-1.0)>1e-3)return baseHit;
    vec2 uv=a*(1.0-u-v)+b*u+c*v,texels=uv*vec2(d.width,d.height);
    if(!all(lumaReliefFinite(texels))||max(abs(texels.x),abs(texels.y))>=1048576.0)return baseHit;
    float ratio=clamp(baseHit/max(limit,1e-6),0.0,1.0);
    float radius=cone.x+(cone.y-cone.x)*ratio;
    vec2 metricUv=uv*d.metric;
    float footprint=max(2.0*radius/dir.z,max(abs(metricUv.x),abs(metricUv.y))*0.0000002384185791015625);
    if(!lumaReliefFinite(footprint)||footprint<0.0)return baseHit;
    vec2 density=vec2(d.width,d.height)/d.metric;
    float fade=1.0-smoothstep(.25,1.0,footprint*max(density.x,density.y));
    vec2 travel=abs(dir.xy)*(d.bound*fade/dir.z);
    float scale=60.0/max(60.0,dot(travel,density));
    if(d.mode==1u)scale=min(scale,8.0*d.cell/max(8.0*d.cell,travel.x+travel.y));
    fade*=scale;
    float maxRay=baseHit-.001,substrate=0.0;
    if(!(maxRay>0.0)||!lumaReliefSubstrate(d,uv,dir,fade,maxRay,substrate))return baseHit;
    float positive=lumaReliefComposite(d,uv,dir,footprint,fade,maxRay,substrate);
    if(!lumaReliefFinite(positive)||positive<=0.0||positive>2.0*d.bound)return baseHit;
    float corrected=baseHit-positive;
    return corrected>.001&&corrected<=baseHit?corrected:baseHit;
}
#endif
)GLSL"
