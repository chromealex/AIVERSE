#pragma once
// The engine's MCP server in the settings of AI clients, as text (agent_settings.fdg). What is not its entry stays byte for byte.
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct AgentServer {
    std::string_view name, command;
    const std::vector<std::string>& args;
};

// {"command": .., "args": [..]}, its lines after the first begin with `indent`.
std::string agentEntryJson(const AgentServer& server, std::string_view indent);
// Makes `entry` mcpServers[name] of JSON settings; an empty entry takes it out. Throws std::runtime_error if the text cannot be
// understood.
void setAgentEntry(std::string& settings, std::string_view name, std::string_view entry);
// The program that mcpServers[name] starts: empty without an entry, "?" if it names none.
std::string agentCommand(std::string_view text, std::string_view name);

enum class AgentSection { None, Other, Same }; // Same: it starts the program of the server
AgentSection agentSection(std::string_view toml, const AgentServer& server);
// Writes the section [mcp_servers.<name>] of TOML settings, or takes it out.
void setAgentSection(std::string& toml, const AgentServer& server, bool remove);

} // namespace nemi::fledge
