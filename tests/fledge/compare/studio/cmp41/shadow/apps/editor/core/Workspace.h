#pragma once
#include "apps/editor/core/MapDoc.h"
#include "engine/data/Json.h"
namespace nemi::editor{struct Workspace{struct{std::string dir;Json rulesJson,manifest;bool rulesDirty=false,manifestDirty=false;bool actorSession()const{return manifest.getStr("module","game")=="actor";}}project;struct{struct{std::vector<DocPlayer> players;}data;std::string path;bool dirty=false;uint64_t revision=0;}map;};}
