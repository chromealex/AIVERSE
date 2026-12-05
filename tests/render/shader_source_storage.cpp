// Compiler-only smoke and exact shader dump for old/new source comparisons.
// No driver or runtime dependency.
#include <cstring>
#include <fstream>
#include <iostream>
#include <string_view>
#ifndef AIVERSE_SHADER_SOURCE_HEADER
#define AIVERSE_SHADER_SOURCE_HEADER "engine/render/Shaders.h"
#endif
#include AIVERSE_SHADER_SOURCE_HEADER

int main(int argc,char** argv){
    using namespace aiverse::render::shaders;
    const std::string_view glsl(kLitFS),msl(kLitMSL);
    if(glsl.size()<24000||msl.size()<15000||
       glsl.find("void main()")==std::string_view::npos||
       msl.find("fs_main")==std::string_view::npos||
       glsl.find("nereidRapidField")==std::string_view::npos||
       msl.find("nereidRapidField")==std::string_view::npos||
       kLitFS[glsl.size()]!='\0'||kLitMSL[msl.size()]!='\0'){
        std::cerr<<"FAIL shader source storage: incomplete shader\n";return 1;
    }
    if(argc==3){
        std::ofstream a(argv[1],std::ios::binary),b(argv[2],std::ios::binary);
        a.write(glsl.data(),static_cast<std::streamsize>(glsl.size()));
        b.write(msl.data(),static_cast<std::streamsize>(msl.size()));
        if(!a||!b)return 2;
    }else if(argc!=1)return 2;
    std::cout<<"PASS shader source storage GLSL="<<glsl.size()<<" MSL="<<msl.size()<<"\n";
    return 0;
}
