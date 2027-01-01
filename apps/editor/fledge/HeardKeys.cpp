#include "HeardKeys.h"
#include "Call.h"

#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view s) { return items(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }
fl_arr_int spots(const JsonRows& rows) { return {const_cast<int32_t*>(&rows.rows.data()->kind), int64_t(rows.rows.size() * 4)}; }
fl_arr_int numbers(const std::vector<int32_t>& from) { return {const_cast<int32_t*>(from.data()), int64_t(from.size())}; }

template <class List> std::vector<fl_str> all(const List& from) {
    std::vector<fl_str> out;
    out.reserve(from.size());
    for (const auto& one : from) out.push_back(given(one));
    return out;
}
fl_arr_str list(std::vector<fl_str>& from) { return {from.data(), int64_t(from.size())}; }

// The rows of the objects in `value`, whose own row is `row`, as JsonRows::add counts them. Gives the row after it.
int32_t place(const Json& value, int32_t row, std::unordered_map<const Json*, int32_t>& out) {
    if (value.isObject()) out.emplace(&value, row);
    ++row;
    for (const Json& item : value.items()) row = place(item, row, out);
    if (value.isObject())
        for (const auto& [name, item] : value.members()) row = place(item, row + 1, out);
    return row;
}

void objects(Json& value, int32_t& row, std::unordered_map<int32_t, Json*>& out) {
    if (value.isObject()) out.emplace(row, &value);
    ++row;
    for (Json& item : value.itemsMut()) objects(item, row, out);
    for (auto& [name, item] : value.membersMut()) objects(item, ++row, out);
}
} // namespace

HeardKeys::HeardKeys(const std::vector<const Json*>& documents, const JsonAccessLog& log) {
    rows_.list(documents.size());
    for (const Json* one : documents) {
        place(*one, int32_t(rows_.rows.size()), places_);
        rows_.add(*one);
    }
    asked_.reserve(log.keys.size() * 2);
    for (const auto& [object, key] : log.keys) {
        const auto [name, isNew] = numbers_.emplace(key, int32_t(names_.size()));
        if (isNew) names_.push_back(key);
        const auto at = places_.find(object);
        if (at != places_.end()) asked_.insert(asked_.end(), {at->second, name->second});
    }
    for (const Json* object : log.iterated)
        if (const auto at = places_.find(object); at != places_.end()) walked_.push_back(at->second);
}

std::vector<HeardKeys::Issue> HeardKeys::unread() const {
    auto names = all(names_);
    const EditorMemory memory;
    const fl_arr_str found = nemi_editor_fdg_heard_lint(bytes({rows_.texts.data(), rows_.texts.size()}), spots(rows_), list(names), numbers(asked_), numbers(walked_));
    std::vector<Issue> out;
    for (int64_t i = 0; i + 2 < found.len; i += 3) out.push_back({text(found.ptr[i]), text(found.ptr[i + 1]), text(found.ptr[i + 2])});
    return out;
}

void HeardKeys::addTo(Blocks& to) const {
    auto names = all(names_);
    const EditorMemory memory;
    int32_t count = 0;
    const fl_arr_str found = nemi_editor_fdg_heard_blocks(bytes({rows_.texts.data(), rows_.texts.size()}), spots(rows_), list(names), numbers(asked_), numbers(walked_), {&count, 1});
    for (int64_t i = 0; i + 1 < count; i += 2) to.keys.emplace(text(found.ptr[i]), text(found.ptr[i + 1]));
    for (int64_t i = count; i < found.len; ++i) to.ids.insert(text(found.ptr[i]));
}

std::vector<HeardKeys::Dropped> HeardKeys::dropUsual(Json& raw, const JsonAccessLog& log, bool (*same)(const Json&, const std::string&),
                                                     bool designs) const {
    std::vector<int32_t> usual;
    usual.reserve(log.defaults.size() * 3);
    for (const auto& one : log.defaults) {
        const auto at = places_.find(one.object);
        const auto name = numbers_.find(one.key);
        if (at == places_.end() || name == numbers_.end()) continue;
        usual.insert(usual.end(), {at->second, name->second, same((*one.object)[one.key], one.def)});
    }
    JsonRows written;
    written.add(raw);
    std::vector<int32_t> places(written.rows.size());
    std::vector<Dropped> out;
    {
        auto names = all(names_);
        const EditorMemory memory;
        const fl_arr_str paths = nemi_editor_fdg_heard_prune(bytes({rows_.texts.data(), rows_.texts.size()}), spots(rows_), list(names), numbers(asked_), numbers(walked_), numbers(usual),
                                                             bytes({written.texts.data(), written.texts.size()}), spots(written), designs, numbers(places));
        for (int64_t i = 0; i < paths.len; ++i) out.push_back({text(paths.ptr[i]), {}});
    }
    if (out.empty()) return out;
    std::unordered_map<int32_t, Json*> parents;
    int32_t row = 0;
    objects(raw, row, parents);
    // The last ones first: the objects before them stay where they are.
    std::vector<size_t> order(out.size());
    for (size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return places[2 * a + 1] > places[2 * b + 1]; });
    for (const size_t i : order) {
        const auto& name = written.rows[size_t(places[2 * i + 1])];
        const std::string key(written.texts.data() + name.from, size_t(name.to - name.from));
        Json& parent = *parents.at(places[2 * i]);
        out[i].value = std::move(*parent.find(key));
        parent.erase(key);
    }
    return out;
}

FormatKeys formatKeys(const HeardKeys::Blocks& from, std::string_view prefix, std::string_view format) {
    std::vector<fl_str> pairs;
    pairs.reserve(from.keys.size() * 2);
    for (const auto& [path, key] : from.keys) pairs.insert(pairs.end(), {given(path), given(key)});
    auto ids = all(from.ids);
    const EditorMemory memory;
    int32_t count = 0;
    const fl_arr_str found = nemi_editor_fdg_heard_page(list(pairs), list(ids), given(prefix), bytes(format), {&count, 1});
    FormatKeys out;
    for (int64_t i = 0; i + 1 < count; i += 2) out.keys.emplace_back(text(found.ptr[i]), text(found.ptr[i + 1]));
    for (int64_t i = count; i < found.len; ++i) out.unnamed.push_back(text(found.ptr[i]));
    return out;
}

} // namespace nemi::fledge
