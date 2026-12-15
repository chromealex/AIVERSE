#include "engine/fluid/LiquaFlip.h"
#include "engine/fluid/LiquaInstall.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>

using namespace aiverse;
using namespace aiverse::fluid;

template<class S> static BasicLiquaSolver<S> dam() {
    BasicLiquaSolver<S> s;
    BasicLiquaParams<S> p;
    p.h = S::fromRatio(1,8);
    p.boxHi = {S::fromRatio(7,8), S::fromRatio(5,8), S::fromRatio(3,8)};
    AIVERSE_TEST_CHECK(s.configure(p));
    AIVERSE_TEST_CHECK(s.fillBox({}, {S::fromRatio(3,8),S::fromRatio(4,8),S::fromRatio(3,8)}) == 288);
    return s;
}

template<class S> static void reference() {
    auto s = dam<S>();
    const auto original = s.hash();
    FlipWork<S> work;
    AIVERSE_TEST_CHECK(!flipStep(s,work,0) && !flipStep(s,work,65) && original == s.hash());
    auto invalid = s;
    invalid.mutableVelocities().pop_back();
    AIVERSE_TEST_CHECK(!flipStep(invalid,work));
    auto params = s.params();
    params.particleRadius = {};
    invalid = s;
    AIVERSE_TEST_CHECK(invalid.configure(params) && !flipStep(invalid,work));
    params = s.params();
    params.boxHi.x = S::fromRatio(15,16);
    AIVERSE_TEST_CHECK(invalid.configure(params) && !flipStep(invalid,work));
    AIVERSE_TEST_CHECK(flipStep(s,work));
    const auto& g = work.grid;
    const auto gravity = flipAxes(s.constants().gravityDt);
    double before = 0, after = 0;
    for (uint32_t i=0; i<g.count; ++i) {
        if (!work.cells[i].fluid) continue;
        S initial{}, final{};
        for (uint32_t a=0; a<3; ++a) {
            auto face = [&](uint32_t k, int sign) {
                initial += (work.cells[k].face[a]+gravity[a])*S::fromInt(sign);
                final += (work.cells[k].face[a]+flip_detail::change(work,k,a,gravity[a]))*S::fromInt(sign);
            };
            if (g.coord(i,a)+1 < g.size[a]) face(i,1);
            if (g.coord(i,a)) face(i-g.stride[a],-1);
        }
        before += initial.toDouble()*initial.toDouble();
        after += final.toDouble()*final.toDouble();
    }
    AIVERSE_TEST_CHECK(before > 0 && after < before*0.1);
    for (int t=1; t<60; ++t) AIVERSE_TEST_CHECK(flipStep(s,work));
    AIVERSE_TEST_CHECK(s.size() == 288 && original != s.hash());
    S front{};
    for (const auto& pos : s.positions()) {
        auto axes = flipAxes(pos);
        for (uint32_t a=0; a<3; ++a)
            AIVERSE_TEST_CHECK(axes[a] >= flipAxes(s.constants().lo)[a] && axes[a] <= flipAxes(s.constants().hi)[a]);
        front = std::max(front,pos.x);
    }
    AIVERSE_TEST_CHECK(front > S::fromInt(4));
    std::printf("FLIP %s: divergence squared %.7g -> %.7g, 60 steps, 288 particles, front %.3f\n",
        std::is_same_v<S,Fixed> ? "Fixed" : "FloatReal",before,after,front.toDouble());
}

struct Host final : GameModule {
    FlipWork<Real> work;
    Entity id;
    std::string name() const override { return "flip"; }
    void setup(Simulation& s, const Json&, const Json&) override {
        install(s,[this]{ return flipSubstep(work); });
        LiquaVolume v;
        v.solver = dam<Real>();
        id = s.world().create();
        s.world().add<LiquaVolume>(id,std::move(v));
    }
    void applyCommand(Simulation&, const Command&) override {}
    void hashState(Simulation&, Hasher&) override {}
    int result(Simulation&) override { return 0; }
    bool serializeState(Simulation&, Archive& a) override { return a.ok(); }
};
int main() {
    reference<Fixed>();
    reference<FloatReal>();
    Simulation a(SimConfig{}, std::make_unique<Host>()), b(SimConfig{}, std::make_unique<Host>());
    a.setup(Json::object(),Json::object());
    b.setup(Json::object(),Json::object());
    a.step();
    auto& host = static_cast<Host&>(a.module());
    AIVERSE_TEST_CHECK(!host.work.pressure.empty());
    AIVERSE_TEST_CHECK(b.deserialize(a.serialize()));
    for (int t=0; t<8; ++t) {
        a.step(); b.step();
        AIVERSE_TEST_CHECK(a.checksum() == b.checksum());
    }
    auto s = dam<Real>();
    const auto old = s.hash();
    auto params = s.params();
    params.materials[1] = liquaPreset<Real>(LiquaPreset::Lava);
    auto test = s;
    AIVERSE_TEST_CHECK(test.configure(params));
    const auto prior = test.hash();
    AIVERSE_TEST_CHECK(!flipSubstep(host.work)(host.id,test,2,[&](uint32_t t){
        if (t) AIVERSE_TEST_CHECK(test.addParticle({}, {}, 1));
    }));
    AIVERSE_TEST_CHECK(test.removeParticle(288) && test.hash() == prior && s.hash() == old);
    std::puts("liqua flip ECS: persistent volume, continuation and refused batch rollback PASS");
}
