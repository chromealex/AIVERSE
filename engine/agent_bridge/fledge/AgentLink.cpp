#include "engine/agent_bridge/fledge/AgentLink.h"

#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

bool linkOrigin(std::string_view origin) {
    const ThreadMemory memory;
    return nemi_fdg_link_origin(given(origin));
}

std::string linkCode(std::string_view typed) {
    const ThreadMemory memory;
    return text(nemi_fdg_link_code(given(typed)));
}

std::string linkMessage(const std::vector<std::string>& rows) {
    const ThreadMemory memory;
    return text(nemi_fdg_link_message(GivenTexts(rows)));
}

std::optional<std::vector<std::string>> linkAnswer(LinkRequest kind, std::string_view body, const std::vector<std::string>& asked) {
    const ThreadMemory memory;
    fl_arr_str out;
    if (nemi_fdg_link_answer(int(kind), given(body), GivenTexts(asked), &out)) return {};
    return texts(out);
}

std::optional<std::vector<std::string>> linkProposal(std::string_view body, const std::vector<std::string>& asked, std::int64_t epoch, std::int64_t tick) {
    const ThreadMemory memory;
    fl_arr_str out;
    if (nemi_fdg_link_proposal(given(body), GivenTexts(asked), epoch, tick, &out)) return {};
    return texts(out);
}

LinkFailure linkFailure(LinkRequest kind, int status, bool late, std::string_view trouble, std::string_view origin) {
    const ThreadMemory memory;
    auto said = texts(nemi_fdg_link_failure(int(kind), status, late, given(trouble), given(origin)));
    return {std::move(said[0]), std::move(said[1]), !said[2].empty()};
}

std::string linkModule(std::span<const std::uint8_t> payload) {
    const ThreadMemory memory;
    return text(nemi_fdg_link_module(given({reinterpret_cast<const char*>(payload.data()), payload.size()})));
}

std::string_view linkKind(int kind) {
    static const std::vector<std::string> all = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_link_kinds());
    }();
    return kind >= 0 && size_t(kind) < all.size() ? std::string_view(all[size_t(kind)]) : std::string_view();
}

int linkKind(std::string_view name) {
    for (int i = 0; !linkKind(i).empty(); ++i)
        if (linkKind(i) == name) return i;
    return -1;
}

bool linkOptions(const std::vector<std::string>& options) {
    const ThreadMemory memory;
    return nemi_fdg_link_options(GivenTexts(options));
}

std::string linkSignedText(const std::vector<std::string>& texts, std::span<const std::uint64_t> numbers) {
    const ThreadMemory memory;
    return text(nemi_fdg_link_signed_text(GivenTexts(texts), items(numbers)));
}

bool linkSigned(const std::vector<std::string>& texts, std::span<const std::uint64_t> numbers, std::span<const std::uint8_t> payload) {
    const ThreadMemory memory;
    return nemi_fdg_link_signed(GivenTexts(texts), items(numbers), items(payload));
}

} // namespace nemi::fledge
