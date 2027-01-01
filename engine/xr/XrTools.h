// Nemi XR · tool helpers for MCP ops and Studio (roadmap xr-ar, stage X10b): summaries and hit tests of recorded
// AR sessions, and the reference XR bindings as JSON. Pure functions over text and data, no device, no files: the
// editor op layer (apps/editor/core/XrOps.cpp) resolves paths inside the game folder and calls these.
//
// GPU-TWIN: exempt — tool-time inspection of small recordings; I/O code.
#pragma once

#include "engine/xr/ArSession.h"
#include "engine/xr/XrGrab.h"
#include "engine/xr/XrRig.h"
#include "engine/xr/XrTeleport.h"
#include "engine/xr/XrWorldUi.h"

#include <string>
#include <vector>

namespace nemi::xr {

// Summary of a recording: frame count, length, tracking over time, planes seen (largest extent per id), light.
// Throws std::runtime_error for text that is not a Nemi AR recording.
Json arRecordingInfo(const std::string& text);

// Hit test a ray against the planes the recording has at `time` (as a game placing an object would).
Json arRecordingHit(const std::string& text, double time, XrVec3 origin, XrVec3 direction);

// The reference XR bindings (contexts XR.Locomotion / XR.Interaction / XR.UI) in InputFlow JSON form.
Json xrReferenceBindings();

// ---- Inspector rows (X10c) --------------------------------------------------------------------------------
// Field values of the XR components as the Studio entity inspector shows them (numbers in metres, seconds, turns).
// Field kinds: "number", "integer", "boolean", "text", "vec3". Studio registers one extension per component with
// these ids (apps/editor/core/XrOps.cpp). Both come from the table in engine/fledge/xr_tools.fdg.
struct XrInspectorField { const char* id; const char* title; const char* kind; };

const std::vector<XrInspectorField>& xrInspectorFields(const std::string& component);

Json xrInspect(const ArAttached& attachment);
Json xrInspect(const XrRig& r);
Json xrInspect(const XrGrabbable& g);
Json xrInspect(const XrHeld& h);
Json xrInspect(const XrTeleporter& t);
Json xrInspect(const XrWorldPanel& p);

} // namespace nemi::xr
