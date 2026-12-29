// Reusable size-bounded GPU stream upload planner. No GPU device dependency:
// the caller issues updateBuffer() for each selected contiguous range after it
// has checked the previous submission's real completion fence. Reused immutable
// BufferHandles and grow-only capacities avoid per-edit driver allocation.
// Sizes are elements, never bytes; the ABI element type must be trivially-copyable.
// The code is Fledge: engine/fledge/gi_pages.fdg.
#pragma once
#include <cstddef>
#include <type_traits>
#include <vector>

namespace nemi::render {

struct GiGpuPatchRange { size_t first=0, count=0; };
struct GiGpuPatchPlan {
    bool full=false;
    size_t changed=0, elements=0;
    std::vector<GiGpuPatchRange> ranges;
    template<class T> size_t bytes() const {
        return elements*sizeof(T);
    }
};

// Existing GPU buffer capacity grows by powers of two, never shrinks on
// transient foliage edits. Bounded by the GPU backend's hard element limit.
size_t giGpuGrowCapacity(size_t oldCapacity,size_t required,size_t maximum);

GiGpuPatchPlan giGpuPlanWords(const void* previous,size_t previousCount,const void* next,
                              size_t nextCount,size_t wordsEach,bool newlyAllocated,size_t maxRanges);

template<class T>
GiGpuPatchPlan giGpuPlanSparsePatch(const std::vector<T>& previous,
                                   const std::vector<T>& next,
                                   bool newlyAllocated=false,
                                   size_t maxRanges=16) {
    static_assert(std::is_trivially_copyable_v<T> && sizeof(T)%4==0);
    return giGpuPlanWords(previous.data(),previous.size(),next.data(),next.size(),sizeof(T)/4,newlyAllocated,maxRanges);
}

} // namespace nemi::render
