#include "PrismaCompositor.h"
#include "engine/fledge/Call.h"
#include "graph/ShaderGraph.h"

namespace nemi::render {
using namespace fledge::detail;

std::shared_ptr<const PrismaCompositor> PrismaCompositor::compile(const Json& doc) {
    auto result = std::shared_ptr<PrismaCompositor>(new PrismaCompositor);
    const Json& passes = doc["passes"];
    struct Shaders {
        const Json& passes;
        std::vector<std::vector<std::string>> textures;
        std::string wrong;
    } shaders{passes, std::vector<std::vector<std::string>>(maxPasses), {}};
    const auto look = [](void* context, int32_t pass) {
        auto& s = *static_cast<Shaders*>(context);
        try { s.textures[size_t(pass)] = graph::compile(s.passes.items()[size_t(pass)]["graph"], "postfx").textures; }
        catch (const std::exception& e) {
            s.wrong = e.what();
            return false;
        }
        return true;
    };
    const std::string text = doc.dump(-1);
    const ThreadMemory memory;
    fl_arr_int numbers{};
    if (nemi_fdg_compositor_read(given(text), {result->amounts_.data(), maxPasses}, {look, &shaders}, &numbers))
        throw std::invalid_argument(shaders.wrong.empty() ? nemi_fdg_error() : "postfx.compositor: " + shaders.wrong);
    auto& form = result->form_;
    form.assign(numbers.ptr, numbers.ptr + numbers.len);
    const int* next = form.data() + 3;
    for (int i = 0, cameras = 0; i < form[0]; ++i, next += 3) {
        std::string name = "scene";
        if (next[1] >= 0) name = doc["sources"].items()[size_t(cameras++)].getStr("id");
        else if (i > 0) name = doc["targets"].items()[size_t(i - 1 - cameras)].getStr("id");
        result->pictures_.push_back({name, next[0], next[1], next[2]});
    }
    for (int i = 0; i < form[1]; ++i, next += 4) {
        PrismaCompositorCommand c{PrismaCompositorOp(next[0]), result->amounts_[size_t(i)], next[3], {}, {}, {}};
        if (c.op == PrismaCompositorOp::ShaderGraph) c.shader = passes.items()[size_t(i)]["graph"], c.shaderKey = c.shader.dump(-1), c.textures = shaders.textures[size_t(i)];
        result->commands_.push_back(std::move(c));
    }
    result->order_.assign(next, next + form[1]);
    return result;
}

} // namespace nemi::render
