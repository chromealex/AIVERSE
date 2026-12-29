// Layers of a map between its document and apps/editor/fledge/CellRows.h.
#pragma once
#include "apps/editor/fledge/CellRows.h"
#include "engine/data/Json.h"

namespace nemi::editor {

inline fledge::CellRows rowsOf(const Json& list) { // what is no text is an empty row
    fledge::CellRows out;
    if (!list.isArray()) return out;
    if (list.size()) out.letters.reserve(list.size() * list[size_t(0)].str().size());
    for (const Json& row : list.items()) out.add(row.str());
    return out;
}

inline Json rowsJson(std::string_view cells, int wide) {
    Json out = Json::array();
    for (size_t at = 0; at + size_t(wide) <= cells.size(); at += size_t(wide)) out.push(Json::string(std::string(cells.substr(at, size_t(wide)))));
    return out;
}

} // namespace nemi::editor
