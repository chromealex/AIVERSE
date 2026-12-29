#include "GameWater.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::game::water {

namespace {

std::vector<render::float3> line(const Body& B) {
    std::vector<render::float3> out;
    for (auto& p : B.points) out.push_back({p[0], p[1], p[2]});
    return out;
}
fledge::BankSea sea(const Body& B) {
    using Sea = fledge::BankSea;
    if (B.kind != Kind::Sea) return Sea::No;
    return B.side == "south" ? Sea::South : B.side == "north" ? Sea::North : B.side == "east" ? Sea::East : Sea::West;
}

} // namespace

const char* kindName(Kind k) { return k == Kind::Strait ? "strait" : k == Kind::Sea ? "sea" : "river"; }
const char* shoreKindName(ShoreKind k) {
    switch (k) { case ShoreKind::Cliff: return "cliff"; case ShoreKind::Beach: return "beach"; case ShoreKind::Natural: return "natural"; default: return "embankment"; }
}

int ShoreTypes::find(const std::string& id) const {
    for (size_t i = 0; i < list.size(); ++i) if (list[i].id == id) return int(i);
    return -1;
}
int ShoreTypes::defaultOf(ShoreKind k) const {
    for (size_t i = 0; i < list.size(); ++i) if (list[i].kind == k) return int(i);
    return -1;
}

int Network::index(int id) const {
    for (size_t i = 0; i < bodies.size(); ++i) if (bodies[i].id == id) return int(i);
    return -1;
}

Geometry buildGeometry(const Network& n, int w, int h, float cm) {
    Geometry g;
    for (size_t bi = 0; bi < n.bodies.size(); ++bi) {
        const Body& B = n.bodies[bi];
        auto made = fledge::waterBanks(line(B), sea(B), {w, h, cm});
        if (made.empty()) g.issues.push_back("water body " + std::to_string(B.id) + ": too short");
        for (size_t k = 0; k < made.size(); ++k) {
            if (made[k].points.size() < 2) continue;
            Bank bank;
            bank.body = int(bi);
            bank.side = B.kind != Kind::Sea && k == 0 ? -1 : 1;
            bank.length = made[k].points.back().s;
            bank.openStart = made[k].first;
            bank.openEnd = made[k].last;
            bank.pts = std::move(made[k].points);
            g.banks.push_back(std::move(bank));
        }
    }
    return g;
}

const Bank* findBank(const Geometry& g, int bi, int side) {
    for (auto& b : g.banks) if (b.body == bi && b.side == side) return &b;
    return nullptr;
}

int shoreAt(const Network& n, const ShoreTypes& T, int bi, int side, float s) {
    if (bi < 0 || size_t(bi) >= n.bodies.size()) return -1;
    for (auto& g : n.bodies[size_t(bi)].shores) if (g.side == side && s >= g.from && s < g.to) return T.find(g.type);
    return -1;
}

std::vector<uint8_t> waterCells(const Network& n, const Geometry&, int w, int h, float cm) {
    std::vector<uint8_t> out(size_t(w) * size_t(h), 0);
    for (auto& B : n.bodies) fledge::waterCellsUnder(line(B), sea(B), {w, h, cm}, out);
    return out;
}

void markOpen(Geometry& g, const std::vector<uint8_t>& wet, int w, int h) {
    for (auto& b : g.banks) fledge::openBanks(b.pts, wet, w, h);
}

namespace {
fledge::BankLook sizes(const ShoreType& t) {
    fledge::BankLook r;
    r.wallHigh = t.wallHeight; r.parapetHigh = t.parapetHeight; r.posts = t.postSpacing; r.promenade = t.promenade; r.stairs = t.stairs;
    r.highMin = t.heightMin; r.highMax = t.heightMax; r.slopeMin = t.slopeMin; r.slopeMax = t.slopeMax; r.top = t.top;
    r.wideMin = t.widthMin; r.wideMax = t.widthMax;
    r.kind = fledge::BankKind(t.kind);
    return r;
}
} // namespace

fledge::BankLook shoreLook(const ShoreType& t) {
    fledge::BankLook r = sizes(t);
    r.parapet = t.parapet == "railing" ? 1 : t.parapet == "stone" ? 2 : 0;
    r.wall = fledge::shoreMaterial(t.wallSurface); r.paving = fledge::shoreMaterial(t.promenadeSurface);
    r.rock = fledge::shoreMaterial(t.rockSurface); r.grass = fledge::shoreMaterial(t.topSurface); r.sand = fledge::shoreMaterial(t.sandSurface);
    r.rubble = t.rubble; r.foam = t.foam; r.surf = t.surf;
    return r;
}

float cliffHeight(const ShoreType& t, int body, int side, float s, float from, float to, bool taperStart, bool taperEnd) {
    return fledge::bankCliff(sizes(t), body, side, s, from, to, taperStart, taperEnd);
}
float beachWidth(const ShoreType& t, int body, int side, float s) { return fledge::bankBeach(sizes(t), body, side, s); }
float footprintCells(const ShoreType& t, float cm) { return fledge::bankFootprint(sizes(t), cm); }

void classify(Network& n, const Geometry& g, const ShoreTypes& T, const std::function<bool(int, int)>& built, int w, int h) {
    for (size_t bi = 0; bi < n.bodies.size(); ++bi) {
        Body& B = n.bodies[bi];
        if (!B.autoShores) continue;
        std::erase_if(B.shores, [](const Segment& s) { return s.generated; });
        std::vector<Segment> made;
        for (int side : {-1, 1}) {
            const Bank* bank = findBank(g, int(bi), side);
            if (!bank || bank->length < 1) continue;
            std::vector<fledge::BankSpan> drawn;
            for (auto& s : B.shores) if (s.side == side) drawn.push_back({s.from, s.to, 0});
            const fledge::BankAuto how{B.kind == Kind::River, B.kind == Kind::Sea, bank->openStart, bank->openEnd, B.id, side, T.defaultOf(ShoreKind::Embankment),
                                       T.defaultOf(ShoreKind::Cliff), T.defaultOf(ShoreKind::Beach), T.defaultOf(ShoreKind::Natural)};
            for (auto& s : fledge::autoShores(bank->pts, built, {w, h, T.cellMeters}, how, drawn))
                made.push_back({side, s.from, s.to, T.list[size_t(s.kind)].id, true});
        }
        B.shores.insert(B.shores.end(), made.begin(), made.end());
        std::sort(B.shores.begin(), B.shores.end(), [](const Segment& a, const Segment& b) { return a.side != b.side ? a.side < b.side : a.from < b.from; });
    }
}

std::vector<uint8_t> cliffCells(const Network& n, const Geometry& g, const ShoreTypes& T, int w, int h) {
    std::vector<uint8_t> out(size_t(w) * size_t(h), 0);
    for (auto& bank : g.banks) {
        const Body& B = n.bodies[size_t(bank.body)];
        for (auto& seg : B.shores) {
            const int ti = seg.side == bank.side ? T.find(seg.type) : -1;
            if (ti < 0 || T.list[size_t(ti)].kind != ShoreKind::Cliff) continue;
            fledge::cellsUnderCliff(bank.pts, sizes(T.list[size_t(ti)]), B.id, bank.side, seg.from, seg.to, {w, h, T.cellMeters}, out);
        }
    }
    return out;
}

} // namespace nemi::game::water
