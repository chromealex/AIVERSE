// Memory of the search; the search itself and what a source sounds like are engine/fledge/sound_space.fdg.
#include "SoundSpace.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::audio {
namespace fc = fledge::detail;
namespace {
static_assert(sizeof(int) == sizeof(int32_t));

SoundGrid grid(const SoundSpace& s) {
    const SoundPoint corner = s.corner();
    const auto& n = s.size();
    return {corner[0], corner[1], corner[2], s.cell(), n[0], n[1], n[2]};
}
SoundSpot spot(SoundPoint p) { return {p[0], p[1], p[2]}; }
template <class T> fc::Items list(const std::vector<T>& v) { return fc::items(std::span<const T>(v)); }

struct Surfaces {
    std::vector<std::string> names;
    std::vector<SoundSurface> rows;
    Surfaces() {
        const fc::ThreadMemory memory;
        names = fc::texts(nemi_fdg_sound_surface_names());
        const auto numbers = nemi_fdg_sound_surfaces();
        for (size_t i = 0; i < names.size(); ++i) rows.push_back({names[i].c_str(), numbers.ptr[i * 2], numbers.ptr[i * 2 + 1]});
    }
};
const std::vector<SoundSurface>& surfaces() {
    static const Surfaces all;
    return all.rows;
}
} // namespace

std::span<const SoundSurface> soundSurfaces() { return surfaces(); }
int findSoundSurface(std::string_view name) {
    const auto& all = surfaces();
    for (size_t i = 0; i < all.size(); ++i) if (name == all[i].name) return int(i);
    return -1;
}

SoundSpace::SoundSpace(SoundPoint corner, float cell, int nx, int ny, int nz) : corner_(corner), cell_(cell), n_{nx, ny, nz} {
    if (!(cell > .01f) || nx < 1 || ny < 1 || nz < 1 || int64_t(nx) * ny * nz > 4'000'000) throw std::invalid_argument("sound space: 1 to 4 million cells of more than a centimetre");
    cells_.assign(size_t(nx) * size_t(ny) * size_t(nz), 0);
}
std::array<int, 3> SoundSpace::cellOf(SoundPoint p) const {
    std::array<int, 3> c;
    for (size_t i = 0; i < 3; ++i) c[i] = int(std::clamp(std::floor((p[i] - corner_[i]) / cell_), 0.f, float(n_[i] - 1)));
    return c;
}
bool SoundSpace::paint(SoundPoint m, SoundPoint size, float yaw, int surface) {
    return nemi_fdg_sound_space_paint(grid(*this), list(cells_), spot(m), spot(size), yaw, surface);
}
bool SoundSpace::box(SoundPoint m, SoundPoint size, float yaw, std::string_view surface) {
    const int s = findSoundSurface(surface);
    if (s < 0) return false;
    version_ += paint(m, size, yaw, s + 1);
    return true;
}
void SoundSpace::open(SoundPoint m, SoundPoint size, float yaw) { version_ += paint(m, size, yaw, 0); }
void SoundSpace::set(int x, int y, int z, uint8_t surface) {
    if (!inside(x, y, z) || surface > surfaces().size()) return;
    uint8_t& c = cells_[index(x, y, z)];
    version_ += c != surface;
    c = surface;
}
void SoundSpace::clear() { std::fill(cells_.begin(), cells_.end(), uint8_t(0)); ++version_; }

void SoundFieldSolver::begin(const SoundSpace& space, SoundPoint ear, float reach) {
    work_.reset(new SoundField(space));
    work_->ear_ = ear;
    reach_ = reach;
    open_.clear();
    const size_t n = space.cells();
    work_->length_.assign(n, -1);
    work_->bend_.assign(n, -1);
    work_->first_.assign(n, -1);
    closed_.assign(n, 0);
    const int32_t start = work_->root_ = nemi_fdg_sound_space_start(grid(space), list(work_->space_.cells_), spot(ear));
    if (start < 0) return;
    const auto room = nemi_fdg_sound_space_room(grid(space), list(work_->space_.cells_), start);
    work_->room_ = {room.seconds, room.enclosed, room.size};
    work_->length_[size_t(start)] = 0;
    work_->bend_[size_t(start)] = work_->first_[size_t(start)] = start;
    open_.push_back(uint64_t(start));                        // a way of length 0
}
bool SoundFieldSolver::advance(int budget) {
    if (!work_) return true;
    SoundField& w = *work_;
    {
        const fc::ThreadMemory memory;
        const auto left = nemi_fdg_sound_space_search(grid(w.space_), list(w.space_.cells_), list(w.length_), list(w.bend_), list(w.first_), list(closed_), list(open_), w.root_, reach_, budget);
        open_.assign(left.ptr, left.ptr + left.len);
    }
    if (!open_.empty()) return false;
    done_ = std::move(work_);
    work_.reset();
    return true;
}

SoundPath SoundField::path(SoundPoint source, SoundPoint ear) const {
    const auto p = nemi_fdg_sound_space_path(grid(space_), list(space_.cells_), list(length_), list(bend_), list(first_), root_, spot(source), spot(ear));
    return {{p.from.x, p.from.y, p.from.z}, p.gain, p.cutoff, p.distance, p.hidden};
}
std::vector<SoundPoint> SoundField::way(SoundPoint source) const {
    const fc::ThreadMemory memory;
    const auto cells = nemi_fdg_sound_space_corners(grid(space_), list(space_.cells_), list(length_), list(bend_), root_, spot(source));
    std::vector<SoundPoint> points;
    if (cells.len && cells.ptr[0] < 0) return points;
    points.push_back(ear_);
    const auto& n = space_.size();
    for (int64_t i = cells.len; i-- > 0;) {
        const int c = cells.ptr[i];
        points.push_back(space_.centre(c % n[0], c / n[0] % n[1], c / n[0] / n[1]));
    }
    points.push_back(source);
    return points;
}

} // namespace nemi::audio
