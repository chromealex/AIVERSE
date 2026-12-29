#pragma once
// Documents and meshes of the modeling library as the Fledge parts take and give them. Only for the .cpp files of this folder.
#include "engine/fledge/Call.h"
#include <nemilib/modeling/Modeling.h>
#include <cstddef>

namespace nemi::modeling {

static_assert(sizeof(ModelVertex) == sizeof(Full) && offsetof(ModelVertex, uv) == offsetof(Full, u) && offsetof(ModelVertex, color) == offsetof(Full, color));

inline void need(int32_t failed) {
    if (failed) require(false, nemi_fdg_error());
}

template <class T> auto all(const std::vector<T>& list) { return fledge::detail::items(std::span(list)); }
template <class T> auto one(T& of) { return fledge::detail::items(std::span(&of, 1)); }

// A document for a call.
class Asked {
public:
    explicit Asked(const Json& what) { given_.add(what); }
    auto texts() const { return fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(given_.texts.data()), given_.texts.size())); }
    auto rows() const { return fledge::detail::items(std::span(given_.rows.data(), given_.rows.size())); }

private:
    JsonRows given_;
};

// `call(triangle, known, &vertices)` gives a mesh; false if it does not know what is asked.
template <class Call> bool take(Mesh& to, Call&& call) {
    const fledge::detail::ThreadMemory memory;
    std::vector<uint32_t> corners;
    const auto add = [](void* list, int32_t a, int32_t b, int32_t c) {
        static_cast<std::vector<uint32_t>*>(list)->insert(static_cast<std::vector<uint32_t>*>(list)->end(), {uint32_t(a), uint32_t(b), uint32_t(c)});
    };
    int32_t known = 0;
    fl_arr_Full vertices{};
    need(call(fl_fn_int_int_int__void{add, &corners}, fl_arr_int{&known, 1}, &vertices));
    if (!known) return false;
    to.vertices = fledge::detail::copiedAs<ModelVertex>(vertices);
    to.indices = std::move(corners);
    return true;
}

} // namespace nemi::modeling
