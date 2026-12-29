// Scenes of rigid bodies over body_scene_file.fdg: World and Scene from random and spoiled files, moved for some ticks; and meshes that fly into each
// other and change their shape over mesh_sweep.fdg; and what a scene lets in, over body_rules.fdg. The digests come from the C++ that these took the place of.
#include "engine/core/Hash.h"
#include "engine/physics/Character.h"
#include "engine/physics/Scene.h"
#include "engine/physics/World.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>

using namespace nemi;

namespace {

uint64_t state;
uint64_t sum;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
Json num(int64_t low, int64_t high) { return Json::number(double(pick(low, high)) / 1000, 3); }   // thousandths
float part_num(int64_t low, int64_t high) { return float(pick(low, high)) / 1000; }
void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v))); }
void add(const std::string& s) {
    for (char c : s) add(uint64_t(uint8_t(c)));
    add(uint64_t(s.size()) << 32);
}

Json three(int64_t low, int64_t high) {
    Json a = Json::array();
    for (int i = 0; i < 3; ++i) a.push(num(low, high));
    return a;
}
Json two(int64_t low, int64_t high) {
    Json a = Json::array();
    a.push(num(low, 0));
    a.push(num(1, high));
    return a;
}
Json strange() {
    switch (pick(0, 9)) {
    case 0: return Json();
    case 1: return Json::fromBool(once(2));
    case 2: return Json::string("odd");
    case 3: return Json::array();
    case 4: return Json::object();
    case 5: return Json::number(-2.0, 3);
    case 6: return Json::number(1e9, 3);
    case 7: return Json::number(2.5, 3);
    case 8: return three(-1000, 1000);
    default: return num(-3000, 3000);
    }
}
Json broken(const Json& j, int64_t seldom) {
    if (once(seldom)) return strange();
    if (j.isArray()) {
        Json a = Json::array();
        for (const Json& v : j.items()) if (!once(seldom)) a.push(broken(v, seldom));
        return a;
    }
    if (j.isObject()) {
        Json o = Json::object();
        for (const auto& [k, v] : j.members()) if (!once(seldom)) o.set(k, broken(v, seldom));
        return o;
    }
    return j;
}

template <class F> void maybe(Json& to, const char* key, int64_t in, F&& value) {
    if (once(in)) to.set(key, value());
}
Json truth() { return Json::fromBool(once(2)); }
Json word(const char* s) { return Json::string(s); }

Json body(int i, bool meshes) {
    Json b = Json::object();
    b.set("id", Json::string("b" + std::to_string(i)));
    const int64_t shape = pick(0, meshes ? 4 : 3);
    static const char* const shapes[] = {"box", "box", "sphere", "capsule", "mesh"};
    const bool mesh = shape == 4;
    if (shape > 0) b.set("shape", word(shapes[shape]));
    static const char* const motions[] = {"static", "dynamic", "kinematic"};
    if (mesh) b.set("motion", word(motions[pick(0, 1)]));
    else maybe(b, "motion", 2, [] { return word(motions[pick(0, 2)]); });
    Json at = Json::array();
    at.push(num(-9000, 9000));
    at.push(num(0, 9000));
    at.push(num(-9000, 9000));
    b.set("position", at);
    maybe(b, "velocity", 3, [] { return three(-5000, 5000); });
    maybe(b, "angularVelocity", 3, [] { return three(-5000, 5000); });
    maybe(b, "linearDamping", 4, [] { return num(0, 2000); });
    maybe(b, "angularDamping", 4, [] { return num(0, 2000); });
    maybe(b, "sleep", 4, truth);
    maybe(b, "bullet", mesh ? 9 : 4, truth);
    maybe(b, "sensor", 8, truth);
    maybe(b, "axis", 3, [] { return three(-1000, 1000); });
    maybe(b, "angle", 2, [] { return num(-3000, 3000); });
    maybe(b, "color", 4, [] { return three(0, 1000); });
    maybe(b, "density", 4, [] { return num(10, 5000000); });
    maybe(b, "friction", 4, [] { return num(0, 2000); });
    maybe(b, "restitution", 4, [] { return num(0, 1000); });
    maybe(b, "collisionGroup", 6, [] { return Json::number(pick(-3, 3)); });
    maybe(b, "userData", 6, [] { return Json::number(pick(0, 90000)); });
    maybe(b, "hitEvents", 6, truth);
    maybe(b, "sound", 6, [] { return word("clang"); });
    maybe(b, "size", 2, [] { return three(20, 3000); });
    maybe(b, "radius", 2, [] { return num(10, 2000); });
    maybe(b, "halfHeight", 2, [] { return num(10, 2000); });
    if (!mesh) return b;
    Json points = Json::array(), corners = Json::array();
    for (int k = 0; k < 4; ++k) {
        Json p = Json::array();
        for (int c = 0; c < 3; ++c) p.push(Json::number(k == c + 1 ? 1.5 : 0.0, 3));
        points.push(p);
    }
    for (int c : {0, 2, 1, 0, 1, 3, 0, 3, 2, 1, 2, 3}) corners.push(Json::number(int64_t(c)));
    b.set("vertices", points);
    b.set("indices", corners);
    if (!once(6)) b.set("meshMass", num(500, 5000));
    if (!once(6)) b.set("meshInertia", num(100, 2000));
    maybe(b, "meshPairs", 2, truth);
    maybe(b, "meshCCD", 2, truth);
    static const char* const ends[] = {"hold", "stop", "continue", "none"};
    maybe(b, "meshImpactPolicy", 3, [] { return word(ends[pick(0, 20) == 0 ? 3 : pick(0, 2)]); });
    maybe(b, "meshImpactLimit", 3, [] { return Json::number(once(20) ? int64_t(300) : pick(1, 256)); });
    return b;
}

