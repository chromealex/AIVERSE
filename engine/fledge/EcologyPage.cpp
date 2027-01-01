#include "EcologyPage.h"
#include "Call.h"

namespace nemi::fledge {
using namespace nemi::fledge::detail;

static_assert(sizeof(GroundPatch) == sizeof(EcologyGround) && sizeof(TreeSpot) == sizeof(EcologyTree));

std::string ecologyPage(std::span<const GroundPatch> grounds, std::span<const TreeSpot> trees) {
    const ThreadMemory memory;
    return text(nemi_fdg_ecology_page(items(grounds), items(trees)));
}

} // namespace nemi::fledge
