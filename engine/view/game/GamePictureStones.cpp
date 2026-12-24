#include "GamePictureStones.h"
#include "../../render/FailedModelUpload.h"
#include "../../render/TerraWeaveRockModel.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace aiverse::game {
using render::float3;
using render::mat4;
namespace {

constexpr int kRocks = 5;                       // shapes per size class
constexpr int kClasses = 3;                     // up to 3 cm, 12 cm, larger: grain of the rock's surface in true size
constexpr float kClassSize[kClasses] = {.018f, .07f, .3f};
constexpr float kRockGrey = .65f;               // base colour of makeRockModel

int64_t tileKey(int ix, int iz) { return (int64_t(ix) << 32) ^ int64_t(uint32_t(iz)); }
int classOf(float size) { return size < .03f ? 0 : size < .12f ? 1 : 2; }

std::unique_ptr<render::Model> builtInRock(int cls, int shape) {
    terraweave::RockProfile p;
    p.shape = shape == 4 ? terraweave::RockShape::Slab : shape % 2 ? terraweave::RockShape::Boulder : terraweave::RockShape::Rounded;
    p.widthCm = 100; p.heightCm = 80; p.depthCm = 90;
    p.weatheringPermille = uint32_t(450 + 90 * shape);
    p.textureRepeatCm = 100;
    auto model = terraweave::makeRockModel(p, uint64_t(0x570e5 + shape));
    model->path = "picture-stones/" + std::to_string(cls) + "/" + std::to_string(shape);
    // The model is one unit long and drawn at the size of the stone: a tile of its texture is a stone long.
    auto& m = model->materials[0];
    m.macro = render::macro::microstructurePreset(render::macro::MicrostructurePreset::Stone);
    m.macro.tileMetresU = m.macro.tileMetresV = kClassSize[cls];
    m.macro.appearance.firstScaleMetres = std::min(m.macro.appearance.firstScaleMetres, kClassSize[cls] * .25f);
    return model;
}

} // namespace

int GamePictureStones::modelIndex(gfx::Device& dev, const std::string& path, const render::FileReader& read) {
    for (size_t i = 0; i < models_.size(); ++i) if (models_[i].path == path) return models_[i].model ? int(i) : -1;
    LoadedModel lm;
    lm.path = path;
    models_.reserve(models_.size() + 1);
    bool uploadStarted = false;
    try {
        if (path.rfind("built-in:", 0) == 0) lm.model = builtInRock(path[9] - '0', path[11] - '0');
        else lm.model = render::loadModel(path, read);
        if (!lm.model) throw std::runtime_error("model import returned no data");
        uploadStarted = true;
        if (!render::uploadModel(dev, *lm.model)) throw std::runtime_error("GPU model upload returned false");
    } catch (const std::exception& e) {
        if (uploadStarted) (void)render::abortFailedModelUpload(dev, lm.model);
        else lm.model.reset();
        warnings_.push_back("ground stones model " + path + ": " + e.what());
    }
    models_.push_back(std::move(lm));
    return models_.back().model ? int(models_.size() - 1) : -1;
}

void GamePictureStones::init(gfx::Device& dev, const GroundCoverConfig& cfg, const render::FileReader& read) {
    kinds_.clear();
    warnings_.clear();
    for (const auto& c : cfg.kinds) {
        if (!c.pictured()) continue;
        Kind k;
        k.cfg = c;
        std::string bytes, error;
        if (!read || !read(c.stones, bytes)) { warnings_.push_back("terrain.groundCover: kind '" + c.id + "': cannot read " + c.stones); continue; }
        try {
            if (!render::pictureStonesFromJson(Json::parse(bytes), k.stones, &error)) throw std::runtime_error(error);
        } catch (const std::exception& e) {
            warnings_.push_back("terrain.groundCover: kind '" + c.id + "': " + c.stones + ": " + e.what());
            continue;
        }
        if (k.stones.empty()) continue;
        if (c.models.empty())
            for (int cls = 0; cls < kClasses; ++cls)
                for (int shape = 0; shape < kRocks; ++shape) k.models.push_back(modelIndex(dev, "built-in:" + std::to_string(cls) + ":" + std::to_string(shape), read));
        else for (const auto& path : c.models) if (const int m = modelIndex(dev, path, read); m >= 0) k.models.push_back(m);
        if (k.models.empty() || std::find(k.models.begin(), k.models.end(), -1) != k.models.end()) continue;    // modelIndex warned
        kinds_.push_back(std::move(k));
    }
}

