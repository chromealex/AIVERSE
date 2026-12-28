// Translation round trip for agents and tools: which strings of a language still need a
// translator, a batch to hand over, and checked application of the answers to lang/<tag>.json.
//
//   auto todo  = todoKeys(rawFileText);                       // keys marked // TODO by nemi_i18n extract
//   Json batch = pendingBatch(base, "en", target, "de", todo);   // give this to the agent / translator
//   ApplyResult r = applyTranslations(rawFileText, base, "en", "de", answers);   // answers: {key: text | {one, other...}}
//   if (r.errors() == 0) write(r.text);
//
// Application patches the file line by line (comments, order and the other keys stay as they are),
// removes the // TODO marker of every key it fills, and refuses an answer whose placeholders differ
// from the source, that misses a plural form the language needs, or that is empty.
// Presentation data only; never feeds the simulation. The work is done by engine/fledge/string_table.fdg.
#pragma once
#include "Localization.h"

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace nemi { class Json; }

namespace nemi::i18n {

// The languages of the project site and README translations (tools/site/render.py SITE_LANGS):
// en, ru, zh-CN, ja, ko, es, pt-BR, de, fr. `nemi_i18n languages --add site` adds them to a game.
const std::vector<std::string>& siteLanguages();
// Name of a language in itself for "@language" of a new table ("Deutsch", "日本語"); empty if unknown.
std::string builtinSelfName(std::string_view tag);

// Keys whose line in a table file ends with "// TODO" (nemi_i18n extract marks untranslated keys so).
std::set<std::string> todoKeys(std::string_view rawFileText);

// JSON handed to a translator: language, direction, plural forms, the rules, and the strings of `base` that `target` does not
// have or that are in `todo`. `limit` > 0 keeps the first `limit` strings (agents translate in chunks) and reports "remaining".
Json pendingBatch(const Catalog& base, const std::string& baseLang, const Catalog& target, const std::string& targetLang,
                  const std::set<std::string>& todo, size_t limit = 0);

struct ApplyResult {
    std::string text;                      // the patched file
    std::vector<std::string> applied;      // keys written
    std::vector<Issue> issues;             // refused answers (Error) and notes (Warning)
    size_t errors() const;
};

// `answers`: object {key: "text"} or {key: {"one": ..., "other": ...}}; also accepts the batch shape
// {"strings": [{"key", "translation"}]} that pendingBatch() produced, with "translation" filled in.
ApplyResult applyTranslations(std::string_view rawFileText, const Catalog& base, const std::string& baseLang,
                              const std::string& targetLang, const Json& answers);

struct LanguageStatus {
    std::string language;
    size_t total = 0, translated = 0, todo = 0, missing = 0;
};
LanguageStatus languageStatus(const Catalog& base, const Catalog& target, const std::string& targetLang,
                              const std::set<std::string>& todo);

} // namespace nemi::i18n
