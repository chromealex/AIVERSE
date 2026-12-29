// SpectraFX authoring model: topology edits for a future node editor.
// Every operation validates a complete temporary graph before committing.
// Pure editor/data operations; no gameplay or GPU ownership.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>
#include "SpectraFxGraph.h"

namespace nemi::fx {

class SpectraFxGraphAuthoring {
public:
    explicit SpectraFxGraphAuthoring(SpectraFxGraph graph = {})
        : graph_(std::move(graph)) {}

    const SpectraFxGraph& graph() const { return graph_; }
    uint64_t revision() const { return revision_; }

    // Graphs are stored topologically: one Input at index zero and later
    // nodes reference only earlier nodes. Retopologizing is explicit.
    bool replace(SpectraFxGraph next,std::string* error=nullptr) {
        if(!next.validate(error)) return false;
        graph_=std::move(next);
        ++revision_;
        return true;
    }

    // Every change checks the whole graph; one that would break it changes nothing.
    bool append(SpectraFxNode node,std::string* error=nullptr) {return edit(0,0,std::move(node),0,error);}
    bool update(size_t index,SpectraFxNode node,std::string* error=nullptr) {return edit(1,index,std::move(node),0,error);}
    // A node with others behind it stays: they have to be connected to another one first.
    bool remove(size_t index,std::string* error=nullptr) {return edit(2,index,{},0,error);}
    bool connect(size_t index,size_t source,std::string* error=nullptr) {return edit(3,index,{},source,error);}

    static SpectraFxGraph createDefault(uint32_t cueId=0) {
        SpectraFxNode input;
        SpectraFxNode emit;
        emit.kind=SpectraFxNodeKind::Emit;
        emit.source=0;
        emit.cueId=cueId;
        SpectraFxGraph graph;
        graph.setNodes({input,emit});
        return graph;
    }

private:
    // `edit` of engine/fledge/cue_graph.fdg with its numbers of changes.
    bool edit(int what,size_t index,SpectraFxNode node,size_t source,std::string* error);
    SpectraFxGraph graph_;
    uint64_t revision_=1;
};
} // namespace nemi::fx
