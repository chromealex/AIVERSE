#include "AgentSettings.h"
#include "Call.h"
#include <array>
#include <span>

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view list) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(list.data())), int64_t(list.size())};
}

void replace(std::string& in, const std::array<int32_t, 2>& place, const fl_str& by) {
    in.replace(size_t(place[0]), size_t(place[1] - place[0]), text(by));
}
} // namespace

std::string agentEntryJson(const AgentServer& server, std::string_view indent) {
    GivenTexts args(server.args);
    const EditorMemory memory;
    return text(nemi_editor_fdg_agent_entry(given(server.command), args, given(indent)));
}

void setAgentEntry(std::string& settings, std::string_view name, std::string_view entry) {
    const EditorMemory memory;
    std::array<int32_t, 2> place{};
    fl_str put{};
    need(nemi_editor_fdg_agent_json(bytes(settings), given(name), given(entry), items(std::span(place)), &put));
    replace(settings, place, put);
}

std::string agentCommand(std::string_view from, std::string_view name) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_agent_command(bytes(from), given(name)));
}

AgentSection agentSection(std::string_view toml, const AgentServer& server) {
    const EditorMemory memory;
    return AgentSection(nemi_editor_fdg_agent_section(bytes(toml), given(server.name), given(server.command)));
}

void setAgentSection(std::string& toml, const AgentServer& server, bool remove) {
    GivenTexts args(server.args);
    const EditorMemory memory;
    std::array<int32_t, 2> place{};
    const auto put = nemi_editor_fdg_agent_toml(bytes(toml), given(server.name), given(server.command), args, remove, items(std::span(place)));
    replace(toml, place, put);
}

} // namespace nemi::fledge
