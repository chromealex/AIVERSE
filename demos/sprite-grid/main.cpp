// The sprite deformation of the engine on a painted metal plate that stands in a 3D scene. A click on the plate hits it.
#include "demos/shared/ShapeView.h"
#include "engine/render/SpriteDeformation.h"

using namespace nemi;
using render::float2;
using render::float3;
using render::float4;
namespace {
enum Widget { Preset, Grid, Undo, Reset, Columns, Strength, Radius, Hit };
constexpr float kWide = 7.2f, kTall = 2.88f, kMiddle = 2.5f; // the size is the one of fledge/plate.fdg
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
gfx::Device* device = nullptr;
std::unique_ptr<render::Model> plate;
render::Image paint;
render::Mesh lines;
std::vector<float2> hits;
int columns = 18, strength = 95, radius = 42, rows = 7, blows = 0;
bool grid = false, dirty = true;

render::Image painted() {
    render::Image out; out.name = "AX-07"; out.repeat = false; out.width = 1280; out.height = 512;
    const fl_arr_u8 pixels = nemi_demos_plate_painting();
    out.rgba.assign(pixels.ptr, pixels.ptr + pixels.len);
    return out;
}
// ---- the deformed sprite as a sheet of metal
void rebuild() {
    dirty = false;
    std::vector<float> at;
    for (const float2& p : hits) at.insert(at.end(), {p.x, p.y});
    const fl_str recipe = nemi_demos_plate_recipe(columns, demo::row(at), strength, radius);
    const auto mesh = render::makeSpriteDeformation(Json::parse(std::string(recipe.ptr, size_t(recipe.len))));
    rows = mesh.rows;
    static_assert(sizeof(mesh.points[0]) == 4 * sizeof(float));
    const fl_arr_f32 points{const_cast<float*>(&mesh.points[0].uv.x), int64_t(mesh.points.size()) * 4};
    auto model = std::make_unique<render::Model>(); model->path = "demo/plate"; model->batching.autoLod = false;
    render::Material front; front.name = "Paint"; front.roughness = .38f; front.metallic = .1f; front.baseTex = 0;
    render::Material metal; metal.name = "Steel"; metal.roughness = .45f; metal.metallic = .6f; metal.baseColor = {.30f, .34f, .38f, 1}; metal.doubleSided = true;
    model->materials = {front, metal};
    model->images = {paint};
    const fl_arr_f32 corners = nemi_demos_plate_corners(columns, points, kMiddle);
    for (const float* c = corners.ptr; c != corners.ptr + corners.len; c += 8) {
        render::ModelVertex v; v.pos = {c[0], c[1], c[2]}; v.nrm = {c[3], c[4], c[5]}; v.uv = {c[6], c[7]};
        model->vertices.push_back(v);
    }
    const fl_arr_int indices = nemi_demos_plate_triangles(columns, rows);
    model->indices.assign(indices.ptr, indices.ptr + indices.len);
    const uint32_t faces = uint32_t(columns * rows * 6); // of the front
    render::MeshDef def; def.name = "Plate";
    render::Primitive a; a.material = 0; a.vertexCount = uint32_t(model->vertices.size()); a.indexCount = faces;
    render::Primitive b = a; b.material = 1; b.firstIndex = faces; b.indexCount = uint32_t(model->indices.size()) - faces;
    def.primitives = {a, b}; model->meshes = {def};
    render::Node node; node.mesh = 0; model->nodes = {node};
    model->finalize();
    demo::require(render::uploadModel(*device, *model), "Plate upload failed");
    if (plate) render::releaseModel(*device, *plate);
    plate = std::move(model);
    render::MeshBuilder wire; // the mesh of the sprite
    const fl_arr_f32 strips = nemi_demos_plate_lines(columns, points, kMiddle);
    for (const float* c = strips.ptr; c != strips.ptr + strips.len; c += 24) {
        uint32_t v[4];
        for (int i = 0; i < 4; ++i) v[i] = wire.addVertex({c[i * 6], c[i * 6 + 1], c[i * 6 + 2]}, {c[i * 6 + 3], c[i * 6 + 4], c[i * 6 + 5]}, ~0u);
        wire.addTriangle(v[0], v[2], v[1]); wire.addTriangle(v[0], v[3], v[2]); wire.addTriangle(v[0], v[1], v[2]); wire.addTriangle(v[0], v[2], v[3]);
    }
    if (lines.indexCount) { device->destroyBuffer(lines.vb); device->destroyBuffer(lines.ib); }
    lines = wire.upload(*device);
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.plateStatus && window.plateStatus($0, $1, $2, $3, $4, $5); }, int(hits.size()), columns, rows, columns * rows * 2, strength, radius);
#endif
}
void hit(float2 uv) {
    if (hits.size() == 24) hits.erase(hits.begin());
    hits.push_back(uv); dirty = true;
}
void command(int device, int widget, float value) {
    const auto set = [&](int& field, int low, int high) { field = std::clamp(int(std::lround(value)), low, high); dirty = true; };
    switch (widget) { // sliders of the page
    case Columns: set(columns, 2, 48); return;
    case Strength: set(strength, 0, 100); return;
    case Radius: set(radius, 15, 100); return;
    default: break;
    }
    if (!stage.press(device)) return;
    switch (widget) {
    case Preset: hits = {{.18f, .03f}, {.77f, .97f}}; dirty = true; break;
    case Grid: grid = !grid; break;
    case Undo: if (!hits.empty()) { hits.pop_back(); dirty = true; } break;
    case Reset: hits.clear(); grid = false; columns = 18; strength = 95; radius = 42; blows = 0; dirty = true; break;
    case Hit: { // the same as a click, for the keyboard
        static constexpr float2 at[]{{.5f, .06f}, {.24f, .92f}, {.84f, .1f}, {.62f, .95f}, {.1f, .2f}};
        hit(at[blows++ % 5]); break;
    }
    default: break;
    }
}
void init(gfx::Device& dev) {
    device = &dev;
    paint = painted();
    ground.hills = .45f; ground.sink = .14f;
    ground.init(dev, 14, "", .12f);
    view.init(dev, 7.5f);
    stage.setSun(40);
    stage.shadowsAround(8, 5);
    stage.orbit = {{0, 2.1f, 0}, 12.5f, .28f, .12f, 4, 40, .02f, 1.3f};
    stage.tap = [](float3 from, float3 direction) {
        if (direction.z >= -.01f) return; // the plate faces +z
        const float3 p = from + direction * (from.z / -direction.z);
        const float2 uv{p.x / kWide + .5f, .5f - (p.y - kMiddle) / kTall};
        if (uv.x >= 0 && uv.x <= 1 && uv.y >= 0 && uv.y <= 1) hit(uv);
    };
}
void frame(gfx::Device&, double) {
    if (dirty) rebuild();
    ground.draw(stage, {1.05f, .92f, 1.f, 1}, {0, 0, 0, 0}, {});
    render::ModelDraw d; d.model = plate.get();
    stage.renderer.drawModel(d);
    if (grid) stage.renderer.drawMesh(lines, {}, {.45f, 1, .85f, 1}, render::kDrawNoCastShadow | render::kDrawNoReceiveShadow, 0, .7f);
    view.draw(stage.renderer, nemi_demos_plate_stand(kMiddle));
}
}
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
DEMO_API void cancelInput() { stage.cancelInput(); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · Sprite grid", {init, frame, command}, argc, argv); }
