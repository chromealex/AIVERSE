#include "EditorOps.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<EditorOp> editorOps(std::string_view group) {
    const EditorMemory memory;
    std::vector<std::string> list = texts(nemi_editor_fdg_op_table(given(group)));
    std::vector<EditorOp> out;
    out.reserve(list.size() / 4);
    for (size_t i = 0; i + 3 < list.size(); i += 4) out.push_back({std::move(list[i]), std::move(list[i + 1]), std::move(list[i + 2]), std::move(list[i + 3])});
    return out;
}

// `call(words, spots, second, rows, &texts)` makes the step.
template<class Call> static Json step(const Json& params, const Json& around, size_t fileSize, Call&& call) {
    constexpr size_t most = size_t(1) << 20; // a thread keeps no more than that of any part for its next step
    static thread_local JsonRows asked;
    static thread_local std::vector<int32_t> rows;
    asked.rows.clear();
    asked.texts.clear();
    asked.add(params);
    const auto second = int32_t(asked.rows.size());
    asked.add(around);
    if (rows.empty()) rows.resize(1024);
    const fl_arr_u8 words = items(std::span(reinterpret_cast<const uint8_t*>(asked.texts.data()), asked.texts.size()));
    const fl_arr_int spots{&asked.rows.data()->kind, int64_t(asked.rows.size() * 4)};
    const BriefEditorMemory memory;
    fl_arr_str texts{};
    // The first number is how many there are; with too little room the step is made again.
    for (;;) {
        need(call(words, spots, second, items(std::span(rows)), &texts));
        if (size_t(rows[0]) <= rows.size()) break;
        rows.resize(size_t(rows[0]));
    }
    Json made;
    const int32_t* at = rows.data() + 1;
    const fl_str* text = texts.ptr;
    JsonRows::read(made, at, [&] {
        const fl_str& x = *text++;
        return std::string_view(x.ptr, size_t(x.len));
    });
    if (asked.texts.size() + asked.rows.size() * sizeof(JsonRows::Spot) + fileSize + rows.size() * sizeof(int32_t) > most) {
        nemi_editor_fdg_thread_end();
        asked = {};
        rows = {};
    }
    return made;
}

Json editorStep(std::string_view group, std::string_view name, const Json& params, const Json& around, std::string_view file) {
    return step(params, around, file.size(), [&](auto words, auto spots, auto second, auto rows, auto* texts) {
        return nemi_editor_fdg_op_step(given(group), given(name), words, spots, second,
                                       items(std::span(reinterpret_cast<const uint8_t*>(file.data()), file.size())), rows, texts);
    });
}

Json buildingStep(std::string_view name, const Json& params) {
    return step(params, Json::object(), 0, [&](auto words, auto spots, auto second, auto rows, auto* texts) {
        return nemi_editor_fdg_building_step(given(name), words, spots, second, rows, texts);
    });
}

Json roomsStep(std::string_view name, const Json& params) {
    return step(params, Json::object(), 0, [&](auto words, auto spots, auto, auto rows, auto* texts) {
        return nemi_editor_fdg_rooms_step(given(name), words, spots, rows, texts);
    });
}

} // namespace nemi::fledge
