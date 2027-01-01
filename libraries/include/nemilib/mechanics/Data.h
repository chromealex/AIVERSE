#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/mechanics/Narrative.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
inline Story readStory(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Story);Story graph;
    in.each([&]{
        StoryNode node;node.id=in.next();in(node.textKey);  // any number is a value here
        in.list(node.choices,[&](StoryChoice& c){
            c.id=in.next();c.next=in.next();in(c.textKey);
            in.list(c.conditions,[&](auto& x){x.key=in.next();x.minimum=in.next();x.maximum=in.next();});
            in.list(c.changes,[&](auto& x){x.key=in.next();x.value=in.next();in(x.add);});
        });
        graph.emplace(node.id,std::move(node));
    });
    if(!valid(graph))throw JsonError("story: invalid graph, choice or condition");
    return graph;
}
}
