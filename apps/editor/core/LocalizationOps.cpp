// What apps/editor/fledge/language_ops.fdg asks for: tables of translations, characters that fonts lack, the game started to see whether its
// texts fit. Shared with tools/i18n: engine/i18n/ProjectLocalization.h, engine/i18n/Translation.h. Guide: docs/localization.md.
#include "LocalizationOps.h"
#include "UiOps.h"

#include "engine/i18n/ProjectLocalization.h"
#include "engine/i18n/TextDirection.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

using i18n::TableScope;

TableScope scopeOf(const Json& p) { return p.getStr("scope") == "engine" ? TableScope::Engine : TableScope::Game; }

fs::path engineAssets(const Workspace& ws) { return fs::path(ws.engineDir) / "engine" / "assets"; }

i18n::ProjectTables tables(const Workspace& ws, TableScope scope) {
    return i18n::loadProjectTables(scope == TableScope::Game ? fs::path(ws.project.dir) : fs::path(), engineAssets(ws));
}

std::string baseOf(const i18n::ProjectTables& p, TableScope scope) { return scope == TableScope::Engine ? "en" : p.langs.source; }

std::vector<std::string> targetLanguages(const i18n::ProjectTables& p, TableScope scope, const Json& params) {
    if (params.has("lang")) return {i18n::normalizeTag(params.getStr("lang"))};
    std::vector<std::string> out;
    for (auto& l : i18n::scopeLanguages(p, scope)) if (l != baseOf(p, scope)) out.push_back(l);
    return out;
}

Json issuesJson(const std::vector<i18n::Issue>& issues) {
    Json a = Json::array();
    for (auto& i : issues) {
        Json o = Json::object();
        o.set("severity", Json::string(i.severity == i18n::Issue::Error ? "error" : "warning"));
        o.set("key", Json::string(i.key));
        o.set("message", Json::string(i.message));
        a.push(o);
    }
    return a;
}

Json words(const std::vector<std::string>& list) {
    Json out = Json::array();
    for (const auto& x : list) out.push(Json::string(x));
    return out;
}

std::string cps(const std::vector<char32_t>& v, size_t limit = 40) {
    std::string s;
    for (size_t i = 0; i < v.size() && i < limit; ++i) s += i18n::encodeUtf8(std::u32string(1, v[i]));
    return s;
}

void writeText(const fs::path& f, const std::string& text) {
    fs::create_directories(f.parent_path());
    std::ofstream o(f, std::ios::binary | std::ios::trunc);
    if (!o) throw std::runtime_error("cannot write " + f.filename().string());
    o << text;
}

Json status(const i18n::ProjectTables& t, TableScope scope) {
    Json langs = Json::array();
    for (auto& l : i18n::scopeLanguages(t, scope)) {
        Json o = Json::object();
        o.set("language", Json::string(l));
        o.set("name", Json::string(i18n::builtinSelfName(l)));
        o.set("direction", Json::string(i18n::isRtlLanguage(l) ? "rtl" : "ltr"));
        if (l == baseOf(t, scope)) {
            o.set("source", Json::fromBool(true));
            o.set("total", Json::number(int64_t(scope == TableScope::Engine ? t.engineBase.entries().size() : t.base.entries().size())));
        } else {
            const i18n::Table tb = i18n::openTable(t, l, scope);
            const auto st = i18n::languageStatus(tb.base, tb.target, l, tb.todo);
            o.set("total", Json::number(int64_t(st.total)));
            o.set("translated", Json::number(int64_t(st.translated)));
            o.set("todo", Json::number(int64_t(st.todo)));
            o.set("missing", Json::number(int64_t(st.missing)));
            o.set("hasTable", Json::fromBool(!tb.fileText.empty()));
            const auto fr = i18n::checkFonts(t, tb);
            o.set("missingGlyphs", Json::number(int64_t(fr.missing.size())));
            if (!fr.suggestion.empty()) o.set("suggestedFont", Json::string(fr.suggestion));
        }
        langs.push(o);
    }
    Json r = Json::object();
    r.set("sourceLanguage", Json::string(baseOf(t, scope)));
    r.set("languages", langs);
    r.set("siteLanguages", words(i18n::siteLanguages()));
    return r;
}

// Languages of the game; "tags": of each word of `asked` the tags that it means, "" for a wrong one.
Json game(const i18n::ProjectTables& t, const Json& asked) {
    Json r = Json::object(), tags = Json::array();
    r.set("source", Json::string(t.langs.source));
    r.set("available", words(t.langs.available));
    r.set("languages", words(i18n::scopeLanguages(t, TableScope::Game)));
    for (const auto& l : asked.items()) tags.push(words(l.str() == "site" ? i18n::siteLanguages() : std::vector{i18n::normalizeTag(l.str())}));
    r.set("tags", std::move(tags));
    return r;
}

