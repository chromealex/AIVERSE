#pragma once
// Motion Director: adapter for motion providers that run outside the engine (a local model server, a Python script,
// a cloud service behind a small client). The engine never starts processes itself: the host gives the adapter a
// runner (editor: a command line from a provider manifest, started without a console window; tests: a function).
//
// Protocol "aiverse.motion/1" (one request, one reply, UTF-8 JSON):
//   request  {"protocol", "provider", "sequence": <*.motion.json document>, "skeleton": {"nodes": [{"name",
//             "parent", "t", "r", "s"}], "clips": [names]}, "roles": {role: bone}, "params": <sequence providerParams>}
//   reply    {"ok": true, "clip": <authoring clip: {"id", "channels": [{"node", "path", "interpolation", "times",
//             "values"}]}>, "notifies": [{"t", "name"}]}   or   {"ok": false, "error": "..."}
// Constraints are not taken from the reply: the host audits the clip (StubMotionProvider::audit), so a provider
// cannot report a target as met when it is not.
//
// Manifest (the host decides where manifests may come from; the editor reads only the user's provider home, never
// the project): {"id", "name", "version", "command": [argv...], "capabilities": {...}, "timeoutSeconds"}.
#include "ClipBake.h"
#include "MotionProvider.h"
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace nemi::animation::director {

inline constexpr const char* kExternalMotionProtocol = "aiverse.motion/1";

struct ExternalProviderManifest {
    ProviderInfo info;
    std::vector<std::string> command;   // argv; the host quotes it for its platform
    float timeoutSeconds = 120;
};

// These three are in engine/animation/fledge/MotionFiles.cpp, their rules in engine/fledge/motion_clip_file.fdg.
bool parseExternalProviderManifest(const Json& j, ExternalProviderManifest& out, std::string& error);
std::string externalMotionRequest(const MotionRequest& request, const std::string& providerId);
// Fills the clip and the notifies; false with `error` set if the program failed or its clip does not fit the skeleton.
bool externalMotionReply(const Json& j, const MotionRequest& request, MotionResult& out);

namespace external_motion {
    // Sends the request text, fills the reply text (the process's stdout). False with error set when the process
    // could not start, timed out, was cancelled or exited with an error.
    using Runner = std::function<bool(const ExternalProviderManifest&, const std::string& request, std::string& reply,
                                      std::string& error, MotionProgress* progress)>;

    inline MotionResult generate(const ExternalProviderManifest& manifest, const Runner& run,
                                 const MotionRequest& request, MotionProgress* progress) {
        MotionResult r;
        if (!request.sequence || !request.skeleton) { r.error = "request needs a sequence and a skeleton"; return r; }
        if (!run) { r.error = "no process runner for provider '" + manifest.info.id + "'"; return r; }
        std::string reply, error;
        if (!run(manifest, externalMotionRequest(request, manifest.info.id), reply, error, progress)) {
            r.cancelled = progress && progress->cancelled();
            r.error = "provider '" + manifest.info.id + "': " + (error.empty() ? "failed" : error);
            return r;
        }
        Json j;
        try { j = Json::parse(reply); } catch (const std::exception& e) {
            r.error = "provider '" + manifest.info.id + "' replied with invalid JSON: " + e.what(); return r;
        }
        if (!externalMotionReply(j, request, r)) { r.error = "provider '" + manifest.info.id + "': " + r.error; return r; }
        if (progress) progress->set(1);
        r.ok = true;
        return r;
    }

} // namespace external_motion

inline bool registerExternalMotionProvider(MotionProviderRegistry& registry, ExternalProviderManifest manifest,
                                           external_motion::Runner run) {
    auto info = manifest.info;
    return registry.add(std::move(info), [manifest = std::move(manifest), run = std::move(run)](
            const MotionRequest& request, MotionProgress* progress) {
        return external_motion::generate(manifest, run, request, progress);
    });
}

} // namespace nemi::animation::director
