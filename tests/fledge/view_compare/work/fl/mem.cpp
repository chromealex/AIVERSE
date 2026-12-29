#include <cstdio>
#include <chrono>
#include <algorithm>
#include "tests/fledge/trace_device.h"
#include "engine/platform/Platform.h"
#include "engine/render/ImGuiLayer.h"
#include "engine/render/FlatDraw.h"
#include "third_party/imgui/imgui.h"
using namespace nemi;static float W=480,H=300,D=1;
#include "stubs.h"
static long rss(){long a,b;FILE*f=fopen("/proc/self/statm","r");fscanf(f,"%ld %ld",&a,&b);fclose(f);return b*4;}
struct Q:TraceDevice{void updateBuffer(gfx::BufferHandle,const void*,size_t,size_t)override{}void setUniforms(int,const void*,size_t)override{}};
int main(){Q a,b;render::ImGuiLayer g;g.init(a,"f",17);render::FlatDraw f;f.init(b,"f",17);using C=std::chrono::steady_clock;double t[2]{};
 for(int i=0;i<60000;++i){char s[32];snprintf(s,32,"Рыцарь %d",i%997);auto x=C::now();
  g.newFrame(.016);auto*l=ImGui::GetForegroundDrawList();for(int k=0;k<30;++k){float X=k*13,Y=k*7;l->AddRectFilled({X,Y},{X+40,Y+5},0xff00ff00,2);l->AddRect({X,Y},{X+40,Y+5},0xff000000,2);l->AddCircleFilled({X,Y},9,0x80ffffff);auto e=ImGui::GetFont()->CalcTextSizeA(20,1e9,0,s);l->AddText(ImGui::GetFont(),20,{X-e.x/2,Y},~0u,s);}g.render();auto y=C::now();
  f.newFrame();for(int k=0;k<30;++k){float X=k*13,Y=k*7;f.rect(X,Y,X+40,Y+5,0xff00ff00,2);f.frame(X,Y,X+40,Y+5,0xff000000,2);f.disc(X,Y,9,0x80ffffff);auto e=f.textSize(20,s);f.text(20,X-e.x/2,Y,~0u,s);}f.render();auto z=C::now();
  t[0]+=std::chrono::duration<double>(y-x).count();t[1]+=std::chrono::duration<double>(z-y).count();if(i%15000==1000)printf("%d rss %ld\n",i,rss());}
 printf("us per frame: imgui %.1f flat %.1f\n",t[0]/.06,t[1]/.06);fflush(stdout);_exit(0);}
