// The compiler of shaders for Vulkan (engine/gfx/fledge/vulkan/shaders.fdg): messages, files of compiled programs, many threads.
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <thread>

using namespace nemi::gfx::vk;
namespace fs = std::filesystem;

namespace {

const std::string kVertex = R"(layout(location = 0) in vec3 aPos;
layout(std140) uniform U0 { mat4 uView; };
out vec2 vUv;
out vec3 vPlace;
void main() { vPlace = aPos; vUv = aPos.xy; gl_Position = uView * vec4(aPos, 1.0); }
)";
// The varyings in another order than the vertex stage has them.
const std::string kFragment = R"(in vec3 vPlace;
in vec2 vUv;
uniform highp sampler2DShadow tex3;
layout(location = 0) out vec4 o;
void main() { o = vec4(vUv, vPlace.z, texture(tex3, vPlace)); }
)";
const std::string kCompute = "layout(std430, binding = 12) buffer B { uint v[]; };\nvoid main() { v[gl_GlobalInvocationID.x] += 3u; }\n";

using Words = std::vector<uint32_t>;
Words copy(std::span<const uint32_t> s) { return {s.begin(), s.end()}; }
std::string line(int n) { return "// " + std::to_string(n) + "\n"; }

size_t files(const fs::path& dir) { return size_t(std::distance(fs::directory_iterator(dir), fs::directory_iterator{})); }

} // namespace

int main() {
    const fs::path dir = fs::temp_directory_path() / "nemi_vulkan_shaders_test";
    fs::remove_all(dir);
    setShaderCacheDir("");

    SpirvProgram first, again, other;
    NEMI_TEST_CHECK(compileProgram(kVertex, kFragment, false, first));
    NEMI_TEST_CHECK(first.vertex[0] == 0x07230203u && first.fragment[0] == 0x07230203u && first.shadowSlots == 1u << 3);
    NEMI_TEST_CHECK(compileProgram(kVertex, kFragment, false, again) && again.vertex.data() == first.vertex.data());
    NEMI_TEST_CHECK(compileProgram(kVertex, kFragment, true, other) && other.vertex.data() != first.vertex.data());

    // What is wrong is said again for a program that is known.
    for (int k = 0; k < 2; ++k) {
        SpirvProgram bad;
        NEMI_TEST_CHECK(!compileProgram(kVertex, "void main() { nothing(); }\n", false, bad));
        NEMI_TEST_CHECK(bad.error.starts_with("fragment shader: ") && bad.error.find("'nothing'") != std::string::npos);
        NEMI_TEST_CHECK(bad.vertex.empty() && bad.fragment.empty());
    }
    Words words, same;
    std::string error;
    NEMI_TEST_CHECK(!compileComputeProgram("", words, error) && error == "compute shader source empty or exceeds 1MiB limit");
    NEMI_TEST_CHECK(!compileComputeProgram("#version 450\nvoid main() { x = 1; }\n", words, &error));
    NEMI_TEST_CHECK(error.starts_with("Vulkan compute: "));

    // Files: the same words come back, and a spoiled file is made again.
    setShaderCacheDir(dir.string());
    SpirvProgram stored;
    NEMI_TEST_CHECK(compileProgram(line(1) + kVertex, kFragment, false, stored));
    NEMI_TEST_CHECK(compileComputeProgram(kCompute, words, error) && error.empty());
    NEMI_TEST_CHECK(files(dir) == 2);
    NEMI_TEST_CHECK(compileComputeProgram(kCompute, same, error) && same == words);
    for (const auto& file : fs::directory_iterator(dir)) fs::resize_file(file.path(), fs::file_size(file.path()) - 4);
    NEMI_TEST_CHECK(compileComputeProgram(kCompute, same, error) && same == words);
    for (const auto& file : fs::directory_iterator(dir)) std::ofstream(file.path()) << "nothing of this kind";
    NEMI_TEST_CHECK(compileComputeProgram(kCompute, same, error) && same == words);
    NEMI_TEST_CHECK(compileRayQueryComputeProgram(kCompute, same, error) && same != words);   // SPIR-V 1.4
    NEMI_TEST_CHECK(files(dir) == 3);

    // Threads with the same programs and with their own.
    std::atomic<int> wrong{0};
    std::vector<std::thread> threads;
    for (int t = 0; t < 6; ++t)
        threads.emplace_back([&, t] {
            for (int k = 0; k < 6; ++k) {
                SpirvProgram p;
                if (!compileProgram(line(k % 2 ? k : 100 * t + k) + kVertex, kFragment, false, p)) ++wrong;
                if (copy(p.vertex) != copy(first.vertex) || copy(p.fragment) != copy(first.fragment)) ++wrong;
            }
        });
    for (auto& t : threads) t.join();
    NEMI_TEST_CHECK(wrong == 0);

    setShaderCacheDir("");
    fs::remove_all(dir);
    return 0;
}
