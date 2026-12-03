#include "engine/render/MacroSurfaceRayProgram.h"
#include "engine/render/graph/TextureGraphTemplates.h"
#include <cstdio>
#include <cassert>
#include <thread>
#include <atomic>
using namespace aiverse::render;
int main(int argc,char**argv){
 auto all=texture_graph::templates();int count=0;auto info=fopen("catalog.txt","w");
 for(auto& row:all.items()){
 auto n=row.getStr("name");if(!n.starts_with("macro_"))continue;
 auto r=macro::SurfaceRayProgram::compile(texture_graph::compile(row["graph"]));assert(r);
 const auto& m=r->metric();int N=256;std::vector<float> data(N*N);std::atomic<int> next(0);
 std::vector<std::thread> jobs;
 for(int k=0;k<16;++k)jobs.emplace_back([&]{for(int y;(y=next.fetch_add(1))<N;)for(int x=0;x<N;x++)
 data[y*N+x]=(2*r->field({(x+.5f)/N,(y+.5f)/N},{0.f,0.f},0.f).value-1)*m.bound*1000;});
 for(auto& t:jobs)t.join();auto f=fopen((n+".bin").c_str(),"wb");assert(f);fwrite(data.data(),4,data.size(),f);fclose(f);
 fprintf(info,"%s %f %f %f\n",n.c_str(),m.tileU*1000,m.tileV*1000,m.bound*1000);fflush(info);
 puts(n.c_str());fflush(stdout);++count;}
 assert(count==16);fclose(info);}
