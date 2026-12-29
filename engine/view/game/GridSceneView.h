// The grid side of a shared match (terrain, roads, units, buildings, their shots) drawn inside the 3D scene of another
// host's client, e.g. the first-person client (apps/actor/client.cpp). It drives the same GameView as the top-down
// client; the host owns the camera, the renderer, the lighting and the frame. docs/game-format.md.
#pragma once
#include "GameView.h"
#include "engine/game/SharedMatch.h"
#include <memory>
#include <vector>

namespace nemi::game {
class GridSceneView {
public:
    // `content` is a set-up match with a grid (GameCore::hasGrid): its rules and map grid are what remote matches draw
    // with. It must outlive this view and is never stepped here.
    void init(gfx::Device&, render::RenderDeviceLifetime::Lease, Simulation& content, const Json& manifest, const Json& map,
              const render::FileReader&);
    bool active() const { return view_ != nullptr; }
    void collectRetired();   // once per frame, outside a render pass

    // The frame's objects, from the match itself when this process runs it...
    void present(Simulation& match, float alpha, uint8_t viewer);
    // ...or from the last two snapshots of a remote match: `blend` 0 = before, 1 = now. Seconds: match time.
    void present(const std::vector<GridObject>& before, const std::vector<GridObject>& now, float blend, uint32_t tick, double seconds);

    // Between Renderer3D::beginScene and render. The scene is in the grid's own coordinates.
    void draw(render::Renderer3D&, double time);
    void drawOverlays(render::FlatDraw& over, const render::Camera&, float width, float height);   // health bars and labels
    float heightAt(float x, float z) const;   // of the drawn terrain
    const GameScene& scene() const { return scene_; }
    void shutdown(gfx::Device&);
private:
    std::unique_ptr<GameView> view_;
    GameScene scene_;
    Simulation* source_ = nullptr;    // whose rules and grid the view draws
    Simulation* content_ = nullptr;
};
}
