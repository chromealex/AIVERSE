extern "C" {
#include "lab.h"
}
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/motion_capture.h"
#include "engine/compute/shaders/generated/pose_image.h"
#include "dev2.h"
#include <vector>
int main(){using namespace nemi::compute;namespace m=motion_capture;namespace p=pose_image;
 std::vector<Kernel>a{m::smoothPoints(),m::evenBones(),m::pictureScale(),m::solve(),m::fingers(),m::face(),m::smoothFace(),m::keepFeet()},b{p::crop(),p::peaks(),p::lines()};
 auto f=[](void*c,int32_t i)->void*{return &(*(std::vector<Kernel>*)c)[i];};
 for(int k=0;k<300;k++){Dev d;prep(d,k);nemi::gfx::DeviceDoor door(d);lab_run(k,door.door(),{f,&a},{f,&b},{[](void*,int64_t v){add(uint64_t(v));},nullptr});if(lab_error())puts(lab_error());printf("%d %u\n",k,digest);}}
