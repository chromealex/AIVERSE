// What a pass sets and draws, written down here and sent to a backend in Fledge with one call. A texture or uniforms that are set again
// before a draw take the place of the ones before. Code in Fledge writes into the same memory (engine/fledge/gpu_list.fdg).
#pragma once
#include "engine/gfx/fledge/Arguments.h"
#include <algorithm>
#include <cstring>
#include <vector>

namespace nemi::gfx {

class Commands {
public:
    static constexpr int64_t kMost = 256;
    Commands() = default;
    Commands(const Commands&) = delete;   // the list has its own address in it
    Commands& operator=(const Commands&) = delete;
    // The list for Fledge, which may write the commands of the bits: Pipeline 0, Texture 1, Uniforms 2, Vertices 3, Indices 4, Draw 5,
    // DrawIndexed 6, Viewport 8, Scissor 9.
    int64_t* shared(int64_t takes) {
        takes_ = takes;
        return &count_;
    }
    static constexpr int64_t kAll = 0x37F;
    // `play(n, cells)` sends n commands of three cells: pair(what, x), a, b.
    template<class Play> void add(Play&& play, int what, int64_t x, int64_t a = 0, int64_t b = 0) {
        if (count_ == kMost) this->play(play);
        write(what, x, a, b);
    }
    // After it nothing before is replaced.
    template<class Play> void act(Play&& play, int what, int64_t x, int64_t a = 0, int64_t b = 0) {
        add(play, what, x, a, b);
        since_ = base_ + count_;
    }
    template<class Play> void texture(Play&& play, int what, int slot, uint32_t id) {
        if (int64_t* c = earlier(slot, 0)) { c[1] = id; return; }
        add(play, what, slot, id);
        remember(slot, 0);
    }
    template<class Play> void uniforms(Play&& play, int what, int slot, const void* data, size_t size) {
        const int64_t room = padded(size);
        if (int64_t* c = earlier(slot, kSlots); c && padded(size_t(c[2])) == room && data) {
            std::memcpy(reinterpret_cast<void*>(intptr_t(c[1])), data, size);
            c[2] = int64_t(size);
            return;
        }
        if (room_ - used_ < room || count_ == kMost) {   // the commands before point into it
            this->play(play);
            if (room_ < room) {
                memory_.resize(size_t(2 * room));
                bytes_ = Row<1>::cell(memory_.data());
                room_ = int64_t(memory_.size());
            }
        }
        if (data) std::memcpy(memory_.data() + used_, data, size);
        write(what, slot, bytes_ + used_, data ? int64_t(size) : 0);
        remember(slot, kSlots);
        used_ += room;
    }
    // Bytes that the command takes along: a = where they are, b = pair(size, more).
    static constexpr size_t kSmall = 4096;
    template<class Play> void data(Play&& play, int what, int64_t x, const void* data, size_t size, int64_t more = 0) {
        const int64_t room = padded(size);
        if (room_ - used_ < room || count_ == kMost) this->play(play);
        std::memcpy(memory_.data() + used_, data, size);   // up to kSmall
        write(what, x, bytes_ + used_, pair(int64_t(size), more));
        used_ += room;
        since_ = base_ + count_;
    }
    // The same for a write: one that goes on where the command before ended becomes part of it.
    // a = where the bytes are, b = pair(size | joined<<20, at).
    template<class Play> void write(Play&& play, int what, int64_t x, const void* data, size_t size, int64_t at) {
        const int64_t room = padded(size);
        if (since_ == base_ + count_ && count_ && end_ == at && room_ - used_ >= room) {
            int64_t* c = &cells_[size_t(3 * (count_ - 1))];
            if (c[0] == pair(what, x)) {
                std::memcpy(memory_.data() + used_, data, size);
                c[2] += int64_t(size) | int64_t(1) << 20;
                used_ += room;
                end_ = room == int64_t(size) ? at + int64_t(size) : -1;
                return;
            }
        }
        this->data(play, what, x, data, size, at);
        end_ = room == int64_t(size) ? at + int64_t(size) : -1;
    }
    template<class Play> void play(Play&& play) {
        if (const int64_t n = take()) play(n, cells_.data());
    }
    // For an operation that takes the commands before it along: their number; they stay in cells() until the next one is written.
    int64_t take() {
        const int64_t n = count_;
        base_ += count_;
        since_ = base_;
        count_ = used_ = 0;
        return n;
    }
    int64_t* cells() { return cells_.data(); }

private:
    static constexpr int kSlots = 64;
    static int64_t padded(size_t size) { return int64_t((size + 7) & ~size_t(7)); }
    void write(int what, int64_t x, int64_t a, int64_t b) {
        int64_t* c = &cells_[size_t(3 * count_++)];
        c[0] = pair(what, x);
        c[1] = a;
        c[2] = b;
    }
    int64_t* earlier(int slot, int kind) {
        if (unsigned(slot) >= unsigned(kSlots)) return nullptr;
        const int64_t place = places_[size_t(kind + slot)];
        return place > since_ ? &cells_[size_t(3 * (place - 1 - base_))] : nullptr;
    }
    void remember(int slot, int kind) {
        if (unsigned(slot) < unsigned(kSlots)) places_[size_t(kind + slot)] = base_ + count_;
    }

    std::vector<char> memory_ = std::vector<char>(1 << 16);
    // Eight numbers, the commands and the places: gpu_list.fdg has the same order.
    int64_t count_ = 0, used_ = 0;                 // commands, bytes of their uniforms
    int64_t base_ = 0, since_ = 0;                 // commands sent before, and before the last draw
    int64_t end_ = -1;                             // of the last write, if one can go on there
    int64_t bytes_ = Row<1>::cell(memory_.data()), room_ = int64_t(memory_.size());   // for uniforms
    int64_t takes_ = 0;
    std::array<int64_t, 3 * kMost> cells_;
    std::array<int64_t, 2 * kSlots> places_{};     // of the command that set a slot last, from 1
};

} // namespace nemi::gfx
