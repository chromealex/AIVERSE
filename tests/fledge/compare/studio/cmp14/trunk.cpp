#include "apps/editor/fledge/LiveForest.h"
#include <cstdio>
using namespace nemi;int main(){const auto t=*fledge::forestTrunk({{8,7,6},{1,0,0},{0,-1,0},.5f,2.5f,1,25,300});auto a=t.transformPoint({0,0,0}),b=t.transformPoint({0,3,0}),c=t.transformPoint({.25f,1.5f,0});
bool ok=a.x==5&&a.y==7&&a.z==6&&b.x==11&&b.y==7&&b.z==6&&c.x==8&&c.y==6.5f&&c.z==6;puts(ok?"trunk ok":"trunk BAD");return !ok;}
