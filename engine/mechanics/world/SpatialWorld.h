#pragma once
#include "engine/core/Fixed.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <memory>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::world {
struct Cell {
    int32_t x=0, y=0, z=0;
    auto operator<=>(const Cell&) const = default;
};
struct Triangle { Vec3 a,b,c; };
struct Bounds { Vec3 min{}, max{}; };
bool overlaps(const Bounds& a, const Bounds& b);
// Segment slab query, including starting inside; t is a fraction in [0,1].
bool intersect(Vec3 start, Vec3 delta, const Bounds& box, Real& t, Vec3& normal);
struct Collider { uint32_t id=0; Bounds bounds; uint64_t generation=0; };
// Expected generation 0 means the ID must be absent. Existing triangles
// cannot be replaced by this box-only operation.
struct BoxUpdate { uint32_t id=0; uint64_t expectedGeneration=0; Bounds bounds{};
    // Optional caller-owned rigid group for relative-motion validation.
    // SpatialWorld itself does not persist or interpret this metadata.
    uint64_t rigidGroup=0;
};
struct Hit { bool hit=false; uint32_t id=0; Real fraction=1_fx; Vec3 normal{}; };
// What bodies run into, by id. The boxes, the triangles and the cells that find them live in engine/fledge/world_solids.fdg, each world in a
// memory of its own. Any number of threads may ask at once, while nobody changes the world.
class SpatialWorld {
public:
    // The solids by id, as a std::map would show them. What `find` and `at` give is a copy and stays as it was when the world changes; a loop
    // sees the world as it was when it began.
    class Colliders {
    public:
        using value_type=std::pair<uint32_t,Collider>;
        class iterator {
        public:
            using iterator_category=std::input_iterator_tag;
            using value_type=Colliders::value_type;
            using difference_type=std::ptrdiff_t;
            using pointer=const value_type*;
            using reference=const value_type&;
            iterator()=default;
            reference operator*() const { return here_; }
            pointer operator->() const { return &here_; }
            iterator& operator++() { ++next_; load(); return *this; }
            iterator operator++(int) { auto old=*this; ++*this; return old; }
            bool operator==(const iterator& o) const { return here_.first==o.here_.first; }
        private:
            friend class Colliders;
            iterator(const std::vector<value_type>* rows,size_t at):rows_(rows),next_(at) { load(); }
            explicit iterator(const Collider& one):here_(one.id,one) {}
            void load() { here_=rows_&&next_<rows_->size()?(*rows_)[next_]:value_type{}; }
            value_type here_{}; // id 0: the end
            const std::vector<value_type>* rows_=nullptr;
            size_t next_=0;
        };
        using const_iterator=iterator;
        size_t size() const;
        bool empty() const { return size()==0; }
        bool contains(uint32_t id) const { return world_->colliderGeneration(id)!=0; }
        size_t count(uint32_t id) const { return contains(id); }
        // The iterator that `find` gives is for this one solid, not to go on from.
        iterator find(uint32_t id) const { Collider c; return world_->look(id,c)?iterator(c):iterator(); }
        Collider at(uint32_t id) const {
            Collider c;
            if(!world_->look(id,c))throw std::out_of_range("SpatialWorld: no such collider");
            return c;
        }
        iterator begin() const { return {&world_->rows(),0}; }
        iterator end() const { return {}; }
        iterator lower_bound(uint32_t id) const;
    private:
        friend class SpatialWorld;
        explicit Colliders(const SpatialWorld& world):world_(&world) {}
        const SpatialWorld* world_;
    };

    explicit SpatialWorld(int cellSize=32);
    SpatialWorld(const SpatialWorld& other);
    SpatialWorld(SpatialWorld&& other) noexcept;
    SpatialWorld& operator=(const SpatialWorld& other);
    SpatialWorld& operator=(SpatialWorld&& other) noexcept;
    ~SpatialWorld();

    bool add(Collider collider);
    // Moves or adds boxes, all of them or none; each has to be as the caller saw it last. Not for triangles.
    bool applyBoxBatch(const std::vector<BoxUpdate>& updates);
    bool addTriangle(uint32_t id,Triangle triangle);
    // True when addTriangle(nonzero id, triangle) would accept it.
    static bool validTriangle(const Triangle& triangle);
    Hit castCollider(uint32_t id,Vec3 start,Vec3 delta,Vec3 halfExtent={}) const;
    void remove(uint32_t id);
    void clear();
    // Host-only mutation identity, not a simulation tick or persisted value.
    // Caller holds the existing world reader/writer exclusion.
    uint64_t mutationVersion() const noexcept { return mutationVersion_; }
    // 0 if there is none; no two solids of the process ever have the same.
    uint64_t colliderGeneration(uint32_t id) const noexcept;
    bool removeIfGeneration(uint32_t id,uint64_t generation) {
        if(!generation||colliderGeneration(id)!=generation)return false;
        remove(id);return true;
    }
    // For legacy full-world staging only: reject a copy if live state changed.
    bool publishCopyIfCurrent(SpatialWorld&& candidate,uint64_t expectedVersion);
    std::vector<uint32_t> query(Bounds bounds) const;
    bool blocked(Bounds bounds)const;
    Hit cast(Vec3 start, Vec3 delta, Vec3 halfExtent={}) const;
    Colliders colliders() const { return Colliders(*this); }
    // A triangle's indexed AABB is not a solid support surface.
    bool isBoxCollider(uint32_t id)const;
    Cell cell(Vec3 point) const;
private:
    struct State;
    State& state(); // made with the first solid
    bool look(uint32_t id,Collider& out) const;
    const std::vector<Colliders::value_type>& rows() const;
    uint64_t mutationVersion_=0;
    int cellSize_;
    std::unique_ptr<State> state_;
};
// Presentation origin only: subtract in Fixed before converting to float. Simulation never rebases.
Vec3 relativeTo(Vec3 absolute, Cell origin, int cellSize);

// Host-side streaming scheduler. A failed load remains missing; required collision must be resident
// before simulation is allowed to enter a cell. Budget is per pump, all observers share residency.
class Streamer {
public:
    using Load = std::function<bool(Cell)>;
    using Unload = std::function<void(Cell)>;
    void desire(std::set<Cell> cells) { desired_=std::move(cells); }
    void pump(size_t budget, const Load& load, const Unload& unload);
    bool resident(Cell c) const { return resident_.contains(c); }
    const std::set<Cell>& loaded() const { return resident_; }
    bool ready() const;
private:
    std::set<Cell> desired_, resident_;
};
}
