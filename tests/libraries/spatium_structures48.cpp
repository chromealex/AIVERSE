// The neighbours of the cells of the cube-sphere.
#include "engine/spatial/CubeSphere.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace nemi::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>20)std::exit(1);}}while(0)

static void testCellsAround(){
    CubeSphere cs(6);
    std::vector<int32_t> out;
    cubeSphereCellsAround(cs,0,6,10,out);CHECK(out.size()==size_t(cs.cellCount())&&out.front()==10);
    for(int c=0;c<cs.cellCount();++c){
        cubeSphereCellsAround(cs,c,1,0,out);
        CHECK(std::is_sorted(out.begin(),out.end()));
        CHECK(std::adjacent_find(out.begin(),out.end())==out.end());
        CHECK(std::find(out.begin(),out.end(),c)!=out.end());
        int nb[8];const int n=cs.neighbors8(c,nb);
        for(int k=0;k<n;++k)CHECK(std::find(out.begin(),out.end(),nb[k])!=out.end());
    }
}

int main(){
    testCellsAround();
    if(failures){std::fprintf(stderr,"spatium_structures48: %d failures\n",failures);return 1;}
    std::printf("spatium_structures48: the cells around a cell are right\n");
    return 0;
}
