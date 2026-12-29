// The report of a playtest by agents (Playtest.h, docs/playtest.md) is made by engine/fledge/playtest_report.fdg.
#include "Playtest.h"
#include "engine/fledge/Call.h"

namespace nemi::playtest {
using namespace fledge::detail;

namespace {
void addRuns(JsonRows& to, const std::vector<Json>& runs) {
    to.list(runs.size());
    for (const Json& run : runs) to.add(run);
}

void need(int status) {
    if (status) throw JsonError(nemi_fdg_error());
}
Items letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }

std::string page(decltype(nemi_fdg_playtest_html)* made, const Json& summary, const std::vector<Json>& runs) {
    JsonRows all;
    all.list(2);
    all.add(summary);
    addRuns(all, runs);
    const ThreadMemory memory;
    fl_str out{};
    need(made(letters(all), items(std::span(all.rows)), &out));
    return text(out);
}
} // namespace

std::string classify(const Json& run) {
    std::vector<std::string> kinds;
    for (const Json& incident : run["incidents"].items()) kinds.push_back(incident.getStr("kind"));
    GivenTexts texts(kinds);
    const BriefMemory memory;
    return text(nemi_fdg_playtest_class(texts, run.getInt("result")));
}

Json summarize(const std::vector<Json>& runs) {
    JsonRows all;
    addRuns(all, runs);
    const ThreadMemory memory;
    fl_str out{};
    need(nemi_fdg_playtest_summary(letters(all), items(std::span(all.rows)), &out));
    return Json::parse(text(out));
}

std::string reportMarkdown(const Json& summary, const std::vector<Json>& runs) { return page(nemi_fdg_playtest_markdown, summary, runs); }

std::string reportHtml(const Json& summary, const std::vector<Json>& runs) { return page(nemi_fdg_playtest_html, summary, runs); }

} // namespace nemi::playtest
