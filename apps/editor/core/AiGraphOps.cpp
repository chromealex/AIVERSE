// Host of apps/editor/fledge/ai_ops.fdg: reads, checks, trains and publishes; the publisher and the history belong to Studio or the MCP server.
#include "AiGraphOps.h"

#include "GraphAssetTransaction.h"

#include <filesystem>
#include <fstream>
#include <iterator>

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
using namespace ai_graph_ops;

fs::path directory(const Workspace& ws, bool model) {
    const auto dir = fs::weakly_canonical(ws.project.dir) / (model ? "ai-models" : "ai");
    const auto status = fs::symlink_status(dir);
    if (fs::is_symlink(status) || (fs::exists(status) && !fs::is_directory(status))) throw std::runtime_error("Invalid AI asset directory");
    return dir;
}

fs::path path(const Workspace& ws, const Json& with) {
    const auto file = directory(ws, with.getBool("model")) / (with.getStr("name") + ".json");
    const auto status = fs::symlink_status(file);
    if (fs::is_symlink(status) || (fs::exists(status) && !fs::is_regular_file(status))) throw std::runtime_error("AI graph must be a regular file");
    return file;
}

Json load(const fs::path& file) {
    if (!fs::is_regular_file(fs::symlink_status(file)) || fs::file_size(file) > maxBytes) throw std::runtime_error("AI graph missing or exceeds 256 KiB");
    std::ifstream in(file, std::ios::binary);
    std::string bytes(maxBytes + 1, '\0');   // the file can grow after the look at its size
    in.read(bytes.data(), std::streamsize(bytes.size()));
    bytes.resize(size_t(in.gcount()));
    if (in.bad() || !in.eof()) throw std::runtime_error("Cannot read AI graph");
    return Json::parse(bytes);
}

Json names(const Workspace& ws, bool model) {
    const auto dir = directory(ws, model);
    Json out = Json::array();
    if (fs::exists(dir)) for (const auto& entry : fs::directory_iterator(dir))
        if (entry.path().extension() == ".json" && fs::is_regular_file(entry.symlink_status())) out.push(Json::string(entry.path().stem().string()));
    return out;
}

Json graphText(const std::string& text) {
    if (text.size() > maxBytes) throw std::runtime_error("AI graph text exceeds 256 KiB or is not a string");
    return Json::parse(text);
}

Json train(const Json& p) {
    using namespace lib;
    ai_data::keys(p, "train", {"model", "dataset", "epochs", "rate"});
    if (p.dump(-1).size() > 1024u * 1024u) throw std::runtime_error("AI training request exceeds 1 MiB");
    const auto seed = readAiModel(ai_data::required(p, "train", "model"));
    const auto rows = readAiDataset(ai_data::required(p, "train", "dataset"), seed);
    const auto epochs = ai_data::field(p, "train", "epochs", 1, 16);
    const auto rate = ai_data::field(p, "train", "rate", 1, 100);
    const auto trained = trainAiImitation(seed, rows, epochs, static_cast<std::int32_t>(rate));
    if (!trained) throw std::runtime_error("AI offline training failed validation");
    const auto matches = [&](const AiFrozenPolicy& model) {
        std::int64_t n = 0;
        for (const auto& row : rows) n += chooseLearnedAction(model, row.features, [](auto) { return true; }) == row.demonstrated;
        return Json::number(n);
    };
    Json out = Json::object();
    out.set("ok", Json::fromBool(true));
    out.set("model", writeAiModel(*trained));
    out.set("samples", Json::number(static_cast<std::int64_t>(rows.size())));
    out.set("beforeMatches", matches(seed));
    out.set("afterMatches", matches(*trained));
    out.set("scope", Json::string("Training set only; not held-out evaluation or successful gameplay"));
    return out;
}

// A host without the history of files must not silently make a checkpoint of Studio wrong.
void requireUntrackedWriteAllowed(const Workspace& ws) {
    const auto cache = fs::path(ws.project.dir) / ".aiverse-cache";
    for (const char* name : {"asset-history.json", "asset-history.dirty", "studio-history-batch", "studio-move-journal"}) {
        std::error_code ec;
        const auto status = fs::symlink_status(cache / name, ec);
        if (ec && ec != std::errc::no_such_file_or_directory) throw std::runtime_error("Cannot inspect asset history state");
        if (fs::exists(status))
            throw std::runtime_error("AI graph writes require the project's Asset History owner; use native Studio or a history-enabled MCP build");
    }
}

// The file has to be still what the caller has seen, or absent for null; all under the lock of the project.
Json publish(Workspace& ws, const Json& with) {
    const bool model = with.getBool("model"), recorded = bool(ws.aiGraphReplacementPublisher);
    if (model && !recorded) throw std::runtime_error("Model publication requires the shared Asset History owner");
    const auto file = path(ws, with);
    const graph_asset::Transaction tx(file, ws.project.dir);
    const bool exists = tx.checkExpected(with, [&] { return load(file); });
    const auto next = with["document"].dump(2) + "\n";
    if (next.size() > maxBytes) throw std::runtime_error("AI model exceeds byte limit");
    const auto before = exists ? readProjectFileBytes(tx.target()) : std::string{};
    if (exists && (before.size() > maxBytes || !graph_asset::sameDocument(Json::parse(before), with["expected"])))
        throw std::runtime_error(model ? "AI model changed before publication" : "AI graph changed before publication");
    const bool changed = !exists || before != next;
    if (changed && recorded) ws.aiGraphReplacementPublisher(ProjectFileEdit{tx.target(), before, next, {}, 0, false, !exists});
    else if (changed) { requireUntrackedWriteAllowed(ws); tx.replace(next, maxBytes); }
    Json out = Json::object();
    out.set("changed", Json::fromBool(changed));
    out.set("recorded", Json::fromBool(changed && recorded));
    return out;
}
} // namespace

std::optional<Json> aiAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("ai.")) return {};
    const std::string part = what.substr(3);
    if (part == "names") return names(ws, with.boolean());
    if (part == "read") return load(path(ws, with));
    if (part == "graph") return validate(with.has("text") ? graphText(with.getStr("text")) : with["document"]);
    if (part == "model") return validateModel(with["document"]);
    if (part == "train") return train(with);
    if (part == "publish") return publish(ws, with);
    if (part == "history") return ws.aiGraphHistoryHandler ? ws.aiGraphHistoryHandler(with.isObject() ? with : Json::object(), with.isObject()) : Json();
    return {};
}

} // namespace nemi::editor
