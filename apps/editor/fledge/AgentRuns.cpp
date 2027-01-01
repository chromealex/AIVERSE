#include "AgentRuns.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {

bool word(std::string_view what, std::string_view of, std::string_view to = {}) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_agent_word(given(what), given(of), given(to));
}

struct Given {
    GivenTexts head, references, captures, checks;
    explicit Given(const AgentRun& r) : head(r.head), references(r.references), captures(r.captures), checks(r.checks) {}
};

AgentRun run(const fl_arr_str& from) {
    const std::vector<std::string> all = texts(from);
    const auto links = all.begin() + 7, pictures = links + std::stoi(all[5]), checks = pictures + std::stoi(all[6]);
    return {{all.begin(), all.begin() + 5}, {links, pictures}, {pictures, checks}, {checks, all.end()}};
}

} // namespace

bool isAgentRun(std::string_view id) { return word("run", id); }
bool isAgentVerdict(std::string_view of) { return word("verdict", of); }
bool isAgentFrame(std::string_view stamp) { return word("frame", stamp); }
bool agentRunMayBecome(std::string_view from, std::string_view to) { return word("next", from, to); }

std::string agentLinkKind(std::string_view url) {
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_agent_link(given(url)));
}

bool agentRunValid(const AgentRun& r) {
    Given g(r);
    const EditorMemory memory;
    return nemi_editor_fdg_agent_good(g.head, g.references, g.captures, g.checks);
}

std::string encodeAgentRun(const AgentRun& r) {
    Given g(r);
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_agent_encode(g.head, g.references, g.captures, g.checks, &out));
    return text(out);
}

AgentRun decodeAgentRun(std::string_view record) {
    const EditorMemory memory;
    fl_arr_str out{};
    need(nemi_editor_fdg_agent_decode(given(record), &out));
    return run(out);
}

void checkAgentRunPart(std::string_view feedback, const AgentRunPart& p) {
    const BriefEditorMemory memory;
    need(nemi_editor_fdg_agent_check(given(feedback), given(p.what), given(p.id), given(p.value), given(p.fresh)));
}

bool addToAgentRun(AgentRun& r, std::string_view feedback, const AgentRunPart& p) {
    Given g(r);
    const EditorMemory memory;
    fl_arr_str out{};
    need(nemi_editor_fdg_agent_add(g.head, g.references, g.captures, g.checks, given(feedback), given(p.what), given(p.id), given(p.value),
                                   given(p.fresh), &out));
    if (out.len == 0) return false;
    r = run(out);
    return true;
}

AgentRun agentRunWithout(const AgentRun& r, const AgentRunPart& p) {
    Given g(r);
    const EditorMemory memory;
    fl_arr_str out{};
    need(nemi_editor_fdg_agent_without(g.head, g.references, g.captures, g.checks, given(p.what), given(p.id), &out));
    return run(out);
}

} // namespace nemi::fledge
