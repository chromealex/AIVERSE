// SYNAPSE: models as rows of numbers, see NeuralRow.h.
#include "NeuralRow.h"
#include <bit>
#include <cstring>

namespace nemi::neural {
namespace {

struct Writer {
    std::vector<int64_t> row;
    int64_t places = -1;   // the place of the next tensor, -1: tensors hold their numbers

    void number(int64_t v) { row.push_back(v); }
    void real(float f) { number(std::bit_cast<uint32_t>(f)); }
    void text(const std::string& s) {
        number(int64_t(s.size()));
        for (const char c : s) number(uint8_t(c));
    }
    void list(const std::vector<int64_t>& v) {
        number(int64_t(v.size()));
        row.insert(row.end(), v.begin(), v.end());
    }
    void list(const std::vector<float>& v) {
        number(int64_t(v.size()));
        for (const float f : v) real(f);
    }
    template <class T, class F> void each(const std::vector<T>& v, F&& put) {
        number(int64_t(v.size()));
        for (const T& x : v) put(x);
    }
    void list(const std::vector<std::string>& v) { each(v, [&](const std::string& s) { text(s); }); }
    void tensor(const TensorData& t) {
        text(t.name);
        number(int64_t(t.type));
        list(t.shape);
        if (places >= 0) { number(1); number(places++); }
        else if (t.isInt()) { number(3); list(t.ints); }
        else { number(2); list(t.floats); }
    }
    void ports(const std::vector<ValueInfo>& v) {
        each(v, [&](const ValueInfo& p) { text(p.name); number(int64_t(p.type)); list(p.shape); list(p.dimNames); });
    }
};

struct Reader {
    std::span<const int64_t> row;
    std::span<const uint8_t> file;
    size_t at = 0;

    int64_t number() { return row[at++]; }
    float real() { return std::bit_cast<float>(uint32_t(number())); }
    std::string text() {
        std::string s(size_t(number()), '\0');
        for (char& c : s) c = char(number());
        return s;
    }
    std::vector<int64_t> longs() {
        std::vector<int64_t> v(static_cast<size_t>(number()));
        for (int64_t& x : v) x = number();
        return v;
    }
    std::vector<float> reals() {
        std::vector<float> v(static_cast<size_t>(number()));
        for (float& x : v) x = real();
        return v;
    }
    template <class T, class F> void each(std::vector<T>& out, F&& get) {
        out.resize(size_t(number()));
        for (T& x : out) get(x);
    }
    void texts(std::vector<std::string>& out) { each(out, [&](std::string& s) { s = text(); }); }
    void tensor(TensorData& t) {
        t.name = text();
        t.type = DType(number());
        t.shape = longs();
        switch (number()) {
        case 1: {
            const size_t place = size_t(number());
            t.floats.resize(size_t(t.count()));
            if (!t.floats.empty()) std::memcpy(t.floats.data(), file.data() + place, t.floats.size() * 4);
            break;
        }
        case 2: t.floats = reals(); break;
        case 3: t.ints = longs(); break;
        default: break;
        }
    }
    void ports(std::vector<ValueInfo>& out) {
        each(out, [&](ValueInfo& p) { p.name = text(); p.type = DType(number()); p.shape = longs(); texts(p.dimNames); });
    }
};

}  // namespace

std::vector<int64_t> rowOf(const NeuralModel& m, bool numbers) {
    Writer w;
    w.places = numbers ? -1 : 0;
    w.number(m.irVersion);
    w.number(m.opset);
    w.text(m.name);
    w.text(m.producer);
    w.ports(m.inputs);
    w.ports(m.outputs);
    w.each(m.initializers, [&](const TensorData& t) { w.tensor(t); });
    w.each(m.nodes, [&](const Node& n) {
        w.text(n.name);
        w.text(n.opType);
        w.text(n.domain);
        w.list(n.inputs);
        w.list(n.outputs);
        w.each(n.attributes, [&](const Attribute& a) {
            w.text(a.name);
            w.number(int64_t(a.kind));
            w.real(a.f);
            w.number(a.i);
            w.text(a.s);
            w.list(a.floats);
            w.list(a.ints);
            w.list(a.strings);
            w.each(a.tensor, [&](const TensorData& t) { w.tensor(t); });
        });
    });
    return std::move(w.row);
}

std::vector<const TensorData*> tensorsOf(const NeuralModel& m) {
    std::vector<const TensorData*> out;
    for (const TensorData& t : m.initializers) out.push_back(&t);
    for (const Node& n : m.nodes)
        for (const Attribute& a : n.attributes)
            for (const TensorData& t : a.tensor) out.push_back(&t);
    return out;
}

NeuralModel modelOf(std::span<const int64_t> row, std::span<const uint8_t> file) {
    Reader r{row, file};
    NeuralModel m;
    m.irVersion = r.number();
    m.opset = r.number();
    m.name = r.text();
    m.producer = r.text();
    r.ports(m.inputs);
    r.ports(m.outputs);
    r.each(m.initializers, [&](TensorData& t) { r.tensor(t); });
    r.each(m.nodes, [&](Node& n) {
        n.name = r.text();
        n.opType = r.text();
        n.domain = r.text();
        r.texts(n.inputs);
        r.texts(n.outputs);
        r.each(n.attributes, [&](Attribute& a) {
            a.name = r.text();
            a.kind = Attribute::Kind(r.number());
            a.f = r.real();
            a.i = r.number();
            a.s = r.text();
            a.floats = r.reals();
            a.ints = r.longs();
            r.texts(a.strings);
            r.each(a.tensor, [&](TensorData& t) { r.tensor(t); });
        });
    });
    return m;
}

}  // namespace nemi::neural
