#define main main_cmp
#include "cmp.cpp"
#undef main
#include <chrono>
int main(){auto p=Json::parse(R"({"samples":[{"cancel":false,"buttons":1,"dx":3.5,"dy":-2,"wheel":0,"height":384,"seconds":0.016,"keys":["KeyW","ShiftLeft"]}],"camera":{"x":1,"y":2,"z":3,"distance":40,"yaw":20,"pitch":35,"ortho":false},"session":"12"})");
auto t=[&](const char* w,auto f){for(int k=0;k<3;++k){auto a=std::chrono::steady_clock::now();size_t s=0;for(int i=0;i<20000;++i)s+=f();if(k==2)std::cout<<w<<" "<<std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-a).count()/20000<<" ns "<<s<<"\n";}};
t("input old",[&]{return was::readPreviewInput(p).size();});t("input new",[&]{return now::readPreviewInput(p).size();});t("camera old",[&]{return size_t(was::readPreviewCamera(p).x);});t("camera new",[&]{return size_t(now::readPreviewCamera(p).x);});t("id old",[&]{return was::readPreviewId(p,"session");});t("id new",[&]{return now::readPreviewId(p,"session");});}
