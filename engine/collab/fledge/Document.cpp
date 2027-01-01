// The C++ side of engine/fledge/collab_document.fdg.
#include "engine/collab/fledge/Held.h"

namespace nemi::collab {
namespace {
Json operation(const char* kind, const std::string& path) {
    Json j = Json::object();
    j.set("k", Json::string(kind));
    j.set("p", Json::string(path));
    return j;
}
} // namespace

Json Op::set(const std::string& path, Json value) {
    Json j = operation("set", path);
    j.set("v", std::move(value));
    return j;
}
Json Op::erase(const std::string& path) { return operation("erase", path); }
Json Op::insert(const std::string& list, Json item, const std::string& after) {
    Json j = operation("insert", list);
    j.set("after", Json::string(after));
    j.set("v", std::move(item));
    return j;
}
Json Op::remove(const std::string& list, const std::string& id) {
    Json j = operation("remove", list);
    j.set("id", Json::string(id));
    return j;
}
Json Op::move(const std::string& list, const std::string& id, const std::string& after) {
    Json j = operation("move", list);
    j.set("id", Json::string(id));
    j.set("after", Json::string(after));
    return j;
}
Json operations(std::initializer_list<Json> list) {
    Json out = Json::array();
    for (const Json& op : list) out.push(op);
    return out;
}

Json apply(Json& document, const Json& operations) {
    const std::string a = document.dump(-1), b = operations.dump(-1);
    const fledge::detail::ThreadMemory memory;
    fl_arr_str out{};
    if (nemi_fdg_collab_apply(given(a), given(b), &out)) throw JsonError(nemi_fdg_error());
    Json back = Json::parse(fledge::detail::text(out.ptr[1]));
    if (!back.items().empty()) document = Json::parse(fledge::detail::text(out.ptr[0]));
    return back;
}

Json diff(const Json& a, const Json& b) {
    const std::string one = a.dump(-1), other = b.dump(-1);
    const fledge::detail::ThreadMemory memory;
    fl_str out{};
    const int32_t code = nemi_fdg_collab_diff(given(one), given(other), &out);
    return Json::parse(need(code, out));
}

bool equivalent(const Json& a, const Json& b) {
    if (a.type() != b.type()) return false;
    const std::string one = a.dump(-1), other = b.dump(-1);
    if (one == other) return true;
    const fledge::detail::ThreadMemory memory;
    bool out = false;
    need(nemi_fdg_collab_same(given(one), given(other), &out), {});
    return out;
}

} // namespace nemi::collab
