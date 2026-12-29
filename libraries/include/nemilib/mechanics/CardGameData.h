#pragma once
// JSON card library for card-games (example: examples/libraries/mechanics/cards-turns/duel.json):
// {"rules":{"seats":2,"startingHand":4,"maxHand":10,"startingHealth":20,"energy":[1,1,10],"drawPerTurn":1,
//   "boardLimit":6,"turnLimit":60,"deck":[10,40],"mulligan":"partial","mulliganPenalty":0,"firstPlayerSkipsDraw":true,
//   "fatigue":true,"separateCombat":false,"unitsAttackImmediately":false},
//  "cards":[{"id":1,"name":"card.ember","kind":"instant","cost":1,"target":"character","side":"enemy",
//            "effects":[{"op":"damage","amount":2,"to":"target"}]},
//           {"id":2,"name":"card.squire","kind":"unit","cost":2,"power":2,"health":3,"guard":true}],
//  "decks":[[1,1,2,2],[2,2,1,1]]}                                                    optional, see readCardDecks
// `rules` is optional; its fields override the passed-in defaults (e.g. cardRulesFromSettings). Unknown keys,
// wrong types, out-of-range integers, duplicate ids and inconsistent effects throw JsonError("cards.<path>: ...").
// Read by engine/fledge/card_library.fdg.
#include "engine/data/Json.h"
#include "engine/fledge/CardGame.h"
