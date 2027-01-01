#include "Bench.h"
#include "demos/shared/fledge/generated/nemi_demos_fdg.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace nemi::meltdemo {
namespace {
heat::HeatConfig config(float speed) {
    heat::HeatConfig c;
    c.size = kSize; c.cell = kCell; c.seconds = 1 / 30.f; c.speed = speed; c.ambient = 293; c.airExchange = 8;
    return c;
}
const int kStone = heat::findMaterial("stone") + 1;
template<class List, class T> List list(const T& of) { return {const_cast<decltype(List{}.ptr)>(of.data()), int64_t(of.size())}; }
}

Bench::Bench() : field_(config(1)) { figure(0); }

void Bench::build(int shape, float speed) {
    constexpr const char* materials[]{"stone", "ice", "basalt"};
    field_ = heat::HeatField(config(speed));
    const fl_arr_int made = nemi_demos_bench_shape(shape);
    for (const int32_t* b = made.ptr; b < made.ptr + made.len; b += 8) field_.box({b[0], b[1], b[2]}, {b[3], b[4], b[5]}, materials[b[6]], float(b[7]));
    steam_ = 0; left_ = 0; melted_ = frozen_ = 0;
}
void Bench::figure(int which) {
    which_ = std::clamp(which, 0, int(kFigures.size()) - 1);
    const Look& look = kFigures[size_t(which_)];
    build(0, look.speed);
    const auto m = uint8_t(heat::findMaterial(look.material) + 1);
    const fl_arr_int cells = nemi_demos_bench_shape(2);
    for (const int32_t* c = cells.ptr; c < cells.ptr + cells.len; c += 3) field_.set(c[0], c[1], c[2], m, look.kelvin);
    at_ = {.5f, 1.35f, .32f};
    count();
}
void Bench::lava() {
    which_ = -1;
    build(1, 90);
    tool_ = Tool::Off;
    count();
}
bool Bench::hit(Point from, Point d, Point& at) const {
    const vec4 p = nemi_demos_bench_hit(list<fl_arr_u8>(field_.matter()), kSize[0], kSize[1], kSize[2], from[0], from[1], from[2], d[0], d[1], d[2]);
    if (p.w != 0) at = {p.x, p.y, p.z};
    return p.w != 0;
}
float Bench::kelvinAt() const {
    const vec3 c = nemi_demos_bench_cell(at_[0], at_[1], at_[2], kSize[0], kSize[2]);
    return field_.kelvin(int(std::floor(c.x)), int(std::floor(c.y)), int(std::floor(c.z)));
}
void Bench::update(double seconds) {
    left_ = std::min(left_ + seconds, .1);
    while (left_ >= 1 / 30.) {
        left_ -= 1 / 30.;
        field_.calm();
        const vec3 c = nemi_demos_bench_cell(at_[0], at_[1], at_[2], kSize[0], kSize[2]);
        const heat::HeatAir air{{c.x, c.y, c.z}, .45f / kCell, tool_ == Tool::Frost ? 90.f : which_ < 0 ? 2200.f : kFigures[size_t(which_)].flame, tool_ == Tool::Frost ? 200.f : 400.f};
        if (tool_ != Tool::Off) field_.air(air);
        const auto r = field_.step();
        melted_ += r.melted; frozen_ += r.frozen;
        steam_ = std::min(1.f, steam_ * .96f + .05f * float(r.boiled));
        count();
    }
}
void Bench::count() {
    std::vector<int32_t> middles;
    for (const heat::HeatLaw& law : field_.laws()) middles.push_back(law.meltFrom + (law.meltTo - law.meltFrom) / 2);
    const DemosMelt sum = nemi_demos_bench_tally(list<fl_arr_u8>(field_.matter()), list<fl_arr_int>(field_.energies()), list<fl_arr_int>(field_.temperatures()), list<fl_arr_int>(middles), kStone);
    solid_ = sum.solid; liquid_ = sum.liquid;
    hottest_ = float(sum.hottest) / heat::kKelvin;
}

} // namespace nemi::meltdemo
