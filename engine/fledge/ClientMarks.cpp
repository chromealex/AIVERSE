#include "ClientMarks.h"
#include "Call.h"

namespace nemi::fledge::card {
using namespace nemi::fledge::detail;

std::vector<std::string> pages(const std::vector<std::string>& used, const std::string& wanted) {
    const ThreadMemory memory;
    return texts(nemi_fdg_card_pages(GivenTexts(used), given(wanted)));
}

std::string name(std::string_view page) {
    const ThreadMemory memory;
    return text(nemi_fdg_card_name(given(page)));
}

std::string back(std::string_view page) {
    const ThreadMemory memory;
    return text(nemi_fdg_card_back(given(page)));
}

Cells cells(int columns, std::span<const std::array<int, 2>> wanted) {
    const ThreadMemory memory;
    const fl_arr_int made = nemi_fdg_card_cells(columns, {const_cast<int32_t*>(wanted.empty() ? nullptr : wanted[0].data()), int64_t(wanted.size() * 2)});
    Cells out{made.ptr[0], made.ptr[1], {}};
    for (int64_t i = 2; i < made.len; i += 2) out.at.push_back({made.ptr[i], made.ptr[i + 1]});
    return out;
}

std::string cellStyle(int column, int row, int columns) {
    const ThreadMemory memory;
    return text(nemi_fdg_card_cell(column, row, columns));
}

std::string cardStyle(int rows) {
    const ThreadMemory memory;
    return text(nemi_fdg_card_size(rows));
}
} // namespace nemi::fledge::card

namespace nemi::fledge::marks {
using namespace nemi::fledge::detail;

std::string frame(float x0, float y0, float x1, float y1, float k) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_frame(x0, y0, x1, y1, k));
}

std::string counter(float x, float y, float k) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_counter(x, y, k));
}

std::string button(float x, float y, float wide, float high, float k) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_button(x, y, wide, high, k));
}

std::vector<std::string> flag(float x, float y, float k, const Colour& colour) {
    const ThreadMemory memory;
    return texts(nemi_fdg_mark_flag(x, y, k, {colour[0], colour[1], colour[2]}));
}

std::vector<std::string> strokes(std::span<const Stroke> strokes, float k, const Colour& colour) {
    const ThreadMemory memory;
    return texts(nemi_fdg_mark_strokes({const_cast<float*>(strokes.empty() ? nullptr : strokes[0].data()), int64_t(strokes.size() * 8)}, k, {colour[0], colour[1], colour[2]}));
}

std::string ring(float x, float y, float k, bool goes) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_ring(x, y, k, goes));
}

std::string sent(float x, float y, float wide, float high, float k, bool valid, bool good) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_sent(x, y, wide, high, k, valid, good));
}

std::string line(float x0, float y0, float x1, float y1, float k) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_line(x0, y0, x1, y1, k));
}

std::string hint(float x, float y, float wide, float high, float k, float below, bool still) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_hint(x, y, wide, high, k, below, still));
}
} // namespace nemi::fledge::marks
