#include "Translation.h"
#include "../data/Json.h"
#include "engine/fledge/Call.h"

#include <algorithm>

namespace nemi::i18n {

using namespace fledge::detail;

static std::vector<fl_str> listed(const std::set<std::string>& names) {
    std::vector<fl_str> out;
    for (auto& name : names) out.push_back(given(name));
    return out;
}

const std::vector<std::string>& siteLanguages() {
    static const std::vector<std::string> k = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_site_languages());
    }();
    return k;
}

std::string builtinSelfName(std::string_view tag) {
    const ThreadMemory memory;
    return text(nemi_fdg_language_name(given(tag)));
}

std::set<std::string> todoKeys(std::string_view raw) {
    const ThreadMemory memory;
    const auto keys = texts(nemi_fdg_table_todo(given(raw)));
    return {keys.begin(), keys.end()};
}

Json pendingBatch(const Catalog& base, const std::string& baseLang, const Catalog& target, const std::string& targetLang,
                  const std::set<std::string>& todo, size_t limit) {
    const std::string from = base.json(), to = target.json();
    std::vector<fl_str> marked = listed(todo);
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_table_pending(given(from), given(baseLang), given(to), given(targetLang),
                                                   items(std::span(marked)), int32_t(std::min(limit, kMost)))));
}

size_t ApplyResult::errors() const {
    return size_t(std::count_if(issues.begin(), issues.end(), [](const Issue& i) { return i.severity == Issue::Error; }));
}

ApplyResult applyTranslations(std::string_view raw, const Catalog& base, const std::string& baseLang,
                              const std::string& targetLang, const Json& answers) {
    const std::string from = base.json(), asked = answers.dump(-1);
    const ThreadMemory memory;
    const auto got = texts(nemi_fdg_table_apply(given(raw), given(from), given(baseLang), given(targetLang), given(asked)));
    ApplyResult r;
    r.text = got.at(0);
    const size_t issues = 2 + std::stoul(got.at(1));
    r.applied.assign(got.begin() + 2, got.begin() + std::ptrdiff_t(issues));
    r.issues = issuesIn(got, issues, targetLang);
    return r;
}

LanguageStatus languageStatus(const Catalog& base, const Catalog& target, const std::string& targetLang, const std::set<std::string>& todo) {
    const std::string from = base.json(), to = target.json();
    std::vector<fl_str> marked = listed(todo);
    const ThreadMemory memory;
    const auto n = copied(nemi_fdg_table_status(given(from), given(to), items(std::span(marked))));
    return {targetLang, n.at(0), n.at(1), n.at(2), n.at(3)};
}

} // namespace nemi::i18n
