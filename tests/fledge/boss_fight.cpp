// The fight with a boss: every line and the check of random rules, settings and seeds.
#include <nemilib/mechanics/EncounterScenario.h>
#include "engine/core/Hash.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
using namespace nemi;
using namespace nemi::lib::mechanics;
static std::mt19937_64 g;
static int64_t in(int64_t a,int64_t b){return a+int64_t(g()%uint64_t(b-a+1));}
static bool one(int n){return in(1,n)==1;}
static Real milli(int64_t a,int64_t b){return Real::fromRatio(in(a,b),1000);}
static EncounterData rules(){
    EncounterData d;const int statuses=int(in(0,5));
    for(int i=1;i<=statuses;++i){
        StatusEffectDef s;s.id=i;s.kind=StatusKind(in(0,3));s.duration=uint32_t(in(1,60));s.tickInterval=uint32_t(in(1,20));s.maxStacks=uint32_t(in(1,4));
        s.speedMilli=in(0,1000);s.damagePerTick=s.kind==StatusKind::Burn?in(0,20):0;s.stacking=StatusStacking(in(0,2));if(one(150))s.duration=0;d.statuses[i]=s;
    }
    const int attacks=int(in(1,8));
    for(int i=1;i<=attacks;++i){
        TelegraphDef a;a.id=i;a.area.shape=AreaShape(in(0,3));a.area.radius=milli(1500,9000);
        a.area.inner=a.area.shape==AreaShape::Ring?a.area.radius*Real::fromRatio(in(0,900),1000):Real{};
        a.area.halfAngle=milli(30,500);a.area.length=milli(2000,14000);a.area.halfWidth=milli(300,2500);
        a.anchor=AreaAnchor(in(0,1));if(one(2)){a.offset.x=milli(-3000,3000);a.offset.y=milli(-3000,3000);}
        a.windup=uint32_t(in(0,40));a.active=uint32_t(in(1,20));a.recovery=uint32_t(in(0,40));a.interval=one(2)?0:uint32_t(in(1,a.active));a.cooldown=uint32_t(in(0,150));
        a.damage=in(0,90);a.damageMin=in(0,a.damage);a.falloff=one(2);a.oncePerTarget=!one(3);a.trackAim=one(2);a.sweep=a.area.shape==AreaShape::Line&&one(2);
        a.cancelOnSourceDeath=one(2);a.friendlyFire=one(2);if(one(2)){a.minRange=milli(0,5000);a.maxRange=a.minRange+milli(0,9000);}
        const int own=int(in(0,3));for(int k=0;k<own;++k)a.statuses.push_back(in(1,6));if(one(300))a.active=0;d.attacks[i]=a;
    }
    for(int b=1;b<=2;++b){
        BossDef x;x.id=b;const int phases=int(in(1,4));
        for(int p=0;p<phases;++p){
            BossPhaseDef q;q.id=p+1;q.hpBelowMilli=p?in(100,999):1000;q.damageMilli=in(500,2000);q.speedMilli=in(0,2500);q.cooldownMilli=in(300,1500);q.afterTicks=p&&one(3)?uint32_t(in(50,1500)):0;
            q.globalCooldown=uint32_t(in(0,40));q.transitionTicks=uint32_t(in(0,40));q.mode=PatternMode(in(0,2));
            const int pattern=int(in(0,5));
            for(int k=0;k<pattern;++k){BossPatternEntry e;e.attack=in(1,attacks);e.alternate=one(3)?in(1,attacks):0;if(one(2)){e.minRange=milli(0,4000);e.maxRange=e.minRange+milli(0,12000);}e.weight=uint32_t(in(1,9));q.pattern.push_back(e);}
            const int waves=int(in(0,3));
            for(int k=0;k<waves;++k){AddWaveDef w;w.unit=in(1,100);w.count=uint32_t(in(1,5));w.maxAlive=one(2)?uint32_t(in(1,8)):0;w.every=one(2)?uint32_t(in(40,400)):0;w.minRadius=milli(0,4000);w.maxRadius=w.minRadius+milli(0,6000);q.adds.push_back(w);}
            x.phases.push_back(q);
        }
        x.enrage.afterTicks=one(2)?uint32_t(in(100,2000)):0;x.enrage.hpBelowMilli=one(2)?in(1,500):0;x.enrage.damageMilli=in(1000,2000);x.enrage.speedMilli=in(500,2000);x.enrage.cooldownMilli=in(300,1000);
        d.bosses[b]=x;
    }
    auto& m=d.mob;m.aggroRange=milli(3000,30000);m.loseRange=m.aggroRange+milli(0,8000);m.stopDistance=milli(300,3000);m.wander=one(2);m.wanderDelay=uint32_t(in(0,30));m.leashRadius=one(4)?milli(3000,9000):Real{};
    if(one(3)){m.fleeBelowMilli=in(1,800);m.fleeRecoverMilli=in(m.fleeBelowMilli,1000);}m.maxNeighbours=uint32_t(in(0,10));m.correctionMilli=in(0,1000);
    return d;
}
static ScenarioConfig settings(const EncounterData& d){
    ScenarioConfig c;c.boss=one(3)?0:in(1,2);if(one(60))c.boss=9;c.maxTicks=uint32_t(in(0,900));c.reaction=uint32_t(in(0,12));c.heroAttackEvery=uint32_t(in(0,15));
    c.heroHp=in(200,20000);c.heroDamage=in(5,80);c.bossMaxHp=in(200,6000);c.addHp=in(1,150);c.addAttack=one(3)?0:in(1,int64_t(d.attacks.size()));if(one(60))c.addAttack=99;
    c.heroSpeed=milli(50,500);c.heroRadius=milli(0,900);c.heroRange=milli(3000,16000);c.heroIdeal=milli(1000,9000);c.bossSpeed=milli(0,400);c.bossReach=milli(500,5000);c.addSpeed=milli(0,400);c.addRadius=milli(100,900);c.log=!one(5);
    return c;
}
static void add(Hasher& h,const ScenarioReport& r){
    h.u32(uint32_t(r.bossDefeated|r.heroDefeated<<1|r.timedOut<<2|r.enraged<<3));
    for(auto v:{r.ticks,r.phases,r.attacks,r.strikes,r.heroHits,r.dodged,r.addsSpawned,r.addsKilled,r.statusesApplied,r.burnTicks})h.u32(v);
    h.i64(r.heroHp);h.i64(r.bossHp);h.u64(r.hash);for(const auto& s:r.log)h.str(s);
}
int main(int argc, char** argv) {
    // Digests of the C++ that this replaced; `p SEED N` prints a line for each fight instead.
    const bool print = argc > 1;
    const uint64_t wanted[2] = {0x5fe176543b91d4b2, 0x35721def0f7afa28};
    const int many = argc > 3 ? std::atoi(argv[3]) : 200;
    g.seed(argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1);
    Hasher all;
    for (int i = 0; i < many; ++i) {
        const auto d = rules();
        const auto c = settings(d);
        const uint64_t seed = g();
        const auto r = runBossScenario(d, c, seed);
        Hasher h;
        add(h, r);
        all.u64(h.value());
        if (print) std::printf("%d %016llx t%u a%u h%u d%u hero %lld boss %lld\n", i, (unsigned long long)h.value(), r.ticks, r.attacks, r.heroHits, r.dodged, (long long)r.heroHp, (long long)r.bossHp);
    }
    if (print) return 0;
    const bool good = all.value() == wanted[kDeterministicSimulation ? 0 : 1];
    std::printf(good ? "boss_fight ok\n" : "boss_fight FAILED %016llx\n", (unsigned long long)all.value());
    return good ? 0 : 1;
}
