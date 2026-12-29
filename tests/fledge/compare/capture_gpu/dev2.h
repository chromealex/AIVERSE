#include "tests/fledge/recorder.h"
#include <bit>
struct Dev:Recorder{Dev(){about.backend=gfx::Backend::Vulkan;}
void beginFrame(int w,int h)override{add("frame"),add(uint64_t(w)),add(uint64_t(h));++fence;}void endFrame()override{add("frame ends");}};
inline void prep(Dev&d,int k){state=88172645463325252ull+uint64_t(k)*7919;digest=2166136261u;d.refuses=k%4==0?0:k%4==1?200:k%4==2?20:8;d.compute=k%13!=12;}
