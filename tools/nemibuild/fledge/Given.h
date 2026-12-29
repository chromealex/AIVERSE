#pragma once
// This computer as the functions of the library take it. Only for the .cpp files next to it.
#include "BuildTools.h"
#include "Call.h"
#include <filesystem>

namespace nemi::fledge::detail {

struct GivenMachine {
    GivenTexts names, values, system;
    fl_str mark;
    int flags;
    explicit GivenMachine(const ToolMachine& m) : system(m.systemDirs), flags((m.inherit ? 1 : 0) | (m.probe ? 2 : 0)) {
        for (const auto& [name, value] : m.vars) names.list.push_back(given(name)), values.list.push_back(given(value));
        mark = given(std::filesystem::path::preferred_separator == '/' ? "/" : "\\");
    }
};

} // namespace nemi::fledge::detail
