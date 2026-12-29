#pragma once
#include "MarkupEdits.h"
#include "MarkupRedact.h"
#include "engine/sim/ExecutionTrace.h"
#include <span>

namespace nemi::markup {

// A value snapshot of the local diagnostics. No reader or World reference escapes a pause.
struct CauseReport {
    using Node=ExecutionTrace::Node;
    using Kind=ExecutionTrace::Kind;
    using Stop=ExecutionTrace::Stop;
    using Id=ExecutionTrace::Id;

    Entity entity;
    std::string component,field;
    LiveEditValue kind;
    Stop status;
    std::uint32_t start,end,gaps,evicted;
    std::vector<Node> nodes;

    explicit CauseReport(const ExecutionTrace& t)
        :entity(t.entity()),component(t.component()),field(t.field()),kind(t.valueKind()),
         status(t.status()),start(t.startTick()),end(t.endTick()),gaps(t.missingOrigins()),
         evicted(t.evicted()),nodes(t.nodes().begin(),t.nodes().end()) {}

    const Node* find(Id id) const {
        if(nodes.empty()||id<nodes.front().id||id>nodes.back().id)return nullptr;
        return &nodes[id-nodes.front().id];
    }
    std::string state() const;
    static std::string name(Kind k);

    // Values use the existing inspector ABI. Decimal strings keep all 64 bits.
    std::string value(const ExecutionTrace::Value& v) const;
    // Only nodes reachable from actual changes. Other participants' events can share the same tick without being evidence for this field.
    Json json(std::span<const std::string> terms={}) const;
    // The way back from a change to what it began with. Each line is a key of the table of words and then a name and a value for each thing it
    // names, `#` before the name of a number, all apart by a line feed; a line that begins with `=` is shown as it is.
    std::vector<std::string> trail(const Node& change) const;
};

} // namespace nemi::markup