Json joint(int bodies) {
    static const char* const kinds[] = {"distance", "hinge", "slider", "ball", "fixed"};
    Json j = Json::object();
    const int64_t a = pick(0, bodies - 1), b = once(12) ? a : (a + 1) % bodies;
    j.set("a", Json::string("b" + std::to_string(a)));
    j.set("b", Json::string("b" + std::to_string(b)));
    const int64_t kind = pick(0, 4);
    if (kind > 0 || once(2)) j.set("kind", word(kinds[kind]));
    maybe(j, "anchorA", 2, [] { return three(-1000, 1000); });
    maybe(j, "anchorB", 2, [] { return three(-1000, 1000); });
    maybe(j, "pivot", 2, [] { return three(-3000, 3000); });
    maybe(j, "axis", 2, [] {
        if (!once(4)) return three(-1000, 1000);
        Json way = Json::array();   // against the axis of a joint of its own
        const bool x = once(2);
        way.push(Json::number(x ? -1.0 : 0.0, 1));
        way.push(Json::number(0.0, 1));
        way.push(Json::number(x ? 0.0 : -1.0, 1));
        return way;
    });
    maybe(j, "value", 2, [] { return num(-1500, 1500); });
    maybe(j, "length", 2, [] { return num(10, 4000); });
    maybe(j, "collide", 3, truth);
    maybe(j, "limits", 2, [] { return two(-3000, 3000); });
    maybe(j, "cone", 2, [] { return num(0, 3000); });
    maybe(j, "twist", 2, [] { return two(-3000, 3000); });
    maybe(j, "motor", 3, [] {
        Json m = Json::object();
        maybe(m, "speed", 2, [] { return num(-5000, 5000); });
        maybe(m, "maxTorque", 2, [] { return num(0, 90000); });
        maybe(m, "maxForce", 2, [] { return num(0, 90000); });
        return m;
    });
    maybe(j, "spring", 3, [] {
        Json s = Json::object();
        maybe(s, "hertz", 2, [] { return num(0, 9000); });
        maybe(s, "damping", 2, [] { return num(0, 2000); });
        maybe(s, "target", 2, [] { return num(-3000, 3000); });
        return s;
    });
    return j;
}