void GamePictureStones::setLayers(const std::vector<Layer>& layers) {
    for (auto& k : kinds_) {
        const auto it = std::find_if(layers.begin(), layers.end(), [&](const Layer& l) { return l.id == k.cfg.layer; });
        k.layer = it == layers.end() ? -1 : int(it - layers.begin());
        if (k.layer < 0) warnings_.push_back("terrain.groundCover: kind '" + k.cfg.id + "': no terrain layer '" + k.cfg.layer + "'");
        else k.look = *it;
        k.tiles.clear();
    }
}

void GamePictureStones::shutdown(gfx::Device& dev) {
    for (auto& m : models_) if (m.model) retirement_.retireModel(dev, m.model);
    models_.clear();
    kinds_.clear();
}

mat4 GamePictureStones::pose(const render::PictureStone& s, const render::PlacedPictureStone& at, float scale, float y,
                             float3 n, float bury, float3 lo, float3 hi) {
    const float size = s.size * scale, tall = s.high * size / (1 - std::clamp(bury, 0.f, .9f));
    float3 along{std::cos(at.turn), 0, std::sin(at.turn)};
    along = render::normalize(along - n * render::dot(along, n));
    const float3 across = render::cross(along, n);
    const float3 box{std::max(hi.x - lo.x, 1e-6f), std::max(hi.y - lo.y, 1e-6f), std::max(hi.z - lo.z, 1e-6f)};
    const float kx = size / box.x, ky = tall / box.y, kz = size * s.wide / box.z;
    const float3 x = along * kx, up = n * ky, z = across * kz;
    // The middle of the box's foot goes `bury` of the height under the ground.
    const float3 foot = float3{float(at.x), y, float(at.z)} - n * (tall * bury) - x * ((lo.x + hi.x) / 2) - up * lo.y - z * ((lo.z + hi.z) / 2);
    mat4 m;
    const float3 columns[4] = {x, up, z, foot};
    for (int c = 0; c < 4; ++c) { m.at(0, c) = columns[c].x; m.at(1, c) = columns[c].y; m.at(2, c) = columns[c].z; }
    return m;
}

void GamePictureStones::build(const Kind& k, Tile& tile, int ix, int iz, float span, const GroundQuery& ground, const HeightQuery& height) {
    tile.bodies.clear();
    // Large first in the list: what is under the floor is its tail.
    const float floor = std::max(tile.floor, k.cfg.minSize) / k.look.scale;
    const auto end = std::partition_point(k.stones.begin(), k.stones.end(), [&](const auto& s) { return s.size >= floor; });
    std::vector<render::PlacedPictureStone> places;
    const double x0 = double(ix) * span, z0 = double(iz) * span;
    render::placePictureStones({k.stones.data(), size_t(end - k.stones.begin())}, k.look.scale, k.lattice, uint32_t(k.layer),
                               x0, z0, std::min(x0 + span, double(w_)), std::min(z0 + span, double(h_)), places);
    tile.bodies.reserve(places.size());
    for (const auto& p : places) {
        const Ground g = ground(int(p.x), int(p.z));
        if (g.layer != k.layer || g.water || g.slope > k.cfg.maxSlope) continue;
        const auto& s = k.stones[p.stone];
        const float x = float(p.x), z = float(p.z), size = s.size * k.look.scale, e = std::max(size * .5f, .02f);
        const float3 normal = render::normalize(float3{height(x - e, z) - height(x + e, z), 2 * e, height(x, z - e) - height(x, z + e)});
        uint32_t h = render::stochasticTileHash(int32_t(p.stone), 0, 0x5701e5u);
        const int shape = k.cfg.models.empty() ? classOf(size) * kRocks + int(h % uint32_t(kRocks)) : int(h % uint32_t(k.models.size()));
        const int index = k.models[size_t(shape)];
        const auto& model = *models_[size_t(index)].model;
        Body b;
        b.model = index;
        b.size = size;
        b.at = {x, height(x, z), z};
        b.world = pose(s, p, k.look.scale, b.at.y, normal, k.cfg.bury, model.boundsMin, model.boundsMax);
        const float own = k.cfg.models.empty() ? 1 / kRockGrey : 1.f;
        b.tint = {std::min(s.color.x * k.look.tint.x * own, 1.5f), std::min(s.color.y * k.look.tint.y * own, 1.5f), std::min(s.color.z * k.look.tint.z * own, 1.5f)};
        tile.bodies.push_back(b);
    }
    std::stable_sort(tile.bodies.begin(), tile.bodies.end(), [](const Body& a, const Body& b) { return a.size > b.size; });
}

