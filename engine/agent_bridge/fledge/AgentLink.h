// What a game on a device and the bridge to an agent say to each other (engine/fledge/agent_link.fdg, docs/agent-bridge.md): the C++ of
// engine/agent_bridge sends the requests and holds the state.
#pragma once
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

enum class LinkRequest : std::uint8_t { Pair, Feedback, Poll, Proposal, Receipt, Relaunch, LocalPatch, PatchState, Module };

bool linkOrigin(std::string_view origin);                      // may the bridge be there?
std::string linkCode(std::string_view typed);                  // empty: it is no code
std::string linkMessage(const std::vector<std::string>& rows); // names and values in turn, '#' before the name of a number
// Nothing: it is no answer to what was asked. Else what the answer brings; agent_link.fdg says what for each request.
std::optional<std::vector<std::string>> linkAnswer(LinkRequest kind, std::string_view body, const std::vector<std::string>& asked);
std::optional<std::vector<std::string>> linkProposal(std::string_view body, const std::vector<std::string>& asked, std::int64_t epoch, std::int64_t tick);
struct LinkFailure {
    std::string status, hint;
    bool forget = false; // the bridge knows this device no longer
};
LinkFailure linkFailure(LinkRequest kind, int status, bool late, std::string_view trouble, std::string_view origin);
std::string linkModule(std::span<const std::uint8_t> payload); // the digest that a change of code names, or nothing

std::string_view linkKind(int kind); // in the order of livepatch::Kind; empty: none
int linkKind(std::string_view name); // -1: none
bool linkOptions(const std::vector<std::string>& options);
// A signed proposal, in the order of agent_link.fdg.
std::string linkSignedText(const std::vector<std::string>& texts, std::span<const std::uint64_t> numbers);
bool linkSigned(const std::vector<std::string>& texts, std::span<const std::uint64_t> numbers, std::span<const std::uint8_t> payload);

} // namespace nemi::fledge
