#include "apps/editor/core/StudioPlugin.h"
#include "apps/editor/core/MedicalViewerOps.h"
#include "apps/editor/core/AnatomyAtlasOps.h"

// This module reads reviewed project inputs only, never game runtime assets.
namespace aiverse::platform {
bool readContentFile(const std::string&, std::string&) { return false; }
}

#ifdef _WIN32
#define SDK_EXPORT __declspec(dllexport)
#else
#define SDK_EXPORT __attribute__((visibility("default")))
#endif

extern "C" SDK_EXPORT void aiverseMedicalV1(const char* name, const char* directory, const char* params,
                                            void* context, aiverse::editor::PluginReply send) {
    using namespace aiverse;
    try {
        const std::string project(directory);
        const auto ops = {editor::medicalViewerOp(project),editor::anatomyAtlasOp(project)};
        Json result = Json::array();
        for (const auto& op : ops) {
            if (*name && op.name == name) {
                const auto input = Json::parse(params);
                const auto reply = op.fn(input).dump();
                send(context,0,reply.c_str());
                return;
            }
            auto item = Json::object();
            item.set("name",Json::string(op.name));
            item.set("description",Json::string(op.description));
            item.set("schema",op.schema);
            result.push(std::move(item));
        }
        if (*name) throw std::runtime_error("Unknown SDK operation");
        send(context,0,result.dump().c_str());
    } catch (const std::exception& e) {
        send(context,1,e.what());
    } catch (...) {
        send(context,1,"Medical SDK failed");
    }
}
