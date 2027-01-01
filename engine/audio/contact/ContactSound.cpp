// Reads "contact" of audio.json. The code is Fledge: contact_file.fdg reads, contact_sound.fdg makes the sounds.
#include "ContactSound.h"
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"
#include <stdexcept>

namespace nemi::audio::contact {
namespace fc = fledge::detail;
namespace {

// What contact_file.fdg gives, part by part in the order of its structs.
struct Reading : fledge::ReflectReader {
    using ReflectReader::number;
    std::vector<uint8_t> bytes;

    Reading(const Json& j, const std::string& path, int part) {
        const std::string text = j.dump(-1);
        {
            const fc::SmallMemory memory;
            bytes = fc::copiedAs<uint8_t>(nemi_fdg_contact_file(fc::given(text), fc::given(path), part));
        }
        at = bytes.data();
        left = bytes.size();
        const std::string fault = bytes.empty() ? path + ": a number is not a plain decimal or a text is not UTF-8" : word();
        if (!fault.empty()) throw std::runtime_error(fault);
    }
    float real() { return number<float>(); }
    Vec place() {
        const float x = real(), y = real(), z = real();
        return {x, y, z};
    }
    Material material() {
        Material m;
        m.name = word();
        for (float* f : {&m.density, &m.young, &m.poisson, &m.loss, &m.grain, &m.rough, &m.friction}) number(*f);
        return m;
    }
    Shape shape() {
        Shape s;
        s.size = place();
        for (float* f : {&s.radius, &s.height, &s.wall}) number(*f);
        s.kind = Shape::Kind(number<int32_t>());
        return s;
    }
};
} // namespace

Material materialFromJson(const Json& j, const std::string& path) { return Reading(j, path, 1).material(); }
Shape shapeFromJson(const Json& j, const std::string& path) {
    Reading r(j, path, 2);
    r.material();
    return r.shape();
}

std::vector<Sound> contactFromJson(const Json& j, const std::string& path, int rate) {
    Reading r(j, path, 0);
    const Material material = r.material();
    const Body a = Body::make(material, r.shape());
    const Material other = r.material();
    const bool endless = r.number<uint8_t>() != 0;
    const Shape shape = r.shape();
    const Body b = endless ? Body::ground(other) : Body::make(other, shape);
    Touch t;
    t.held = r.real();
    const float seconds = r.real();
    const int motion = r.number<int32_t>();
    const float given = r.real(), force = given < 0 ? a.mass() * 9.81f : given;
    std::vector<Sound> out;
    for (size_t n = r.count(); n > 0; --n) {
        t.speed = r.real();
        t.point = r.place();
        t.normal = r.place();
        t.seed = uint32_t(r.number<int64_t>());
        out.push_back(motion == 0 ? impact(a, b, t, rate, seconds) : rubbing(a, b, t, force, motion == 2, seconds, rate));
    }
    return out;
}

} // namespace nemi::audio::contact
