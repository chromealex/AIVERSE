#pragma once
#include "Hospital.h"
#include <array>
#include <map>
#include <string>
#include <vector>

namespace aiverse::medical::facility {
struct Room {
    std::string id,name;
    int floor,x,z,clearance;
    int cx() const{return x*400+200;}
    int cz() const{return z*400+200;}
    int height() const{return floor*350;}
};
struct Connection {
    std::string id,kind;
    int a,b,width,depth;
    bool closed;
};
struct Mobility {
    std::string id;
    int width,length,speed;
    bool stairs;
};
// Planning envelopes including clearance, not statutory accessibility limits.
inline const std::array<Mobility,3> profiles{{
    {"walk",65,65,130,true},{"wheelchair",95,130,95,false},{"stretcher",120,225,75,false}
}};
struct Leg {int edge,from,to,ticks;};
struct Path {
    bool reachable=false;
    int ticks=0;
    std::string reason;
    std::vector<Leg> legs;
    std::map<std::string,std::string> excluded;
};
struct Layout {
    std::vector<Room> rooms;
    std::vector<Connection> edges;
    std::map<std::string,int> roomIds,edgeIds;
    explicit Layout(const Json& layout);
    int room(const Json& id)const;
    static int mode(const Json& id);
    Path route(int from,int to,int mobility)const;
};
Json describe(const Layout& layout,const Path& path);
}
