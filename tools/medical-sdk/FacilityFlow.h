#pragma once
#include "Facility.h"
namespace aiverse::medical::facility {
// Immutable experiment inputs are materialized once and shared across plans.
struct Arrival {int tick,priority,mode,duration;};
struct Stream {
    int horizon,evacuate;
    std::string origin,destination,exit;
    std::vector<Arrival> arrivals;
    explicit Stream(const Json& flow);
    Json journal()const;
};
struct Sample {int id,mode,x,y,z,dx,dz;};
struct Run {
    Json report;
    std::vector<Sample> frame;
};
Run simulate(const Json& layout,const Stream& stream,int sampleTick,bool detail);
}
