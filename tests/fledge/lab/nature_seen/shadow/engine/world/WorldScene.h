#pragma once
#include "engine/world/NereidWindPresentation.h"
#include "engine/world/TerraWeaveWind.h"
#include "engine/world/TerraWeaveWindField.h"
#include "../../lab_log.h"
#include <memory>
#define WorldScene WorldSceneLab
namespace nemi::world {
struct NereidWindZone {};
class WorldScene {
public:
    terraweave::ForestWindState now;
    terraweave::ForestWindState vegetationWind() const { return now; }
    void setVegetationWind(terraweave::ForestWindState w) { now = w; lab::tag(10); for (auto v : {std::int64_t(w.xCmPerSec), std::int64_t(w.zCmPerSec), std::int64_t(w.gustPermille), std::int64_t(w.cycleTicks), std::int64_t(w.maxLeanMilliDegrees), std::int64_t(w.branchFlexPermille)}) lab::whole(v); }
    void setVegetationWindField(std::shared_ptr<const terraweave::ForestWindField> f) { lab::tag(11); field(f.get()); }
    static void field(const terraweave::ForestWindField* f) {
        if (!f) { lab::whole(0); return; }
        lab::whole(f->columns); lab::whole(f->rows); lab::raw(std::uint64_t(f->originXcm), 8); lab::raw(std::uint64_t(f->originZcm), 8); lab::whole(f->spacingCm);
        for (const auto& s : f->samples) { lab::whole(s.xCmPerSec); lab::whole(s.zCmPerSec); lab::whole(s.gustPermille); }
    }
    void setNereidVisualWind(NereidVisualWind w) { lab::tag(12); for (float v : {w.east, w.north, w.gust, w.coupling}) lab::f(v); }
    void setNereidWindZones(std::vector<NereidWindZone>) {}
};
}
