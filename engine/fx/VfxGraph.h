// Graphs of effects: nodes that a person connects, compiled to an effect (EffectDef). The code is engine/fledge/effect_graph.fdg.
// A graph belongs to the presentation, it never changes the state of a game.
#pragma once
#include "FxEffect.h"
#include "SpectraDataInterfaces.h"
#include "SpectraParticleProgram.h"
#include "engine/fx/fledge/EffectGraph.h"
#include <string>
#include <vector>

namespace nemi::fx {

// Version 1 has the way of particles alone:
// {
//   "version": 1,
//   "parameters": {"color":"#ffffffff"},
//   "nodes": [
//     {"id":"spawn","type":"Spawn","properties":{"burst":10}},
//     {"id":"init","type":"Initialize","properties":{"life":1}},
//     {"id":"update","type":"Update","properties":{"color":{"$param":"color"}}},
//     {"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:soft"}}
//   ],
//   "links": [{"from":"spawn","to":"init"}, ...],
//   "outputs": ["out"]
// }
// A node has one parent and any number of children. The properties are those of an emitter (FxEffect.h), later nodes lie on top.
//
// Version 2 adds modules, values and functions. {"$node":"id"} stands for the value of a node, {"$curve":"id","samples":33} for its
// values over the life of a particle. A link with "toPort" puts a value into a property at that path:
// {"version":2,"parameters":{"speed":4},
//  "nodes":[{"id":"speed","type":"Parameter","name":"speed"},
//           {"id":"double","type":"Multiply","properties":{"a":{"$node":"speed"},"b":2}},
//           {"id":"sp","type":"Spawn","properties":{"burst":12}},
//           {"id":"init","type":"Initialize","properties":{}},
//           {"id":"noise","type":"NoiseModule","properties":{"strength":0.2}},
//           {"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:soft"}}],
//  "links":[{"from":"sp","to":"init"},{"from":"init","to":"noise"},{"from":"noise","to":"out"},
//           {"from":"double","to":"init","toPort":"speed"}],
//  "outputs":["out"]}
//
// `overrides` has values for "parameters". On an error `out` is empty and `errors` says why; it is cleared first. Files are read only
// through `sdfReader`.
bool compileSpectraGraph(const Json& graph, const Json& overrides, EffectDef& out, std::vector<std::string>& errors,
                         const SdfResourceReader& sdfReader = {});
inline bool compileSpectraGraph(const Json& graph, EffectDef& out, std::vector<std::string>& errors) {
    return compileSpectraGraph(graph, Json::object(), out, errors);
}

// Older names, for projects that still use them.
inline bool compileVfxGraph(const Json& graph, const Json& overrides, EffectDef& out, std::vector<std::string>& errors) {
    return compileSpectraGraph(graph, overrides, out, errors);
}
inline bool compileVfxGraph(const Json& graph, EffectDef& out, std::vector<std::string>& errors) { return compileSpectraGraph(graph, out, errors); }

} // namespace nemi::fx
