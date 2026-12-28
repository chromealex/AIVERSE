#pragma once
// What the tests of grid navigation check paths with, written apart from the searches.
#include "engine/nav/GridLineOfSight.h"
#include "engine/nav/GridPathfinding.h"
#include <cmath>

namespace nemi::nav {

inline bool gridLineOfSight(const NavGrid& g,uint32_t a,uint32_t b){
    const auto open=[&](int x,int y){return g.passable(x,y);};
    const auto step=[&](int ax,int ay,int bx,int by){return open(bx,by)&&(ax==bx||ay==by||(open(bx,ay)&&open(ax,by)));};
    return gridLineWalk(int(a%g.width),int(a/g.width),int(b%g.width),int(b/g.width),open,open,step);
}
// 10 per cell of the straight distance, rounded down.
inline uint32_t gridStraight(const NavGrid& g,uint32_t a,uint32_t b){
    const int64_t dx=int64_t(a%g.width)-int64_t(b%g.width),dy=int64_t(a/g.width)-int64_t(b/g.width);
    const int64_t square=100*(dx*dx+dy*dy);
    int64_t root=int64_t(std::sqrt(double(square)));
    while(root*root>square)--root;
    while((root+1)*(root+1)<=square)++root;
    return uint32_t(root);
}
inline uint32_t gridStraightCost(const NavGrid& g,const std::vector<uint32_t>& turns){
    uint32_t sum=0;
    for(size_t i=1;i<turns.size();++i)sum+=gridStraight(g,turns[i-1],turns[i]);
    return sum;
}

} // namespace nemi::nav
