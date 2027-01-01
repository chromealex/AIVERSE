#pragma once
// Repeats on a GPU what kernels did on the CPU: tests/fledge/kernels/recorded, made by tools/fledge/kernel_tests.py from tests in
// Fledge, which also say what is right. A kernel needs no code here.
#include "engine/compute/shaders/generated/all.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::test {

class RecordedKernels {
    gfx::Device& device_;
    std::map<std::string, compute::Kernel> kernels_;
    std::map<std::string, std::unique_ptr<spatial::GpuKernelSet>> sets_;
    std::map<std::string, gfx::BufferHandle> buffers_;
    int runs_ = 0, checks_ = 0;

    static std::vector<uint32_t> words(std::istream& line) {
        std::vector<uint32_t> out;
        for (std::string word; line >> word && word != ":";) {
            const size_t star = word.find('*');
            const size_t count = star == std::string::npos ? 1 : std::stoul(word.substr(0, star));
            out.insert(out.end(), count, uint32_t(std::stoul(star == std::string::npos ? word : word.substr(star + 1), nullptr, 16)));
        }
        return out;
    }
    static void need(bool good, const std::string& what) {
        if (!good) throw std::runtime_error("recorded kernels: " + what);
    }
    template <class F> void submit(const std::string& what, F&& encode) {
        device_.beginFrame(8, 8);
        const bool good = encode();
        device_.endFrame();
        need(good && device_.waitForSubmittedGpuWork() && device_.gpuHealthy(), what);
    }
    void drop(const std::string& name) {
        if (const auto old = buffers_.find(name); old != buffers_.end()) device_.destroyBuffer(old->second), buffers_.erase(old);
    }
    void run(const std::string& name, uint32_t threads, uint32_t rows, const std::vector<uint32_t>& params, const std::vector<gfx::BufferHandle>& buffers) {
        const auto kernel = kernels_.find(name);
        need(kernel != kernels_.end() && kernel->second.buffers == buffers.size(), "no kernel " + name + " with these buffers");
        auto& set = sets_[name];
        if (!set) {
            set = std::make_unique<spatial::GpuKernelSet>();
            need(set->initialize(device_, {kernel->second}, name.c_str()), name + " does not compile: " + device_.lastError());
        }
        submit(name, [&] { return set->encode(device_, 0, buffers.data(), buffers.size(), params.data(), params.size() * 4, threads, rows); });
        ++runs_;
    }
    void check(const std::string& name, size_t count, uint64_t digest) {
        std::vector<uint32_t> found(count);
        need(device_.readBuffer(buffers_.at(name), found.data(), count * 4), "read " + name);
        uint64_t h = 7;
        for (const uint32_t w : found) h = (h * 1000003 + w) % 1099511627689ull;
        need(h == digest, "check " + std::to_string(checks_) + ", " + name + ": not what the CPU gave");
        ++checks_;
    }
    void near(const std::string& name, float tolerance, const std::vector<uint32_t>& right) {
        std::vector<uint32_t> found(right.size());
        need(tolerance > 0 && device_.readBuffer(buffers_.at(name), found.data(), found.size() * 4), "read " + name);
        for (size_t i = 0; i < right.size(); ++i) {
            if (found[i] == right[i] || right[i] == 0x7fc0dead) continue; // record.any_word
            const float a = std::bit_cast<float>(found[i]), b = std::bit_cast<float>(right[i]);
            const bool whole = found[i] < 0x800000 && right[i] < 0x800000;
            need(!whole && std::fabs(a - b) <= tolerance * (1 + std::fabs(b)),
                 name + " word " + std::to_string(i) + ": " + std::to_string(a) + ", on the CPU " + std::to_string(b));
        }
        ++checks_;
    }

public:
    explicit RecordedKernels(gfx::Device& device) : device_(device) {
        for (auto& [name, kernel] : compute::allKernels(true)) kernels_.emplace(name, kernel);
    }
    ~RecordedKernels() {
        for (auto& [name, buffer] : buffers_) device_.destroyBuffer(buffer);
        for (auto& [name, set] : sets_) set->shutdown(device_);
    }
    void play(const std::filesystem::path& path) {
        std::ifstream file(path);
        need(bool(file), "no file " + path.filename().string());
        for (std::string text; std::getline(file, text);) {
            std::istringstream line(text);
            std::string what, name;
            line >> what >> name;
            if (what == "buffer") {
                auto data = words(line);
                data.resize(std::max<size_t>(data.size(), 4));
                drop(name);
                gfx::BufferDesc desc{};
                desc.type = gfx::BufferType::Storage;
                desc.size = data.size() * 4;
                desc.data = data.data();
                buffers_[name] = device_.createBuffer(desc);
                need(buffers_[name].valid(), "buffer " + name);
            } else if (what == "run") {
                std::string entry, buffer;
                uint32_t threads = 0, rows = 1;
                line >> entry >> threads;
                if (line.peek() == 'x') line.get(), line >> rows; // record.run_flat
                const auto params = words(line);
                std::vector<gfx::BufferHandle> buffers;
                while (line >> buffer) buffers.push_back(buffers_.at(buffer));
                run(name + " " + entry, threads, rows, params, buffers);
            } else if (what == "near") {
                float tolerance = 0;
                line >> tolerance;
                near(name, tolerance, words(line));
            } else {
                size_t count = 0;
                uint64_t digest = 0;
                line >> count >> digest;
                need(what == "check" && bool(line), "a line that is not known");
                check(name, count, digest);
            }
        }
    }
    int runs() const { return runs_; }
    int checks() const { return checks_; }
};

inline void runRecordedKernels(gfx::Device& device) {
    std::vector<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(NEMI_RECORDED_KERNELS))) files.push_back(entry.path());
    std::sort(files.begin(), files.end());
    for (const auto& path : files) {
        RecordedKernels player(device);
        try {
            player.play(path);
        } catch (const std::exception& error) {
            throw std::runtime_error(path.stem().string() + ", " + error.what());
        }
        std::printf("%s: %d runs on the GPU give what the CPU gave, %d buffers\n", path.stem().string().c_str(), player.runs(), player.checks());
    }
}

} // namespace nemi::test
