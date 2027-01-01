constexpr float kDeg = 3.14159265358979f / 180.0f;
// Keep one appearance of each initial model. Remaining material/body variants are appended later.
std::vector<size_t> initialModelChoices(const Json& view) {
    const auto& choices = view["model"].items();
    const auto limit = view["streaming"].getInt("initialModels", 0);
    std::vector<size_t> result;
    std::vector<std::string> paths;
    for (size_t i = 0; i < choices.size(); ++i) {
        const auto path = choices[i].isString() ? choices[i].str() : choices[i].getStr("file");
        if (limit > 0) {
            if (paths.size() >= size_t(limit) || std::find(paths.begin(), paths.end(), path) != paths.end()) continue;
            paths.push_back(path);
        }
        result.push_back(i);
    }
    return result;
}

float num(const Json& j, float def) { return j.isNumber() ? float(j.toDouble(def)) : def; }
float3 vec3(const Json& j, float3 def) {
    return j.size() >= 3 ? float3{num(j[0], def.x), num(j[1], def.y), num(j[2], def.z)} : def;
}
std::string lower(std::string s) {
    for (auto& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
float srgb(float c) { return c * c; } // the engine's ~sRGB -> linear convention (lit shader squares colours)

uint32_t stateBit(const std::string& n) {
    if (n == "idle") return kProcIdle;
    if (n == "moving" || n == "move") return kProcMoving;
    if (n == "attacking" || n == "attack") return kProcAttacking;
    if (n == "gathering" || n == "gather") return kProcGathering;
    if (n == "building" || n == "build") return kProcBuilding;
    if (n == "carrying" || n == "carry") return kProcCarrying;
    if (n == "constructing" || n == "construct") return kProcConstructing;
    if (n == "producing" || n == "produce" || n == "work") return kProcProducing;
    if (n == "dead" || n == "die") return kProcDead;
    if (n == "air" || n == "flying") return kProcAir;
    return 0;
}
int eventIndex(const std::string& n) {
    if (n == "attack") return kProcEvAttack;
    if (n == "hit") return kProcEvHit;
    if (n == "spawn") return kProcEvSpawn;
    if (n == "death" || n == "die") return kProcEvDeath;
    return kProcEvNone;
}

// clip-name candidates for automatic mapping when a model has no "animations" block
const char* const kAuto[12][6] = {
    {"idle", "stand", "breath", nullptr}, {"walk", "run", "move", "locomotion", nullptr},
    {"attack", "shoot", "fire", "slash", "punch", nullptr}, {"gather", "harvest", "mine", "chop", "work", nullptr},
    {"build", "hammer", "repair", "work", nullptr}, {"carry", nullptr},
    {"death", "die", "dead", nullptr}, {"spawn", "appear", "birth", nullptr},
    {"hit", "hurt", "damage", nullptr}, {"working", "produce", "work", nullptr},
    {"construct", nullptr}, {"cast", "spell", nullptr},
};

// Preset defaults; JSON fields override them.
void preset(ProcAnim& p, const std::string& type, bool& special, std::string& err) {
    special = true;
    if (type == "bob") { p.channel = ProcAnim::Translate; p.axis = {0, 1, 0}; p.amp = 0.05f; p.wave = ProcAnim::Abs; p.by = ProcAnim::ByDistance; p.freq = 1.2f; p.when = kProcMoving; }
    else if (type == "hover") { p.channel = ProcAnim::Translate; p.axis = {0, 1, 0}; p.amp = 0.12f; p.freq = 0.48f; }
    else if (type == "sway") { p.channel = ProcAnim::Rotate; p.axis = {1, 0, 0}; p.amp = 4 * kDeg; p.freq = 0.5f; }
    else if (type == "spin") { p.channel = ProcAnim::Rotate; p.axis = {0, 1, 0}; p.spin = 180 * kDeg; p.amp = 0; }
    else if (type == "wheel") { p.channel = ProcAnim::Rotate; p.axis = {0, 0, 1}; p.by = ProcAnim::ByDistance; p.spin = -1 / 0.2f; p.amp = 0; }
    else if (type == "steer") { p.channel = ProcAnim::Rotate; p.axis = {0, 1, 0}; p.special = ProcAnim::Steer; p.amp = 1; p.limit = 45 * kDeg; }
    // a wheel node follows its suspension spring (V1, rules "driving" types with suspension): node + "wheel" index
    else if (type == "suspension") { p.channel = ProcAnim::Translate; p.axis = {0, 1, 0}; p.special = ProcAnim::Suspension; p.amp = 1; p.randomPhase = false; }
    else if (type == "pulse") { p.channel = ProcAnim::Scale; p.axis = {1, 1, 1}; p.amp = 0.05f; p.freq = 1; }
    else if (type == "recoil") { p.channel = ProcAnim::Translate; p.axis = {-1, 0, 0}; p.amp = 0.15f; p.wave = ProcAnim::Const; p.on = kProcEvAttack; p.attack = 0.02f; p.decay = 12; }
    else if (type == "lunge") { p.channel = ProcAnim::Translate; p.axis = {1, 0, 0}; p.amp = 0.12f; p.wave = ProcAnim::Const; p.on = kProcEvAttack; p.attack = 0.08f; p.decay = 8; }
    else if (type == "shake") { p.channel = ProcAnim::Translate; p.axis = {0, 0, 1}; p.amp = 0.05f; p.freq = 18; p.on = kProcEvHit; p.attack = 0.0f; p.decay = 10; }
    else if (type == "flap") { p.channel = ProcAnim::Rotate; p.axis = {1, 0, 0}; p.amp = 25 * kDeg; p.freq = 3; }
    else if (type == "pop") { p.channel = ProcAnim::Scale; p.axis = {1, 1, 1}; p.amp = -0.35f; p.wave = ProcAnim::Const; p.on = kProcEvSpawn; p.attack = 0; p.decay = 6; p.randomPhase = false; }
    else if (type == "squash") { p.channel = ProcAnim::Scale; p.axis = {0.5f, -1, 0.5f}; p.amp = 0.15f; p.wave = ProcAnim::Const; p.on = kProcEvAttack; p.attack = 0.03f; p.decay = 10; }
    else if (type == "lean") { p.channel = ProcAnim::Rotate; p.axis = {1, 0, 0}; p.special = ProcAnim::Lean; p.amp = 0.12f; p.limit = 15 * kDeg; p.when = kProcMoving; }
    else if (type == "aim") { p.channel = ProcAnim::Rotate; p.axis = {0, 1, 0}; p.special = ProcAnim::Aim; p.limit = 180 * kDeg; p.turnSpeed = 180 * kDeg; }
    else if (type == "aimPitch") { p.channel = ProcAnim::Rotate; p.axis = {0, 0, 1}; p.special = ProcAnim::AimPitch; p.limit = 30 * kDeg; p.turnSpeed = 90 * kDeg; }
    else if (type == "look") { p.channel = ProcAnim::Rotate; p.axis = {0, 1, 0}; p.special = ProcAnim::Aim; p.limit = 70 * kDeg; p.turnSpeed = 240 * kDeg; }
    else if (type == "align") { p.channel = ProcAnim::Rotate; p.special = ProcAnim::Align; p.amp = 1; p.turnSpeed = 8; }
    else if (type == "fall") { p.channel = ProcAnim::Rotate; p.axis = {1, 0, 0}; p.special = ProcAnim::Fall; p.amp = 90 * kDeg; p.on = kProcEvDeath; p.decay = 0.6f; }
    else if (type == "sink") { p.channel = ProcAnim::Translate; p.axis = {0, -1, 0}; p.special = ProcAnim::Fall; p.amp = 0.8f; p.on = kProcEvDeath; p.decay = 2.5f; }
    else if (type == "custom" || type.empty()) special = false;
    else err = "unknown procedural type '" + type + "'";
}

static uint32_t parseWhen(const Json& when, const std::function<void(const std::string&)>& bad) {
    std::vector<std::string> states;
    if (when.isString()) states.push_back(when.str());
    for (const auto& w : when.items()) states.push_back(w.str());
    uint32_t bits = 0;
    for (const auto& st : states) {
        uint32_t b = stateBit(st);
        if (!b) bad(st);
        bits |= b;
    }
    return bits;
}

struct T {
 using TypeLook=GameView::TypeLook; using ModelChoice=GameView::ModelChoice; using ClipSpec=GameView::ClipSpec; using Attachment=GameView::Attachment; using WeaponPose=GameView::WeaponPose;
 using Fx=GameView::Fx; using AdditiveSpec=GameView::AdditiveSpec; using LegIK=GameView::LegIK; using Construction=GameView::Construction;
 enum AnimKind { kAnimIdle, kAnimMove, kAnimAttack, kAnimGather, kAnimBuild, kAnimCarry, kAnimDie, kAnimSpawn, kAnimHit, kAnimWork, kAnimConstruct, kAnimCast, kAnimCount };
 std::vector<std::string> warnings_; const Rules* rules_; std::function<Model*(const std::string&)> load; bool strictAppearanceReload_=false;
 void warn(const UnitType&, const std::string& m){warnings_.push_back(m);}
 Model* loadModelCached(int, const UnitType&, const std::string& p){return load(p);}
const char* animName(int k) {
    static const char* names[kAnimCount] = {"idle", "move", "attack", "gather", "build", "carry", "die", "spawn", "hit", "work", "construct", "cast"};
    return k >= 0 && k < kAnimCount ? names[k] : "?";
}

TypeLook::GroundShadow parseGroundShadow(const Json& gs) {
    TypeLook::GroundShadow S;
    if (!gs.isObject() || !gs["image"].isString()) return S;
    S.image = gs["image"].str();
    S.w = num(gs["size"][0], 1); S.d = num(gs["size"][1], S.w);
    S.ox = num(gs["offset"][0], 0); S.oz = num(gs["offset"][1], 0);
    S.lift = num(gs["lift"], 0.05f);
    const Json& sc = gs["color"];
    auto b = [&](int i, float def) { return uint32_t(std::lround(std::clamp(num(sc[i], def), 0.0f, 1.0f) * 255)); };
    S.rgba = sc.size() >= 3 ? (b(0, 0) << 24) | (b(1, 0) << 16) | (b(2, 0) << 8) | b(3, 1) : 0x0000008cu;
    S.flipU = gs["flip"][0].boolean(false); S.flipV = gs["flip"][1].boolean(false);
    if (!(S.w > 0 && S.d > 0) || !std::isfinite(S.w) || !std::isfinite(S.d)) S.image.clear();
    return S;
}

void configureExtras(int dev, const UnitType& t, const Json& v, ModelChoice& c) {
    const Model& m = *c.model;
    auto bad = [&](const char* what) { return [&, what](const std::string& st) { warn(t, std::string(what) + ": unknown state '" + st + "'"); }; };
    auto node = [&](const Json& j, const char* what) {
        if (!j.isString()) return -1;
        int n = m.findNode(j.str());
        if (n < 0) warn(t, std::string(what) + ": node '" + j.str() + "' not found in " + m.path);
        return n;
    };
    if (v.has("attach")) {c.attach.clear();c.attachmentsComplete=true;}
    for (const auto& aj : v["attach"].items()) { // sockets: weapons, shields, carried cargo, banners
        Attachment at;
        at.model = loadModelCached(dev, t, aj.getStr("model"));
        if (!at.model) {c.attachmentsComplete=false;continue;}
        at.modelGeneration=view::ModelPublicationEpoch::next();
        at.materials = at.model->materials;
        for (auto& mt : at.materials) if (lower(mt.name).find("team") != std::string::npos && mt.team == TeamMode::None) mt.team = TeamMode::Tint;
        at.node = node(aj["node"], "attach");
        at.socketValid=!aj["node"].isString()||aj["node"].str().empty()||at.node>=0;
        at.weapon=aj.getStr("weapon");
        const float3 r = vec3(aj["rotate"], {0, 0, 0}) * kDeg;
        const float sc = num(aj["scale"], 1);
        at.local = mat4::translate(vec3(aj["offset"], {0, 0, 0})) * mat4::rotateY(r.y) * mat4::rotateX(r.x) * mat4::rotateZ(r.z) * mat4::scale({sc, sc, sc});
        at.when = parseWhen(aj["when"], bad("attach"));
        if (aj.has("carry")) {
            std::string res = aj.getStr("carry");
            at.carry = res == "any" || res.empty() ? -1 : -3;
            for (size_t i = 0; i < rules_->resources.size(); ++i) if (rules_->resources[i].id == res) at.carry = int(i);
            if (at.carry == -3) { warn(t, "attach: unknown resource '" + res + "'"); at.carry = -1; }
        }
        c.attach.push_back(std::move(at));
    }
    if(v.has("weaponAnimations")){
        c.weaponPoses.clear();const auto& spec=v["weaponAnimations"];c.weaponMask=m.findNode(spec.getStr("mask","Spine"));
        for(const auto&[name,pose]:spec.members())if(pose.isObject()){
            WeaponPose wp;wp.weapon=name;wp.hold=m.findClip(pose.getStr("hold"));wp.aim=m.findClip(pose.getStr("aim"));wp.attack=m.findClip(pose.getStr("attack"));c.weaponPoses.push_back(wp);
        }
    }
    if(v.has("weaponClipSets")){
        c.weaponClipSets.clear();
        if(!v["weaponClipSets"].isArray())warn(t,"weaponClipSets: expected an array of clip suffixes");
        else for(const auto& suffix:v["weaponClipSets"].items())c.weaponClipSets.push_back(suffix.str());
    }
    if (v.has("muzzle")) {
        const Json& mz = v["muzzle"];
        c.muzzle = node(mz.isObject() ? mz["node"] : mz, "muzzle");
        c.muzzleOffset = vec3(mz["offset"], {0, 0, 0});
    }
    if (v.has("fx")) c.fx.clear();
    for (const auto& fj : v["fx"].items()) { // effect anchors for particles
        Fx f;
        f.effect = fj.getStr("effect");
        if (f.effect.empty()) { warn(t, "fx: missing \"effect\""); continue; }
        f.node = node(fj["node"], "fx");
        f.offset = vec3(fj["offset"], {0, 0, 0});
        f.when = parseWhen(fj["when"], bad("fx"));
        f.hpBelow = num(fj["hpBelow"], 2);
        f.intensity = num(fj["intensity"], 1);
        c.fx.push_back(f);
    }
    if (v.has("additive")) c.additive.clear();
    for (const auto& aj : v["additive"].items()) { // additive clips layered on any action
        AdditiveSpec a;
        a.clip = m.findClip(aj.getStr("clip"));
        if (a.clip < 0) { warn(t, "additive: clip '" + aj.getStr("clip") + "' not found in " + m.path); continue; }
        a.when = parseWhen(aj["when"], bad("additive"));
        a.weight = num(aj["weight"], 1);
        c.additive.push_back(a);
    }
    if (v.has("footIK")) c.legs.clear();
    for (const auto& lj : v["footIK"].items()) { // two-bone legs planted on the terrain
        LegIK l{node(lj["hip"], "footIK"), node(lj["knee"], "footIK"), node(lj["foot"], "footIK")};
        if (l.hip >= 0 && l.knee >= 0 && l.foot >= 0) c.legs.push_back(l);
    }
}

void parseProcedural(const UnitType& t, const Json& list, ModelChoice& c) {
    if (!list.isArray()) { warn(t, "procedural must be an array"); return; }
    for (const auto& j : list.items()) {
        ProcAnim p;
        bool isPreset = false;
        std::string err;
        preset(p, j.getStr("type", "custom"), isPreset, err);
        if (!err.empty()) { warn(t, err + " (bob, hover, sway, spin, wheel, steer, suspension, pulse, recoil, lunge, shake, flap, pop, squash, lean, aim, aimPitch, look, align, fall, sink, custom)"); continue; }
        p.nodeName = j.getStr("node");
        if (j.has("channel")) {
            std::string ch = j.getStr("channel");
            p.channel = ch == "rotate" ? ProcAnim::Rotate : ch == "scale" ? ProcAnim::Scale : ProcAnim::Translate;
        }
        p.axis = vec3(j["axis"], p.axis);
        const float angular = p.channel == ProcAnim::Rotate ? kDeg : 1.0f; // rotations are given in degrees
        if (j.has("amp")) p.amp = num(j["amp"], 0) * angular;
        if (j.has("radius") && num(j["radius"], 0) > 0) p.spin = -1 / num(j["radius"], 1); // wheels: rad per unit travelled
        if (j.has("spin")) p.spin = num(j["spin"], 0) * kDeg;
        std::string wave = j.getStr("wave");
        if (!wave.empty()) {
            p.wave = wave == "abs" ? ProcAnim::Abs : wave == "saw" ? ProcAnim::Saw : wave == "triangle" ? ProcAnim::Triangle
                   : wave == "square" ? ProcAnim::Square : wave == "const" ? ProcAnim::Const : ProcAnim::Sine;
        }
        p.freq = num(j["freq"], p.freq);
        if (j.has("by")) p.by = j.getStr("by") == "distance" ? ProcAnim::ByDistance : ProcAnim::ByTime;
        p.phase = num(j["phase"], p.phase);
        p.randomPhase = j.getBool("randomPhase", p.randomPhase);
        if (j.has("on")) {
            p.on = eventIndex(j.getStr("on"));
            if (p.on < 0) warn(t, "procedural: 'on' must be attack, hit, spawn or death");
        }
        p.attack = num(j["attack"], p.attack);
        p.decay = num(j["decay"], p.decay);
        if (j.has("duration")) p.decay = num(j["duration"], p.decay);
        const Json& when = j["when"];
        std::vector<std::string> states;
        if (when.isString()) states.push_back(when.str());
        for (const auto& w : when.items()) states.push_back(w.str());
        if (!states.empty()) p.when = 0;
        for (const auto& s : states) {
            uint32_t b = stateBit(s);
            if (!b) warn(t, "procedural: unknown state '" + s + "'");
            p.when |= b;
        }
        p.fade = num(j["fade"], p.fade);
        if (j.has("limit")) p.limit = num(j["limit"], 180) * kDeg;
        if (j.has("turnSpeed")) p.turnSpeed = num(j["turnSpeed"], 180) * kDeg;
        p.scaleBySpeed = j.getBool("scaleBySpeed", p.scaleBySpeed);
        p.speedRef = num(j["speedRef"], float(t.speed.toDouble()) > 0 ? float(t.speed.toDouble()) : 1.0f);
        if (j.has("wheel")) p.wheel = int(num(j["wheel"], -1));
        if (p.special == ProcAnim::Suspension && (p.wheel < 0 || p.nodeName.empty())) { warn(t, "procedural suspension: needs \"node\" and \"wheel\" (the vehicle definition's wheel index)"); continue; }
        c.procs.push_back(p);
    }
}

// Light motion for objects whose model has no clip for it, so shapes and static models feel alive.
void defaultProcedural(const UnitType& t, const TypeLook& L, ModelChoice& c) {
    auto add = [&](const char* type, auto&& tweak) {
        ProcAnim p;
        bool sp = false;
        std::string err;
        preset(p, type, sp, err);
        tweak(p);
        c.procs.push_back(p);
    };
    if (t.structure) {
        if (!c.hasClip[kAnimDie]) add("sink", [&](ProcAnim& p) { p.amp = 1.2f; p.decay = L.corpse; });
        return;
    }
    if (L.air) add("hover", [](ProcAnim&) {});
    else {
        if (!c.hasClip[kAnimMove]) add("bob", [](ProcAnim&) {});
        if (!c.hasClip[kAnimDie]) {
            add("fall", [](ProcAnim&) {});
            add("sink", [&](ProcAnim& p) { p.amp = 0.6f; p.decay = L.corpse; });
        }
    }
    if (!c.hasClip[kAnimAttack]) add("lunge", [](ProcAnim&) {});
    if (!c.hasClip[kAnimSpawn]) add("pop", [](ProcAnim&) {});
}

 void clips(const UnitType& t,const Json& v,ModelChoice& c){ Model& m=*c.model;
    // ---- clips
    const Json& anims = v["animations"];
    for (int k = 0; k < kAnimCount; ++k) {
        ClipSpec& cs = c.clips[k];
        cs.loop = !(k == kAnimAttack || k == kAnimDie || k == kAnimSpawn || k == kAnimHit || k == kAnimCast);
        cs.layer = k == kAnimHit ? 2 : k == kAnimCast ? 1 : 0;
        if (k == kAnimMove || k == kAnimCarry) cs.speedRef = float(t.speed.toDouble());
        const Json& a = anims[animName(k)];
        std::vector<std::string> names;
        if (a.isString()) names.push_back(a.str());
        else if (a.isArray()) for (const auto& n : a.items()) names.push_back(n.str());
        else if (a.isObject()) {
            const Json& cl = a["clip"];
            if (cl.isString()) names.push_back(cl.str());
            for (const auto& n : cl.items()) names.push_back(n.str());
            cs.speed = num(a["speed"], cs.speed);
            cs.speedRef = num(a["speedRef"], cs.speedRef);
            cs.fade = num(a["fade"], cs.fade);
            cs.loop = a.getBool("loop", cs.loop);
            if (a.has("mask")) {
                cs.mask = m.findNode(a.getStr("mask"));
                if (cs.mask < 0) warn(t, "animations." + std::string(animName(k)) + ": mask node '" + a.getStr("mask") + "' not found");
                if (k == kAnimAttack) cs.layer = 1;
            }
            const Json& ly = a["layer"];
            if (ly.isString()) cs.layer = ly.str() == "base" ? 0 : ly.str() == "hit" ? 2 : 1;
            else if (ly.isNumber()) cs.layer = std::clamp(int(num(ly, 0)), 0, Animator::kLayers - 1);
            for (const auto& [at, name] : a["events"].members()) { // "events": {"0.35": "hit", "0.1": "step"}
                char* end = nullptr;
                const float tm = std::strtof(at.c_str(), &end);
                if (end == at.c_str()) { warn(t, "animations." + std::string(animName(k)) + ": event time '" + at + "' is not a number"); continue; }
                cs.events.push_back({tm, name.str()});
            }
            for (const auto& bp : a["blend"].items()) { // blend space: [{"clip": "Walk", "speed": 1.5}, {"clip": "Run", "speed": 4}]
                const int ci = m.findClip(bp.getStr("clip"));
                if (ci < 0) { warn(t, "animations." + std::string(animName(k)) + ": blend clip '" + bp.getStr("clip") + "' not found in " + m.path); continue; }
                cs.blend.push_back({ci, num(bp["speed"], 1)});
            }
            std::sort(cs.blend.begin(), cs.blend.end(), [](auto& x, auto& y) { return x.speed < y.speed; });
            if (!cs.blend.empty() && names.empty()) cs.clips.push_back(cs.blend[0].clip);
        }
        for (const auto& n : names) {
            int ci = m.findClip(n);
            if (ci >= 0) { cs.clips.push_back(ci); continue; }
            std::string avail;
            for (auto& cl : m.clips) avail += (avail.empty() ? "" : ", ") + cl.name;
            warn(t, "animations." + std::string(animName(k)) + ": clip '" + n + "' not found in " + m.path + (avail.empty() ? " (no clips)" : " (has: " + avail + ")"));
        }
        if (!anims.isObject() && names.empty() && !m.clips.empty()) { // automatic mapping by clip name
            for (int ci = 0; ci < int(m.clips.size()) && cs.clips.empty(); ++ci) {
                const std::string ln = lower(m.clips[size_t(ci)].name);
                for (const char* const* cand = kAuto[k]; *cand && cs.clips.empty(); ++cand)
                    if (ln.find(*cand) != std::string::npos) cs.clips.push_back(ci);
            }
            // numbered variants of the same action ("Stand", "Stand - 2", "Attack - 1",
            // "Attack - 2"): all of them, one picked at random like an explicit list
            if (cs.clips.size() == 1) {
                auto base = [](std::string n) {
                    n = lower(n);
                    while (!n.empty() && (std::isdigit(static_cast<unsigned char>(n.back())) || n.back() == ' ' || n.back() == '-' || n.back() == '_')) n.pop_back();
                    return n;
                };
                const std::string key = base(m.clips[size_t(cs.clips[0])].name);
                for (int ci = 0; ci < int(m.clips.size()); ++ci)
                    if (ci != cs.clips[0] && !key.empty() && base(m.clips[size_t(ci)].name) == key) cs.clips.push_back(ci);
            }
        }
        c.hasClip[k] = !cs.clips.empty();
    }
}

 void look(const UnitType& t, TypeLook& L, bool buildStages){ const Json& v=t.view;
    L.scale = num(v["scale"], 1);
    const Json& c = v["color"];
    L.tint = c.size() >= 3 ? float4{srgb(num(c[0], 1)), srgb(num(c[1], 1)), srgb(num(c[2], 1)), 1} : float4{1, 1, 1, 1};
    L.corpse = num(v["corpse"], t.structure ? 3.0f : 2.5f);
    L.corpseFade = std::max(0.0f, num(v["corpseFade"], 0.6f));
    L.turnSpeed = num(v["turnSpeed"], t.structure ? 0.0f : 10.0f);
    if (v.has("impactHeight")) {
        const float height = num(v["impactHeight"], -1);
        if (std::isfinite(height) && height >= 0) L.impactHeight = height;
        else {
            warn(t, "impactHeight must be a finite nonnegative distance");
            if (strictAppearanceReload_) throw std::runtime_error("invalid impactHeight");
        }
    }
    L.tracer = v.getBool("tracer", false);
    if (const Json& ps = v["projectileScale"]; ps.isNumber()) L.projectileScaleDefault = std::max(0.0f, num(ps, 1));
    else if (ps.isObject()) {   // {"default": 0.3, "<weapon id>": 1}: bullets small, rockets big
        L.projectileScaleDefault = std::max(0.0f, num(ps["default"], 1));
        L.projectileScale.assign(t.weapons.size(), L.projectileScaleDefault);
        for (const auto& [wid, x] : ps.members()) {
            if (wid == "default") continue;
            bool found = false;
            for (size_t i = 0; i < t.weapons.size(); ++i) if (t.weapons[i].id == wid) { L.projectileScale[i] = std::max(0.0f, num(x, 1)); found = true; }
            if (!found) warn(t, "projectileScale: the type has no weapon '" + wid + "'");
        }
    }
    L.flyHeight = num(v["flyHeight"], 2.4f);
    // "groundShadow": {"image", "size": [w, d] (world units), "offset": [x, z] (model frame, world units), "color": [r, g,
    // b, a] (0..1, multiplies the image), "lift", "flip": [u, v]}: a flat image on the ground under the model, turning
    // with it (image u along the model's +x, its top towards the model's -z unless flipped). docs/scripting.md
    L.shadow = parseGroundShadow(v["groundShadow"]);
    const std::string cons = v.getStr("construction", buildStages ? "stages" : "grow");
    L.construction = cons == "dissolve" ? Construction::Dissolve : cons == "stages" ? Construction::Stages : Construction::Grow;
    if (cons != "grow" && cons != "dissolve" && cons != "stages") warn(t, "construction must be grow, dissolve or stages");
    const Json& flash = v["hitFlash"];
    if (flash.type() == Json::Type::Bool) {
        if (!v.getBool("hitFlash")) L.hitFlashStrength = 0;
    } else if (flash.isObject()) {
        L.hitFlashStrength = std::max(0.f, num(flash["strength"], 0.3f));
        L.hitFlashDuration = std::max(0.f, num(flash["duration"], 0.3f));
        const auto& rgb = flash["color"];
        if (flash.has("color")) {
            if (rgb.isArray() && rgb.size() == 3 && rgb[0].isNumber() && rgb[1].isNumber() && rgb[2].isNumber()) {
                uint32_t packed = 0;
                for (size_t i = 0; i < 3; ++i)
                    packed = (packed << 8) | uint32_t(std::lround(std::clamp(num(rgb[i], 1), 0.f, 1.f) * 255.f));
                L.hitFlashColor = packed + 1;
            } else warn(t, "hitFlash.color expects three RGB values");
        }
    } else if (!flash.isNull()) warn(t, "hitFlash expects a boolean or an object");
    const bool dis = v.getBool("dissolve", false);
    L.dissolveSpawn = v.getBool("dissolveSpawn", dis);
    L.dissolveDeath = v.getBool("dissolveDeath", dis);
    L.transparent = v.getBool("transparent", false);   // whole model drawn as render::kDrawTransparent
}

};
