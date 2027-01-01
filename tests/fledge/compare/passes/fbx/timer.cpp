#include "engine/render/Model.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iterator>
using namespace nemi::render;
int main(int c,char**a){ for(int k=1;k<c;++k){ std::ifstream in(a[k],std::ios::binary); std::string b((std::istreambuf_iterator<char>(in)),{}); double best=1e9; size_t v=0;
 for(int i=0;i<(b.size()>100000?9:300);++i){ auto t=std::chrono::steady_clock::now(); std::vector<std::string> w; auto m=loadFbx("a.fbx",b,[](const std::string&,std::string&){return false;},&w); v=m->vertices.size()+m->clips.size(); best=std::min(best,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()); }
 std::printf("%s %.2f ms (%zu)\n",a[k],best,v);} }
