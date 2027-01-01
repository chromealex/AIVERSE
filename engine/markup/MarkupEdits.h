#pragma once
// MARKUP Stage 5A: on-device developer edits (Debug only). Portable model
// for the inspector and history thread. It authors LivePatch Object payloads
// (engine/livepatch/ObjectPatch.h format) from the running simulation's
// registered field schema, and tracks each edit from proposal through
// preview, accept/rollback and carry-over into the next build. It never
// mutates the simulation itself: the existing LivePatch session, verifier
// and owner adapters apply and roll back edits at the paused barrier.
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::markup {

// Same character set and length as engine/sim/LiveEdit.h liveEditName:
// payload names are emitted without JSON escaping.
bool editName(std::string_view s) noexcept;

enum class FieldKind : std::uint8_t { Integer, Number, Vec3 };
inline std::size_t fieldArity(FieldKind k) noexcept {return k==FieldKind::Vec3?3:1;}
// The owner may omit a current value (write-only or absent field). Never
// fabricate a read result from an empty vector, and don't initialize a
// writable form from a value it cannot represent.
std::optional<std::array<double,3>> checkedFieldValue(FieldKind kind,std::span<const double> values) noexcept;
struct EditableField {
    std::string component, field, title;
    FieldKind kind=FieldKind::Number;
    std::optional<std::array<double,3>> current{};
};
// Host-supplied read model (livepatch::objectPatchSchema of the CURRENT
// simulation). Unknown fields are refused here and again by the owner.
struct EditSchema {
    std::vector<EditableField> fields;
    bool spawn=false, remove=false;
    const EditableField* find(std::string_view component,std::string_view field)const noexcept {
        for(const auto& f:fields)if(f.component==component&&f.field==field)return &f;
        return nullptr;
    }
};

// entity:INDEX:GENERATION from a packed generational ECS id (index low 32).
std::optional<std::string> entityTarget(std::uint64_t packed);

// Plain decimal, locale independent; the owner parses it as Fixed. Bounded
// magnitude and four fractional digits (UI precision, not simulation).
std::optional<std::string> editDecimal(double v,bool integer);

// Builds one all-or-nothing Object proposal. Target: one entity (set /
// remove) or the world (spawn). Mirrors the owner limits; the owner still
// validates everything at prepare time.
class ObjectEditBuilder {
public:
    ObjectEditBuilder(const EditSchema& schema,std::string target):schema_(&schema),target_(std::move(target)) {}
    const std::string& target()const noexcept{return target_;}
    bool world()const noexcept{return target_=="world";}
    std::size_t size()const noexcept{return ops_.size();}
    bool set(std::string_view component,std::string_view field,std::span<const double> value);
    bool remove();
    bool spawn(std::string_view type,std::uint32_t owner,std::span<const double,3> point);
    std::optional<std::string> payload()const;
private:
    const EditSchema* schema_;
    std::string target_;
    std::vector<std::string> ops_;
    bool removed_=false;
};

// ---- History thread per markup -------------------------------------------
enum class EditAuthor : std::uint8_t { Developer, Agent };
enum class EditDomain : std::uint8_t { Appearance, Object, Asset, Logic, UiScript };
enum class EditOutcome : std::uint8_t { Proposed, Previewing, Accepted, Rejected, RolledBack, Failed, RelaunchRequested };
// Carry-over of an ACCEPTED edit into the next build; only advances.
enum class CarryOver : std::uint8_t { LiveOnly, ProjectPatch, CppBuiltTested, InBuild };
// Logic edits: how the running build took the change.
enum class LogicApply : std::uint8_t { None, AppliedLive, HotRelaunchRequired, NextBuildOnly, FailedKeptPrevious };
enum class LogicOption : std::uint8_t { LuaPreviewNow=1, RebuildSameTick=2 };
enum class Parity : std::uint8_t { Unknown, Match, Differs };

struct HistoryEntry {
    std::string id;            // LivePatch patch id (32 hex) or local draft id
    EditAuthor author=EditAuthor::Agent;
    EditDomain domain=EditDomain::Appearance;
    std::string target, summary, language; // language: "lua", "cpp", "json", ... for logic
    std::uint64_t tick=0;
    EditOutcome outcome=EditOutcome::Proposed;
    CarryOver carry=CarryOver::LiveOnly;
    std::string buildId;       // set when InBuild
    LogicApply logic=LogicApply::None;
    std::uint32_t moduleVersion=0;
    std::uint8_t options=0;    // LogicOption bits offered
    std::optional<LogicOption> chosen;
    Parity parity=Parity::Unknown;
    std::vector<std::string> differences; // bounded, after a rebuild
    bool persist=false;
};

// Gameplay Lua may be previewed but never persisted; UI Lua may be persisted.
bool mayPersist(EditDomain domain,std::string_view language) noexcept;
std::string outcomeName(EditOutcome o);
std::string carryName(CarryOver c);
std::string logicName(LogicApply l);
// One-line status shown in the history thread.
std::string historyLine(const HistoryEntry& e);

class EditHistory {
public:
    static constexpr std::size_t MaxText=512; // of a target and of a summary
    HistoryEntry* find(std::string_view id) noexcept {
        for(auto& e:entries_)if(e.id==id)return &e;
        return nullptr;
    }
    const std::vector<HistoryEntry>& entries()const noexcept{return entries_;}
    bool add(HistoryEntry e);
    // Legal transitions only; terminal outcomes stay terminal.
    bool outcome(std::string_view id,EditOutcome next);
    bool choose(std::string_view id,LogicOption option);
    bool logic(std::string_view id,LogicApply apply,std::uint32_t moduleVersion=0);
    bool parity(std::string_view id,std::vector<std::string> differences);
    // Carry-over only for accepted, persistable edits, and only forward.
    // C++ build/test applies to logic; other domains go straight to InBuild.
    bool carry(std::string_view id,CarryOver next,std::string buildId={});
private:
    std::vector<HistoryEntry> entries_;
};

} // namespace nemi::markup
