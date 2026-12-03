#pragma once
#include "engine/data/Json.h"

namespace aiverse::medical {
// Editor projections of an immutable teaching case and ordered input journals.
Json examplePatient();
Json patient(const Json& request);
Json pulse(const Json& network,int ticks,const Json& checkpoint={});
Json neuron(const Json& network,int ticks);
}
