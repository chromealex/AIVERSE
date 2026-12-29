// Houses, structures of games and bridges: the C++ side of house_told.fdg. Styles and recipes go to Fledge as a row of numbers and one text; a mesh
// comes back as triangles that `Told` hears about and vertices in memory that stays with the thread, the rest of a result as a row.
#include "engine/toolkit/fledge/HouseRows.h"
#include "engine/fledge/Call.h"

namespace nemi::lib::systems {
namespace {

using namespace fledge::detail;

constexpr bool kExact = std::is_same_v<Real, Fixed>;

struct Row {
    std::vector<double> n;
    std::string names;
    Row() { n.reserve(2048); }
    template <class... T> void operator()(const T&... x) { (put(x), ...); }
    void exact() { n.push_back(kExact); }
    fl_arr_f64 numbers() { return {n.data(), int64_t(n.size())}; }
    fl_str text() const { return given(names); }

private:
    template <class T> void put(const T& x) {
        if constexpr (std::is_same_v<T, uint64_t>) { // as two halves: a double has no 64 bits
            n.push_back(double(x >> 32));
            n.push_back(double(uint32_t(x)));
        } else if constexpr (std::is_arithmetic_v<T>) n.push_back(double(x));
        else if constexpr (std::is_enum_v<T>) n.push_back(double(int(x)));
        else each(*this, const_cast<T&>(x));
    }
    void put(Real x) { n.push_back(x.toDouble()); }
    void put(const Vec3& x) { (*this)(x.x, x.y, x.z); }
    void put(const BuildingBox& x) { (*this)(x.min, x.max); }
    void put(const std::string& x) {
        n.push_back(double(x.size()));
        names += x;
    }
    template <class T, size_t N> void put(const std::array<T, N>& x) { for (const T& i : x) put(i); }
    template <class T> void put(const std::vector<T>& x) {
        n.push_back(double(x.size()));
        for (const T& i : x) put(i);
    }
    template <class K, class T> void put(const std::map<K, T>& x) {
        n.push_back(double(x.size()));
        for (const auto& [k, i] : x) (*this)(k, i);
    }
};

using Vertices = std::vector<StyledVertex>;

// Memory for vertices that stays between calls; it grows to what was needed, up to 4 MB.
Vertices& room() {
    static thread_local Vertices memory(16384);
    return memory;
}

// What Fledge tells while it works (house_mesh.fdg): the triangles of each material, that a mesh is complete, the row at the end.
struct Told {
    struct Mesh {
        size_t vertices;
        std::vector<StyledPart> parts;
    };
    std::vector<Mesh> meshes;
    std::vector<StyledPart> open;
    std::vector<double> row;

    static void hear(void* self, void* data, int32_t what, int32_t count) {
        auto& told = *static_cast<Told*>(self);
        if (what >= 0) {
            const auto* first = static_cast<const uint32_t*>(data);
            told.open.push_back({what, std::vector<uint32_t>(first, first + count)});
        } else if (what == -1) {
            told.meshes.push_back({size_t(count), std::move(told.open)});
            told.open.clear();
        } else {
            const auto* first = static_cast<const double*>(data);
            told.row.assign(first, first + count);
        }
    }
};

template <class T> T number(double x) {
    if constexpr (kExact) return T::fromRatio(int64_t(x * 65536.0), 65536);
    else return T::fromDouble(x);
}

// Reads a row back. Meshes come in the order in which they were told.
struct Back {
    const double* n;
    Told* told = nullptr;
    const StyledVertex* v = nullptr;
    size_t mesh = 0;

