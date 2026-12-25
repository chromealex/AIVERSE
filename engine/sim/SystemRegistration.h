#pragma once
#include "../core/ECS.h"
#include "../core/Fixed.h"
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <string>
#include <vector>

namespace aiverse {
class Simulation;
class Hasher;
class Archive;
class Json;
struct Command;
struct SystemAccess;

// One character as the grid sees it (HostSystems::characters).
struct HostCharacter {
    uint8_t slot = 0;
    int32_t health = 0;   // 0..100, 0 = dead
    Vec3 pos{};           // feet
    Real yaw{};           // turns; 0 looks along +Z
};

// A move-only registration built once from the project's concrete installer.
// Callbacks borrow that installer. All authoritative state belongs to Simulation's
// World. No host instance is cloned into snapshots or shared between matches.
template<bool Nested>
class SystemRegistration final {
    std::shared_ptr<void> owner_;
    const std::type_info* type_;
    void* (*service_)(void*, const std::type_info&) = nullptr;
    std::string (*name_)(const void*) = nullptr;
    void (*setup_)(void*, Simulation&, const Json&, const Json&);
    void (*command_)(void*, Simulation&, const Command&);
    void (*hash_)(void*, Simulation&, Hasher&);
    int (*result_)(void*, Simulation&);
    void (*archived_)(void*, Simulation&, Hasher&, uint32_t) = nullptr;
    bool (*serialize_)(void*, Simulation&, Archive&) = nullptr;
    uint32_t (*minimum_)(const void*, const Simulation&) = nullptr;
    void (*snapshot_)(void*, Simulation&) = nullptr;
    bool (*ready_)(void*, Simulation&) = nullptr;
    double (*speed_)(void*, Simulation&) = nullptr;
    void (*damage_)(void*, Simulation&, Entity, Real, Entity) = nullptr;
    Real (*water_)(void*, Simulation&, Real, Real) = nullptr;
    bool (*owns_)(const Command&) = nullptr;
    size_t (*savePools_)(World&) = nullptr;
    void (*resultAccess_)(SystemAccess&) = nullptr;
    std::vector<HostCharacter> (*characters_)(void*, const Simulation&) = nullptr;
    void (*hurt_)(void*, Simulation&, uint8_t, int32_t) = nullptr;
    bool (*lineClear_)(const void*, Vec3, Vec3) = nullptr;
    void (*charactersAccess_)(SystemAccess&) = nullptr;

public:
    template<class T>
    SystemRegistration(std::unique_ptr<T> host)
        : owner_(std::move(host)),
          type_(&typeid(T)) {
        if (!owner_) throw std::invalid_argument("Simulation requires a host");
        if constexpr (!Nested)
            name_ = [](const void* p) -> std::string { return static_cast<const T*>(p)->name(); };
        setup_ = [](void* p, Simulation& s, const Json& rules, const Json& map) {
            static_cast<T*>(p)->setup(s, rules, map);
        };
        command_ = [](void* p, Simulation& s, const Command& c) { static_cast<T*>(p)->applyCommand(s, c); };
        hash_ = [](void* p, Simulation& s, Hasher& h) { static_cast<T*>(p)->hashState(s, h); };
        result_ = [](void* p, Simulation& s) -> int { return static_cast<T*>(p)->result(s); };
        if constexpr (requires { &T::hashArchivedState; })
            archived_ = [](void* p, Simulation& s, Hasher& h, uint32_t v) { static_cast<T*>(p)->hashArchivedState(s, h, v); };
        static_assert(!Nested || requires { &T::serializeState; });
        if constexpr (requires { &T::serializeState; })
            serialize_ = [](void* p, Simulation& s, Archive& a) { return static_cast<T*>(p)->serializeState(s, a); };
        if constexpr (requires { &T::minimumSaveVersion; })
            minimum_ = [](const void* p, const Simulation& s) { return static_cast<const T*>(p)->minimumSaveVersion(s); };
        if constexpr (requires { &T::prepareSnapshot; })
            snapshot_ = [](void* p, Simulation& s) { static_cast<T*>(p)->prepareSnapshot(s); };
        if constexpr (requires { &T::readyToStep; })
            ready_ = [](void* p, Simulation& s) { return static_cast<T*>(p)->readyToStep(s); };
        if constexpr (requires { &T::speedScale; })
            speed_ = [](void* p, Simulation& s) -> double { return static_cast<T*>(p)->speedScale(s); };
        if constexpr (requires { &T::environmentDamage; })
            damage_ = [](void* p, Simulation& s, Entity e, Real amount, Entity source) {
                static_cast<T*>(p)->environmentDamage(s, e, amount, source);
            };
        if constexpr (requires { &T::environmentWaterDepth; })
            water_ = [](void* p, Simulation& s, Real x, Real z) { return static_cast<T*>(p)->environmentWaterDepth(s, x, z); };
        // Shared matches (grid systems beside this host): which commands are the host's, the component pools its save
        // covers (created if missing; returns how many of them no other owner counts) and what result() reads.
        if constexpr (requires { &T::ownsCommand; }) owns_ = &T::ownsCommand;
        if constexpr (requires { &T::touchSavePools; }) savePools_ = &T::touchSavePools;
        if constexpr (requires { &T::declareResult; }) resultAccess_ = &T::declareResult;
        // Characters the grid's units can see, block and hurt (engine/game/SharedMatch.cpp): all four or none.
        if constexpr (requires { &T::gridCharacters; }) {
            characters_ = [](void* p, const Simulation& s) { return static_cast<const T*>(p)->gridCharacters(s); };
            hurt_ = [](void* p, Simulation& s, uint8_t slot, int32_t amount) { static_cast<T*>(p)->hurtCharacter(s, slot, amount); };
            lineClear_ = [](const void* p, Vec3 from, Vec3 to) { return static_cast<const T*>(p)->lineClear(from, to); };
            charactersAccess_ = &T::declareCharacters;
        }
        // Optional explicit service, e.g. a local editor permission gateway.
        if constexpr (requires { typename T::SimulationService; }) {
            using Service = typename T::SimulationService;
            static_assert(std::is_base_of_v<Service, T>);
            service_ = [](void* p, const std::type_info& type) -> void* {
                return type == typeid(Service) ? static_cast<Service*>(static_cast<T*>(p)) : nullptr;
            };
        }
    }

