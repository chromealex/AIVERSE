#pragma once
// One body for GLSL ES 3.00 and MSL: the macros of WeatherVolumes.cpp hide the difference.
// Helpers take what they need as arguments, because MSL helpers cannot see the uniforms.
#include "WebShaderSource.h"
namespace aiverse::render::weather {
AIVERSE_WEB_SHADER_SOURCE(helpers,
    R"(
// how: radius, grown, waterspout, angle; lean: x, z, phase of the waves, rise of the noise in cells.
vec2 funnelAxis(float s,float ceiling,vec4 how,vec4 lean){
    return lean.xy*ceiling*pow(s,1.5)+how.x*(vec2(sin(s*5.2-lean.z),cos(s*4.1-lean.z+1.0))*1.5*s*(1.0-s*.6)+vec2(sin(s*13.0+lean.z*2.0),cos(s*11.0+lean.z*2.0))*.22*s);
}
float funnelWide(float s,float ceiling,float radius){return radius*(.50+.42*exp(-s*11.0)+1.15*s)+ceiling*.44*pow(s,4.2);}
// x: cloud, y: dust or spray; extinction per metre. p from the foot.
vec2 funnelMatter(vec3 p,float ceiling,vec4 how,vec4 lean,bool fine){
    float s=clamp(p.y/ceiling,0.0,1.0);vec2 r=p.xz-funnelAxis(s,ceiling,how,lean);
    float q=length(r),wide=funnelWide(s,ceiling,how.x),c=cos(how.w),n=sin(how.w);vec2 m=vec2(0.0);
    // It turns as one piece: rings with speeds of their own would wind the noise up into threads.
    vec3 w=vec3(r.x*c-r.y*n,p.y*.42,r.x*n+r.y*c)/(how.x*1.1);w.y-=lean.w;w+=vec3(128.0);
    float a=.5,b=0.0;
    if(q<wide*2.6+how.x*5.0){a=.66*fogNoise(w)+.34*fogNoise(w*2.3+vec3(17,31,7));if(fine)b=fogNoise(w*5.1+vec3(43,11,29))-.5;}
    float down=1.0-smoothstep(1.0-how.y*1.12-.10,1.0-how.y*1.12+.02,s),rough=mix(.72,.80,smoothstep(.5,1.0,s));
    float e=q/wide+(a-.5)*rough*1.6+b*.55;
    m.x=(1.0-smoothstep(.78,1.08,e))*(1.0-down)*mix(2.75,1.1,smoothstep(.6,1.0,s))/how.x*(1.0-smoothstep(.97,1.03,p.y/ceiling));
    // Under the cloud a dark lid turns with it, lower than the rest.
    if(s>.62){float lid=1.0-smoothstep(.55,1.1,q/(ceiling*.95)+(a-.5)*.9),low=ceiling*(1.0-.16*lid*(.5+a));
        m.x=max(m.x,.012*lid*smoothstep(low-ceiling*.05,low+ceiling*.04,p.y)*min(how.y*2.0,1.0));}
    // What it tears off the ground flies round in a bowl that opens upwards.
    float g=p.y/(how.x*mix(3.2,2.2,how.z));
    if(g<1.6){float bowl=how.x*mix(1.35,1.1,how.z)*(1.0+1.5*sqrt(max(g,0.0))),z=q/bowl+(a-.5)*1.5+b*.5;
        m.y=(1.0-smoothstep(.72,1.18,z))*exp(-g*1.9)*(.5+a)*mix(1.65,1.43,how.z)/how.x*smoothstep(.55,.95,how.y)*(1.0-smoothstep(1.1,1.6,g));}
    return m;
}
// shape: eye, outer radius, height, strength; turn: angle, sense, 0, 0. p from the middle of the underside.
float hurricaneMatter(vec3 p,vec4 shape,vec4 turn,bool fine){
    float r=length(p.xz),x=r/shape.x;if(r>=shape.y||p.y<0.0||x<.55)return 0.0;
    float out_=r/shape.y,top=shape.z*mix(1.0,.42,smoothstep(1.6/max(shape.y/shape.x,2.0),1.0,out_));if(p.y>top*1.1)return 0.0;
    float angle=atan2_(p.z,p.x),spin=turn.x*turn.y;
    vec2 d=vec2(cos(-spin)*p.x-sin(-spin)*p.z,sin(-spin)*p.x+cos(-spin)*p.z)/shape.x;
    // Every octave is turned against the axes and the last one, or the cells of the noise show as ledges.
    vec3 e=vec3(d.x,p.y/shape.x*1.2,d.y)*2.2,q=vec3(.36*e.x+.48*e.y-.80*e.z,-.80*e.x+.60*e.y,.48*e.x+.64*e.y+.60*e.z)+vec3(128.0);
    vec3 q2=vec3(q.x*.8+q.z*.6,q.y+q.x*.3,q.z*.8-q.x*.6)*2.3,q3=vec3(q.x*.28-q.z*.96,q.y-q.z*.35,q.z*.28+q.x*.96)*5.3;
    float n=.54*fogNoise(q)+(fine?.29*fogNoise(q2)+.17*fogNoise(q3):.23);
    float arms=.5+.5*cos(2.0*(angle-spin)+turn.y*3.1*log(max(x,.6)));
    float wall=smoothstep(.86,1.06,x+(n-.5)*.22)*(1.0-smoothstep(1.9,3.0,x)),bands=smoothstep(.50,.88,arms*.75+(n-.35)*1.1)*(1.0-smoothstep(.55,1.0,out_))*smoothstep(1.2,2.2,x);
    float cover=max(wall,bands),h=p.y/top;
    return shape.w*cover*smoothstep(0.0,.06,h)*(1.0-smoothstep(.62+.38*n,.80+.38*n,h))*smoothstep(.22,.55,n+cover*.25)*14.0/shape.z;
}
// ---- a wall of dust. q: across its way, along it, over its ground. way: x, z, half its width, full height T; at.w: height now.
float frontRim(float s){return 9000.0*sin(s/67000.0+.4)+5000.0*sin(s/23000.0+2.6)+2600.0*sin(s/38000.0+1.1)+2300.0*abs(sin(s/11000.0+.6*sin(s/27000.0)))+800.0*abs(sin(s/2700.0+.9*sin(s/7100.0)));}
float frontInside(vec2 q,vec4 way,float size){
    float deep=way.z*.5,u=q.x/way.z,v=q.y/deep,k=length(vec2(u,v)),slope=length(vec2(u*.5,v));
    return (slope>1e-3?deep*k*(1.0-k)/slope:deep)+frontRim(atan2_(u,v)*way.z*.75/size)*size*smoothstep(-.5,.3,v);
}
vec3 frontPlace(vec3 p,vec4 at,vec4 way){vec3 d=p-at.xyz;return vec3(d.x*way.y-d.z*way.x,d.x*way.x+d.z*way.y,d.y);}
// x: metres inside the smooth body, y: behind the edge at the foot. Steep, leaning back only near its top; lower behind its head.
vec2 frontBody(vec3 q,vec4 at,vec4 way,float size){
    float H=at.w,s=max(q.z,0.0)/H,in_=frontInside(q.xy,way,size);
    return vec2(min((in_-way.w*(.16*s+.95*s*s*s*s))*.86,H*(1.0-.28*smoothstep(1.0,7.0,in_/H))-q.z),in_);
}
// A billow: round outside, a crease where two meet. The crease is where noise of slopes is nought:
// noise of values would draw its square cells there.
float frontSlope(vec3 i,vec3 f){float h=fogHash(i);return dot(vec3(h,fract(h*61.7),fract(h*3719.3))*2.0-vec3(1.0),f);}
float frontPuff(vec3 p){
    vec3 i=floor(p),f=p-i,w=f*f*f*(f*(f*6.0-vec3(15.0))+vec3(10.0));vec2 o=vec2(0.0,1.0);
    float a=mix(mix(frontSlope(i,f),frontSlope(i+o.yxx,f-o.yxx),w.x),mix(frontSlope(i+o.xyx,f-o.xyx),frontSlope(i+o.yyx,f-o.yyx),w.x),w.y);
    float b=mix(mix(frontSlope(i+o.xxy,f-o.xxy),frontSlope(i+o.yxy,f-o.yxy),w.x),mix(frontSlope(i+o.xyy,f-o.xyy),frontSlope(i+vec3(1.0),f-vec3(1.0)),w.x),w.y);
    return min(abs(mix(a,b,w.z))*2.0,1.0);
}
// Loss of light per metre. foot: metres a pixel covers there.
float frontMatter(vec3 q,float foot,vec4 at,vec4 way,vec4 roll,bool fine){
    float H=at.w,T=way.w,A=.55*H;vec2 b=frontBody(q,at,way,roll.w);if(b.x<-A||q.z<-.1*T)return 0.0;
    float y=q.y/(way.z*.5),far=1.0;
    // Behind its head it is torn into long streaks and thins out.
    if(y<.75){float k=.65*fogNoise(vec3((.94*q.x+.34*q.y)/(way.z*.16),(.94*q.y-.34*q.x)/(way.z*.5),7.0)+vec3(128.0))+.35*fogNoise(vec3((.94*q.x+.34*q.y)/(way.z*.05),(.94*q.y-.34*q.x)/(way.z*.17),19.0)+vec3(128.0))-.45,rear=1.0-smoothstep(-.1,.75,y);
        b.x=min(b.x,(b.y-rear*way.z*(.12+.7*k))*.5);if(b.x<-A)return 0.0;far=smoothstep(-.95,.45,y+k*2.4*rear+.25*(1.0-rear));}
    vec3 r=vec3(.80*q.x+.60*q.y,.80*q.y-.60*q.x,q.z);
    float big=fogNoise(r/(T*2.6)+vec3(128.0,128.0,128.0-roll.x*.24)),wide=frontPuff(r/(T*.62)+vec3(128.0,131.0,128.0-roll.x)+vec3(0.0,0.0,big));
    float x=(big-.5)*1.05+(wide-.36)*.62;
    if(foot<T*.10)x+=(frontPuff(r.yxz/(T*.20)+vec3(141.0,128.0,128.0-roll.y)+vec3(wide*.5))-.36)*.30;
    if(fine&&foot<T*.03)x+=(frontPuff(r/(T*.06)+vec3(128.0,149.0,128.0-roll.z))-.36)*.12;
    float s=clamp(q.z/H,0.0,1.0),d=b.x+x*A*(.35+.65*smoothstep(0.0,.45,s))*(1.0-.55*smoothstep(.95,1.35,q.z/H));if(d<=0.0)return 0.0;
    return smoothstep(0.0,mix(.045,.17,s)*T+foot*2.0,d)*mix(52.0,17.0,s)/T*mix(.006,1.0,far*far*far)*(.55+.9*big);
}
vec2 cylinderHit(vec3 o,vec3 d,float radius,float low,float high,float cap){
    float a=dot(d.xz,d.xz),b=dot(o.xz,d.xz),c=dot(o.xz,o.xz)-radius*radius,t0=0.0,t1=cap;
    if(a<1e-9){if(c>0.0)return vec2(1,-1);}
    else {float q=b*b-a*c;if(q<=0.0)return vec2(1,-1);q=sqrt(q);t0=max(t0,(-b-q)/a);t1=min(t1,(-b+q)/a);}
    if(abs(d.y)<1e-6){if(o.y<low||o.y>high)return vec2(1,-1);}
    else {float u=(low-o.y)/d.y,v=(high-o.y)/d.y;t0=max(t0,min(u,v));t1=min(t1,max(u,v));}
    return vec2(t0,t1);
}
)");
AIVERSE_WEB_SHADER_SOURCE(body,
    R"(
vec2 uv=UV(s);vec4 background=COLOR(uv);float depth=DEPTH(uv);
// The ray comes from the camera's own axes: from an inverted matrix it would shake over tens of kilometres.
vec3 origin=eye.xyz,dir=rayX.xyz*(s.x*2.0-1.0)+rayY.xyz*(s.y*2.0-1.0)+rayZ.xyz;float stretch=length(dir);dir/=stretch;
float reach=depth<.9999999?min(rayZ.w/(depth*px.w+1.0-px.w-eye.w)*stretch,200000.0):200000.0,mu=dot(dir,sun.xyz);
float jit=fract(52.9829189*fract(dot(floor(s/px.xy),vec2(.06711056,.00583715))));
float g=.45,phase=mix(.55,(1.0-g*g)/pow(max(1.0+g*g-2.0*g*mu,.001),1.5),.45);
float trans=1.0,first=reach;vec3 lit=vec3(0.0);
// ---- a hurricane, the farthest and largest
if(shape.w>0.0){
    vec3 o=origin-center.xyz;vec2 hit=cylinderHit(o,dir,shape.y,0.0,shape.z*1.1,reach);
    if(hit.y>hit.x){float ds=min((hit.y-hit.x)/params.x,shape.x*1.5),t=hit.x+ds*jit;first=min(first,hit.x);
        for(int i=0;i<96;++i){if(t>=hit.y||trans<.01)break;vec3 p=o+dir*t;float k=hurricaneMatter(p,shape,turn,ds<shape.x);
            if(k>0.0){float optical=0.0;for(int j=1;j<=3;++j){float l=shape.z*.16*float(j*j);optical+=hurricaneMatter(p+sun.xyz*l,shape,turn,false)*shape.z*.16*float(2*j-1);}
                float x=1.0-exp(-k*ds);lit+=trans*x*(sunColor.rgb*phase*.62*(exp(-optical)+.18*exp(-optical*.18))+skyColor.rgb*(.25+.45*clamp(p.y/shape.z,0.0,1.0)));trans*=1.0-x;t+=ds;}
            else t+=ds*1.6;}
    }
}
// ---- funnels
vec3 side=normalize(vec3(sun.x,.35,sun.z)+vec3(1e-3)),open=(sunColor.rgb*(.07+.30*params.y)+skyColor.rgb*.56);
float glow=dot(dir,side);glow=.75+.65*glow*glow*step(0.0,glow);
for(int f=0;f<4;++f){if(how[f].x<=0.0)continue;
    vec3 o=origin-foot[f].xyz;float B=foot[f].w;vec2 mid=lean[f].xy*B*.4;vec2 hit=cylinderHit(o-vec3(mid.x,0.0,mid.y),dir,B*.95+how[f].x*8.0,-2.0,B*1.03,reach);
    if(hit.y<=hit.x)continue;float t=hit.x;bool begun=false;
    for(int i=0;i<96;++i){if(float(i)>=params.x||t>=hit.y||trans<.02)break;
        vec3 p=o+dir*t;float h01=clamp(p.y/B,0.0,1.0),R=funnelWide(h01,B,how[f].x),off=length(p.xz-funnelAxis(h01,B,how[f],lean[f]));
        // Far from it the stride is the way to its skin.
        float wideAt=max(R*1.75,p.y<how[f].x*7.0?how[f].x*5.2:0.0);if(p.y>B*.60)wideAt=max(wideAt,B*1.05);
        float gap=off-wideAt,unit_=how[f].x*.1;if(gap>unit_){t+=max(gap*.75,unit_);continue;}
        float ds=clamp(max(R*.13,max(off-R*1.45,0.0)*.4),unit_*.6,max(unit_*.6,B*.09));if(!begun){t+=ds*(jit-.5);begun=true;p=o+dir*t;}
        vec2 m=funnelMatter(p,B,how[f],lean[f],true);float k=m.x+m.y;
        if(k>1e-6){float x=1.0-exp(-k*ds);vec2 toward=funnelMatter(p+side*max(R*.55,unit_*2.0),B,how[f],lean[f],false),above=funnelMatter(p+vec3(0,1,0)*max(R*.7,unit_*4.0),B,how[f],lean[f],false);
            float shade=exp(-(toward.x+toward.y)*max(R*.75,unit_*3.0)*1.1),roof=exp(-(above.x+above.y)*max(R*.7,unit_*4.0)*.6),under=1.0-.72*smoothstep(.45,1.0,h01);
            vec3 tone=mix(mix(vec3(.47,.49,.52),vec3(.66,.69,.72),how[f].z),dust[f].rgb*.85,m.y/k),c=open*(shade*1.05*glow+roof*.34+.17)*under*tone;
            c+=vec3(1.0,.36,.07)*dust[f].w*3.0*exp(-h01*5.0)*(.4+.6*fogNoise(p/how[f].x*2.0+vec3(128.0,128.0-lean[f].w*2.0,128.0)));
            c+=vec3(.72,.82,1.0)*params.z*.25;first=min(first,t);lit+=trans*x*c;trans*=1.0-x;}
        t+=ds;}
}
// ---- a wall of dust
if(frontAt.w>0.0){
    float T=frontWay.w,H=frontAt.w;vec3 o=origin-frontAt.xyz;vec2 hit=cylinderHit(o,dir,frontWay.z*1.35,-.1*T,H*1.6,reach);
    if(hit.y>hit.x){float t=hit.x,ds=0.0;bool begun=false;
        // The head throws light back at who looks away from the star, and lets some through its thin top.
        float g2=.35,many=mix(1.0,(1.0-g2*g2)/pow(max(1.0+g2*g2-2.0*g2*mu,.001),1.5),.5);
        for(int i=0;i<150;++i){if(t>=hit.y||trans<.012||(begun&&float(i)>params.x+60.0))break;
            vec3 p=origin+dir*t,q=frontPlace(p,frontAt,frontWay);float foot=t*px.y*1.2;
            // Not further than one may go and still meet no billow.
            float s=clamp(q.z/H,0.0,1.0),lean=.16+3.8*s*s*s,in_=frontInside(q.xy,frontWay,frontRoll.w),a=(T*(.16*s+.95*s*s*s*s)-in_)*.86;
            if(q.z<H)a/=sqrt(1.0+lean*lean*T*T/(H*H));float gap=max(a,q.z-H)-.56*H;
            if(gap>H*.04){t+=max(gap*.85,T*.03);continue;}
            ds=max(max(min(T*.03,2.0+t*.25),foot*.7),begun?T*.02:0.0);if(in_>3.0*H)ds=max(ds,H*.35);if(!begun){t+=ds*(jit-.5);begun=true;}
            float k=frontMatter(q,foot,frontAt,frontWay,frontRoll,true)*frontTint.w*(1.0-.85*params.w);
            if(k>1e-7){float od=0.0,h=T*.05,u=0.0;
                for(int j=0;j<3;++j){od+=frontMatter(frontPlace(p+sun.xyz*(u+h*.6),frontAt,frontWay),max(foot,h*.5),frontAt,frontWay,frontRoll,false)*h;u+=h;h*=2.7;}
                od*=frontTint.w;float body=max(min(in_-T*(.16*s+.95*s*s*s*s),H-q.z)+.2*H,0.0),deep=exp(-body/(.55*T)),open_=(.16+.84*smoothstep(0.0,1.0,s))*mix(.35,1.0,deep);
                // Light that went from grain to grain takes their colour each time.
                vec3 c=frontTint.rgb,tone=mix(vec3(1.0),c/max(c.r,.01),.45+.35*(1.0-exp(-od*.4)));
                vec3 L=(sunColor.rgb*(.40*many*(exp(-od)+.45*exp(-od*.25)+.10*exp(-od*.05)))*smoothstep(-.05,.05,sun.y)+skyColor.rgb*.62*open_)*c*tone*mix(.5,1.0,smoothstep(-.05,.6,s))+vec3(.72,.82,1.0)*params.z*.06*c;
                L=mix(L,c*.65*(skyColor.rgb*.75+sunColor.rgb*.30*params.y),params.w);
                float x=1.0-exp(-k*ds);first=min(first,t);lit+=trans*x*L;trans*=1.0-x;}
            t+=ds;}
    }
}
// ---- the veil: what hangs in the air between the eye and everything behind, cloud included
vec3 color=background.rgb*trans+lit;
if(veil.w>0.0){float away=trans<.5?min(first,reach):reach;float see=exp(-veil.w*min(away,60000.0));
    vec3 air=veil.rgb*(skyColor.rgb*.75+sunColor.rgb*.30*params.y)+vec3(.72,.82,1.0)*params.z*.12;color=color*see+air*(1.0-see);}
RETURN(vec4(color,background.a));
)");
// A line of two world points that keeps its width in metres and never gets thinner than a pixel.
// style: side -1..1, end 0 or 1, half width in metres, brightness; tint.w: 1 for light, 0 for matter.
AIVERSE_WEB_SHADER_SOURCE(lineVertex,
    R"(
vec4 A=vp*vec4(a,1),B=vp*vec4(b,1);vec4 pos=vec4(2,2,2,1);float fade=0.0;float nearW=.05;
if(A.w>nearW||B.w>nearW){
    // The end behind the eye is pulled forward to the near side.
    if(A.w<nearW)A=mix(A,B,(nearW-A.w)/(B.w-A.w));
    if(B.w<nearW)B=mix(B,A,(nearW-B.w)/(A.w-B.w));
    vec2 view=vec2(.5)/px.xy,e=(B.xy/B.w-A.xy/A.w)*view;float size=length(e);e=size>1e-4?e/size:vec2(0,1);
    pos=A;if(style.y>.5)pos=B;
    float least=mix(.7,3.2,tint.w),half_=style.z*lens.x/pos.w,drawn=max(half_,least);
    pos.xy+=(vec2(-e.y,e.x)*style.x*drawn+e*(style.y*2.0-1.0)*.7)/view*pos.w;
    fade=style.w*mix(sqrt(min(half_/least,1.0)),1.0,tint.w);
}
)");
AIVERSE_WEB_SHADER_SOURCE(lineFragment,
    R"(
if(FRAG.z>DEPTH(FRAG.xy*px.xy))DISCARD;
float x=abs(across.x),core=1.0-smoothstep(.12,.34,x),halo=exp(-x*x*7.0)*.10*(1.0-x);
float cover=mix(1.0-x*x,core+halo,tint.w)*across.y;
RETURN(vec4(tint.rgb*cover,cover*(1.0-tint.w)));
)");
}
