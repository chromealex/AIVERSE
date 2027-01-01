#pragma once
// Static rigid box batch registration in a host-owned physics scene.
// This is a runtime resource lease, not an ECS state store or physics solver.
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::physics {
using StaticBoxAxes=std::array<std::array<double,3>,3>;
inline constexpr StaticBoxAxes kStaticBoxIdentity{{{1,0,0},{0,1,0},{0,0,1}}};
struct StaticBoxInput {
    std::array<double,3> centerM{}, halfExtentsM{};
    StaticBoxAxes axes=kStaticBoxIdentity; // local basis vectors, Y-up world
};
struct StaticBoxBody {
    std::array<float,3> position{}, size{};
    std::array<float,4> rotation{0,0,0,1}; // x,y,z,w
};
inline constexpr std::size_t kStaticBoxBatchLimit = 4096;

// The bodies of boxes moved by `translation` (engine/fledge/static_boxes.fdg), in an order of their own. Y-up metres. False, with `out` as it was,
// for a box that is not valid or thinner than 1 cm, whose axes are no rotation, that would be more than 1 mm off as a body, or for two boxes that
// share more than a side.
bool prepareStaticBoxes(const std::array<double,3>& translation,const std::vector<StaticBoxInput>& boxes,std::vector<StaticBoxBody>& out);

// Backend wraps the existing scene; it must outlive the lease and run on the
// scene owner thread. createStatic returns 0 on refusal, destroy tolerates
// dead handles. Host erases the lease at its ECS structural barrier, before
// destroying the scene. The handles are transient and must not be serialized.
template<class Backend>
class StaticBoxBatch {
public:
    explicit StaticBoxBatch(Backend backend) : backend_(backend) {}
    ~StaticBoxBatch() { detach(); }
    StaticBoxBatch(const StaticBoxBatch&)=delete;
    StaticBoxBatch& operator=(const StaticBoxBatch&)=delete;
    StaticBoxBatch(StaticBoxBatch&&)=delete;
    StaticBoxBatch& operator=(StaticBoxBatch&&)=delete;

    bool attach(const std::array<double,3>& translation,const std::vector<StaticBoxInput>& boxes,
                std::uint32_t ownerToken) {
        if (!handles_.empty() || ownerToken==0) return false;
        std::vector<StaticBoxBody> plan;
        if (!prepareStaticBoxes(translation,boxes,plan)) return false;
        const auto count=backend_.bodyCount(), limit=backend_.maxBodies();
        if (count>limit || plan.size()>limit-count) return false;
        handles_.reserve(plan.size()); // no vector allocation after create
        try {
            for (const auto& d : plan) {
                const auto h=backend_.createStatic(d,ownerToken);
                if (!h) { detach(); return false; }
                handles_.push_back(h);
            }
        } catch (...) {
            detach();
            throw;
        }
        return true;
    }
    void detach() {
        for (auto it=handles_.rbegin(); it!=handles_.rend(); ++it) backend_.destroy(*it);
        handles_.clear();
    }
    const std::vector<std::uint32_t>& handles() const { return handles_; }
private:
    Backend backend_;
    std::vector<std::uint32_t> handles_;
};
} // namespace nemi::physics
