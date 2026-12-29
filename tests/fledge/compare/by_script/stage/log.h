#pragma once
#include <cstdio>
#include <cstring>
#include <string>
#include <cmath>
// script S (what happened) and results R
inline FILE*S,*R;
inline uint32_t bits(float v){uint32_t b=0x7fc00000u;if(v==v)std::memcpy(&b,&v,4);return b;}
inline uint32_t rbits(float v){return v==0?0:bits(v);}
inline void s(float v){fprintf(S," %u",bits(v));}
inline void s(int v){fprintf(S," %d",v);}
inline void s(const std::string&v){fprintf(S," %s",v.empty()?"-":v.c_str());}
inline void s(const nemi::render::float3&v){s(v.x);s(v.y);s(v.z);}
inline void s(const nemi::render::quat&v){s(v.x);s(v.y);s(v.z);s(v.w);}
inline void s(const nemi::render::mat4&v){for(float x:v.m)s(x);}
template<class...T>void op(const char*o,const T&...v){fprintf(S,"%s",o);(s(v),...);fprintf(S,"\n");}
inline void r(float v){fprintf(R," %x",rbits(v));}
inline void r(double v){r(float(v));}
inline void r(int v){fprintf(R," %d",v);}
inline void r(size_t v){fprintf(R," %d",int(v));}
inline void r(bool v){fprintf(R," %d",int(v));}
inline void r(const std::string&v){fprintf(R," '%s'",v.c_str());}
inline void r(const nemi::render::float3&v){r(v.x);r(v.y);r(v.z);}
template<class T>struct Hash{};
inline uint64_t fold(uint64_t h,float v){return (h^rbits(v))*1099511628211ull;}
inline void r(const nemi::render::Pose&p){uint64_t h=1469598103934665603ull,w=h;for(auto&n:p){for(float v:{n.t.x,n.t.y,n.t.z,n.r.x,n.r.y,n.r.z,n.r.w,n.s.x,n.s.y,n.s.z})h=fold(h,v);for(float v:n.w)w=fold(w,v);}
 fprintf(R," %llu %llu",(unsigned long long)h,(unsigned long long)w);if(getenv("FULL"))for(auto&n:p)for(float v:{n.t.x,n.t.y,n.t.z,n.r.x,n.r.y,n.r.z,n.r.w,n.s.x,n.s.y,n.s.z})fprintf(R," %g",double(v));}
inline void r(const std::vector<float>&v){uint64_t h=1469598103934665603ull;for(float x:v)h=fold(h,x);fprintf(R," %d %llu",int(v.size()),(unsigned long long)h);}
template<class...T>void out(const char*o,const T&...v){fprintf(R,"%s",o);(r(v),...);fprintf(R,"\n");}
inline void model(const nemi::render::Model&m){using namespace nemi::render;
 op("M",int(m.nodes.size()),int(m.clips.size()));
 for(auto&n:m.nodes){fprintf(S,"N");s(n.name);s(n.parent);s(n.mesh);s(n.skin);s(n.t);s(n.r);s(n.s);for(float w:n.weights)s(w);fprintf(S,"\n");}
 for(auto&c:m.clips){op("C",c.name,c.duration,int(c.channels.size()));for(auto&k:c.channels){fprintf(S,"K");s(k.node);s(int(k.path));s(int(k.interp));s(int(k.times.size()));s(int(k.values.size()));for(float t:k.times)s(t);for(float v:k.values)s(v);fprintf(S,"\n");}}}
inline void json(const char*o,const std::string&t){fprintf(S,"%s %s\n",o,t.c_str());}
inline void open(const char*n){S=fopen((std::string(n)+".script").c_str(),"w");R=fopen((std::string(n)+".old").c_str(),"w");if(getenv("NOBUF")){setvbuf(S,0,_IONBF,0);setvbuf(R,0,_IONBF,0);}}
template<class P>void params(const P&p){for(auto&[k,v]:p.values)op("p",k,v);for(auto&[k,v]:p.vectors)op("v",k,v);}
