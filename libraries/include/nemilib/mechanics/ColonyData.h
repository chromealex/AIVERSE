#pragma once
#include "engine/mechanics/Namespace.h"
// JSON for settlement-production (example: examples/libraries/mechanics/production-survival/colony.json):
// {"restNeed":2,
//  "needs":[{"id":1,"decayPerTick":30,"initial":80000,"lowAt":35000,"criticalAt":10000,"recoveredAt":90000,"mood":[{"below":10000,"mood":-40000}]}],
//  "restores":[{"activity":"sleeping","need":2,"perTick":120}],          activity: sleeping | leisure | working
//  "meals":[{"resource":3,"need":1,"amount":50000,"ticks":20}],
//  "workTypes":[{"id":1,"defaultPriority":3}],
//  "recipes":[{"id":1,"workstationType":1,"workType":2,"work":80,"inputs":[[1,2]],"outputs":[[3,1]]}],
//  "blueprints":[{"id":1,"workType":3,"work":300,"workstationType":2,"needsPower":true,"cost":[[2,20]]}],
//  "gathers":[{"id":1,"workType":4,"resource":1,"yield":5,"work":60}],
//  "hauls":[{"id":1,"from":1,"to":2,"resource":3,"keep":10,"batch":5,"work":30,"workType":5}],
//  "alerts":[{"id":1,"workType":6,"priority":1000,"workPerSeverity":40,"mood":-5000,"preempt":true,"ignoreSchedule":true}]}
// Power grid: {"restoreDelayTicks":50,"nodes":[{"id":1,"medium":1,"kind":"producer","output":100}, {"id":2,"kind":"consumer","demand":40,"priority":5},
//   {"id":3,"kind":"storage","capacity":5000,"rate":50,"charge":0}, {"id":4,"kind":"conduit"}],"links":[[1,4],[4,2]]}
// Config (tick rate, mood bands, speeds) comes from the optional `colony` settings section (ColonyConfigured.h).
// Errors: JsonError("colony.<path>: ...") with index paths for syntax and id paths for references. Whole numbers up to 2^53.
// readColonyDefinitions and readPowerGrid are in engine/toolkit/fledge/Colony.h.
#include "engine/data/Json.h"
#include "engine/toolkit/fledge/Colony.h"
