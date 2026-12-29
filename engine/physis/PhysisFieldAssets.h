// PHYSIS Stage 19: typed, deterministic field assets from a generic map JSON.
// No editor, renderer, Box3D, NEREID, TerraWeave or game-specific dependencies.
#pragma once
#include "PhysisIntegration.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace nemi::physis {

enum class AuthoredFieldKind : std::uint8_t { Wind, Storm, Gravity };

struct AuthoredField {
    std::string id; // stable map authoring ID; sorted before deterministic spawn
    AuthoredFieldKind kind = AuthoredFieldKind::Wind;
    std::variant<WindZone, StormEvent, GravityField> data{WindZone{}};
};

// Whether a name may be used: 1 to 64 ASCII letters, digits, '_', '-' and '.'.
bool validFieldName(const std::string& name);

// Must run before install(sim, options) so malformed authored data cannot
// partially install resources or seal a mismatched persistence registry.
std::vector<AuthoredField> parseFieldAssets(const Json& physisBlock, const InstallOptions& options);

// Called once at native module setup. Entity allocation order is based on
// stable authored IDs, independent of JSON array/key order.
inline void spawnFieldAssets(World& world, const std::vector<AuthoredField>& fields) {
    for (const auto& asset : fields) {
        const Entity entity = world.create();
        switch (asset.kind) {
            case AuthoredFieldKind::Wind:
                world.add<WindZone>(entity, std::get<WindZone>(asset.data)); break;
            case AuthoredFieldKind::Storm:
                world.add<StormEvent>(entity, std::get<StormEvent>(asset.data)); break;
            case AuthoredFieldKind::Gravity:
                world.add<GravityField>(entity, std::get<GravityField>(asset.data)); break;
        }
    }
}

} // namespace nemi::physis
