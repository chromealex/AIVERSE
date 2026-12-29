#include "iface.h"
#include "engine/ui/UiPatch.h"
#include "engine/fledge/MapPicture.h"
#include <cstdio>
#include <cstring>
#include <algorithm>
void old_premul(uint8_t*,size_t);std::vector<float> old_quads(const int*,const int*,float,float,int,int,float);
using namespace nemi::ui::patch;using namespace nemi::fledge;
template<class T>uint32_t digest(const std::vector<T>&l){uint32_t h=2166136261u;auto*b=reinterpret_cast<const uint8_t*>(l.data());for(size_t i=0;i<l.size()*sizeof(T);++i)h=(h^b[i])*16777619u;return h;}
static uint64_t state=1;static uint64_t next(){state^=state<<13u;state^=state>>7u;state^=state<<17u;return state;}
static float part(float from,float to){return from+(to-from)*float(next()%1025)/1024;}
int main(){std::vector<uint8_t> p;for(int a=0;a<256;++a)for(int c=0;c<256;++c)p.insert(p.end(),{uint8_t(c),uint8_t(255-c),uint8_t(c*7),uint8_t(a)});old_premul(p.data(),p.size()/4);
 std::vector<float> q;const Layout plain{{0,0,320,128},{48,20,224,88}},panel{{0,0,256,256},{68,68,120,120},{86,86,84,84},{96,96,64,64}};
 for(auto&l:{plain,panel})for(int w:{713,945,21,1})for(int m=0;m<4;++m){int M[3]={m,3,m==3?4:m};auto a=old_quads(&l.outer.x,M,256,256,w,407,.75f);q.insert(q.end(),a.begin(),a.end());}
 printf("%08x %08x %zu\n",digest(p),digest(q),q.size()/8);
 uint32_t hash=2166136261u;
    for (int i = 0; i < 60; ++i) {
        const int columns = int(1 + next() % 90), rows = int(1 + next() % 90);
        const float left = part(0, float(columns) / 2), top = part(0, float(rows) / 2);
        const MapPart map{{left, top, float(columns), float(rows)}, {int(1 + next() % 192), int(1 + next() % 192), columns, rows}};
        std::vector<uint8_t> cells(size_t(columns * rows)), seen(cells.size()), painted;
        for (auto& c : cells) c = uint8_t(next() >> 9u);
        for (auto& s : seen) s = uint8_t((next() >> 9u) % 3);
        const int width = int(next() % 40), height = width ? 25 : 0;
        painted.resize(size_t(width * height * 4));
        for (auto& p : painted) p = uint8_t(next() >> 9u);
        std::vector<uint32_t> pixels(size_t(map.size[0]) * size_t(map.size[1]));
        std::vector<MapDisc> discs;
        std::vector<uint32_t> colours;
        std::vector<uint8_t> rings;
        for (int k = 0; k < 9; ++k) {
            discs.push_back({part(-3, float(columns + 3)), part(-3, float(rows + 3)), part(.1f, 9)});
            colours.push_back(uint32_t(next() >> 9u));
            rings.push_back(uint8_t(k % 2));
        }
        std::array<float, 8> view;
        for (auto& v : view) v = part(-20, 110);
MapArgs A{};std::copy_n(map.at.data(),4,A.b);A.w=map.size[0];A.h=map.size[1];A.cw=columns;A.ch=rows;A.cells=&cells;A.img=&painted;A.iw=width;A.ih=height;A.seen=&seen;for(auto&d:discs)A.dots.insert(A.dots.end(),{d.x,d.z,d.radius});A.marks=A.dots;A.dc=A.mc=colours;A.rings=rings;std::copy_n(view.data(),8,A.quad);A.rect=i%2==0;std::vector<uint32_t> base;old_map(A,base,pixels);
        for (uint32_t p : pixels) hash = (hash ^ p) * 16777619u;
    }
printf("%08x\n",hash);}
