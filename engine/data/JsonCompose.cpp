#include "JsonCompose.h"
#include "engine/fledge/Call.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace nemi {
using namespace fledge::detail;

namespace {
// Composing and resolving are not the loader reading keys: keep them out of an installed JsonAccessLog
// (rules_lint / rules_prune would see every block as read).
struct NoAccessLog {
    JsonAccessLog* saved = Json::accessLog();
    NoAccessLog() { Json::setAccessLog(nullptr); }
    ~NoAccessLog() { Json::setAccessLog(saved); }
};

// The first text of an answer is its error.
std::vector<std::string> checked(std::vector<std::string> answer) {
    if (!answer.at(0).empty()) throw JsonError(answer[0]);
    return answer;
}

Json composed(const std::string& path, const JsonReadText& read, JsonOrigin& origin, bool resolved) {
    origin = JsonOrigin{};
    const std::string first = std::filesystem::path(path).generic_string();
    std::map<std::string, std::string> have;
    std::vector<fl_str> names, contents;
    const ThreadMemory memory;
    std::vector<std::string> wanted = texts(nemi_fdg_data_wanted(given(""), given(""), given(first)));
    for (size_t i = 0; i < wanted.size(); ++i) {
        std::string content;
        if (have.count(wanted[i]) || !read(wanted[i], content)) continue;
        if (content.size() > kMost) throw JsonError(wanted[i] + ": too large");
        const auto it = have.emplace(wanted[i], std::move(content)).first;
        names.push_back(given(it->first));
        contents.push_back(given(it->second));
        for (auto& next : texts(nemi_fdg_data_wanted(names.back(), contents.back(), given(first)))) wanted.push_back(std::move(next));
    }
    auto answer = checked(texts(nemi_fdg_data_compose(given(first), items(std::span(names)), items(std::span(contents)), resolved)));
    origin.pieces = std::move(answer[2]);
    origin.files.assign(answer.begin() + 3, answer.end());
    for (size_t i = 0; i < origin.files.size(); ++i) origin.text[i] = have[origin.files[i]];
    return Json::parse(answer[1]);
}

// Entries of a top-level collection by name: object members, or array items with a string "id".
bool isEntry(const Json& e) { return e.isObject() && (e.has("extends") || e.has("abstract")); }
} // namespace

JsonReadText fileReader() {
    return [](const std::string& path, std::string& out) {
        std::ifstream f(path, std::ios::binary);
        if (!f) return false;
        std::ostringstream ss;
        ss << f.rdbuf();
        out = ss.str();
        return true;
    };
}

Json composeJson(const std::string& path, const JsonReadText& read, JsonOrigin* origin) {
    JsonOrigin local;
    return composed(path, read, origin ? *origin : local, false);
}

std::vector<std::string> composedFiles(const std::string& path, const JsonReadText& read) {
    JsonOrigin origin;
    composed(path, read, origin, false);
    return origin.files;
}

// Asked before every resolveExtends, most often of documents without any entry: writing them out as text would cost more.
bool needsExtends(const Json& doc) {
    const NoAccessLog quiet;
    for (auto& [k, v] : doc.members()) {
        for (auto& [m, e] : v.members()) if (isEntry(e)) return true;
        for (auto& e : v.items()) if (isEntry(e)) return true;
    }
    return false;
}

Json resolveExtends(const Json& doc) {
    const std::string all = doc.dump(-1);
    const ThreadMemory memory;
    return Json::parse(checked(texts(nemi_fdg_data_resolve(given(all))))[1]);
}

Json readComposedJson(const std::string& path, const JsonReadText& read) {
    JsonOrigin origin;
    return composed(path, read, origin, true);
}

std::vector<std::pair<std::string, Json>> splitComposed(const Json& doc, const JsonOrigin& origin) {
    const std::string all = doc.dump(-1);
    const size_t count = std::max<size_t>(1, origin.files.size());
    const ThreadMemory memory;
    const auto parts = checked(texts(nemi_fdg_data_split(given(all), given(origin.pieces), int32_t(count))));
    std::vector<std::pair<std::string, Json>> out;
    for (size_t i = 0; i < count; ++i) out.emplace_back(origin.files.empty() ? std::string() : origin.files[i], Json::parse(parts[i + 1]));
    return out;
}

} // namespace nemi
