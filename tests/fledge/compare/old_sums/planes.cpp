#include <cstdint>
#include "engine/view/Frustum.h"
#include <vector>
#include <cstdio>
#include <limits>
using namespace nemi::spatial;using namespace nemi;using V=std::array<float,3>;using P=std::array<float,4>;
uint64_t s,h;void reset(){s=88172645463325252ull;h=1469598103934665603ull;}
int64_t nx(){s^=s<<13;s^=s>>7;s^=s<<17;return int64_t(s>>1);}
float some(int64_t n){return float(nx()%(2*n+1)-n);}
void add(int64_t v){h=(h^uint64_t(v))*1099511628211ull;}
V pl(int64_t n,float k){float x=some(n),y=some(n),z=some(n);return{x*k,y*k,z*k};}
V plus(V a,V b){for(int i=0;i<3;++i)a[i]=a[i]+std::fabs(b[i]);return a;}
render::float3 f3(V a){return{a[0],a[1],a[2]};}
int main(){
 reset();for(int i=0;i<60000;++i){V n=pl(1000,.37f),l=pl(1000,.13f),u=plus(l,pl(1000,i%2==0?0.f:.031f));P p{n[0],n[1],n[2],0};V q=planeSupportPoint(p,l,u);
  float d=n[0]*q[0]+n[1]*q[1]+n[2]*q[2];p[3]=i%3==0?some(100000):-d;
  add(planeRejectsAabb<PlaneBoundary::Exact>(p,l,u));add(planeRejectsAabb<PlaneBoundary::Conservative>(p,l,u));add(planeRejectsSphere(p,l,some(50)*.1f,1.7f));}
 printf("planes %llu\n",(unsigned long long)h);
 reset();for(int i=0;i<4000;++i){render::mat4 m{};for(int c=0;c<4;++c){V v=pl(1000,.01f);float w=0;if(i%100)w=some(1000)*.02f;else v={0,0,0};float r[4]={v[0],v[1],v[2],w};for(int k=0;k<4;++k)m.at(k,c)=r[k];}
  auto f=view::SideFrustum::fromViewProjection(m,i%2==0);
  for(int q=0;q<20;++q){V l=pl(1000,.01f);add(f.visibleAABB(f3(l),f3(plus(l,pl(100,.07f)))));add(f.visibleSphere(f3(l),some(100)*.05f));}}
 printf("sides %llu\n",(unsigned long long)h);
 reset();for(int i=0;i<60000;++i){V l=pl(100,.1f),u=plus(l,pl(100,.07f)),f=pl(200,.1f),w=pl(i%4==0?1:100,.03f);if(i%10==0)f=l;if(i%500==0)w[0]=std::numeric_limits<float>::quiet_NaN();
  add(rayAabbDirect(l,u,f,w,9.f,1e-6f));float nr=0;bool r=rayAabbReciprocal(l,u,f,rayAabbFlooredInverse(w,1e-6f),9.f,1.00001f,nr);add(r);if(r)add(int64_t(nr*65536.f));
  float a=0,b=0;add(rayAabbPickInterval<RaySlabArithmetic::Divide>(l,u,f,w,.5f,20.f,1e-8f,a,b));add(int64_t(a*65536.f));add(int64_t(b*65536.f));
  a=b=0;add(rayAabbPickInterval<RaySlabArithmetic::MultiplyInverse>(l,u,f,w,.5f,20.f,1e-8f,a,b));add(int64_t(a*65536.f));add(int64_t(b*65536.f));}
 printf("rays %llu\n",(unsigned long long)h);
 reset();struct Q{float x,y;};for(int i=0;i<3000;++i){std::vector<Q>c;for(int k=0;k<i%9;++k){float x=some(40),y=some(40);c.push_back({x*.3f,y*.3f});}
  for(int q=0;q<30;++q){double x=double(some(40)*.3f),y=double(some(40)*.3f);add(evenOddContains(c,x,y));}}
 printf("polygons %llu\n",(unsigned long long)h);
}
