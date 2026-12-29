// The tree of objects of a running world, in Fledge (world_tree.fdg): data of scripts, settings of the tree, the search.
#pragma once
#include "engine/data/Json.h"
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::fledge {

// Data that a script keeps with an object, an empty object when it is damaged.
Json scriptData(std::string_view blob);
// Names and texts of its values that are no tables and not empty.
std::vector<std::pair<std::string, std::string>> scriptValues(std::string_view blob);

// What the search looks at. `add` in the order of the constants in world_tree.fdg, then id and title of each component, then name and text
// of each value.
class WorldRowTexts {
public:
    // Kinds of texts, as in world_tree.fdg.
    enum Part { Type = 1, Owner = 2, Components = 4, Region = 8, Values = 16, Number = 32, Origin = 64 };

    // Begins with an object. Texts of parts that the query does not look at may be empty, those of components and values left out.
    void start(const std::string& query);
    bool wants(Part part) const { return (needs_ & part) != 0; }
    void add(std::string_view text) { texts_ += text; ends_.push_back(int32_t(texts_.size())); }
    // `components`: how many of the texts belong to components
    bool match(int components) const;

private:
    std::string query_;
    int needs_ = 0;
    std::string texts_;
    std::vector<int32_t> ends_;
};

} // namespace nemi::fledge