Json extracted(const i18n::ProjectTables& t, const Json& tags) {
    Json out = Json::array();
    for (const auto& tag : tags.items()) {
        int todo = 0;
        Json o = Json::object();
        o.set("text", Json::string(i18n::extractTable(t, tag.str(), &todo)));
        o.set("language", tag);
        o.set("todo", Json::number(int64_t(todo)));
        out.push(std::move(o));
    }
    return out;
}

Json pending(const i18n::ProjectTables& t, TableScope scope, const Json& p) {
    const auto tb = i18n::openTable(t, p.getStr("lang"), scope);
    if (tb.language == tb.baseLang) throw std::runtime_error(tb.language + " is the source language");
    Json r = i18n::pendingBatch(tb.base, tb.baseLang, tb.target, tb.language, tb.todo, size_t(std::max<int64_t>(0, p["limit"].integer(0))));
    return r;
}

Json apply(const i18n::ProjectTables& t, TableScope scope, const Json& p) {
    const auto tb = i18n::openTable(t, p.getStr("lang"), scope);
    const auto res = i18n::applyTranslations(tb.fileText, tb.base, tb.baseLang, tb.language, p["translations"]);
    if (!res.applied.empty()) writeText(tb.file, res.text);
    const auto after = i18n::openTable(t, tb.language, scope);
    const auto st = i18n::languageStatus(after.base, after.target, after.language, after.todo);
    Json r = Json::object();
    r.set("language", Json::string(tb.language));
    r.set("applied", words(res.applied));
    r.set("issues", issuesJson(res.issues));
    r.set("remaining", Json::number(int64_t(st.todo + st.missing)));
    return r;
}

Json fonts(const i18n::ProjectTables& t, TableScope scope, const Json& p) {
    Json out = Json::array();
    for (auto& l : targetLanguages(t, scope, p)) {
        const auto fr = i18n::checkFonts(t, i18n::openTable(t, l, scope));
        Json o = Json::object();
        o.set("language", Json::string(l));
        o.set("missingCount", Json::number(int64_t(fr.missing.size())));
        if (!fr.missing.empty()) {
            o.set("missing", Json::string(cps(fr.missing)));
            o.set("keys", words(fr.keys));
            if (!fr.suggestion.empty()) o.set("suggestedFont", Json::string(fr.suggestion));
        }
        o.set("fonts", words(fr.fonts));
        out.push(o);
    }
    return out;
}

Json estimate(const i18n::ProjectTables& t, TableScope scope, const Json& p) {
    const float ratio = p.has("ratio") ? float(p["ratio"].toDouble(1.5)) : 1.5f;
    Json out = Json::array();
    for (auto& l : targetLanguages(t, scope, p))
        for (auto& i : i18n::estimateFit(t, i18n::openTable(t, l, scope), ratio, 30)) {
            Json o = Json::object();
            o.set("language", Json::string(l));
            o.set("key", Json::string(i.key));
            o.set("source", Json::string(i.source));
            o.set("text", Json::string(i.text));
            o.set("ratio", Json::number(double(i.ratio), 2));
            out.push(o);
        }
    return out;
}

// Starts the game and reads what it says about its texts.
Json fit(Workspace& ws, const Json& with) {
    const fs::path report = fs::temp_directory_path() /
        ("nemi-fit-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".json");
    Json run = Json::object();
    try {
        Json shot = runUiPreview(ws, with, report.string());
        std::ifstream f(report, std::ios::binary);
        std::stringstream ss;
        ss << f.rdbuf();
        std::error_code ec;
        fs::remove(report, ec);
        if (ss.str().empty()) throw std::runtime_error("the client wrote no text report (old NemiGame build?)");
        const Json rep = Json::parse(ss.str());
        run.set("overflows", rep["overflows"]);
        if (rep["overflows"].size() && with.getBool("screenshots")) run.set("png_base64", shot["png_base64"]);
        if (shot["log"].size()) run.set("log", shot["log"]);
    } catch (const std::exception& e) {
        run.set("error", Json::string(e.what()));
    }
    return run;
}

} // namespace

std::optional<Json> languageAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("i18n.")) return {};
    if (what == "i18n.fit") return fit(ws, with);
    const TableScope scope = scopeOf(with);
    const auto t = tables(ws, scope);
    if (what == "i18n.status") return status(t, scope);
    if (what == "i18n.game") return game(t, with["languages"]);
    if (what == "i18n.extract") return extracted(t, with);
    if (what == "i18n.pending") return pending(t, scope, with);
    if (what == "i18n.apply") return apply(t, scope, with);
    if (what == "i18n.fonts") return fonts(t, scope, with);
    if (what == "i18n.estimate") return estimate(t, scope, with);
    return {};
}

} // namespace nemi::editor
