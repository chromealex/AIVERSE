#pragma once
// LivePatch Stage 32 — model and sound uploads (Kind::Model, Kind::Sound). Texture and material uploads already
// exist (Stages 3–7). Payloads are bounded binary packets framed like LPIMG1: fixed magic, u32 little-endian
// header length, exact UTF-8 JSON header, then the file bytes. No paths, URLs or native code travel in a packet;
// the device decodes with the engine's existing importers and publishes through the existing owners:
//  - Model: the authored model source of a rules type is served from memory by GameView's source override and
//    reloaded through GameView::reloadModelSources (the hot-reload owner with fence-safe GPU retirement).
//  - Sound: audio::AudioEngine::replaceSoundClips (voices already playing keep their clip).
// Rollback restores the previous override / clip list through the same owner. The accepted file reaches the
// project through the carry-over record (livepatch_record_project_patch), never from the running build.
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fledge/PatchPayloads.h"
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace nemi::audio { struct Clip; }

namespace nemi::livepatch {

// The payload of a model for whoever packs one: this, the length of the header as four bytes, the header, the file.
inline constexpr std::string_view ModelPacketMagic = "LPMDL1\n";
inline constexpr std::size_t MaxModelBytes = 16u * 1024u * 1024u - 8192u;   // within Session::MaxPayload

// ---------------------------------------------------------------- model
// Target model:TYPE_ID or model:TYPE_ID:INDEX (INDEX-th authored model source of that rules type, default 0).
struct ModelAddress { std::string type; std::size_t index = 0; };
inline std::optional<ModelAddress> parseModelAddress(std::string_view s) {
    auto at = fledge::patchModelPlace(s);
    return at ? std::optional(ModelAddress{std::move(at->first), at->second}) : std::nullopt;
}
inline std::string_view extensionOf(std::string_view path) noexcept {
    const auto dot = path.rfind('.');
    const auto slash = path.find_last_of('/');
    if (dot == std::string_view::npos || (slash != std::string_view::npos && dot < slash)) return {};
    return path.substr(dot + 1);
}
struct ModelCandidate { std::string format; std::shared_ptr<const std::string> bytes; };
// Header: {"format":"glb","bytes":N}; body exactly N bytes.
inline std::optional<ModelCandidate> parseModelPacket(std::span<const std::uint8_t> bytes) {
    auto file = fledge::patchModel(bytes);
    if (!file) return {};
    return ModelCandidate{std::move(file->name), std::make_shared<const std::string>(file->bytes.begin(), file->bytes.end())};
}

struct ModelPatchHost {
    // Authored model source path of the type's INDEX-th model, or nullopt (unknown type, not resident, busy).
    std::function<std::optional<std::string>(const ModelAddress&)> source;
    // CPU import check of `bytes` as `path` with the engine importer, without touching the live view.
    std::function<bool(const std::string& path, const std::string& bytes)> validate;
    // Current override (null if none), set (null removes) and reload through the view's hot-reload owner.
    std::function<std::shared_ptr<const std::string>(const std::string& path)> current;
    std::function<bool(const std::string& path, std::shared_ptr<const std::string> bytes)> setOverride;
    std::function<std::size_t(const std::string& path)> reload;   // cache keys invalidated; 0 = nothing changed
};

class PreparedModelPatch final : public PreparedPatch {
public:
    PreparedModelPatch(ModelPatchHost host, std::string path, std::shared_ptr<const std::string> bytes)
        : host_(std::move(host)), path_(std::move(path)), bytes_(std::move(bytes)) {}
    Mutation publish() noexcept override {
        try {
            if (published_) return Mutation::Unchanged;
            previous_ = host_.current(path_);
            if (!host_.setOverride(path_, bytes_)) return Mutation::Unchanged;
            if (host_.reload(path_) == 0) {
                return host_.setOverride(path_, previous_) ? Mutation::Unchanged : Mutation::Indeterminate;
            }
            published_ = true;
            return Mutation::Done;
        } catch (...) {
            return Mutation::Indeterminate;
        }
    }
    Mutation rollback() noexcept override {
        try {
            if (!published_ || host_.current(path_) != bytes_) return Mutation::Unchanged;
            if (!host_.setOverride(path_, previous_)) return Mutation::Unchanged;
            if (host_.reload(path_) == 0) return Mutation::Indeterminate;
            published_ = false;
            return Mutation::Done;
        } catch (...) {
            return Mutation::Indeterminate;
        }
    }
    const std::string& path() const { return path_; }

private:
    ModelPatchHost host_;
    std::string path_;
    std::shared_ptr<const std::string> bytes_, previous_;
    bool published_ = false;
};

class ModelPatchAdapter final : public Adapter {
public:
    explicit ModelPatchAdapter(ModelPatchHost host) : host_(std::move(host)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        try { return k == Kind::Model && parseModelAddress(target).has_value(); } catch (...) { return false; }
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const std::uint8_t> payload) override {
        const auto address = parseModelAddress(e.target);
        auto candidate = parseModelPacket(payload);
        if (!address || !candidate || !host_.source || !host_.validate || !host_.current || !host_.setOverride ||
            !host_.reload)
            return nullptr;
        const auto path = host_.source(*address);
        // The importer is chosen by extension. A .gltf source also takes a self-contained GLB (Stage 41b: the
        // packer embeds the .bin buffers and textures; the glTF importer detects the GLB magic).
        if (!path) return nullptr;
        const auto ext = extensionOf(*path);
        if (ext != candidate->format && !(ext == "gltf" && candidate->format == "glb")) return nullptr;
        if (!host_.validate(*path, *candidate->bytes)) return nullptr;
        return std::make_unique<PreparedModelPatch>(host_, *path, std::move(candidate->bytes));
    }

private:
    ModelPatchHost host_;
};

// ---------------------------------------------------------------- sound
// Target sound:NAME (a sound of the loaded audio bank). Header {"clips":[N1,...]}: 1..8 encoded WAV/OGG/MP3/FLAC
// files, concatenated in order, at most 8 MiB in total; decoded with audio::decodeClip by the host.
inline std::optional<std::string> parseSoundAddress(std::string_view s) { return fledge::patchName(s, "sound:", 128); }
inline std::optional<std::vector<std::string>> parseSoundPacket(std::span<const std::uint8_t> bytes) {
    std::vector<std::string> out;
    for (const auto& clip : fledge::patchSounds(bytes)) out.emplace_back(clip.begin(), clip.end());
    return out.empty() ? std::nullopt : std::optional(std::move(out));
}

using SoundClips = std::vector<std::shared_ptr<const audio::Clip>>;
struct SoundPatchHost {
    std::function<bool(const std::string& name)> exists;
    // Decode one encoded file into a clip (audio::decodeClip + bounds); null refuses.
    std::function<std::shared_ptr<const audio::Clip>(const std::string& encoded)> decode;
    std::function<SoundClips(const std::string& name)> current;
    std::function<bool(const std::string& name, SoundClips clips)> replace;
};

class PreparedSoundPatch final : public PreparedPatch {
public:
    PreparedSoundPatch(SoundPatchHost host, std::string name, SoundClips clips)
        : host_(std::move(host)), name_(std::move(name)), clips_(std::move(clips)) {}
    Mutation publish() noexcept override {
        try {
            if (published_ || !host_.exists(name_)) return Mutation::Unchanged;
            previous_ = host_.current(name_);
            if (previous_.empty() || !host_.replace(name_, clips_)) return Mutation::Unchanged;
            published_ = true;
            return Mutation::Done;
        } catch (...) {
            return Mutation::Indeterminate;
        }
    }
    Mutation rollback() noexcept override {
        try {
            if (!published_ || host_.current(name_) != clips_) return Mutation::Unchanged;   // bank reloaded meanwhile
            if (!host_.replace(name_, previous_)) return Mutation::Indeterminate;
            published_ = false;
            return Mutation::Done;
        } catch (...) {
            return Mutation::Indeterminate;
        }
    }

private:
    SoundPatchHost host_;
    std::string name_;
    SoundClips clips_, previous_;
    bool published_ = false;
};

class SoundPatchAdapter final : public Adapter {
public:
    explicit SoundPatchAdapter(SoundPatchHost host) : host_(std::move(host)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        try { return k == Kind::Sound && parseSoundAddress(target).has_value(); } catch (...) { return false; }
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const std::uint8_t> payload) override {
        const auto name = parseSoundAddress(e.target);
        auto files = parseSoundPacket(payload);
        if (!name || !files || !host_.exists || !host_.decode || !host_.current || !host_.replace || !host_.exists(*name))
            return nullptr;
        SoundClips clips;
        for (const auto& f : *files) {
            auto c = host_.decode(f);
            if (!c) return nullptr;
            clips.push_back(std::move(c));
        }
        return std::make_unique<PreparedSoundPatch>(host_, *name, std::move(clips));
    }

private:
    SoundPatchHost host_;
};

} // namespace nemi::livepatch
