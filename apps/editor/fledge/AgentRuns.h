#pragma once
// Records of the journal of MARKUP about work given to agents, in Fledge (agent_runs.fdg).
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct AgentRun {
    std::vector<std::string> head; // the run, what it answers, the program, its state and the code it ended with
    std::vector<std::string> references; // addresses on GitHub
    std::vector<std::string> captures{}; // a picture and its frame "epoch:serial:width:height"
    std::vector<std::string> checks{}; // a picture, the verdict, and "fresh" or nothing
};
struct AgentRunPart {
    std::string_view what; // "link", "picture" or "verdict"
    std::string_view id; // the address or the picture
    std::string_view value = {}, fresh = {}; // as in the lists above
};

bool isAgentRun(std::string_view id);
bool isAgentVerdict(std::string_view word);
bool isAgentFrame(std::string_view stamp);
bool agentRunMayBecome(std::string_view from, std::string_view to);
std::string agentLinkKind(std::string_view url); // "commit", "issue", "pull" or nothing

bool agentRunValid(const AgentRun& run);
// These throw std::runtime_error with the reason.
std::string encodeAgentRun(const AgentRun& run);
AgentRun decodeAgentRun(std::string_view record);
void checkAgentRunPart(std::string_view feedback, const AgentRunPart& part); // what needs no run
bool addToAgentRun(AgentRun& run, std::string_view feedback, const AgentRunPart& part); // false: it is there already
AgentRun agentRunWithout(const AgentRun& run, const AgentRunPart& part);

} // namespace nemi::fledge
