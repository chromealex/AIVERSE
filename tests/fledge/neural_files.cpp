// Pictures of image networks and files of training examples over neural_picture.fdg and neural_examples.fdg. The digests come from the C++
// that they took the place of.
#include "engine/core/Hash.h"
#include "engine/neural/NeuralDataset.h"
#include "engine/neural/NeuralImage.h"

#include <bit>
#include <cstdio>

using namespace nemi;
using namespace nemi::neural;

namespace {

uint64_t state;
uint64_t sum;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
float part(int64_t low, int64_t high) { return float(pick(low, high)) / 1000.f; }
void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(const std::vector<uint8_t>& bytes) {
    for (uint8_t b : bytes) add(uint64_t(b));
    add(uint64_t(bytes.size()) << 32);
}
void add(const std::string& s) { add(std::vector<uint8_t>(s.begin(), s.end())); }
void add(const ImageRGBA8& p) {
    add(uint64_t(p.width) << 32 | p.height);
    add(p.pixels);
}

ImageRGBA8 picture(uint32_t most) {
    ImageRGBA8 p;
    p.width = uint32_t(pick(1, most));
    p.height = uint32_t(pick(1, most));
    p.pixels.resize(size_t(p.width) * p.height * 4);
    for (uint8_t& b : p.pixels) b = uint8_t(pick(0, 255));
    return p;
}

void pictures() {
    for (int i = 0; i < 300; ++i) {
        const ImageRGBA8 p = picture(40);
        const uint32_t w = uint32_t(pick(1, 90)), h = uint32_t(pick(1, 90));
        const ImageRGBA8 q = resizeBilinear(p, w, h);
        add(q);
        ImageRGBA8 near = p;
        if (!once(9)) near.pixels[size_t(pick(0, int64_t(near.pixels.size()) - 1))] = uint8_t(pick(0, 255));
        add(std::bit_cast<uint64_t>(psnrRgb(p, near)));
        add(std::bit_cast<uint64_t>(psnrRgb(p, q)));

        std::vector<uint8_t> file = writePpm(p);
        add(file);
        if (once(3)) file.resize(size_t(pick(0, int64_t(file.size()))));
        if (once(3) && !file.empty()) file[size_t(pick(0, 1))% file.size()] = uint8_t(pick(32, 90));
        if (once(4)) {
            const std::string head = "P6 # a remark\n" + std::to_string(p.width) + "\n# one more\n" + std::to_string(p.height) + "  255\n";
            file.assign(head.begin(), head.end());
            const std::vector<uint8_t> all = writePpm(p);
            file.insert(file.end(), all.end() - long(size_t(p.width) * p.height * 3), all.end());
        }
        ImageRGBA8 back;
        const bool ok = readPpm(file, back);
        add(uint64_t(ok));
        if (ok) add(back);
    }
}

void examples() {
    for (int i = 0; i < 400; ++i) {
        NeuralDataset set;
        const size_t seen = size_t(pick(0, 9)), done = size_t(pick(0, 4));
        for (int64_t k = pick(0, 20); k > 0; --k) {
            std::vector<float> a(once(12) ? 3 : seen), b(done);
            for (float& x : a) x = part(-5000, 5000);
            for (float& x : b) x = part(-1000, 1000);
            const uint32_t tick = uint32_t(pick(0, 0xFFFFFFFF)), entity = uint32_t(pick(0, 9)), episode = uint32_t(pick(0, 3));
            add(uint64_t(set.add(tick, entity, episode, part(-9, 9), a, b)));
        }
        std::vector<uint8_t> file = set.bytes();
        add(file);
        if (once(4)) file.resize(size_t(pick(0, int64_t(file.size()))));
        if (once(4) && !file.empty()) file[size_t(pick(0, 15)) % file.size()] = uint8_t(pick(0, 12));
        NeuralDataset back;
        std::string error;
        const bool ok = NeuralDataset::load(file, back, error);
        add(uint64_t(ok));
        add(error);
        if (!ok) continue;
        add(uint64_t(back.rows()) << 32 | back.observationSize() << 8 | back.actionSize());
        for (size_t r = 0; r < back.rows(); ++r) {
            add(uint64_t(back.tick(r)));
            for (uint32_t k = 0; k < back.observationSize(); ++k) add(uint64_t(std::bit_cast<uint32_t>(back.observation(r)[k])));
            for (uint32_t k = 0; k < back.actionSize(); ++k) add(uint64_t(std::bit_cast<uint32_t>(back.action(r)[k])));
        }
        add(back.bytes());
    }
}

int wrong;
void part_of(const char* what, void (*run)(), uint64_t want) {
    state = 5;
    sum = 0;
    run();
    if (sum == want) return;
    std::printf("%s: %016llx instead of %016llx\n", what, (unsigned long long)sum, (unsigned long long)want);
    ++wrong;
}

} // namespace

int main() {
    part_of("pictures", pictures, 0x47b4b9059a4a4e82);
    part_of("examples", examples, 0x15b99656726b7b01);
    return wrong;
}
