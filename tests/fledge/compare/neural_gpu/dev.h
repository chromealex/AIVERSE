#pragma once
#include "tests/fledge/recorder.h"
#include <bit>
#include <functional>
#include <vector>
// Runs the kernels on the processor, refuses some calls, writes down the rest.
struct Machine : Recorder {
    std::map<uint32_t, std::vector<uint32_t>> mem;
    std::map<uint32_t, std::vector<uint32_t>>::iterator none;
    std::vector<uint32_t> bound, words;
    std::function<void(const uint32_t*, std::vector<uint32_t>&, std::vector<uint32_t>&)> step;
    bool blurs = false;
    Machine() { about.backend = gfx::Backend::Vulkan; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        auto h = Recorder::createBuffer(d);
        if (h.valid()) { mem[h.id].resize(d.size / 4); std::memcpy(mem[h.id].data(), d.data, d.size); add(d.data, d.size); }
        return h;
    }
    void updateBuffer(gfx::BufferHandle h, const void* data, size_t size, size_t offset) override {
        Recorder::updateBuffer(h, data, size, offset);
        std::memcpy(reinterpret_cast<char*>(mem.at(h.id).data()) + offset, data, size);
    }
    bool beginCompute(gfx::ComputeHandle h) override { bound.clear(); return Recorder::beginCompute(h); }
    void setComputeBuffer(int slot, gfx::BufferHandle h) override { Recorder::setComputeBuffer(slot, h); bound.push_back(h.id); }
    void setComputeUniforms(const void* data, size_t size) override { Recorder::setComputeUniforms(data, size); words.resize(size / 4); std::memcpy(words.data(), data, size); }
    bool dispatchChecked(uint32_t x, uint32_t y) override {
        if (!Recorder::dispatchChecked(x, y)) return false;
        std::vector<uint32_t> no;
        step(words.data(), bound.size() > 1 ? mem.at(bound[0]) : no, mem.at(bound.back()));
        return true;
    }
    void beginFrame(int w, int h) override { add("frame"), add(uint64_t(w)), add(uint64_t(h)); ++fence; }
    void endFrame() override { add("frame ends"); }
    bool waitForSubmittedGpuWork() override { add("wait"); return accepts(); }
    bool readBuffer(gfx::BufferHandle h, void* to, size_t size) override {
        add("take"), add(h.id), add(size);
        if (!accepts()) return false;
        std::memcpy(to, mem.at(h.id).data(), size);
        if (blurs && !random(3)) static_cast<uint32_t*>(to)[random(uint32_t(size / 4))] ^= 1;
        return true;
    }
    bool beginGpuScope(uint64_t) override { add("scope"); return false; }
};
inline const char* const FILES[] = {"attention_block","cnn_pose","conv1d_vocoder","dyn_len_a","dyn_len_b","humanoid_locomotion","image_ops","legacy_fp16","mlp_policy","quant_policy","recurrent","reduce_pointwise","scatter_scan","seek_policy","seek_policy_q","stft_atan","upscale_x2"};
inline void prepare(Machine& d, int name, int k, int round) {
    state = 88172645463325252ull + uint64_t(name * 100 + k * 10 + round) * 7919;
    digest = 2166136261u;
    d.refuses = 0;
    d.blurs = round == 2;
    if (round == 3) d.refuses = 60;
    if (round == 4) d.compute = false;
}
