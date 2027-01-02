#pragma once
// Documents and meshes of the modeling library as the Fledge parts take and give them. Only for the .cpp files of this folder.
#include "engine/fledge/Call.h"
#include "engine/core/ExactNumber.h"
#include <nemilib/modeling/Modeling.h>
#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstring>
#include <exception>

namespace nemi::modeling {

static_assert(sizeof(ModelVertex) == sizeof(Full) && offsetof(ModelVertex, uv) == offsetof(Full, u) && offsetof(ModelVertex, color) == offsetof(Full, color));

inline void need(int32_t failed) {
    if (failed) require(false, nemi_fdg_error());
}

template <class T> auto all(const std::vector<T>& list) { return fledge::detail::items(std::span(list)); }
template <class T> auto one(T& of) { return fledge::detail::items(std::span(&of, 1)); }

struct Value {
    const Json& json;
    Value(const Json& json) : json(json) {}
};

// A document for a call.
class Asked {
public:
    explicit Asked(const Json& what) { given_.add(what); }
    explicit Asked(std::initializer_list<Value> list) {
        given_.list(list.size());
        for (const Value& what : list) given_.add(what.json);
    }
    auto texts() const { return fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(given_.texts.data()), given_.texts.size())); }
    auto rows() const { return fledge::detail::items(std::span(given_.rows.data(), given_.rows.size())); }

private:
    JsonRows given_;
};

// What a call may ask while it works: whether to stop, and the files that a document names: the font of a text (kind 0), a drawing (kind 1).
std::string readShapeFile(const std::string& name, int kind);
class Shelf {
public:
    explicit Shelf(const std::atomic<bool>* cancel) : cancel_(cancel) {}
    fl_fn_void__bool stopped() {
        return {[](void* self) { const auto* cancel = static_cast<Shelf*>(self)->cancel_; return cancel && cancel->load(); }, this};
    }
    fl_fn_str_int__int open() {
        return {[](void* self, fl_str name, int32_t kind) { return static_cast<Shelf*>(self)->take(fledge::detail::text(name), kind); }, this};
    }
    fl_fn_int__long part() {
        return {[](void* self, int32_t from) {
                    const std::string& all = static_cast<Shelf*>(self)->file_;
                    int64_t out = 0;
                    std::memcpy(&out, all.data() + from, std::min<size_t>(8, all.size() - size_t(from)));
                    return out;
                }, this};
    }
    // What stopped the call.
    void need(int32_t failed) const {
        if (!failed) return;
        if (error_) std::rethrow_exception(error_);
        const std::string said = nemi_fdg_error();
        if (said.starts_with("build cancelled")) throw std::runtime_error(said);
        require(false, said);
    }

private:
    int32_t take(const std::string& name, int32_t kind) {
        try {
            file_ = readShapeFile(name, kind);
            return int32_t(file_.size());
        } catch (...) { error_ = std::current_exception(); }
        return -1;
    }
    const std::atomic<bool>* cancel_;
    std::string file_;
    std::exception_ptr error_{};
};

// What document_tools.fdg makes of a few values.
inline Json done(std::string_view what, std::initializer_list<Value> values = {}) {
    const Asked asked(values);
    const fledge::detail::ThreadMemory memory;
    fl_str out{};
    need(nemi_fdg_modeling_done(fledge::detail::given(what), asked.texts(), asked.rows(), &out));
    return Json::parse(fledge::detail::text(out));
}
inline Json word(std::string_view text) { return Json::string(std::string(text)); }
// With all of its digits.
inline Json same(float number) {
#if defined(__APPLE__) && ((__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ < 130300 && defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__)) || \
                          (__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ < 160300 && defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)))
    // Older Apple deployment targets lack floating-point to_chars.
    return Json::numberText(exactNumber(number));
#else
    char text[32];
    return Json::numberText(std::string(text, std::to_chars(text, text + sizeof text, number).ptr));
#endif
}

// `call(triangle, known, &vertices)` gives a mesh; false if it does not know what is asked.
template <class Call> bool take(Mesh& to, Call&& call, const Shelf* shelf = nullptr) {
    const fledge::detail::ThreadMemory memory;
    std::vector<uint32_t> corners;
    const auto add = [](void* list, int32_t a, int32_t b, int32_t c) {
        static_cast<std::vector<uint32_t>*>(list)->insert(static_cast<std::vector<uint32_t>*>(list)->end(), {uint32_t(a), uint32_t(b), uint32_t(c)});
    };
    int32_t known = 0;
    fl_arr_Full vertices{};
    const int32_t failed = call(fl_fn_int_int_int__void{add, &corners}, fl_arr_int{&known, 1}, &vertices);
    shelf ? shelf->need(failed) : need(failed);
    if (!known) return false;
    to.vertices = fledge::detail::copiedAs<ModelVertex>(vertices);
    to.indices = std::move(corners);
    return true;
}

} // namespace nemi::modeling
