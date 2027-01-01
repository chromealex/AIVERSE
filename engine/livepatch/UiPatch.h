#pragma once
// LivePatch Stage 38 — UI documents, styles and UI Lua (Kind::Ui). Owner rule: UI is content the existing UiLayer
// reads through its file interface; a patch never touches the simulation. The target names one UI content file
// "ui:<name>" where ':' separates folders ("ui:hud.rml" -> ui/hud.rml, "ui:hud:score.rml" -> ui/hud/score.rml).
// The payload is the whole new UTF-8 text of that file (RML, RCSS or Lua loaded by a document). Publish puts the
// text in the UI file overlay and reloads the open documents; rollback restores the previous overlay entry (or no
// entry) and reloads again. Nothing is written to disk: the agent records the source change separately
// (livepatch_record_project_patch). Gameplay Lua is never accepted (only files the UI loads).
#include "LivePatchSession.h"
#include "engine/fledge/PatchPayloads.h"
#include <functional>
#include <memory>
#include <optional>
#include <string>

namespace nemi::livepatch {

// "ui:<seg>[:<seg>...]" -> "ui/<seg>/<seg>". Segments: [A-Za-z0-9_-] plus dots, no "..", last one .rml/.rcss/.lua.
inline std::optional<std::string> parseUiAddress(std::string_view s) { return fledge::patchUiPath(s); }

// Text only: no NUL, valid UTF-8, bounded.
inline bool validUiText(std::span<const std::uint8_t> b) { return fledge::patchUiText(b); }

struct UiPatchHost {
    using Text = std::shared_ptr<const std::string>;
    std::function<bool()> barrier;                                 // owner pause barrier
    std::function<bool(const std::string& path)> exists;           // the UI can read this file now
    std::function<Text(const std::string& path)> overlay;          // current overlay entry (null = none)
    std::function<void(const std::string& path, Text)> setOverlay; // null removes the entry
    std::function<bool()> reload;                                  // reload open documents; false = they failed
};

class UiPatchAdapter final : public Adapter {
public:
    explicit UiPatchAdapter(UiPatchHost host) : host_(std::move(host)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        try { return k == Kind::Ui && parseUiAddress(target).has_value(); } catch (...) { return false; }
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const std::uint8_t> bytes) override {
        if (e.kind != Kind::Ui || !host_.barrier || !host_.exists || !host_.overlay || !host_.setOverlay || !host_.reload)
            return {};
        auto path = parseUiAddress(e.target);
        if (!path || !validUiText(bytes) || !host_.barrier() || !host_.exists(*path)) return {};
        auto next = std::make_shared<const std::string>(reinterpret_cast<const char*>(bytes.data()), bytes.size());
        return std::make_unique<Change>(host_, std::move(*path), host_.overlay(*path), std::move(next));
    }

private:
    class Change final : public PreparedPatch {
    public:
        Change(UiPatchHost h, std::string path, UiPatchHost::Text old, UiPatchHost::Text next)
            : h_(std::move(h)), path_(std::move(path)), old_(std::move(old)), next_(std::move(next)) {}
        Mutation publish() noexcept override {
            if (applied_) return Mutation::Unchanged;
            try {
                if (!h_.barrier()) return Mutation::Unchanged;
                h_.setOverlay(path_, next_);
                if (!h_.reload()) {   // documents failed: put the previous text back, nothing changed
                    h_.setOverlay(path_, old_);
                    return h_.reload() ? Mutation::Unchanged : Mutation::Indeterminate;
                }
                applied_ = true;
                return Mutation::Done;
            } catch (...) { return Mutation::Indeterminate; }
        }
        Mutation rollback() noexcept override {
            if (!applied_) return Mutation::Unchanged;
            try {
                h_.setOverlay(path_, old_);
                if (!h_.reload()) return Mutation::Indeterminate;
                applied_ = false;
                return Mutation::Done;
            } catch (...) { return Mutation::Indeterminate; }
        }
    private:
        UiPatchHost h_;   // copied: the prepared patch may outlive the adapter
        std::string path_;
        UiPatchHost::Text old_, next_;
        bool applied_ = false;
    };
    UiPatchHost host_;
};
} // namespace nemi::livepatch
