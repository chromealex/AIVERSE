// Reads and runs the neural networks that apps/editor/fledge/neural_ops.fdg asks for.
#include "NeuralModelOps.h"
#include "SoundGenOps.h"

#include "engine/compute/ComputeProfile.h"
#include "engine/neural/NeuralDataset.h"
#include "engine/neural/NeuralSession.h"
#include "engine/neural/OnnxReader.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace nemi::editor {
namespace {
namespace nn = nemi::neural;
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;

Json whole(uint64_t v) { return Json::number(int64_t(v)); }
double since(Clock::time_point t) { return std::chrono::duration<double, std::milli>(Clock::now() - t).count(); }

std::string fileOf(const Workspace& ws, const std::string& rel, const char* what) {
    const fs::path full = fs::path(ws.project.dir) / rel;
    if (!fs::is_regular_file(full)) throw std::runtime_error(std::string(what) + ": '" + rel + "' not found in the game");
    return full.string();
}

nn::NeuralModel modelOf(const Workspace& ws, const Json& with) {
    nn::NeuralModel m;
    std::string error;
    if (!nn::loadOnnxFile(fileOf(ws, with.getStr("model"), "model"), m, error)) throw std::runtime_error(error);
    return m;
}

nn::SessionOptions optionsOf(const Json& with) {
    nn::SessionOptions o;
    o.defaultDim = with.getInt("batch", 1);
    for (const auto& [name, shape] : with["shapes"].members()) {
        nn::Shape s;
        for (const Json& d : shape.items()) s.push_back(d.integer());
        o.inputShapes.push_back({name, s});
    }
    return o;
}

void start(nn::NeuralSession& s, const nn::NeuralModel& m, const Json& with) {
    std::string error;
    if (!s.create(m, optionsOf(with), error)) throw std::runtime_error(error);
}

Json sizes(const nn::Shape& s) {
    Json a = Json::array();
    for (int64_t v : s) a.push(Json::number(v));
    return a;
}

Json socket(const std::string& name, const nn::Shape& shape) {
    Json o = Json::object();
    o.set("name", Json::string(name));
    o.set("shape", sizes(shape));
    return o;
}

Json sockets(const auto& all) {
    Json out = Json::array();
    for (const auto& v : all) {
        Json one = socket(v.name, v.shape), names = Json::array();
        for (const auto& n : v.dimNames) names.push(Json::string(n));
        one.set("names", std::move(names));
        one.set("type", Json::string(v.type == nn::DType::Float ? "float" : "integer"));
        out.push(std::move(one));
    }
    return out;
}

Json files(const Workspace& ws) {
    const fs::path root(ws.project.dir);
    Json out = Json::array();
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(root, fs::directory_options::skip_permission_denied, ec);
         it != fs::recursive_directory_iterator() && out.size() < 500; it.increment(ec)) {
        if (ec) break;
        const std::string name = it->path().filename().string(), ext = it->path().extension().string();
        if (it->is_directory() && (name.empty() || name[0] == '.' || name == "build" || name == "node_modules")) {
            it.disable_recursion_pending();
            continue;
        }
        if (!it->is_regular_file() || (ext != ".onnx" && ext != ".synds")) continue;
        Json e = Json::object();
        e.set("path", Json::string(fs::relative(it->path(), root).generic_string()));
        e.set("bytes", whole(it->file_size()));
        out.push(std::move(e));
    }
    return out;
}

Json describe(const Workspace& ws, const Json& with) {
    const nn::NeuralModel m = modelOf(ws, with);
    Json r = Json::object(), operators = Json::array();
    for (const auto& t : nn::operatorTypes(m)) operators.push(Json::string(t));
    r.set("producer", Json::string(m.producer));
    r.set("opset", Json::number(int64_t(m.opset)));
    r.set("inputs", sockets(m.inputs));
    r.set("outputs", sockets(m.outputs));
    r.set("operators", std::move(operators));
    r.set("parameters", whole(m.parameterCount()));
    nn::NeuralPlan plan, strictPlan;
    std::string error, strict;
    nn::SessionOptions how = optionsOf(with);
    if (nn::planModel(m, how, plan, error)) {
        Json p = Json::object(), outputs = Json::array();
        p.set("steps", whole(plan.steps.size()));
        p.set("arenaFloats", whole(plan.arenaSize));
        p.set("weightFloats", whole(plan.weights.size()));
        p.set("foldedNodes", whole(plan.foldedNodes));
        p.set("fusedActivations", whole(plan.fusedActivations));
        p.set("multiplyAdds", whole(plan.multiplyAdds));
        for (const auto& o : plan.outputs) outputs.push(socket(o.name, o.shape));
        p.set("outputs", std::move(outputs));
        r.set("plan", std::move(p));
    } else r.set("error", Json::string(error));
    how.deterministic = true;
    if (!nn::planModel(m, how, strictPlan, strict)) r.set("strict", Json::string(strict.empty() ? "not deterministic" : strict));
    const std::string beside = fileOf(ws, with.getStr("model"), "model") + ".json";
    if (fs::is_regular_file(beside)) {
        try { r.set("sidecar", Json::parseFile(beside)); } catch (const std::exception&) {}
    }
    return r;
}