Json scene(bool meshes) {
    Json s = Json::object();
    maybe(s, "tickRate", 4, [] { return Json::number(pick(10, 240)); });
    maybe(s, "substeps", 4, [] { return Json::number(pick(1, 8)); });
    maybe(s, "gravity", 4, [] { return three(-10000, 10000); });
    maybe(s, "maxBodies", 20, [] { return Json::number(pick(1, 9)); });
    Json bodies = Json::array(), joints = Json::array();
    const int n = int(pick(2, 7));
    for (int i = 0; i < n; ++i) bodies.push(body(once(60) ? 0 : i, meshes));
    for (int64_t k = pick(0, 4); k > 0; --k) joints.push(joint(n));
    s.set("bodies", bodies);
    if (!once(9)) s.set("joints", joints);
    if (once(2)) return s;
    return broken(s, once(3) ? 60 : 400);
}

}
static FILE*S,*O;
static uint32_t bits(float f){return std::bit_cast<uint32_t>(f);}
static void of(float f){if(f!=f)fprintf(O," nan");else fprintf(O," %u",bits(f));}
static void ov(b3Vec3 v){of(v.x);of(v.y);of(v.z);}
static float fl(float a,float b){return a+(b-a)*float(pick(0,100000))/100000.f;}
static void sf(float f){fprintf(S," %u",bits(f));}
int main(int c,char**a){using namespace physics;int cases=atoi(a[1]);int seed=c>3?atoi(a[3]):1;std::string b=a[2];S=fopen((b+".script").c_str(),"w");O=fopen((b+".old").c_str(),"w");
for(int n=0;n<cases;++n){state=seed*1000003ull+n;const Json made=Json::parse(scene(n%2).dump());
 std::string js=made.dump();std::erase(js,'\n');fprintf(S,"new %d\nJ %s\n",n,js.c_str());fprintf(O,"new %d\n",n);
 if(n%2==0){std::unique_ptr<physics::World> w;std::string why;try{w=std::make_unique<physics::World>(made);}catch(const std::exception&e){why=e.what();}
  fprintf(S,"world\n");fprintf(O,"world %d %s\n",w!=nullptr,why.c_str());if(!w)continue;
  std::string kept;int64_t ops=pick(5,40);
  for(int64_t i=0;i<ops;++i){int64_t k=pick(0,9);
   if(k<6){int64_t m=pick(1,8);fprintf(S,"step %d\n",int(m));fprintf(O,"step");for(int q=0;q<m;++q){w->step();fprintf(O," %llu",(unsigned long long)w->trajectoryHash());}
     for(size_t j=0;j<w->joints().size();++j)of(w->jointValue(j));fprintf(O,"\n");}
   else if(k==6){int64_t m=pick(0,8);b3Vec3 v{fl(-900,900),fl(-900,900),fl(-900,900)};fprintf(S,"hit %d",int(m));sf(v.x);sf(v.y);sf(v.z);fprintf(S,"\n");fprintf(O,"hit %d\n",w->impulse("b"+std::to_string(m),v));}
   else if(k==7){kept=w->save();fprintf(S,"save\n");fprintf(O,"save\n");}
   else if(k==8&&!kept.empty()){std::string e;bool ok=w->restore(kept,&e);fprintf(S,"restore\n");fprintf(O,"restore %d %s %llu %llu\n",ok,e.c_str(),(unsigned long long)w->tick(),(unsigned long long)w->trajectoryHash());}
  }
 }else{bool still=pick(1,4)==1;std::unique_ptr<Scene> s;std::string why;fprintf(S,"scene %d\n",still);
  try{s=Scene::fromJson(made,still?Scene::Load::StaticOnly:Scene::Load::All);}catch(const std::exception&e){why=e.what();}
  fprintf(O,"scene %d %s\n",s!=nullptr,why.c_str());if(!s)continue;
  fprintf(S,"more\n");std::string w2;try{s->load(made);}catch(const std::exception&e){w2=e.what();}fprintf(O,"more %zu %s\n",s->bodyCount(),w2.c_str());
  int t=int(pick(3,60));fprintf(S,"run %d\n",t);for(int q=0;q<t;++q){s->step();fprintf(O,"run %zu %zu",s->contactBegins().size(),s->meshImpacts().size());
   for(int j=0;j<8;++j){auto h=s->find("b"+std::to_string(j));fprintf(O," %u",h);if(!s->valid(h))continue;ov(s->position(h));ov(s->linearVelocity(h));ov(s->angularVelocity(h));fprintf(O," %u %d",s->userData(h),s->awake(h));}fprintf(O,"\n");}
 }
}fclose(S);fclose(O);}
