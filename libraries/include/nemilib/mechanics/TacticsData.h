#pragma once
// JSON tactics scenario (example: examples/libraries/mechanics/cards-turns/skirmish.json):
// {"grid":{"shape":"hex","rows":["..h..","....."],"legend":{"r":{"cost":2}}},          shape: square|hex
//  "rules":{"roundLimit":30,"attackEndsTurn":true,"halfCoverMilli":200,"fullCoverMilli":400,"flankBonusMilli":150,
//           "rangePenaltyMilli":40,"overwatchPenaltyMilli":150,"minHitMilli":50,"maxHitMilli":950,"coverCosMilli":707},
//  "unitTypes":[{"id":1,"name":"unit.rifle","hp":6,"ap":2,"mobility":4,"aimMilli":700,"damage":3,"flankDamage":1,
//                "range":[5,8],"sight":10,"initiative":10}],
//  "units":[{"id":1,"type":1,"team":1,"at":[0,0]}]}
// Default legend: '.' floor, ',' rough (cost 2), 'h' low wall (half cover), 'H' high wall and '#' rock (full cover,
// block sight), '~' water (impassable, open). Rows are y from 0, characters x from 0 (hex: axial q, r).
// `rules` fields override the passed-in defaults (tacticsRulesFromSettings). Errors: JsonError("tactics.<path>: ...").
// Read by engine/fledge/tactics_files.fdg.
#include "engine/data/Json.h"
#include "engine/fledge/Tactics.h"
