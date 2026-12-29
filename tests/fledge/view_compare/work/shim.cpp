// same calls, old code
#include "iface.h"
#include "engine/ui/UiColor.h"
#include "engine/ui/UiPatch.h"
#include "engine/fledge/MapPicture.h"
#include <cstring>
void old_premul(uint8_t*,size_t);std::vector<float> old_quads(const int*,const int*,float,float,int,int,float);
namespace oldrun{using namespace nemi;
void premultiplyLinearSrgb8(uint8_t*p,size_t n){old_premul(p,n);}}
