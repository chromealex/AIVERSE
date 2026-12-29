#include "engine/data/fledge/RuleRows.h"
#include "engine/fledge/Call.h"
#include <cstring>

namespace nemi::fledge {
using namespace detail;

// Tools that listen which keys are read (JsonAccessLog) hear all of them: a reader looks at each one, if only to refuse it.
static void hear(const Json& value) {
    if (value.isObject()) for (const auto& [name, item] : value.members()) hear(item);
    else if (value.isArray()) for (const Json& item : value.items()) hear(item);
}

RuleRows::RuleRows(const Json& file, RuleFile what, std::string_view path, std::span<const int64_t> known) {
    if (Json::accessLog()) hear(file);
    JsonRows all;
    all.add(file);
    const ThreadMemory memory;
    fl_arr_long got{};
    if (nemi_fdg_rule_rows_read({reinterpret_cast<uint8_t*>(all.texts.data()), int64_t(all.texts.size())}, items(std::span<const JsonRows::Spot>(all.rows)),
                            std::is_same_v<Real, Fixed>, int32_t(what), detail::given(path), items(known), &got) != 0)
        throw JsonError(nemi_fdg_error());
    row.assign(got.ptr, got.ptr + got.len);
}

RuleRow& RuleRow::operator()(std::string_view text) {
    row.push_back(int64_t(text.size()));
    const size_t from = row.size();
    row.resize(from + (text.size() + 7) / 8);
    if (!text.empty()) std::memcpy(row.data() + from, text.data(), text.size());
    return *this;
}

Json RuleRow::written(RuleFile what) const {
    const ThreadMemory memory;
    return Json::parse(detail::text(nemi_fdg_rules_write(int32_t(what), std::is_same_v<Real, Fixed>, items(std::span<const int64_t>(row)))));
}

void RuleRows::text(std::string& to) {
    const int64_t size = next();
    if (size == kAbsent) return;
    to.assign(reinterpret_cast<const char*>(row.data() + at), size_t(size));
    at += size_t(size + 7) / 8;
}

} // namespace nemi::fledge
