// Files and plans of networks over Fledge (neural_onnx.fdg, neural_plan.fdg) end in the same bits as with the C++ that they took the place of.
// The digests come from that C++. `networks` is the namespace of the engine's networks.
struct PlanDigest {
    uint64_t sum = 0, state = 7;

    void add(uint64_t v) { sum = nemi::splitMix64(sum ^ v); }
    void add(std::string_view text) {
        for (char c : text) add(uint64_t(uint8_t(c)));
        add(text.size());
    }
    uint64_t pick(uint64_t many) { return (state = nemi::splitMix64(state)) % many; }

    void add(const std::vector<networks::PlanIo>& list) {
        for (const auto& io : list) {
            add(io.name), add(uint64_t(io.type)), add(io.slot);
            for (int64_t d : io.shape) add(uint64_t(d));
        }
    }
    void add(const networks::NeuralPlan& plan) {
        for (const auto& step : plan.steps) add(std::string_view(reinterpret_cast<const char*>(&step), sizeof step));
        for (uint64_t v : {uint64_t(plan.weights.size()), uint64_t(plan.arenaSize), uint64_t(plan.foldedNodes), uint64_t(plan.fusedActivations),
                           plan.multiplyAdds, uint64_t(plan.guards.size())})
            add(v);
        add(plan.inputs), add(plan.outputs);
    }

    // A file, what is written of it, and its plans: plain, with other shapes, without joined activations, exact only.
    void file(std::span<const uint8_t> bytes) {
        networks::NeuralModel model;
        std::string error;
        const bool good = networks::loadOnnx(bytes, model, error);
        add(good), add(error);
        const auto written = networks::saveOnnx(model);
        add(std::string_view(reinterpret_cast<const char*>(written.data()), written.size()));
        for (int k = 0; k < 4; ++k) {
            networks::SessionOptions options;
            options.defaultDim = k == 1 ? 3 : 1, options.fuseActivations = k != 2, options.deterministic = k == 3, options.seed = 5;
            networks::NeuralPlan plan;
            bool data = false;
            const bool planned = networks::planModel(model, options, plan, error, &data);
            add(planned), add(data);
            if (planned) add(plan);
            else if (!data) add(error);
        }
    }
    // The same file with a few bytes changed or its end cut off: taken or refused, never read past its end.
    void damaged(std::vector<uint8_t> bytes) {
        for (uint64_t k = 1 + pick(3); k--;) {
            const size_t at = pick(bytes.size());
            if (pick(4)) bytes[at] = uint8_t(pick(256));
            else bytes.resize(at + 1);
        }
        networks::NeuralModel model;
        std::string error;
        const bool good = networks::loadOnnx(bytes, model, error);
        add(good);
        if (good) add(model.nodes.size()), add(model.initializers.size()), add(networks::saveOnnx(model).size());
    }
};
