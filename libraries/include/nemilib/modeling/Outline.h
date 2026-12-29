// Modeling library: 3D text and logos (docs/modeling.md "3D text and logos").
//
// Closed 2D outlines come from a font (TTF / OTF through engine/fledge/Font.h: TrueType quadratic and CFF cubic outlines),
// from SVG (path / rect / circle / ellipse / polygon / polyline with transforms and the viewBox), or from explicit
// point lists (geometry kind "outline", also produced by modeling_reference from a picture's silhouette). They are
// flattened, sorted into solid regions and holes by nesting depth (even-odd), triangulated, and extruded along Z with
// an optional chamfer or round bevel. The geometry kinds "text", "svg" and "outline" (Geometry.cpp) call outlineGeometry.
//
// GPU twin: the bevel ring vertices (outlineRingVertex: positions and profile normals, one per contour vertex and
// profile ring) run in GpuOutline.h (catalog modeling.outline_extrude, Tolerance). Glyph decoding, SVG parsing,
// curve flattening, nesting and ear clipping are sequential per contour (catalog modeling.outline_triangulate,
// GPU-TWIN: exempt — sequential parsing and polygon ear clipping of a few hundred points per region, run once per
// authoring edit).
//
// Units are metres. Authoring geometry is presentation data, not simulation state, so it is float (no Fixed/Real).
#pragma once
#include "Modeling.h"
#include "engine/render/fledge/OutlineRings.h"
#include <cmath>
#include <string>
#include <vector>

namespace nemi::modeling {

using Contour = std::vector<render::float2>;

struct Outlines {
    std::vector<Contour> contours;   // closed, no repeated last point; any orientation (fixed by nesting)
    std::vector<std::string> warnings;
};

struct TextOptions {
    std::string text;                // UTF-8; "\n" starts a new line
    float size = .2f;                // cap height (height of "H") in metres
    float letterSpacing = 0;         // extra advance, fraction of size
    float lineSpacing = 1;           // multiple of the font's line height
    std::string align = "center";    // left | center | right (per line, around x = 0)
    float tolerance = .004f;         // curve flattening, fraction of size
};
// Font bytes (TTF / OTF / TTC first face). Missing glyphs are skipped with a warning; kerning from the kern table.
Outlines textOutlines(const std::string& font, const TextOptions& options);

struct SvgOptions {
    float width = 0, height = 0;     // fit the drawing to this width or height in metres (height wins); both 0 = 1 m high
    float tolerance = .002f;         // curve flattening, fraction of the larger fitted extent
};
// Filled shapes of an SVG document (fill="none" and <use>/<text>/<image> are skipped with a warning). Y points up.
Outlines svgOutlines(const std::string& svg, const SvgOptions& options);

struct ExtrudeOptions {
    float depth = .05f;              // total thickness along Z, centred on z = 0
    float bevel = 0;                 // bevel width and height (clamped to depth / 2, reduced when strokes are thinner)
    int bevelSegments = 3;           // round bevel segments (chamfer always 1)
    bool round = false;              // false = chamfer, true = quarter-circle round
    float smoothAngle = .61f;        // contour corners sharper than this (radians) get split normals
    bool front = true, back = true;  // caps
};
struct ExtrudeResult {
    Mesh mesh;
    float bevel = 0;                 // applied bevel
    int regions = 0, holes = 0, points = 0;
    std::vector<std::string> warnings;
};
// inputs (optional): the twinned ring kernel's inputs, all regions' contour vertices concatenated (GPU parity tests).
ExtrudeResult extrudeOutlines(const Outlines& outlines, const ExtrudeOptions& options, const std::atomic<bool>* cancel = nullptr,
                              fledge::OutlineRingInputs* inputs = nullptr);

// Geometry kinds "text" | "svg" | "outline" (docs/modeling.md). info: size, regions, holes, points, bevel, warnings.
Mesh outlineGeometry(const Json& specification, const std::atomic<bool>* cancel = nullptr, Json* info = nullptr);
Json outlineInfo(const Json& specification);
// Built-in fonts (embedded in the library): [{name, family, style}].
Json builtinFonts();
// Directory that resolves project-relative "font" and "file" paths (models' project). Empty clears it. Paths must be
// relative, without "..", and stay inside this directory.
void setModelingProjectRoot(const std::string& directory);

// ---- Bevel ring vertices (CPU reference of the GPU twin, GpuOutline.h) ----
using OutlineVertex = fledge::OutlineVertex;
using OutlineRing = fledge::OutlineRing;
using OutlineRingInputs = fledge::OutlineRingInputs;
using OutlineRingOut = fledge::OutlineRingOut;
using fledge::outlineRingVertex;

} // namespace nemi::modeling