    template <class... T> void operator()(T&... x) { (get(x), ...); }
    void exact() {}

private:
    template <class T> void get(T& x) {
        if constexpr (std::is_same_v<T, uint64_t>) {
            x = uint64_t(n[0]) << 32 | uint64_t(n[1]);
            n += 2;
        } else if constexpr (std::is_same_v<T, bool>) x = *n++ != 0;
        else if constexpr (std::is_unsigned_v<T>) x = T(int64_t(*n++));
        else if constexpr (std::is_arithmetic_v<T>) x = T(*n++);
        else if constexpr (std::is_enum_v<T>) x = T(int(*n++));
        else each(*this, x);
    }
    void get(Real& x) {
        x = number<Real>(*n++);
    }
    void get(Vec3& x) { (*this)(x.x, x.y, x.z); }
    void get(BuildingBox& x) { (*this)(x.min, x.max); }
    void get(std::string& x) {
        x.resize(size_t(*n++));
        for (char& c : x) c = char(*n++);
    }
    template <class T, size_t N> void get(std::array<T, N>& x) { for (T& i : x) get(i); }
    template <class T> void get(std::vector<T>& x) {
        x.resize(size_t(*n++));
        for (T& i : x) get(i);
    }
    void get(StyledMesh& x) {
        Told::Mesh& from = told->meshes[mesh++];
        x.vertices.assign(v, v + from.vertices);
        v += from.vertices;
        x.parts = std::move(from.parts);
        n += 2; // how many vertices and corners
        (*this)(x.materials);
        for (float& c : x.boundsMin) get(c);
        for (float& c : x.boundsMax) get(c);
    }
};

// Calls a generator and reads what it made into `out`. Whether it made something.
template <class Out, class Call> bool made(Out& out, Call&& call) {
    const ThreadMemory memory;
    Vertices& mine = room();
    Told told;
    const auto all = call(items(std::span(mine)), fl_fn_ptr_int_int__void{Told::hear, &told});
    if (all.len > int64_t(mine.size()) && all.len <= 1 << 17) mine.resize(size_t(all.len));
    if (told.row.empty()) return false;
    Back back{told.row.data(), &told, reinterpret_cast<const StyledVertex*>(all.ptr)};
    back(out);
    return true;
}

// The mesh that levels of detail are made for.
void finest(Row& row, const StyledStructure& base) {
    row(int(base.mesh.vertices.size()), int(base.mesh.triangles() * 3), base.mesh.materials, base.boxes);
}

struct Rules {
    Real n[16];
    int32_t counts[3];
    explicit Rules(const BuildingDef& d)
        : n{d.width, d.depth, d.floorHeight, d.wall, d.slab, d.doorWidth, d.doorHeight, d.windowWidth, d.windowHeight, d.windowSill, d.windowSpacing,
              d.stairWidth, d.stairRun, d.maxStepRise, d.agentRadius, d.agentHeight},
          counts{int32_t(std::min(d.floors, 1000u)), d.partition, d.roof} {}
    Items numbers() const { return items(std::span(n)); }
    fl_arr_int whole() { return {counts, 3}; }
};

} // namespace

bool valid(const BuildingDef& d) {
    const SmallMemory memory;
    Rules rules(d);
    if constexpr (kExact) return nemi_fdg_house_fits(rules.numbers(), rules.whole());
    else return nemi_fdg_house_fits_float(rules.numbers(), rules.whole());
}

std::optional<BuildingLayout> generateBuilding(const BuildingDef& d, uint64_t seed, Vec3 origin, uint32_t yaw) {
    if (yaw > 3) return {};
    const ThreadMemory memory;
    Rules rules(d);
    const Real at[3]{origin.x, origin.y, origin.z};
    const Real* n = nullptr;
    const auto take = [&](const auto& row) { n = row.len ? reinterpret_cast<const Real*>(row.ptr) : nullptr; };
    if constexpr (kExact) take(nemi_fdg_house_plan(rules.numbers(), rules.whole(), int64_t(seed), items(std::span(at)), int32_t(yaw)));
    else take(nemi_fdg_house_plan_float(rules.numbers(), rules.whole(), int64_t(seed), items(std::span(at)), int32_t(yaw)));
    if (!n) return {};
    const auto count = [&] { return size_t((n++)->toInt()); };
    const auto many = [&]<class T>(std::vector<T>& out, size_t size) {
        static_assert(sizeof(T) % sizeof(Real) == 0);
        const auto* first = reinterpret_cast<const T*>(n);
        out.assign(first, first + size);
        n += size * (sizeof(T) / sizeof(Real));
    };
    BuildingLayout out;
    const size_t boxes = count(), openings = count(), places = count(), flights = count();
    out.doorSide = uint32_t(count());
    std::memcpy(static_cast<void*>(&out.door), n, sizeof(Vec3));
    std::memcpy(static_cast<void*>(&out.doorOutside), n + 3, sizeof(Vec3));
    n += 6;
    many(out.boxes, boxes);
    std::vector<BuildingBox> holes;
    many(holes, openings);
    out.openings.reserve(openings);
    for (const BuildingBox& hole : holes) {
        out.openings.push_back({hole, uint32_t(n[0].toInt()), uint32_t(n[1].toInt()), n[2].toInt() != 0});
        n += 3;
    }
    many(out.lootSpots, places);
    many(out.stairs, flights);
    many(out.stairHalls, flights);
    return out;
}

void buildingStyleDetail::Mesher::box(int mat, float x0, float y0, float z0, float x1, float y1, float z1, unsigned skip) {
    if (mat < 0 || size_t(mat) >= perMaterial.size()) return;
    const SmallMemory memory;
    StyledVertex corners[24];
    uint32_t indices[36];
    const int sides = nemi_fdg_house_box(items(std::span(corners)), {indices, 36}, int32_t(v.size()), x0, y0, z0, x1, y1, z1, int32_t(skip));
    v.insert(v.end(), corners, corners + sides * 4);
    perMaterial[size_t(mat)].insert(perMaterial[size_t(mat)].end(), indices, indices + sides * 6);
}

StyledMesh dressBuilding(const BuildingDef& d, const BuildingStyle& st, uint64_t seed, Vec3 origin, uint32_t yaw) {
    StyledMesh out;
    if (yaw > 3) return out;
    Row row;
    row(st);
    Rules rules(d);
    const Real at[3]{origin.x, origin.y, origin.z};
    made(out, [&](Items v, fl_fn_ptr_int_int__void to) {
        if constexpr (kExact)
            return nemi_fdg_house_outside(rules.numbers(), rules.whole(), int64_t(seed), items(std::span(at)), int32_t(yaw), row.numbers(), row.text(), v, to);
        else
            return nemi_fdg_house_outside_float(rules.numbers(), rules.whole(), int64_t(seed), items(std::span(at)), int32_t(yaw), row.numbers(), row.text(), v, to);
    });
    return out;
}

static StyledStructure hull(const BuildingStyle& st, const std::string& kind, uint64_t seed, Vec3 origin, uint32_t yaw, StructureSize size,
    const BuildingGenerationOptions& opts, bool whole) {
    Row row;
    row(st, origin, size, opts);
    StyledStructure out;
    made(out, [&](Items v, fl_fn_ptr_int_int__void to) {
        return nemi_fdg_house_hull(row.numbers(), row.text(), given(kind), int64_t(seed), int32_t(yaw), whole, v, to);
    });
    return out;
}

StyledStructure dressStructureGeometry(const BuildingStyle& st, const std::string& kindId, uint64_t seed, Vec3 origin, uint32_t yaw, StructureSize body,
    BuildingGenerationOptions opts) {
    return hull(st, kindId, seed, origin, yaw, body, opts, false);
}

StyledStructure dressStructure(const BuildingStyle& st, const std::string& kindId, uint64_t seed, Vec3 origin, uint32_t yaw, StructureSize size,
    BuildingGenerationOptions opts) {
    return hull(st, kindId, seed, origin, yaw, size, opts, true);
}

void generateStructureVisualLods(const BuildingStyle& st, const std::string& kindId, uint64_t seed, Vec3 origin, uint32_t yaw, StructureSize size,
    StyledStructure& base, BuildingGenerationOptions opts) {
    if (base.mesh.vertices.empty()) return;
    Row row;
    row(st, origin, size, opts);
    finest(row, base);
    StyledStructure levels;
    made(levels, [&](Items v, fl_fn_ptr_int_int__void to) {
        return nemi_fdg_house_hull_levels(row.numbers(), row.text(), given(kindId), int64_t(seed), int32_t(yaw), v, to);
    });
    base.visualLods = std::move(levels.visualLods);
}

GeneratedBridge generateBridge(const BuildingStyle& style, const BridgeSpec& spec, Vec3 origin, uint32_t yaw) {
    Row row;
    row(style, origin, spec);
    GeneratedBridge out;
    if (!made(out, [&](Items v, fl_fn_ptr_int_int__void to) { return nemi_fdg_house_bridge(row.numbers(), row.text(), int32_t(yaw), v, to); }))
        out.error = "The bridge could not be made";
    return out;
}

void generateBridgeVisualLods(const BuildingStyle& style, const BridgeSpec& spec, GeneratedBridge& base, Vec3 origin, uint32_t yaw) {
    if (!base) return;
    Row row;
    row(style, origin, spec);
    finest(row, base.structure);
    StyledStructure levels;
    made(levels, [&](Items v, fl_fn_ptr_int_int__void to) { return nemi_fdg_house_bridge_levels(row.numbers(), row.text(), int32_t(yaw), v, to); });
    base.structure.visualLods = std::move(levels.visualLods);
}

std::string validateFunctionalRecipe(const FunctionalBuildingRecipe& recipe) {
    const ThreadMemory memory;
    Row row;
    row(recipe);
    return text(nemi_fdg_house_wrong(row.numbers(), row.text()));
}

BuildingStructureGraph buildFunctionalStructureGraph(const FunctionalBuildingRecipe& recipe) {
    const ThreadMemory memory;
    Row row;
    row(recipe);
    BuildingStructureGraph out;
    const fl_arr_f64 told = nemi_fdg_house_graph(row.numbers(), row.text());
    if (told.len) Back{told.ptr}(out);
    else out.error = "The building could not be made";
    return out;
}

FunctionalBuildingResult generateFunctionalBuilding(const BuildingStyle& style, const FunctionalBuildingRecipe& recipe, Vec3 origin, uint32_t yaw,
    bool includeInitialLiftPlatform, bool includeDynamicPanels, uint32_t visualDetail) {
    Row row;
    row(style, origin, recipe);
    FunctionalBuildingResult out;
    if (!made(out, [&](Items v, fl_fn_ptr_int_int__void to) {
            return nemi_fdg_house_rooms(row.numbers(), row.text(), int32_t(yaw), includeInitialLiftPlatform, includeDynamicPanels, int32_t(visualDetail), v, to);
        }))
        out.error = out.building.fitError = "The building could not be made";
    return out;
}

void generateFunctionalBuildingVisualLods(const BuildingStyle& style, const FunctionalBuildingRecipe& recipe, FunctionalBuildingResult& base,
    Vec3 origin, uint32_t yaw, bool includeInitialLiftPlatform, bool includeDynamicPanels) {
    if (!base) return;
    Row row;
    row(style, origin, recipe);
    finest(row, base.building);
    StyledStructure levels;
    made(levels, [&](Items v, fl_fn_ptr_int_int__void to) {
        return nemi_fdg_house_rooms_levels(row.numbers(), row.text(), int32_t(yaw), includeInitialLiftPlatform, includeDynamicPanels, int32_t(base.anchors.size()), v, to);
    });
    base.building.visualLods = std::move(levels.visualLods);
}

} // namespace nemi::lib::systems
