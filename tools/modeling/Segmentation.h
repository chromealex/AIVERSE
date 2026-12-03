#pragma once
#include "VolumeRenderer.h"

namespace aiverse::modeling::imaging {
enum class BrushPlane { Sphere, Axial, Coronal, Sagittal };
struct Brush {
    float3 centreMm;
    float radiusMm=1;
    BrushPlane plane=BrushPlane::Sphere;
    bool erase=false;
};
struct Review {
    std::string digest;
    size_t added=0, removed=0;
};
// Independent binary layers on a common calibrated image lattice.
// A successful edit toggles exactly the changed voxels. Undo and redo share the same delta.
class Masks {
public:
    explicit Masks(const volume::Layout& source,uint32_t layers=1);
    const volume::Field& layer(size_t i) const {return layers_.at(i);}
    void paint(size_t index,const Brush& brush);
    void threshold(size_t index,const volume::Field& source,double low,double high,uint32_t frame=0,uint32_t channel=0);
    Review review(size_t index,const volume::Field& candidate) const;
    void accept(size_t index,const volume::Field& candidate,std::string_view reviewedDigest);
    bool undo();
    bool redo();
    Mesh surface(size_t index) const;
private:
    struct Change {size_t layer; std::vector<uint32_t> toggles;};
    std::vector<volume::Field> layers_;
    std::vector<Change> history_;
    size_t cursor_=0, retained_=0;
    void replace(size_t index,const std::vector<uint8_t>& bytes);
    void toggle(const Change& change);
};
// Single calibrated, scalar 3D frame, with no source text or private extensions.
std::string exportNifti(const volume::Field& field);
} // namespace aiverse::modeling::imaging
