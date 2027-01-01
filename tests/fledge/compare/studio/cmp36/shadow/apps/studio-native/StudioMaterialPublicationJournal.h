#pragma once
#include "engine/data/Json.h"
#include "apps/studio-native/StudioContentDirectory.h"
#include <filesystem>
namespace nemi::studio{struct StudioMaterialPublicationJournal{static Json inspect(const std::filesystem::path&){Json a=Json::array(),p=Json::object(),l=Json::array(),x=Json::object();x.set("path",Json::string("GeneratedBuildingMaterials/lost.png"));x.set("recoverable",Json::fromBool(true));l.push(x);p.set("assets",l);a.push(p);return a;}};}
