#include "apps/editor/core/MapDoc.h"
#include "engine/render/Renderer3D.h"
namespace nemi::editor{std::string MapDoc::newHistoryEpoch(){return "e";}}
namespace nemi::render{void LightSystem::add(const PointLight&){}}
#include <cstdio>
namespace nemi::editor{Json exactNumber(double v);Json exactNumber(double v){char t[40];std::snprintf(t,sizeof t,"%.17g",std::isfinite(v)?v:0.0);return Json::numberText(t);}}
