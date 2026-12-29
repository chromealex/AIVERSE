// Modeling library: model from a picture or a sketch (docs/modeling.md "Model from a picture").
//
// renderView draws a built model from a named view (front, back, left, right, top, bottom, iso) or yaw/pitch, usually
// orthographic, into a shaded image plus per-pixel depth and triangle/node ids. It needs no graphics device, so MCP and
// the CLI can show an agent the model from the same angle as its reference picture. extractSilhouette turns a picture
// (PNG/JPEG; transparent background or a plain background colour) into a cleaned foreground mask; matchSilhouettes
// aligns the picture's silhouette to the model's (by height, width or stretched) and reports IoU, aspect ratios and
// per-band width/height differences in metres with plain-language hints; silhouetteContours / latheProfile turn the
// picture's silhouette into ready "outline" (extrude) contours or a "lathe" profile.
//
// GPU twins (catalog): modeling.view_raster (rasterizeView, Tolerance: float edge functions may differ by contraction
// on edge pixels), modeling.silhouette_match (classifySilhouette + compareMasks, BitExact: integer only). Shading,
// mask cleanup (connected components), contour tracing and simplification are sequential or per-request control work
// (modeling.image_contour, GPU-TWIN: exempt — flood fill and boundary chaining are sequential, run once per request).
// Images are presentation data, not simulation state: float, no Fixed/Real. Written in Fledge: engine/fledge/view_draw.fdg, view_match.fdg.
#pragma once
#include "Modeling.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace nemi::modeling {

struct ViewSpec {
    std::string view = "front";   // front | back | left | right | top | bottom | iso | custom (yaw/pitch)
    float yaw = 0, pitch = 0;     // radians, used for "custom" (and "iso" defaults .65 / .4 like modeling_preview)
    bool ortho = true;
    float fov = .75f;             // perspective vertical field of view, radians
    int width = 512, height = 512;
    float margin = .06f;          // empty border, fraction of the frame
    bool outline = true;          // dark lines on silhouette and part edges
};
// Parses {view, yaw, pitch, projection: "ortho"|"perspective", fov (degrees), width, height, margin, outline}.
ViewSpec viewSpec(const Json& params);

// ---- Rasterization (CPU reference of the GPU twin GpuImageMatch.h) ----
// Screen-space triangle: 4 x vec4 = v0 (x, y, z, 0), v1, v2, bounds (minX, minY, maxX, maxY); pixels have centres at
// +0.5, y down, z in 0..1 (smaller is nearer). A pixel is covered when all three edge functions share the triangle's
// orientation (both windings are drawn); the nearest z wins, ties keep the lower triangle index.
using ScreenTriangle = std::array<std::array<float, 4>, 4>;
struct ViewRaster {
    int width = 0, height = 0;
    std::vector<float> depth;          // +inf where empty
    std::vector<int32_t> triangle;     // -1 where empty
};
ViewRaster rasterizeView(const std::vector<ScreenTriangle>& triangles, int width, int height);

struct ViewRender {
    ViewRaster raster;
    std::vector<uint8_t> rgba;          // shaded image (sRGB)
    std::vector<int32_t> triangleNode;  // node index per triangle
    std::vector<std::string> nodeNames;
    std::vector<ScreenTriangle> triangles;
    float metresPerPixel = 0;           // orthographic only (0 for perspective)
    render::float3 right{}, up{}, forward{};   // world directions of screen right, screen up and the view direction
    render::float3 low{}, high{};       // world bounds of the model (bind pose)
    Json camera;
};
ViewRender renderView(const Model& model, const ViewSpec& spec);

// ---- Reference silhouettes ----
// Classification of one RGBA8 pixel (r | g << 8 | b << 16 | a << 24), integer only (BitExact twin):
// alpha mode: foreground when a >= alphaThreshold; colour mode: when the squared RGB distance to the background
// colour exceeds threshold^2 and a >= alphaThreshold.
struct ClassifyParams {
    uint32_t alphaMode = 0;
    uint32_t background = 0xffffffffu;  // packed RGBA
    uint32_t threshold2 = 48 * 48;
    uint32_t alphaThreshold = 128;
};
uint32_t classifySilhouettePixel(uint32_t rgba, const ClassifyParams& p);
struct Silhouette {
    int width = 0, height = 0;
    std::vector<uint8_t> mask;          // 0 / 1
    int minX = 0, minY = 0, maxX = -1, maxY = -1;   // bounding box of the mask (inclusive), y down
    int pixels = 0;
    ClassifyParams classify;
    std::vector<std::string> notes;
};
// rgba: width * height RGBA8. options: {mode: auto|alpha|color, background: [r,g,b] 0..255, threshold: 1..255,
// minArea: fraction of the foreground below which components are dropped (default 0.002), keepLargest, fillHoles}.
Silhouette extractSilhouette(const std::vector<uint8_t>& rgba, int width, int height, const Json& options = Json());
// Decodes PNG / JPEG (at most 4096 x 4096) into RGBA8.
bool decodeReferenceImage(const std::string& bytes, std::vector<uint8_t>& rgba, int& width, int& height, std::string& error);

// ---- Comparison (CPU reference of the GPU twin) ----
// mapX / mapY: reference column / row for each model-frame column / row (0xffffffff = outside). classes per model
// pixel: 0 empty, 1 both, 2 model only, 3 picture only. counts[4] per class. rows: per model row (minModel + 1,
// maxModel + 1, minPicture + 1, maxPicture + 1) with min initialised to 0xffffffff and max to 0; cols likewise.
struct MaskCompare {
    std::vector<uint32_t> classes, rows, cols;
    std::array<uint32_t, 4> counts{};
};
MaskCompare compareMasks(const std::vector<uint32_t>& modelMask, int width, int height, const std::vector<uint32_t>& pictureMask,
                         int pictureWidth, const std::vector<uint32_t>& mapX, const std::vector<uint32_t>& mapY);

// Builds mapX/mapY for fit "height" (default), "width" or "stretch" between the model mask's and the picture
// silhouette's bounding boxes; returns false when either is empty.
bool silhouetteMapping(const std::vector<uint32_t>& modelMask, int width, int height, const Silhouette& picture, const std::string& fit,
                       std::vector<uint32_t>& mapX, std::vector<uint32_t>& mapY);
// Full report: {iou, fit, model: {size, aspect}, picture: {aspect}, scale: {x, y}, bands, columns, hints[]}; overlay
// (optional) receives an RGBA image of the render with picture-only pixels red and model-only pixels blue.
Json matchSilhouettes(const ViewRender& render, const Silhouette& picture, const Json& options, std::vector<uint8_t>* overlay = nullptr);

// Picture silhouette as closed contours in metres (scaled so the silhouette is `height` high, centred on x = 0,
// bottom at y = 0), simplified to `tolerance` pixels; and as a lathe profile [[radius, y], ...] from the mean
// half-width around the silhouette's vertical axis (`samples` rows, 4..256).
Json silhouetteContours(const Silhouette& picture, float height, float tolerance = 1.f);
Json latheProfile(const Silhouette& picture, float height, int samples = 32);
Json silhouetteSummary(const Silhouette& picture, int bands = 10);

// PNG encoding of an RGBA8 image (stb_image_write).
std::string encodeRgbaPng(const std::vector<uint8_t>& rgba, int width, int height);
std::vector<uint8_t> maskImage(const Silhouette& picture);

} // namespace nemi::modeling
