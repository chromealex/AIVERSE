extern "C" {
#include "lab.h"
}
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/debris.h"
#include "engine/compute/shaders/generated/load_paths.h"
#include "engine/compute/shaders/generated/fracture_cells.h"
#include "tests/fledge/recorder.h"
#include "run.h"
int main(int c,char**v){int one=c>1?atoi(v[1]):-1,N=c>2?atoi(v[2]):400;using namespace nemi::compute;nemi::compute::Kernel all[]={debris::moveBodies(),debris::meet(),debris::settle(),load_paths::damage(),load_paths::begin(),load_paths::nextLayer(),load_paths::passDown(),load_paths::shareDown(),load_paths::findBelow(),load_paths::bending(),fracture_cells::label(),fracture_cells::measure()};
 for(int k=0;k<N;k++){if(one>=0&&k!=one)continue;Dev d;prep(d,k);nemi::gfx::DeviceDoor door(d);uint64_t sum=1469598103934665603ull;
#if NEMI_NUMERIC_FLOAT
 if(k%4<3)sum=lab_run_float(k);
#else
 if(k%4<3)sum=lab_run(k);else sum=lab_device(k,door.door(),{[](void*p,int32_t i)->void*{return (nemi::compute::Kernel*)p+i;},all});
#endif
 if(lab_error())puts(lab_error());printf("%d %llu %u\n",k,(unsigned long long)sum,digest);}}
