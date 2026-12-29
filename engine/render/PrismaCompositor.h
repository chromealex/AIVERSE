#pragma once
// A frame compositor: passes with names on the scene and on pictures of other cameras (engine/fledge/post_compositor.fdg).
#include "engine/data/Json.h"
#include <array>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::render {

enum class PrismaCompositorOp { Downsample, Bright, BlurX, BlurY, Add, ShaderGraph };
struct PrismaCompositorCommand {
    PrismaCompositorOp op;
    float amount;
    int target;   // the picture that it draws
    Json shader;
    std::string shaderKey;
    std::vector<std::string> textures;
};
struct PrismaCompositorPicture {
    std::string name;
    int divisor;  // a side of the scene is so many times larger
    int camera;   // number in the list of cameras that it depends on, or -1
    int slot;     // place in memory, which pictures may share that are not needed at once; -1: given
};

// Made only by `compile`, which throws std::invalid_argument for one that can not be drawn.
class PrismaCompositor {
public:
    static constexpr unsigned maxPasses = 12;
    static constexpr unsigned maxCameraInputs = 8;
    static std::shared_ptr<const PrismaCompositor> compile(const Json& document);
    const std::vector<PrismaCompositorPicture>& pictures() const { return pictures_; }   // the first is the scene
    const std::vector<PrismaCompositorCommand>& commands() const { return commands_; }
    const std::vector<int>& order() const { return order_; }   // of the commands
    int output() const { return form_[2]; }
    // For compositor_run of engine/fledge/exports/passes.fdg.
    const std::vector<int>& form() const { return form_; }
    const std::array<float, maxPasses>& amounts() const { return amounts_; }

private:
    PrismaCompositor() = default;
    std::vector<PrismaCompositorPicture> pictures_;
    std::vector<PrismaCompositorCommand> commands_;
    std::vector<int> order_, form_;
    std::array<float, maxPasses> amounts_{};
};

} // namespace nemi::render
