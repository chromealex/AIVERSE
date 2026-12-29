// What a pass sets and draws, written down here and sent to a backend in Fledge with one call. A texture or uniforms that are set again
// before a draw take the place of the ones before.
#pragma once
#include "engine/gfx/fledge/Arguments.h"
#include <algorithm>
#include <cstring>
#include <vector>

namespace nemi::gfx {

class Commands {
public:
    static constexpr size_t kMost = 256;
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
        const size_t room = (size + 7) & ~size_t(7);
        if (int64_t* c = earlier(slot, kSlots); c && ((size_t(c[2]) + 7) & ~size_t(7)) == room && data) {
            std::memcpy(reinterpret_cast<void*>(intptr_t(c[1])), data, size);
            c[2] = int64_t(size);
            return;
        }
        if (bytes_.size() - used_ < room || count_ == kMost) {   // the commands before point into it
            this->play(play);
            if (bytes_.size() < room) bytes_.resize(2 * room);
        }
        if (data) std::memcpy(bytes_.data() + used_, data, size);
        write(what, slot, Row<1>::cell(bytes_.data() + used_), data ? int64_t(size) : 0);
        remember(slot, kSlots);
        used_ += room;
    }
    // Bytes that the command takes along: a = where they are, b = pair(size, more).
    static constexpr size_t kSmall = 4096;
    template<class Play> void data(Play&& play, int what, int64_t x, const void* data, size_t size, int64_t more = 0) {
        const size_t room = (size + 7) & ~size_t(7);
        if (bytes_.size() - used_ < room || count_ == kMost) this->play(play);
        std::memcpy(bytes_.data() + used_, data, size);   // up to kSmall
        write(what, x, Row<1>::cell(bytes_.data() + used_), pair(int64_t(size), more));
        used_ += room;
        since_ = base_ + count_;
    }
    // The same for a write: one that goes on where the command before ended becomes part of it.
    // a = where the bytes are, b = pair(size | joined<<20, at).
    template<class Play> void write(Play&& play, int what, int64_t x, const void* data, size_t size, int64_t at) {
        const size_t room = (size + 7) & ~size_t(7);
        if (since_ == base_ + count_ && count_ && end_ == at && bytes_.size() - used_ >= room) {
            int64_t* c = &cells_[3 * (count_ - 1)];
            if (c[0] == pair(what, x)) {
                std::memcpy(bytes_.data() + used_, data, size);
                c[2] += int64_t(size) | int64_t(1) << 20;
                used_ += room;
                end_ = room == size ? at + int64_t(size) : -1;
                return;
            }
        }
        this->data(play, what, x, data, size, at);
        end_ = room == size ? at + int64_t(size) : -1;
    }
    template<class Play> void play(Play&& play) {
        const size_t n = count_;
        base_ += count_;
        since_ = base_;
        count_ = used_ = 0;
        if (n) play(int64_t(n), cells_.data());
    }

private:
    static constexpr int kSlots = 64;
    void write(int what, int64_t x, int64_t a, int64_t b) {
        int64_t* c = &cells_[3 * count_++];
        c[0] = pair(what, x);
        c[1] = a;
        c[2] = b;
    }
    int64_t* earlier(int slot, int kind) {
        if (unsigned(slot) >= unsigned(kSlots)) return nullptr;
        const uint64_t place = places_[size_t(kind + slot)];
        return place > since_ ? &cells_[3 * size_t(place - 1 - base_)] : nullptr;
    }
    void remember(int slot, int kind) {
        if (unsigned(slot) < unsigned(kSlots)) places_[size_t(kind + slot)] = base_ + count_;
    }

    std::array<int64_t, 3 * kMost> cells_;
    size_t count_ = 0, used_ = 0;                  // commands, bytes of their uniforms
    uint64_t base_ = 0, since_ = 0;                // commands sent before, and before the last draw
    int64_t end_ = -1;                             // of the last write, if one can go on there
    std::array<uint64_t, 2 * kSlots> places_{};    // of the command that set a slot last, from 1
    std::vector<char> bytes_ = std::vector<char>(1 << 16);
};

} // namespace nemi::gfx
