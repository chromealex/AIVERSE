// PHYSIS Stage 22: deterministic authored-field change planning.
// Pure planning only: the authoritative Simulation/World owner must apply changes
// at a tick boundary, with rollback and entity identity handled by the host.
#pragma once
#include "PhysisFieldAssets.h"
#include <algorithm>
#include <string>
#include <vector>

namespace nemi::physis {

enum class FieldChangeKind : std::uint8_t { Remove, Update, Add };

struct FieldChange {
    FieldChangeKind operation{};
    std::string id;
    AuthoredFieldKind kind{};
};

// Compare explicit serialized properties, not memory bytes (padding/ABI differ).
// The caller supplies the canonical asset JSON fingerprints from its validated
// MapDoc; a changed fingerprint means a component must be replaced.
struct FieldRevision {
    std::string id;
    AuthoredFieldKind kind{};
    std::string canonicalJson;
};

std::vector<FieldChange> planFieldChanges(std::vector<FieldRevision> before, std::vector<FieldRevision> after);

} // namespace nemi::physis
