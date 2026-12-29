#include "engine/spine/SpineSkeleton.h"
#include <fstream>
#include <sstream>
#include <iostream>
using namespace nemi::spine;
static std::string rd(const std::string&p){std::ifstream f(p,std::ios::binary);std::stringstream s;s<<f.rdbuf();return s.str();}
int main(int c,char**v){ auto at=std::make_shared<Atlas>(parseAtlas(rd(v[2]))); auto d=parseSkeleton(rd(v[1]),at,1); Skeleton sk(d); AnimationState st(d); size_t n=0; st.listener=[&](const TrackEvent&){n++;}; std::ostringstream o; o.precision(7);
 for(auto&a:d->animations){ st.setAnimation(0,a.name,true); for(int k=0;k<8;k++){ st.update(.17f); st.apply(sk); sk.updateWorldTransform(); DrawList l; sk.buildDrawList(l); o<<l.vertices.size()<<" "<<l.indices.size()<<" "<<l.batches.size()<<"\n"; for(auto&x:l.vertices)o<<x.x<<" "<<x.y<<" "<<x.u<<" "<<x.v<<"\n"; } }
 std::cout<<d->animations.size()<<" "<<n<<"\n"<<o.str(); }
