#include "Localization.h"
#include "../data/Json.h"
#include "engine/fledge/Call.h"

#include <sstream>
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

std::string negotiate(const std::vector<std::string>& preferred, const std::vector<std::string>& available, const std::string& fallback) {
    const ThreadMemory memory;
    return text(nemi_fdg_language_best(GivenTexts(preferred), GivenTexts(available), given(fallback)));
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

const int64_t* Args::counted() const {
    const int64_t* first = nullptr;
    for (const A& a : args_) {
        if (!a.isNum) continue;
        if (a.name == "count") return &a.n;
        if (!first) first = &a.n;
    }
    return first;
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

std::string pseudoLocalize(std::string_view s) {
    const ThreadMemory memory;
    return text(nemi_fdg_pseudo_text(given(s)));
}

// ------------------------------------------------------------------ localization

struct Localization::Texts {
    fl_memory* memory = nemi_fdg_memory_new(65536);
    fl_fn_TextsDo_str_str_long__long object{};
    std::string* answer = nullptr;

    Texts() {
        const InMemory here(memory);
        object = nemi_fdg_game_texts({[](void* self, fl_str said) { static_cast<Texts*>(self)->answer->assign(said.ptr, size_t(said.len)); }, this});
    }
    ~Texts() { nemi_fdg_memory_free(memory); }
    Texts(const Texts&) = delete;
    Texts& operator=(const Texts&) = delete;

    bool ask(TextsDo what, std::string_view a, std::string_view b, int64_t n, std::string& out) {
        answer = &out;
        const InMemory here(memory);
        return object.fn(object.ctx, what, given(a), given(b), n) != 0;
    }
};

Localization::Localization() : texts_(std::make_shared<Texts>()) {}

void Localization::clear() {
    texts_ = std::make_shared<Texts>();
    chain_.clear();
    language_.clear();
}

void Localization::addTable(const std::string& language, const Json& table) {
    if (std::string why; texts_->ask(TextsDo_Add, language, table.dump(-1), 0, why)) throw std::runtime_error(why);
}

void Localization::setLanguage(const std::string& language, const std::vector<std::string>& fallbacks) {
    std::string all, chain;
    for (const std::string& f : fallbacks) (all += f) += '\n';
    texts_->ask(TextsDo_Speak, language, all, 0, chain);
    language_ = normalizeTag(language);
    chain_.clear();
    std::istringstream lines(chain);
    for (std::string tag; std::getline(lines, tag);) chain_.push_back(tag);
}

void Localization::load(const FileReader& read, const std::string& language, const std::vector<std::string>& dirs,
                        const std::vector<std::string>& fallbacks) {
    clear();
    setLanguage(language, fallbacks);
    std::vector<std::string> files;
    {
        const ThreadMemory memory;
        files = texts(nemi_fdg_language_files(GivenTexts(chain_), GivenTexts(dirs)));
    }
    for (size_t i = 0; i < files.size(); ++i) {
        std::string file, why;
        if (read(files[i], file) && texts_->ask(TextsDo_Add, chain_[i % chain_.size()], file, 0, why)) throw std::runtime_error(files[i] + ": " + why);
    }
}

bool Localization::has(std::string_view key) const {
    std::string found;
    return texts_->ask(TextsDo_Find, key, {}, 0, found);
}

std::string Localization::trOr(std::string_view key, std::string_view fallback, const Args& args) const {
    const int64_t* n = args.counted();
    std::string pattern;
    if (!texts_->ask(n ? TextsDo_FindCounted : TextsDo_Find, key, {}, n ? *n : 0, pattern)) pattern = fallback;
    std::string out = format(pattern, args);
    return pseudo_ ? pseudoLocalize(out) : out;
}

std::string Localization::text(std::string_view s, const Args& args) const {
    if (s.size() < 2 || s[0] != '@') return format(s, args);
    return s[1] == '@' ? std::string(s.substr(1)) : tr(s.substr(1), args);
}

std::string Localization::meta(std::string_view key, std::string_view def) const {
    std::string found;
    return texts_->ask(TextsDo_About, key, {}, 0, found) ? found : std::string(def);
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

std::vector<Issue> check(const Json& base, const std::string& baseLanguage, const Json& table, const std::string& language) {
    const std::string from = base.dump(-1), to = table.dump(-1);
    const ThreadMemory memory;
    const auto found = texts(nemi_fdg_table_check(given(from), given(baseLanguage), given(to), given(language)));
    std::vector<Issue> out;
    for (size_t i = 0; i + 2 < found.size(); i += 3)
        out.push_back({found[i].empty() ? Issue::Warning : Issue::Error, language, found[i + 1], found[i + 2]});
    return out;
}

} // namespace nemi::i18n
