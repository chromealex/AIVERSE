// SpectraFX graph v2: bounded presentation-cue DAG with typed parameters.
// Executes on the host's presentation thread, never during authoritative ECS
// simulation. The ParticleSystem remains the renderer/simulation backend.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "SpectraFxCueBridge.h"

namespace nemi::fx {

enum class SpectraFxNodeKind : uint8_t {
    Input, Scale, Tint, Emit,
    ParameterScale, ParameterTint, Offset, Gate, EventFilter
};

struct SpectraFxNode {
    SpectraFxNodeKind kind = SpectraFxNodeKind::Input;
    // One source, strictly preceding this node. The topology is a DAG:
    // multiple nodes may reference the same previous node to branch.
    uint32_t source = 0;
    float factor = 1;
    float4 tint{1, 1, 1, 1};
    // Emit overrides the cue's effect binding ID. EventFilter matches it.
    uint32_t cueId = 0;
    // Named typed parameter for ParameterScale, ParameterTint and Gate.
    std::string parameter;
    float3 offset{};
};

struct SpectraFxGraphParameters {
    std::unordered_map<std::string, float> scalars;
    std::unordered_map<std::string, float4> colors;
    std::unordered_map<std::string, bool> flags;

    void setScalar(std::string name, float value) { scalars[std::move(name)] = value; }
    void setColor(std::string name, float4 value) { colors[std::move(name)] = value; }
    void setFlag(std::string name, bool value) { flags[std::move(name)] = value; }
};

class SpectraFxGraph {
public:
    static constexpr size_t kMaxNodes = 128;
    struct Result {
        size_t emitted = 0;
        size_t rejected = 0;
        bool valid = false;
    };

    void setNodes(std::vector<SpectraFxNode> nodes);
    const std::vector<SpectraFxNode>& nodes() const { return nodes_; }

    bool validate(std::string* error = nullptr) const;

    // Old call sites keep their behavior when the parameter block is absent.
    Result execute(const SpectraFxCue& input, SpectraFxCueBridge& bridge,
                   SpectraFxCommandQueue& queue) const {
        return execute(input, {}, bridge, queue);
    }

    Result execute(const SpectraFxCue& input, const SpectraFxGraphParameters& params,
                   SpectraFxCueBridge& bridge, SpectraFxCommandQueue& queue) const;

    // The nodes without their names, as engine/fledge/cue_graph.fdg has them.
    struct Row {
        int32_t kind = 0;
        uint32_t source = 0;
        int32_t letters = 0; // how long the name is
        float factor = 1;
        float4 tint{1, 1, 1, 1};
        uint32_t cueId = 0;
        float3 offset{};
    };
    static Row row(const SpectraFxNode& node) {
        return {int32_t(node.kind), node.source, int32_t(node.parameter.size()), node.factor, node.tint, node.cueId, node.offset};
    }
    static SpectraFxNode node(const Row& row, std::string name) {
        return {SpectraFxNodeKind(row.kind), row.source, row.factor, row.tint, row.cueId, std::move(name), row.offset};
    }
    const std::vector<Row>& rows() const { return rows_; }

private:
    friend class SpectraFxGraphAuthoring;
    std::vector<SpectraFxNode> nodes_;
    std::vector<Row> rows_;
    int fault_ = 1; // of `nodes_`: there are none
};

} // namespace nemi::fx
