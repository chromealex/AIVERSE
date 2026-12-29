#include "AgentWork.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::string agentTask(const AgentTask& t) {
    GivenTexts languages(t.languages);
    const EditorMemory memory;
    return text(nemi_editor_fdg_agent_task(given(t.title), given(t.dir), given(t.base), given(t.idea), given(t.wishes), languages));
}

std::vector<AgentNews> agentSaid(const std::string& client, const std::string& line) {
    const BriefEditorMemory memory;
    auto all = texts(nemi_editor_fdg_agent_said(given(client), items(std::span(line))));
    std::vector<AgentNews> out;
    for (size_t i = 0; i + 1 < all.size(); i += 2) {
        const auto kind = all[i] == "tool" ? AgentNews::Tool : all[i] == "result" ? AgentNews::Result : all[i] == "session" ? AgentNews::Session : AgentNews::Say;
        out.push_back({kind, std::move(all[i + 1])});
    }
    return out;
}

} // namespace nemi::fledge
