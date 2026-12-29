#include "engine/animation/fledge/FaceControls.h"
#include "engine/data/fledge/FileBytes.h"

#include <stdexcept>

namespace nemi::fledge {
using namespace detail;

FaceControls::FaceControls(const Json& file) {
    paper_.add(file);
    const ThreadMemory memory;
    bool fine = false;
    std::string error;
    if (!worked(fine, error, [&](auto* to) { return nemi_fdg_face_rig_head(PAPER(paper_), to); })) throw std::invalid_argument(error);
}

std::vector<FaceControl> FaceControls::read(const std::vector<std::string>& nodes, const std::vector<std::vector<std::string>>& names, const std::vector<int>& channels,
                                            const std::vector<std::string>& usable) const {
    std::vector<int> first{0};
    GivenTexts all;
    for (const auto& list : names) {
        for (const std::string& s : list) all.list.push_back(given(s));
        first.push_back(int(all.list.size()));
    }
    const ThreadMemory memory;
    fl_arr_u8 bytes{};
    std::string error;
    if (!worked(bytes, error, [&](auto* to) {
            return nemi_fdg_face_rig_controls(PAPER(paper_), GivenTexts(nodes), all, items(std::span(first)), items(std::span(channels)), GivenTexts(usable), to);
        }))
        throw std::invalid_argument(error);
    Reading r(bytes);
    std::vector<FaceControl> out(r.count());
    for (FaceControl& c : out) {
        c.parameter = r.word();
        c.part = r.word();
        c.shape = r.word();
        r.number(c.node);
        r.number(c.channel);
        for (float* x : {&c.rule.gain, &c.rule.bias, &c.rule.half}) r.number(*x);
        c.rule.adds = r.flag();
    }
    return out;
}

} // namespace nemi::fledge
