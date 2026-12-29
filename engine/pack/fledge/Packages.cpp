// Which cached package is the newest: engine/fledge/chunk_loads.fdg.
#include "engine/pack/Packages.h"
#include "engine/fledge/Call.h"

namespace nemi::pack {

std::filesystem::path cachedPackageDir(const std::string& id, const std::filesystem::path& home) {
    namespace fs = std::filesystem;
    using namespace fledge::detail;
    std::error_code ec;
    if (home.empty()) return {};
    std::vector<std::string> names;
    for (fs::directory_iterator it(home / id, ec), end; !ec && it != end; it.increment(ec))
        if (fs::is_regular_file(it->path() / "aiverse.package.json", ec)) names.push_back(it->path().filename().string());
    GivenTexts list(names);
    const ThreadMemory memory;
    const int32_t newest = nemi_fdg_package_newest(list);
    return newest < 0 ? fs::path{} : home / id / names[size_t(newest)];
}

} // namespace nemi::pack
