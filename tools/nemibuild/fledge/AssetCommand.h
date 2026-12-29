#pragma once
// The command `assetpipe`, written in Fledge (asset_command.fdg). Texts are UTF-8.
#include <functional>
#include <string>
#include <vector>

namespace nemi::fledge {

struct AssetWork {
    std::string engine; // its folder, if the line names none
    std::function<void(const std::string&)> say, note; // to the output and to the place for faults, as it stands
    // What the engine does with packs: its name and what it is about. May not throw. A failure is "!" and the reason; several texts end with
    // a zero byte each.
    std::function<std::string(const std::string& what, const std::string& a, const std::string& b)> ask;
};
// For the words after the name of the program; gives the code to end with.
int assetCommand(const AssetWork& work, const std::vector<std::string>& args);

} // namespace nemi::fledge
