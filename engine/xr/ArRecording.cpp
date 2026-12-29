// The host side of engine/fledge/ar_record.fdg: films of AR sessions as text and as frames.
#include "engine/xr/ArRows.h"

namespace nemi::xr {
namespace {

using rows::fc::given;
using rows::fc::SmallMemory;
using rows::fc::ThreadMemory;

// Reads the numbers that `row` of ar_record.fdg wrote.
struct Numbers {
    const double* at;
    const double* end;
    bool left() const { return at < end; }
    double next() { return at < end ? *at++ : 0.0; }
    float small() { return float(next()); }
    XrPose pose() {
        XrPose p;
        for (float* f : {&p.position.x, &p.position.y, &p.position.z, &p.orientation.x, &p.orientation.y, &p.orientation.z, &p.orientation.w})
            *f = small();
        p.valid = next() != 0;
        return p;
    }
};

ArFrame frame(Numbers& n) {
    ArFrame f;
    f.time = n.next();
    f.tracking = ArTracking(int(n.next()));
    f.camera = n.pose();
    for (float* v : {&f.fov.left, &f.fov.right, &f.fov.down, &f.fov.up}) *v = n.small();
    f.fov.valid = n.next() != 0;
    f.light.intensity = n.small();
    for (float& c : f.light.colour) c = n.small();
    for (float* v : {&f.light.mainDirection.x, &f.light.mainDirection.y, &f.light.mainDirection.z}) *v = n.small();
    f.light.valid = n.next() != 0;
    f.planes.resize(std::size_t(n.next()));
    for (ArPlaneState& p : f.planes) {
        p.id = std::uint64_t(int64_t(n.next()));
        p.subsumedBy = std::uint64_t(int64_t(n.next()));
        p.kind = ArPlaneKind(int(n.next()));
        p.tracking = ArTracking(int(n.next()));
        p.pose = n.pose();
        p.extentX = n.small();
        p.extentZ = n.small();
        p.polygon.resize(std::size_t(n.next()));
        for (ArVec2& v : p.polygon) {
            v.x = n.small();
            v.z = n.small();
        }
    }
    return f;
}

std::string frameText(const ArFrame& f) {
    static thread_local rows::Sheets sheets;
    sheets.clear();
    for (const ArPlaneState& p : f.planes) sheets.add(p);
    const SmallMemory memory;
    return rows::fc::text(nemi_fdg_ar_shot_text(f.time, int32_t(f.tracking), rows::stand(f.camera), rows::fc::value(f.fov), rows::glow(f.light),
                                                rows::fc::items(std::span(sheets.list)), rows::numbers(sheets.points)));
}

} // namespace

ArRecording::ArRecording(const std::string& text, bool loop) : loop_(loop) {
    const ThreadMemory memory;
    const fl_arr_f64 row = nemi_fdg_ar_film(given(text));
    if (row.len == 1) {
        Json::parse(text);  // no JSON: the parser of the engine throws and says at which line
        return;
    }
    for (Numbers n{row.ptr, row.ptr + row.len}; n.left();) {
        frames_.push_back(frame(n));
        times_.push_back(frames_.back().time);
    }
}

const ArFrame* ArRecording::at(double time) const {
    const int i = nemi_fdg_ar_frame_at(rows::fc::items(std::span(times_)), time, loop_);
    return i < 0 ? nullptr : &frames_[std::size_t(i)];
}

Json arFrameToJson(const ArFrame& f) { return Json::parse(frameText(f)); }

ArFrame arFrameFromJson(const Json& j) {
    const ThreadMemory memory;
    const fl_arr_f64 row = nemi_fdg_ar_shot(given(j.dump(-1)));
    Numbers n{row.ptr, row.ptr + row.len};
    return row.len > 1 ? frame(n) : ArFrame{};
}

void ArRecorder::add(const ArFrame& f) { frames_.push_back(frameText(f)); }

std::string ArRecorder::json() const {
    const ThreadMemory memory;
    rows::fc::GivenTexts list(frames_);
    return rows::fc::text(nemi_fdg_ar_film_text(list));
}

} // namespace nemi::xr
