// The order of drawing models and the rules learned from times: draw_order.fdg and batch_choice.fdg.
// The numbers were recorded from the C++ that did it before.
#include "engine/render/AutoCpuBatchPolicy.h"
#include "engine/render/CpuMdiAdaptivePolicy.h"
#include "engine/render/DrawOrder.h"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi::render;

namespace {

uint64_t state = 0x1234567;
uint32_t random(uint32_t below) {
    state ^= state << 13, state ^= state >> 7, state ^= state << 17;
    return uint32_t((state >> 20) % below);
}

uint32_t digest = 2166136261u;
void add(uint64_t v) {
    for (int i = 0; i < 8; ++i) digest = (digest ^ uint32_t(v >> (8 * i) & 255)) * 16777619u;
}

uint32_t orders() {
    digest = 2166136261u;
    DrawOrder order;
    for (int round = 0; round < 6000; ++round) {
        const uint32_t n = round % 200 == 0 ? 3000 + random(2000) : random(round % 5 == 0 ? 400 : 40);
        const uint32_t kinds = 1 + random(round % 3 == 0 ? 200 : 6);
        const bool many = round % 400 == 0;   // more groups than there may be
        DrawOrderHow how;
        how.backToFront = random(6) == 0, how.palette = random(3) == 0, how.buffers = random(2) == 0;
        how.splitFlags = random(2) ? 5u : 0u;
        const uint32_t pages = 1 + random(3), states = random(4) == 0 ? 2 : 1;
        auto& rows = order.begin(n);
        std::vector<uint32_t> items;
        uint32_t item = 0;
        for (uint32_t i = 0; i < n; ++i) {
            DrawKey k;
            k.page = 4096 + 64 * uint64_t(random(pages));
            const uint32_t shape = random(kinds);
            k.model = 0x7f0000001000 + 512 * uint64_t(shape / 3), k.shape = 0x7f0000100000 + 128 * uint64_t(shape);
            k.material = many ? i : shape % 5, k.palette = k.material / 2;
            k.vertices = 7 + random(states), k.indices = 9 + random(states);
            k.flags = 3 + 4 * random(states);
            k.flags += 8 * random(states);
            k.depth = float(random(50)) * 8.0f + float(i) * 0.001f;   // equal depths had no fixed order before
            k.light = int32_t(random(states)), k.lightPage = int32_t(random(states)) - 1;
            for (const int32_t bit : {DrawKey::Skinned, DrawKey::Baked, DrawKey::Fades, DrawKey::Clear}) k.bits |= int32_t(random(states)) * bit;
            if (many || random(4)) k.bits = DrawKey::Shared;
            rows.push_back(k);
            item += 1 + random(3);
            items.push_back(item);
        }
        if (!how.backToFront && random(3)) {
            const uint32_t least = 2 + random(random(8) == 0 ? 40 : 5);
            const auto found = order.findGroups(least, 1 + random(300));
            add(found.groups), add(found.ready), add(found.over);
            how.shared = found.ready > 0;
            if (how.shared) {
                size_t allowed = 0;
                const bool strict = random(3) == 0;
                for (DrawGroup& g : order.groups()) {
                    if (!g.ready) continue;
                    if (strict) g.allowed = random(2) != 0;
                    allowed += g.allowed;
                    add(uint64_t(g.first)), add(uint64_t(g.items));
                }
                add(order.setModes(items, item + 1));
                how.shared = allowed > 0;
            }
        }
        for (uint32_t i = 0; i < item + 2; ++i) add(order.modeOf(i));
        order.arrange(items, how);
        for (const uint32_t i : items) add(i);
    }
    return digest;
}

uint32_t rules() {
    digest = 2166136261u;
    for (int round = 0; round < 60; ++round) {
        AutoCpuBatchPolicy policy;
        const double way = 0.2 + 0.1 * random(20);
        for (int i = 0; i < 1500; ++i) {
            const size_t phase = random(9) == 0 ? 2 : random(2);
            const size_t items = random(1200);
            switch (random(8)) {
            case 0: policy.recordNoSubmission(phase, items); break;
            case 1: add(policy.useMdi(phase, items)); break;
            case 2: {
                const bool automatic = random(4) != 0, learns = random(4) != 0;
                add(autoCpuMdiPermit(policy, automatic, learns, phase, items, 16 + random(200)));
                break;
            }
            default: {
                const bool mdi = random(2);
                const uint32_t odd = random(60);
                policy.observe(phase, items, mdi, odd == 0 ? 0.0 / 0.0 : odd == 1 ? -1.0 : odd == 2 ? 1.0 / 0.0
                    : (mdi ? way : 1.0) * (0.5 + 0.001 * random(1000)));
            }
            }
        }
        for (const auto& phase : policy.lanes)
            for (const auto& l : phase) {
                add(std::bit_cast<uint64_t>(l.directMs)), add(std::bit_cast<uint64_t>(l.mdiMs));
                add(l.directSamples), add(l.mdiSamples), add(l.opportunities), add(l.mdiNoSubmission);
            }
        CpuMdiAdaptiveFeedback cost;
        for (int i = 0; i < 400; ++i) {
            const uint32_t odd = random(40);
            const double us = odd == 0 ? 0.0 / 0.0 : odd == 1 ? -3.0 : odd == 2 ? 1e9 : 0.1 * random(2000);
            const uint32_t commands = random(9);
            cost.observe(us, commands, random(3) != 0);
            const double budget = 1.0 + random(40);
            const uint32_t every = random(41);
            add(cost.permit(budget, every));
        }
        add(std::bit_cast<uint64_t>(cost.avgUsPerCommand)), add(cost.samples), add(cost.opportunities);
        add(cost.successfulSubmissions), add(cost.measuredAttempts);
    }
    return digest;
}

} // namespace

int main() {
    const uint32_t order = orders(), rule = rules();
    std::printf("draw order 0x%08x, rules 0x%08x\n", order, rule);
    constexpr uint32_t ORDER = 0xde9f9e6e, RULES = 0x18b775c8;
    if (order != ORDER || rule != RULES) { std::puts("the order of drawing changed"); return 1; }
}
