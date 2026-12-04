#pragma once
// Headless MCP uses exactly the native Studio CPU asset history owner. No
// editor window, GPU, browser or separate timeline is needed.
#include "apps/editor/core/Workspace.h"
#include "apps/editor/core/ProjectAssetWriteLock.h"
#include "apps/editor/core/ProjectDocumentJournal.h"
#include "apps/studio-native/StudioAssetTransfers.h"

namespace aiverse::editor {
inline std::string mcpAssetHistoryVersion(const std::filesystem::path& project){
    namespace fs=std::filesystem;
    const auto path=fs::canonical(project)/".aiverse-cache"/"asset-history.json";
    if(!project_file_detail::journalExists(path))return "absent";
    if(!fs::is_regular_file(fs::symlink_status(path))||fs::file_size(path)>64u*1024u*1024u)
        throw std::runtime_error("Unsafe or oversized asset history checkpoint");
    return project_file_detail::digest(readProjectFileBytes(path));
}
inline void installMcpAiGraphHistory(Workspace& ws){
    ws.recoverAssetsBeforeProjectLoad=[](const std::string& project){
        // Workspace owns the project writer lock across this hook and open.
        recoverProjectFileEdits(project);
        studio::studioRecoverAssetJournal(project);
    };
    ws.aiGraphReplacementPublisher=[&ws](const ProjectFileEdit& edit){
        ProjectAssetWriteLock lock(ws.project.dir);
        if(!studio::studioValidateAiGraphHistoryEdit(ws.project.dir,edit))
            throw std::runtime_error("Invalid AI history document");
        // Reload the actual shared cursor for each operation. Concurrent
        // native/standalone writers are excluded by the same project lock.
        auto current=studio::studioLoadAssetHistoryCheckpoint(ws.project.dir);
        auto next=current;
        next.record({edit},std::string(edit.reversiblePresence?"Create AI ":"AI ")+
            (edit.path.parent_path().filename()=="ai-models"?"model · ":"graph · ")+edit.path.filename().string());
        if(!next.canUndo()||next.next(false).files.size()!=1||next.next(false).files.front().path!=edit.path)
            throw std::runtime_error("AI graph history budget exceeded");
        studio::studioApplyHistoryBatch(ws.project.dir,{}, {edit},{},&current,&next);
    };
    ws.aiGraphHistoryHandler=[&ws](const Json& p,bool step){
        ProjectAssetWriteLock lock(ws.project.dir);
        // Do not continue after an uncertain earlier publication: reopen
        // through the normal recovery path before reading or stepping.
        const auto cache=std::filesystem::path(ws.project.dir)/".aiverse-cache";
        for(const char* name:{"studio-history-batch","studio-move-journal","project-document-journal"})
            if(project_file_detail::journalExists(cache/name))
                throw std::runtime_error("Pending asset recovery; reopen project");
        auto history=studio::studioLoadAssetHistoryCheckpoint(ws.project.dir);
        const auto version=mcpAssetHistoryVersion(ws.project.dir);
        if(step){
            if(p.getStr("expectedVersion")!=version)
                throw std::runtime_error("Asset history changed; refresh AI history");
            studio::studioAiGraphHistoryStep(ws.project.dir,history,p.getStr("direction")=="redo");
            ws.note({Change::Project,0,0,-1,-1,-1,"AI graph history navigated"});
        }
        return studio::studioAiGraphHistoryStatus(ws.project.dir,history,
            mcpAssetHistoryVersion(ws.project.dir),ws.projectLifetime());
    };
}
} // namespace aiverse::editor