void GamePictureStones::draw(render::Renderer3D& r, const GroundQuery& ground, const HeightQuery& height, bool stochastic) {
    drawn_ = 0;
    if (kinds_.empty() || w_ <= 0 || h_ <= 0) return;
    ++frame_;
    const render::MaterialQuality mq = r.materialQuality();
    const float share = mq == render::MaterialQuality::High ? 1.0f : mq == render::MaterialQuality::Medium ? 0.6f : 0.3f;
    const size_t most = size_t(float(kMaxDrawn) * share);
    const float3 eye = r.cameraPos();
    const float above = eye.y - height(std::clamp(eye.x, 0.f, float(w_)), std::clamp(eye.z, 0.f, float(h_)));
    int left = kMaxTilesPerFrame;
    struct Near { float distance; int ix, iz; };
    std::vector<Near> near;
    for (auto& k : kinds_) {
        const bool lattice = stochastic && k.look.stochastic;
        if (lattice != k.lattice) { k.lattice = lattice; k.tiles.clear(); }
        const float R = k.cfg.radius * share;
        if (k.layer < 0 || !(above < R)) continue;
        const float span = std::max(k.cfg.radius / 6, .5f);
        near.clear();
        for (int iz = std::max(0, int(std::floor((eye.z - R) / span))); iz <= int(std::floor((std::min(eye.z + R, float(h_))) / span)); ++iz)
            for (int ix = std::max(0, int(std::floor((eye.x - R) / span))); ix <= int(std::floor((std::min(eye.x + R, float(w_))) / span)); ++ix) {
                const float dx = std::clamp(eye.x, float(ix) * span, float(ix + 1) * span) - eye.x, dz = std::clamp(eye.z, float(iz) * span, float(iz + 1) * span) - eye.z;
                const float d = std::sqrt(dx * dx + dz * dz + std::max(above, 0.f) * std::max(above, 0.f));
                if (d < R) near.push_back({d, ix, iz});
            }
        std::sort(near.begin(), near.end(), [](const Near& a, const Near& b) { return a.distance != b.distance ? a.distance < b.distance : a.iz != b.iz ? a.iz < b.iz : a.ix < b.ix; });
        for (const auto& n : near) {
            // Of a far tile only the large stones are asked for; it is laid again, with finer ones, when it comes nearer.
            const float needed = n.distance / kReach;
            auto it = k.tiles.find(tileKey(n.ix, n.iz));
            if (it == k.tiles.end() || it->second.floor > needed) {
                if (left > 0) {
                    --left;
                    if (it == k.tiles.end()) it = k.tiles.emplace(tileKey(n.ix, n.iz), Tile{}).first;
                    it->second.floor = needed * .6f;
                    build(k, it->second, n.ix, n.iz, span, ground, height);
                } else if (it == k.tiles.end()) continue;
            }
            it->second.lastUsed = frame_;
            for (const auto& b : it->second.bodies) {
                if (b.size < needed || drawn_ >= most) break;
                const float3 to = b.at - eye;
                const float reach = std::min(R, b.size * kReach);
                if (render::dot(to, to) > reach * reach) continue;
                render::ModelDraw d;
                d.model = models_[size_t(b.model)].model.get();
                d.world = b.world;
                d.tint = {b.tint.x, b.tint.y, b.tint.z, 1};
                d.flags = render::kDrawStatic | (k.cfg.castShadow ? 0u : uint32_t(render::kDrawNoCastShadow));
                r.drawModel(d);
                ++drawn_;
            }
        }
        if ((frame_ & 63u) == 0) std::erase_if(k.tiles, [&](const auto& t) { return frame_ - t.second.lastUsed > 120; });
    }
}

} // namespace aiverse::game
