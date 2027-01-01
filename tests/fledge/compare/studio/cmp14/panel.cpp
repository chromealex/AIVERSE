#include "apps/studio-native/StudioPanelInput.h"
#include "old_panel.h"
#include <iostream>
#include <random>
#include <chrono>
using namespace nemi;using namespace nemi::studio;
static std::mt19937 g(9);static int r(int n){return int(g()%unsigned(n));}
template<class T> T conv(const StudioPanelInput::Sample& s){T o;o.buttons=s.buttons;o.x=s.x;o.y=s.y;o.hasPointer=s.hasPointer;o.wheel=s.wheel;o.seconds=s.seconds;o.keys=s.keys;o.cancel=s.cancel;o.pressure=s.pressure;return o;}
int main(){using K=platform::Key;long n=0,bad=0,ev=0;std::map<std::string,long> kinds;
 for(int run=0;run<2500;++run){StudioPanelInput a;OldPanelInput b;StudioPanelInput::Sample s;const bool an=r(3)==0,hi=r(3)==0;
  for(int i=0;i<60;++i){std::vector<StudioPanelInput::Sample> A;std::vector<OldPanelInput::Sample> B;for(int k=r(4)+1;k-->0;){if(r(3)==0)s.buttons=r(3)?r(2):r(8);if(r(3)){s.x+=r(3)?r(5)-2:r(60)-30;s.y+=r(5)-2;}s.hasPointer=r(6)!=0;s.wheel=r(8)?0:r(9)-4;s.seconds=r(3)*.016;s.cancel=r(60)==0;s.pressure=r(3)?-1:r(11)/10.;
    for(K q:{K::R,K::Delete,K::Backspace,K::Escape,K::F2,K::F,K::D,K::Z,K::Y,K::LeftShift,K::LeftCtrl})s.keys[size_t(q)]=r(12)==0;A.push_back(s);B.push_back(conv<OldPanelInput::Sample>(s));}
   auto x=a.apply(A,an,hi);auto y=b.apply(B,an,hi);n+=A.size();ev+=x.size();bool same=x.size()==y.size();for(size_t k=0;same&&k<x.size();++k){auto&p=x[k];auto&q=y[k];++kinds[p.kind];same=p.kind==q.kind&&p.x==q.x&&p.y==q.y&&p.dx==q.dx&&p.dy==q.dy&&p.amount==q.amount&&p.shift==q.shift;}
   if(!same&&bad++<5){std::cout<<"differs\n";for(auto&p:x)std::cout<<" n "<<p.kind<<p.x<<","<<p.y<<" "<<p.amount;std::cout<<"\n";for(auto&p:y)std::cout<<" o "<<p.kind<<p.x<<","<<p.y<<" "<<p.amount;std::cout<<"\n";}}}
 std::cout<<n<<" samples "<<ev<<" events, differ "<<bad<<"\n";for(auto&[k,c]:kinds)std::cout<<k<<" "<<c<<"  ";std::cout<<"\n";
 StudioPanelInput a;OldPanelInput b;std::vector<StudioPanelInput::Sample> A(1);A[0].hasPointer=true;A[0].buttons=1;std::vector<OldPanelInput::Sample> B(1);B[0]=conv<OldPanelInput::Sample>(A[0]);
 auto t=[&](auto& in,auto& v){auto t0=std::chrono::steady_clock::now();for(int i=0;i<20000;++i){v[0].x=i%500;in.apply(v);}return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t0).count()/20000;};
 double o=t(b,B),w=t(a,A);std::cout<<"sample us "<<o<<" -> "<<w<<"\n";return bad!=0;}
