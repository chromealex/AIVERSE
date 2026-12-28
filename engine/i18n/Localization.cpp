#include "Localization.h"
#include "../data/Json.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <stdexcept>

namespace nemi::i18n {

using namespace fledge::detail;

// ------------------------------------------------------------------ plurals

static const char* const kPluralNames[kPluralCount] = {"zero", "one", "two", "few", "many", "other"};

const char* pluralName(Plural p) { return kPluralNames[int(p)]; }

bool parsePlural(std::string_view s, Plural& out) {
    for (int i = 0; i < kPluralCount; ++i)
        if (s == kPluralNames[i]) { out = Plural(i); return true; }
    return false;
}

Plural pluralOf(std::string_view tag, int64_t n) {
    const ThreadMemory memory;
    return Plural(nemi_fdg_plural(given(tag), n));
}

std::vector<Plural> requiredPlurals(std::string_view lang) {
    const ThreadMemory memory;
    const int32_t needed = nemi_fdg_plurals_needed(given(lang));
    std::vector<Plural> out;
    for (int i = 0; i < kPluralCount; ++i) if (needed >> i & 1) out.push_back(Plural(i));
    return out;
}

// ------------------------------------------------------------------ language tags

std::string normalizeTag(std::string_view tag) {
    const ThreadMemory memory;
    return text(nemi_fdg_language_tag(given(tag)));
}

std::string baseLanguage(std::string_view tag) {
    const ThreadMemory memory;
    return text(nemi_fdg_language_base(given(tag)));
}

std::string negotiate(const std::vector<std::string>& preferred, const std::vector<std::string>& available,
                      const std::string& fallback) {
    std::vector<std::string> avail;
    for (auto& a : available) avail.push_back(normalizeTag(a));
    for (auto& p : preferred) {
        std::string want = normalizeTag(p);
        if (want.empty()) continue;
        for (size_t i = 0; i < avail.size(); ++i) if (avail[i] == want) return available[i];
        std::string base = baseLanguage(want);
        for (size_t i = 0; i < avail.size(); ++i) if (avail[i] == base) return available[i];
        for (size_t i = 0; i < avail.size(); ++i) if (baseLanguage(avail[i]) == base) return available[i];
    }
    if (!fallback.empty()) return fallback;
    return available.empty() ? std::string() : available.front();
}

// ------------------------------------------------------------------ args / formatting

Args& Args::str(std::string name, std::string value) {
    args_.push_back({std::move(name), std::move(value), 0, false});
    return *this;
}

Args& Args::num(std::string name, int64_t value) {
    args_.push_back({std::move(name), std::to_string(value), value, true});
    return *this;
}

const std::string* Args::find(std::string_view name) const {
    for (auto& a : args_) if (a.name == name) return &a.text;
    return nullptr;
}

bool Args::number(std::string_view name, int64_t& out) const {
    for (auto& a : args_) if (a.name == name && a.isNum) { out = a.n; return true; }
    return false;
}

bool Args::firstNumber(int64_t& out) const {
    for (auto& a : args_) if (a.isNum) { out = a.n; return true; }
    return false;
}

std::string format(std::string_view p, const Args& args) {
    if (p.find_first_of("{}") == std::string_view::npos) return std::string(p);
    std::vector<fl_str> names, values;
    names.reserve(args.args_.size());
    values.reserve(args.args_.size());
    for (auto& a : args.args_) { names.push_back(given(a.name)); values.push_back(given(a.text)); }
    const ThreadMemory memory;
    return text(nemi_fdg_pattern_fill(given(p), {names.data(), int64_t(names.size())}, {values.data(), int64_t(values.size())}));
}

std::vector<std::string> placeholders(std::string_view p) {
    const ThreadMemory memory;
    return texts(nemi_fdg_pattern_names(given(p)));
}

static bool bracesBalanced(std::string_view p) {
    const ThreadMemory memory;
    return nemi_fdg_pattern_balanced(given(p));
}

std::string pseudoLocalize(std::string_view s) {
    const ThreadMemory memory;
    return text(nemi_fdg_pseudo_text(given(s)));
}

// ------------------------------------------------------------------ catalog

static bool isPluralObject(const Json& j) {
    if (!j.isObject() || j.size() == 0) return false;
    bool other = false;
    for (auto& [k, v] : j.members()) {
        Plural p;
        if (!parsePlural(k, p) || !v.isString()) return false;
        if (p == Plural::Other) other = true;
    }
    return other;
}

void Catalog::merge(const Json& table) {
    if (!table.isObject()) throw std::runtime_error("string table must be a JSON object");
    mergeObject(table, "");
}

void Catalog::mergeObject(const Json& obj, const std::string& prefix) {
    for (auto& [k, v] : obj.members()) {
        if (!k.empty() && k[0] == '@') {
            if (prefix.empty()) meta_[k] = v.str();
            continue;
        }
        std::string key = prefix.empty() ? k : prefix + "." + k;
        if (v.isString()) {
            Entry e; e.text = v.str();
            entries_[key] = std::move(e);
        } else if (isPluralObject(v)) {
            Entry e; e.plural = true;
            for (auto& [pk, pv] : v.members()) { Plural p = Plural::Other; if (!parsePlural(pk, p)) continue; e.forms[int(p)] = pv.str(); }
            e.text = e.forms[int(Plural::Other)];
            entries_[key] = std::move(e);
        } else if (v.isObject()) {
            mergeObject(v, key);
        } else {
            throw std::runtime_error("key '" + key + "': expected a string, plural forms or a nested object");
        }
    }
}

const Entry* Catalog::find(std::string_view key) const {
    auto it = entries_.find(key);
    return it == entries_.end() ? nullptr : &it->second;
}

// ------------------------------------------------------------------ localization

void Localization::clear() {
    catalogs_.clear();
    chain_.clear();
    language_.clear();
}

void Localization::addTable(const std::string& language, const Json& table) {
    catalogs_[normalizeTag(language)].merge(table);
}

void Localization::setLanguage(const std::string& language, const std::vector<std::string>& fallbacks) {
    language_ = normalizeTag(language);
    chain_.clear();
    auto push = [&](const std::string& l) {
        if (!l.empty() && std::find(chain_.begin(), chain_.end(), l) == chain_.end()) chain_.push_back(l);
    };
    // "zh-Hant-TW" -> "zh-Hant" -> "zh"
    for (std::string l = language_; !l.empty();) {
        push(l);
        size_t d = l.rfind('-');
        l = d == std::string::npos ? std::string() : l.substr(0, d);
    }
    for (auto& f : fallbacks) {
        std::string n = normalizeTag(f);
        push(n);
        push(baseLanguage(n));
    }
}

void Localization::load(const FileReader& read, const std::string& language, const std::vector<std::string>& dirs,
                        const std::vector<std::string>& fallbacks) {
    clear();
    setLanguage(language, fallbacks);
    for (auto& dir : dirs) {
        for (auto& lang : chain_) {
            std::string path = dir.empty() ? lang + ".json" : dir + "/" + lang + ".json";
            std::string text;
            if (!read(path, text)) continue;
            try {
                catalogs_[lang].merge(Json::parse(text));
            } catch (const std::exception& e) {
                throw std::runtime_error(path + ": " + e.what());
            }
        }
    }
}

const Catalog* Localization::catalog(const std::string& language) const {
    auto it = catalogs_.find(normalizeTag(language));
    return it == catalogs_.end() ? nullptr : &it->second;
}

std::pair<const Entry*, const std::string*> Localization::lookup(std::string_view key) const {
    for (auto& lang : chain_) {
        auto it = catalogs_.find(lang);
        if (it == catalogs_.end()) continue;
        if (const Entry* e = it->second.find(key)) return {e, &lang};
    }
    return {nullptr, nullptr};
}

std::string Localization::render(const Entry* e, const std::string& lang, std::string_view fallback, const Args& args) const {
    std::string_view pattern = fallback;
    if (e) {
        pattern = e->text;
        if (e->plural) {
            int64_t n = 0;
            if (args.number("count", n) || args.firstNumber(n)) {
                const std::string& f = e->forms[int(pluralOf(lang, n))];
                if (!f.empty()) pattern = f;
            }
        }
    }
    std::string out = format(pattern, args);
    return pseudo_ ? pseudoLocalize(out) : out;
}

std::string Localization::tr(std::string_view key, const Args& args) const {
    auto [e, lang] = lookup(key);
    return render(e, lang ? *lang : language_, key, args);
}

std::string Localization::trOr(std::string_view key, std::string_view fallback, const Args& args) const {
    auto [e, lang] = lookup(key);
    return render(e, lang ? *lang : language_, fallback, args);
}

std::string Localization::text(std::string_view s, const Args& args) const {
    if (s.size() >= 2 && s[0] == '@' && s[1] == '@') return std::string(s.substr(1));
    if (s.size() >= 2 && s[0] == '@') return tr(s.substr(1), args);
    return format(s, args);
}

std::string Localization::meta(std::string_view key, std::string_view def) const {
    for (auto& lang : chain_) {
        auto it = catalogs_.find(lang);
        if (it == catalogs_.end()) continue;
        auto m = it->second.meta().find(key);
        if (m != it->second.meta().end()) return m->second;
    }
    return std::string(def);
}

// ------------------------------------------------------------------ markup

std::vector<std::string> markupKeys(std::string_view m) {
    const ThreadMemory memory;
    return texts(nemi_fdg_markup_keys(given(m)));
}

std::string visibleText(std::string_view p) {
    const ThreadMemory memory;
    return text(nemi_fdg_pattern_visible(given(p)));
}

// ------------------------------------------------------------------ validation

std::vector<Issue> check(const Catalog& base, const std::string& baseLang, const Catalog& lang, const std::string& language) {
    std::vector<Issue> out;
    auto add = [&](Issue::Severity s, const std::string& key, std::string msg) {
        out.push_back({s, language, key, std::move(msg)});
    };
    auto join = [](const std::vector<std::string>& v) {
        std::string s;
        for (auto& x : v) s += (s.empty() ? "{" : ", {") + x + "}";
        return s.empty() ? std::string("none") : s;
    };
    auto patterns = [](const Entry& e) {
        std::vector<std::string> p;
        if (e.plural) { for (auto& f : e.forms) if (!f.empty()) p.push_back(f); }
        else p.push_back(e.text);
        return p;
    };
    for (auto& [key, be] : base.entries()) {
        const Entry* le = lang.find(key);
        if (!le) { add(Issue::Warning, key, "not translated"); continue; }
        std::vector<std::string> want;
        for (auto& p : patterns(be)) for (auto& n : placeholders(p)) want.push_back(n);
        std::sort(want.begin(), want.end());
        want.erase(std::unique(want.begin(), want.end()), want.end());
        for (auto& p : patterns(*le)) {
            auto got = placeholders(p);
            for (auto& n : got)
                if (!std::binary_search(want.begin(), want.end(), n))
                    add(Issue::Error, key, "unknown placeholder {" + n + "} (" + baseLang + " has " + join(want) + ")");
        }
        // Only words count: "{name}: {text}" is legitimately the same in every language.
        if (!le->plural && !be.plural && le->text == be.text && baseLanguage(language) != baseLanguage(baseLang) &&
            visibleText(le->text).find_first_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos)
            add(Issue::Warning, key, "same text as in " + baseLang + " (not translated yet?)");
        if (be.plural && !le->plural)
            add(Issue::Warning, key, "is plural in " + baseLang + " but a plain string here");
        if (le->plural) {
            for (Plural p : requiredPlurals(language))
                if (le->forms[int(p)].empty()) add(Issue::Error, key, std::string("missing plural form '") + pluralName(p) + "'");
        }
    }
    for (auto& [key, le] : lang.entries()) {
        if (!base.find(key)) add(Issue::Warning, key, "not present in " + baseLang + " (stale key?)");
        for (auto& p : patterns(le))
            if (!bracesBalanced(p)) add(Issue::Error, key, "unbalanced braces (use {{ and }} for literal braces)");
    }
    return out;
}

} // namespace nemi::i18n