    SystemRegistration(SystemRegistration&&) noexcept = default;
    SystemRegistration& operator=(SystemRegistration&&) = delete;

    template<class T>
    static std::shared_ptr<SystemRegistration> bind() requires Nested {
        static_assert(!std::is_polymorphic_v<T>, "Register concrete ECS systems");
        return std::make_shared<SystemRegistration>(std::make_unique<T>());
    }

private:
    template<class T> void* lookup() const {
        static_assert(std::is_class_v<T>);
        if (*type_ == typeid(T)) return owner_.get();
        return service_ ? service_(owner_.get(), typeid(T)) : nullptr;
    }
public:
    template<class T> T* getIf() { return static_cast<T*>(lookup<T>()); }
    template<class T> const T* getIf() const { return static_cast<const T*>(lookup<T>()); }
    template<class T> T& as() {
        if (auto* p = getIf<T>()) return *p;
        throw std::bad_cast();
    }
    template<class T> const T& as() const {
        if (auto* p = getIf<T>()) return *p;
        throw std::bad_cast();
    }

    std::string name() const requires (!Nested) { return name_(owner_.get()); }
    void setup(Simulation& s, const Json& rules, const Json& map) { setup_(owner_.get(), s, rules, map); }
    void applyCommand(Simulation& s, const Command& c) { command_(owner_.get(), s, c); }
    void hashState(Simulation& s, Hasher& h) { hash_(owner_.get(), s, h); }
    void hashArchivedState(Simulation& s, Hasher& h, uint32_t v) {
        if (archived_) archived_(owner_.get(), s, h, v);
        else hashState(s, h);
    }
    int result(Simulation& s) { return result_(owner_.get(), s); }
    bool serializeState(Simulation& s, Archive& a) { return serialize_ && serialize_(owner_.get(), s, a); }
    uint32_t minimumSaveVersion(const Simulation& s) const { return minimum_ ? minimum_(owner_.get(), s) : 0; }
    void prepareSnapshot(Simulation& s) { if (snapshot_) snapshot_(owner_.get(), s); }
    bool readyToStep(Simulation& s) { return !ready_ || ready_(owner_.get(), s); }
    double speedScale(Simulation& s) { return speed_ ? speed_(owner_.get(), s) : 1.0; }
    void environmentDamage(Simulation& s, Entity e, Real amount, Entity source) {
        if (damage_) damage_(owner_.get(), s, e, amount, source);
    }
    bool canShareMatch() const { return owns_ != nullptr; }
    bool ownsCommand(const Command& c) const { return owns_ && owns_(c); }
    size_t touchSavePools(World& w) const { return savePools_ ? savePools_(w) : 0; }
    void declareResult(SystemAccess& access) const { if (resultAccess_) resultAccess_(access); }
    bool hasCharacters() const { return characters_ != nullptr; }
    std::vector<HostCharacter> characters(const Simulation& s) const { return characters_(owner_.get(), s); }
    // amount in health points (of 100); negative heals. Armour, knockdown and death follow the host's own rules.
    void hurtCharacter(Simulation& s, uint8_t slot, int32_t amount) { hurt_(owner_.get(), s, slot, amount); }
    // Nothing of the host's own collision between two points (the grid's buildings do not count).
    bool lineClear(Vec3 from, Vec3 to) const { return !lineClear_ || lineClear_(owner_.get(), from, to); }
    void declareCharacters(SystemAccess& access) const { if (charactersAccess_) charactersAccess_(access); }
    Real environmentWaterDepth(Simulation& s, Real x, Real z) {
        return water_ ? water_(owner_.get(), s, x, z) : Real{};
    }
};

using GameModule = SystemRegistration<false>;
namespace game { using HostSystems = SystemRegistration<true>; }
} // namespace aiverse
