#include "ServiceProvider.h"

#include "engine/fledge/Call.h"
#include "engine/platform/Plugins.h"

#include <algorithm>

namespace nemi::services {
using namespace fledge::detail;

std::vector<std::string> availableProviders(const std::string& section, const char* usual) {
    const std::string block = plugins::gameSection(section);
    std::vector<std::string> named, out;
    {
        const SmallMemory memory;
        named = texts(nemi_fdg_service_order(given(block), given(usual)));
    }
    for (auto& name : named)
        if (plugins::available(name) && std::find(out.begin(), out.end(), name) == out.end()) out.push_back(name);
    return out;
}

std::string firstProvider(const std::string& section, const char* usual) {
    const auto all = availableProviders(section, usual);
    return all.empty() ? std::string() : all[0];
}

std::string message(const std::vector<std::string>& rows) {
    const SmallMemory memory;
    return text(nemi_fdg_service_message(GivenTexts(rows)));
}

std::vector<std::string> heard(const std::string& reply, std::initializer_list<const char*> names, bool list) {
    GivenTexts wanted;
    for (const char* name : names) wanted.list.push_back(given(name));
    const SmallMemory memory;
    return texts(nemi_fdg_service_heard(given(reply), wanted, list));
}

} // namespace nemi::services
