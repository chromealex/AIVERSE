#pragma once
// The AI agent that finishes the game of the wizard: its task, and what it says. Written in Fledge (agent_work.fdg).
#include <string>
#include <vector>

namespace nemi::fledge {

struct AgentTask {
    std::string title, dir, base; // of the game, its folder, its template
    std::string idea, wishes;     // what the user wrote about the game, and about what is around its matches
    std::vector<std::string> languages;
};
std::string agentTask(const AgentTask& task);

struct AgentNews {
    enum Kind { Say, Tool, Result, Session } kind = Say; // for the user; the same, for a call of a tool; the last message; to go on later
    std::string text;
};
std::vector<AgentNews> agentSaid(const std::string& client, const std::string& line); // of a line that its program wrote

} // namespace nemi::fledge
