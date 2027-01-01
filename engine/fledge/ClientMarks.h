// The pages and cells of the card of commands (client_card.fdg) and the styles of what lies over the picture of a game (client_marks.fdg).
#pragma once
#include <array>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge::card {

std::vector<std::string> pages(const std::vector<std::string>& used, const std::string& wanted); // the open one, then those it leads to
std::string name(std::string_view page); // its last part
std::string back(std::string_view page); // the page before it
struct Cells {
    int columns = 1, rows = 0;
    std::vector<std::array<int, 2>> at; // column and row
};
Cells cells(int columns, std::span<const std::array<int, 2>> wanted);
std::string cellStyle(int column, int row, int columns);
std::string cardStyle(int rows);

} // namespace nemi::fledge::card

// Places are logical points of the window, `k` makes pixels of them.
namespace nemi::fledge::marks {

using Colour = std::array<float, 3>;
using Stroke = std::array<float, 8>; // from x, y to x, y, width, how bright, how clear, is it the shadow
std::string frame(float x0, float y0, float x1, float y1, float k); // empty for a drag of a few points
std::string counter(float x, float y, float k);
std::string button(float x, float y, float wide, float high, float k);
std::vector<std::string> flag(float x, float y, float k, const Colour& colour);
std::vector<std::string> strokes(std::span<const Stroke> strokes, float k, const Colour& colour);
std::string ring(float x, float y, float k, bool goes);
std::string sent(float x, float y, float wide, float high, float k, bool valid, bool good);
std::string line(float x0, float y0, float x1, float y1, float k);
std::string hint(float x, float y, float wide, float high, float k, float below, bool still); // below: where the bar at the top ends, pixels

} // namespace nemi::fledge::marks