Json run(const Workspace& ws, const Json& with) {
    const nn::NeuralModel m = modelOf(ws, with);
    nn::NeuralSession s;
    start(s, m, with);
    for (const auto& [name, values] : with["inputs"].members()) {
        const std::span<float> in = s.input(name);
        if (in.empty()) throw std::runtime_error("unknown input '" + name + "'");
        if (values.size() != in.size())
            throw std::runtime_error("input '" + name + "' needs " + std::to_string(in.size()) + " values, got " + std::to_string(values.size()));
        for (size_t i = 0; i < in.size(); ++i) in[i] = float(values[i].toDouble());
    }
    const auto begin = Clock::now();
    if (!s.runCpu()) throw std::runtime_error(s.lastError());
    Json r = Json::object(), outputs = Json::array();
    r.set("ms", exactNumber(since(begin)));
    for (const auto& o : m.outputs) {
        const nn::Shape* shape = s.outputShape(o.name);
        const auto v = s.output(o.name);
        Json one = socket(o.name, shape ? *shape : nn::Shape{}), values = Json::array();
        for (size_t i = 0; i < std::min(v.size(), size_t(with.getInt("most"))); ++i) values.push(exactNumber(v[i]));
        one.set("values", std::move(values));
        one.set("count", whole(v.size()));
        outputs.push(std::move(one));
    }
    r.set("outputs", std::move(outputs));
    return r;
}

Json timed(const Workspace& ws, const Json& with) {
    const nn::NeuralModel m = modelOf(ws, with);
    nn::NeuralSession s;
    start(s, m, with);
    const int runs = int(with.getInt("runs"));
    if (!s.runCpu()) throw std::runtime_error(s.lastError());
    const auto begin = Clock::now();
    for (int i = 0; i < runs; ++i) s.runCpu();
    Json r = Json::object(), parts = Json::array();
    r.set("ms", exactNumber(since(begin) / runs));
    r.set("multiplyAdds", whole(s.plan().multiplyAdds));
    // Where the time goes: the same runs again through the Compute Profiler, one frame for each.
    compute::ComputeProfiler profiler;
    s.setProfiler(&profiler);
    const auto frames = uint32_t(std::clamp(runs, 1, int(compute::kMaxComputeCaptureFrames)));
    profiler.start(frames);
    for (uint32_t i = 0; i < frames; ++i) {
        s.runCpu();
        profiler.endFrame(i + 1);
    }
    s.setProfiler(nullptr);
    const auto twins = compute::computeTwins();
    for (size_t t = 0; t < twins.size(); ++t) {
        uint64_t ns = 0, calls = 0;
        for (const auto& frame : profiler.frames()) {
            ns += frame.twins[t].cpuNs;
            calls += frame.twins[t].cpuCalls;
        }
        if (!calls) continue;
        Json one = Json::object();
        one.set("row", Json::string(std::string(twins[t].id)));
        one.set("calls", whole(calls));
        one.set("ns", whole(ns));
        parts.push(std::move(one));
    }
    r.set("frames", whole(frames));
    r.set("parts", std::move(parts));
    return r;
}

// Least, greatest and sum of the first 64 columns.
Json columns(const nn::NeuralDataset& d, bool seen) {
    Json out = Json::array();
    for (uint32_t c = 0; c < std::min(64u, uint32_t(seen ? d.observationSize() : d.actionSize())); ++c) {
        double lo = 1e300, hi = -1e300, sum = 0;
        for (size_t r = 0; r < d.rows(); ++r) {
            const double v = (seen ? d.observation(r) : d.action(r))[c];
            lo = std::min(lo, v);
            hi = std::max(hi, v);
            sum += v;
        }
        Json one = Json::array();
        for (double v : {lo, hi, sum}) one.push(exactNumber(v));
        out.push(std::move(one));
    }
    return out;
}

Json rows(const Workspace& ws, const std::string& path) {
    std::ifstream f(fileOf(ws, path, "path"), std::ios::binary);
    const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)), {});
    nn::NeuralDataset d;
    std::string error;
    if (!nn::NeuralDataset::load(bytes, d, error)) throw std::runtime_error(error);
    uint32_t first = UINT32_MAX, last = 0;
    for (size_t r = 0; r < d.rows(); ++r) {
        first = std::min(first, d.tick(r));
        last = std::max(last, d.tick(r));
    }
    Json r = Json::object(), ticks = Json::array();
    if (d.rows()) for (uint32_t t : {first, last}) ticks.push(whole(t));
    r.set("rows", whole(d.rows()));
    r.set("observation", whole(d.observationSize()));
    r.set("action", whole(d.actionSize()));
    r.set("ticks", std::move(ticks));
    r.set("observationColumns", columns(d, true));
    r.set("actionColumns", columns(d, false));
    return r;
}
} // namespace

std::optional<Json> neuralAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "neural.files") return files(ws);
    if (what == "neural.model") return describe(ws, with);
    if (what == "neural.run") return run(ws, with);
    if (what == "neural.time") return timed(ws, with);
    if (what == "neural.rows") return rows(ws, with.str());
    return {};
}

} // namespace nemi::editor
