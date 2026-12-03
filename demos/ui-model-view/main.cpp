#include "engine/ui/UiLayer.h"
#include "engine/ui/UiModelView.h"
#include <RmlUi/Core.h>
#include <emscripten.h>
#include <fstream>
#include <iostream>
#include <memory>

using namespace aiverse;
namespace {
ui::UiLayer layer;
ui::UiModelView portrait;
render::Animator animator;
std::unique_ptr<render::Model> model;
gfx::Device* device = nullptr;
bool playing = true;
int steps = 0;

void require(bool ok, const char* reason) {
    if (!ok) {
        std::cerr << reason << std::endl;
        EM_ASM({ document.getElementById("status").textContent = UTF8ToString($0); }, reason);
        std::exit(1);
    }
}

void restart() {
    animator.setModel(nullptr);
    animator.setModel(model.get());
    animator.play(0, 0, {});
    steps = 0;
}
}

extern "C" EMSCRIPTEN_KEEPALIVE void control(int action) {
    if (!model) return;
    playing = action == 1;
    if (action == 2) ++steps;
    if (action == 3) restart();
}

int aiverseMain(int, char**) {
    platform::AppConfig cfg;
    cfg.highDpi = false;
    cfg.width = 512;
    cfg.height = 384;
    cfg.title = "AIVERSE · Model view";
    platform::AppCallbacks cb;
    cb.init = [](gfx::Device& dev) {
        device = &dev;
        require(layer.init(dev), "UI unavailable");
        layer.setViewport(platform::framebufferWidth(), platform::framebufferHeight(), platform::framebufferWidth() / 512.f);
        require(portrait.init(dev, layer, "preview", 256, 256), "Preview unavailable");
        model = render::loadModel("models/portrait-animated.gltf", [](const std::string& path, std::string& data) {
            std::ifstream file("/content/" + path, std::ios::binary);
            if (!file) return false;
            data.assign(std::istreambuf_iterator<char>(file), {});
            return true;
        });
        require(model && !model->clips.empty() && render::uploadModel(dev, *model), "Model unavailable");
        restart();
        auto* doc = layer.context()->LoadDocumentFromMemory(
            R"(<rml><head><title>Preview</title></head><body style="margin:0px;">)"
            R"(<img style="position:absolute;left:128dp;top:64dp;width:256dp;height:256dp;" src="#model:preview"/></body></rml>)");
        require(doc, "Preview document unavailable");
        doc->Show();
        EM_ASM({ window.previewReady(); });
    };
    cb.frame = [](gfx::Device& dev, double dt) {
        if (playing) animator.update(float(dt));
        while (steps > 0) {
            animator.update(1.f / 60.f);
            --steps;
        }
        render::Camera camera;
        camera.ortho = true;
        camera.orthoHalfHeightOverride = 1.65f;
        camera.distance = 5;
        camera.pitch = 0;
        camera.yaw = .08f;
        require(portrait.renderAnimator(*model, animator, camera), "Pose unavailable");
        layer.setViewport(platform::framebufferWidth(), platform::framebufferHeight(), platform::framebufferWidth() / 512.f);
        layer.update();
        gfx::PassDesc pass;
        dev.beginPass(pass);
        layer.render();
        dev.endPass();
    };
    cb.shutdown = [] {
        portrait.shutdown();
        if (model) render::releaseModel(*device, *model);
        animator.setModel(nullptr);
        model.reset();
        layer.shutdown();
        device = nullptr;
    };
    return platform::run(cfg, cb);
}
