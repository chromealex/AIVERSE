// Calls of shore_types.fdg: kinds of shores and the block "waterNetwork" of a map. A kind and a body are a run of numbers and one of texts.
#include "engine/view/game/GameWater.h"
#include "engine/view/fledge/DocumentRows.h"

namespace nemi::game::water {
using namespace fledge::detail;

namespace {
template <class Number> struct Reader {
    const Number* at;
    std::string* word;
    template <class T> void number(T& to) { to = T(*at++); }
    void text(std::string& to) { to = std::move(*word++); }
    size_t count(size_t) { return size_t(*at++); }
};
template <class Number> struct Writer {
    std::vector<Number>& row;
    std::vector<fl_str>& words;
    template <class T> void number(const T& from) { row.push_back(Number(from)); }
    void text(const std::string& from) { words.push_back(given(from)); }
    size_t count(size_t n) { row.push_back(Number(n)); return n; }
};

// The order of `put` in shore_types.fdg.
void kind(auto& a, auto& t) {
    a.number(t.kind); a.number(t.wallHeight); a.number(t.parapetHeight); a.number(t.postSpacing); a.number(t.promenade); a.number(t.stairs);
    a.number(t.heightMin); a.number(t.heightMax); a.number(t.slopeMin); a.number(t.slopeMax); a.number(t.top); a.number(t.rubble); a.number(t.foam);
    a.number(t.widthMin); a.number(t.widthMax); a.number(t.surf); a.number(t.builtin);
    const size_t props = a.count(t.props.size());
    for (auto* s : {&t.id, &t.name, &t.wallSurface, &t.parapet, &t.promenadeSurface, &t.rockSurface, &t.topSurface, &t.sandSurface}) a.text(*s);
    if constexpr (requires { t.props.resize(props); }) t.props.resize(props);
    for (auto& p : t.props) {
        a.number(p.spacing); a.number(p.phase); a.number(p.offset); a.number(p.scale);
        a.text(p.shape); a.text(p.model);
    }
}

// The order of `network` there.
void body(auto& a, auto& b) {
    a.number(b.id); a.number(b.kind); a.number(b.depth); a.number(b.autoShores);
    const size_t points = a.count(b.points.size());
    if constexpr (requires { b.points.resize(points); }) b.points.resize(points);
    for (auto& p : b.points) for (auto& x : p) a.number(x);
    a.text(b.side);
    const size_t shores = a.count(b.shores.size());
    if constexpr (requires { b.shores.resize(shores); }) b.shores.resize(shores);
    for (auto& s : b.shores) {
        a.number(s.side); a.number(s.from); a.number(s.to); a.number(s.generated);
        a.text(s.type);
    }
}
} // namespace

ShoreTypes loadShoreTypes(const Json& rules) {
    const DocumentRows doc(rules);
    std::vector<std::string> words;
    words.reserve(128);
    ShoreTypes out;
    const ThreadMemory memory;
    fl_arr_f32 row{};
    orThrow(nemi_fdg_shore_types(doc.texts(), doc.spots(), textsInto(words), &row));
    Reader<float> read{row.ptr, words.data()};
    read.number(out.cellMeters);
    out.list.resize(read.count(0));
    for (ShoreType& t : out.list) {
        kind(read, t);
        for (size_t n = read.count(0); n > 0; --n) {
            std::string name, path;
            read.text(name);
            read.text(path);
            t.textures[std::move(name)] = std::move(path);
        }
    }
    return out;
}

Json shoreTypeToJson(const ShoreType& t) {
    std::vector<float> row;
    std::vector<fl_str> words;
    Writer<float> write{row, words};
    kind(write, t);
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_shore_type_said(items(std::span(row)), items(std::span(words)))));
}

Network parseNetwork(const Json& j, const ShoreTypes& types) {
    Network out;
    if (j.isNull()) return out;
    const DocumentRows doc(j);
    std::vector<fl_str> known;
    for (const ShoreType& t : types.list) known.push_back(given(t.id));
    std::vector<std::string> words;
    const ThreadMemory memory;
    fl_arr_f64 row{};
    orThrow(nemi_fdg_water_network(doc.texts(), doc.spots(), items(std::span(known)), textsInto(words), &row));
    Reader<double> read{row.ptr, words.data()};
    while (read.at < row.ptr + row.len) body(read, out.bodies.emplace_back());
    for (std::string* end = words.data() + words.size(); read.word < end; read.word += 2) out.tiles[read.word[0]] = read.word[1];
    out.baked = j["baked"];
    return out;
}

Json networkToJson(const Network& n) {
    std::vector<double> row;
    std::vector<fl_str> words;
    Writer<double> write{row, words};
    for (const Body& b : n.bodies) body(write, b);
    for (const auto& [name, letter] : n.tiles) {
        write.text(name);
        write.text(letter);
    }
    const ThreadMemory memory;
    Json out = Json::parse(text(nemi_fdg_water_network_said(items(std::span(row)), items(std::span(words)))));
    if (!n.baked.isNull()) out.set("baked", n.baked);
    return out;
}

} // namespace nemi::game::water
