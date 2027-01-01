#include "ProcessForms.h"
#include "engine/fledge/Call.h"
#include <span>
#include <vector>

namespace nemi::fledge {
using namespace detail;

namespace {
struct Rows {
    JsonRows all;
    explicit Rows(const Json& value) { all.add(value); }
    auto letters() const { return items(std::span(reinterpret_cast<const uint8_t*>(all.texts.data()), all.texts.size())); }
    auto spots() const { return items(std::span(all.rows)); }
};
} // namespace

ProcessGroup processGroup(std::string_view component) {
    const BriefMemory memory;
    return ProcessGroup(nemi_fdg_process_group(given(component)));
}

Json processDefaults(std::string_view component) {
    const BriefMemory memory;
    return Json::parse(text(nemi_fdg_process_usual(given(component))));
}

std::string processTarget(std::string_view component, std::string_view field) {
    const BriefMemory memory;
    return text(nemi_fdg_process_target(given(component), given(field)));
}

std::optional<std::pair<int64_t, int64_t>> processBounds(std::string_view component, std::string_view field) {
    const BriefMemory memory;
    const auto both = nemi_fdg_process_bounds(given(component), given(field));
    if (both.len != 2) return {};
    return std::pair(both.ptr[0], both.ptr[1]);
}

bool processValue(std::string_view component, std::string_view field, const Json& value) {
    const Rows rows(value);
    const BriefMemory memory;
    return nemi_fdg_process_value(given(component), given(field), rows.letters(), rows.spots());
}

std::string processWrong(std::string_view component, const Json& document) {
    const Rows rows(document);
    const ThreadMemory memory;
    return text(nemi_fdg_process_wrong(given(component), rows.letters(), rows.spots()));
}

std::string processEdit(std::string_view component, std::string_view field, const Json& value, Json& document) {
    if (!processValue(component, field, value)) return "Invalid field: " + std::string(field);
    if (std::string wrong = processWrong(component, document); !wrong.empty()) return wrong;
    Json next = document;
    std::vector<std::string> needed;
    {
        const BriefMemory memory;
        needed = texts(nemi_fdg_process_needed(given(component), given(field)));
    }
    for (const auto& name : needed)
        if (!next.has(name)) next.set(name, Json::number(int64_t(0)));
    next.set(std::string(field), value);
    std::string wrong = processWrong(component, next);
    if (wrong.empty()) document = std::move(next);
    return wrong;
}

} // namespace nemi::fledge
