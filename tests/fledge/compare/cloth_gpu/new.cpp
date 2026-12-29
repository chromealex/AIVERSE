extern "C" {
#include "lab.h"
}
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/cloth.h"
#include "engine/compute/shaders/generated/volume.h"
#include "engine/render/shaders/generated/cloth_draw.h"
#include "dev.h"
int main(int c,char**v){int one=c>1?atoi(v[1]):-1;namespace s=nemi::render::cloth_draw;auto a=nemi::compute::cloth::cloth(),b=nemi::compute::volume::press();
 for(int k=0;k<400;k++){if(one>=0&&k!=one)continue;Dev d;prep(d,k);nemi::gfx::DeviceDoor door(d);
 auto T=[](const char*c){return fl_cstr(c);};fl_str t[3]={T(s::kVertex),T(s::kFragment),T(s::kMetal)};uint64_t sum=0;lab_run(k,door.door(),&a,&b,fl_arr_str{t,3},{[](void*p,int64_t v){*(uint64_t*)p=uint64_t(v);},&sum});if(lab_error())puts(lab_error());add(d.gone);add(d.many);printf("%d %llu %u\n",k,(unsigned long long)sum,digest);}}
