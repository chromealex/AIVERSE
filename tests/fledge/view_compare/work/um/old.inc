constexpr float kPi = 3.14159265358979f;
float wrap(float a) {
    while (a > kPi) a -= 2 * kPi;
    while (a < -kPi) a += 2 * kPi;
    return a;
}
float yawOf(float3 f) { return std::atan2(-f.z, f.x); }
uint64_t mix64(uint64_t x) { return splitMix64(x); }   // stable per-object variety (variant, phase, clip pick)
bool fresh(float age, float dt) { return age <= dt + 1e-4f; }
struct Old {
 using TypeLook=GameView::TypeLook; using ModelChoice=GameView::ModelChoice; using ClipSpec=GameView::ClipSpec; using AdditiveSpec=GameView::AdditiveSpec;using EntityAnim=GameView::EntityAnimState;
 enum AnimKind { kAnimIdle, kAnimMove, kAnimAttack, kAnimGather, kAnimBuild, kAnimCarry, kAnimDie, kAnimSpawn, kAnimHit, kAnimWork, kAnimConstruct, kAnimCast, kAnimCount };
 struct Ev{std::string name;Entity e;uint16_t t;uint8_t o;float3 p;}; std::vector<Ev> events_; std::vector<TypeLook> looks_;
 struct Control{struct{std::map<std::string,float> values;}parameters;}; Control* control=nullptr;
uint32_t stateBits(const EntityAnim& st, const SceneObject& o, bool moving) const {
    const TypeLook& L = looks_[o.modelType()];
    uint32_t state = 0;
    if (st.dead) state |= kProcDead;
    if (moving) state |= kProcMoving;
    if (st.eventAge[kProcEvAttack] < 1.5f || (o.order == uint8_t(OrderType::Attack) + 1 && o.hasTarget)) state |= kProcAttacking;
    if (!moving && o.order == uint8_t(OrderType::Gather) + 1) state |= kProcGathering;
    if (!moving && (o.order == uint8_t(OrderType::Build) + 1 || o.order == uint8_t(OrderType::Repair) + 1)) state |= kProcBuilding;
    if (o.carry > 0) state |= kProcCarrying;
    if (o.build < 1) state |= kProcConstructing;
    if (o.producing) state |= kProcProducing;
    if (L.air) state |= kProcAir;
    if (!(state & (kProcDead | kProcMoving | kProcAttacking | kProcGathering | kProcBuilding | kProcConstructing | kProcProducing))) state |= kProcIdle;
    return state;
}

void emitClipEvents(EntityAnim& st, const ModelChoice& ch, const SceneObject& o) {
    for (int l = 0; l < Animator::kLayers; ++l) {
        const int clip = st.anim.clip(l);
        const float t = st.anim.time(l);
        if (clip >= 0 && clip == st.prevClip[l]) {
            const float t0 = st.prevTime[l];
            for (int k = 0; k < kAnimCount; ++k) {
                const ClipSpec& cs = ch.clips[k];
                if (cs.events.empty() || std::find(cs.clips.begin(), cs.clips.end(), clip) == cs.clips.end()) continue;
                for (const auto& [at, name] : cs.events) {
                    const bool crossed = t >= t0 ? (at > t0 && at <= t) : (at > t0 || at <= t); // wrapped loop
                    if (crossed) events_.push_back({name, o.entity, o.modelType(), o.owner, o.pos});
                }
            }
        }
        st.prevClip[l] = clip;
        st.prevTime[l] = t;
    }
}

void animate(EntityAnim& st, const SceneObject& o, float dt, uint32_t& stateOut, bool& movingOut){ const TypeLook& L=looks_[o.modelType()]; const ModelChoice& ch=L.models[size_t(st.choice)]; const Model& m=*ch.model;
    // ---- kinematics from the interpolated positions
    float3 d = o.pos - st.lastPos;
    d.y = 0;
    float dist = length(d);
    if (dist > 4.0f) dist = 0; // teleport (garrison exit, editor move)
    st.lastPos = o.pos;
    st.distance += dist;
    if (dt > 0) {
        const float inst = dist / dt;
        st.accel = (inst - st.speed) / dt;
        st.speed += (inst - st.speed) * std::min(1.0f, dt * 12.0f);
    }
    if (!st.dead) {
        // Script attack cues have no Combat component: remember their shot direction.
        const bool aiming = !L.structure && st.eventAge[kProcEvAttack] < 1.5f &&
            st.attackDirection.x * st.attackDirection.x + st.attackDirection.z * st.attackDirection.z > 1e-6f;
        const float diff = wrap(yawOf(aiming ? st.attackDirection : o.facing) - st.yaw);
        const float step = aiming && fresh(st.eventAge[kProcEvAttack], dt) ? 1e9f : (L.turnSpeed > 0 ? L.turnSpeed * dt : 1e9f);
        const float turn = std::clamp(diff, -step, step);
        st.yaw = wrap(st.yaw + turn);
        st.turnRate += ((dt > 0 ? turn / dt : 0) - st.turnRate) * std::min(1.0f, dt * 8.0f);
    }
    for (float& a : st.eventAge) a += dt;
    st.castAge += dt;
    if (st.dead) st.eventAge[kProcEvDeath] = st.deathAge;

    float locomotionSpeed = -1.f;
    float strideScale = 1.f;
    if (control) {
        const auto& values = control->parameters.values;
        auto locomotion = values.find("locomotionSpeed");
        if (locomotion != values.end()) locomotionSpeed = locomotion->second;
        auto stride = values.find("strideScale");
        if (stride != values.end()) strideScale = std::clamp(stride->second, .7f, 1.f);
    }
    if (locomotionSpeed >= 0.f) st.speed = locomotionSpeed;
    const bool moving = !st.dead && (locomotionSpeed >= 0.f ? st.speed > .015f : (o.moving || st.speed > .15f));
    const uint32_t state = stateBits(st, o, moving); stateOut=state; movingOut=moving; Animator& A=st.anim; if(m.clips.empty())return;
        auto pick = [&](int kind) { const auto& v = ch.clips[kind].clips; return v[size_t(mix64(uint64_t(st.distance * 7) + uint64_t(kind)) % v.size())]; };
        auto play = [&](int kind, bool restart) {
            const ClipSpec& cs = ch.clips[kind];
            Animator::Play p;
            p.loop = cs.loop; p.speed = cs.speed; p.fade = cs.fade; p.restart = restart;
            A.play(cs.layer, pick(kind), p);
            A.setMask(cs.layer, cs.layer > 0 ? cs.mask : -1);
        };
        // one-shots from events
        if (fresh(st.eventAge[kProcEvAttack], dt) && ch.hasClip[kAnimAttack] && !st.dead) {
            if (ch.clips[kAnimAttack].layer > 0) play(kAnimAttack, true);
            else if (!moving) { play(kAnimAttack, true); st.baseKind = kAnimAttack; }
        }
        if (fresh(st.castAge, dt) && ch.hasClip[kAnimCast] && !st.dead) {
            play(kAnimCast, true);
            if (ch.clips[kAnimCast].layer == 0) st.baseKind = kAnimCast;
        }
        if (fresh(st.eventAge[kProcEvHit], dt) && ch.hasClip[kAnimHit] && !st.dead && ch.clips[kAnimHit].layer > 0) play(kAnimHit, true);
        if (fresh(st.eventAge[kProcEvSpawn], dt) && ch.hasClip[kAnimSpawn]) {
            play(kAnimSpawn, true);
            if (ch.clips[kAnimSpawn].layer == 0) st.baseKind = kAnimSpawn;
        }
        for (int l = 1; l < Animator::kLayers; ++l) if (A.clip(l) >= 0 && A.finished(l)) A.stop(l, 0.15f);
        // base layer: a running one-shot (attack / spawn / cast) finishes first, unless the unit moves
        const bool oneShot = st.baseKind == kAnimAttack || st.baseKind == kAnimSpawn || st.baseKind == kAnimCast;
        if (st.dead) {
            for(int l=1;l<Animator::kLayers;++l) A.stop(l,0);
            if(!ch.hasClip[kAnimDie] && st.baseKind!=-1){A.stop(0,.08f);st.baseKind=-1;}
            if (ch.hasClip[kAnimDie] && st.baseKind != kAnimDie) { play(kAnimDie, true); st.baseKind = kAnimDie; }
        } else if (!(oneShot && !A.finished(0) && !moving)) {
            int kind = kAnimIdle;
            if ((state & kProcConstructing) && ch.hasClip[kAnimConstruct]) kind = kAnimConstruct;
            else if (moving) kind = (state & kProcCarrying) && ch.hasClip[kAnimCarry] ? kAnimCarry : kAnimMove;
            else if (state & kProcGathering) kind = kAnimGather;
            else if (state & kProcBuilding) kind = ch.hasClip[kAnimBuild] ? kAnimBuild : kAnimGather;
            else if (state & kProcProducing) kind = kAnimWork;
            if (!ch.hasClip[kind]) kind = kind == kAnimCarry ? kAnimMove : kAnimIdle;
            if (!ch.hasClip[kind]) {
                if (st.baseKind != -1) { A.stop(0, 0.25f); st.baseKind = -1; }
            } else if (kind != st.baseKind) {
                play(kind, false);
                st.baseKind = kind;
            }
            const ClipSpec& cs = ch.clips[kind];
            if (ch.hasClip[kind] && (kind == kAnimMove || kind == kAnimCarry)) {
                if (cs.blend.size() >= 2) { // blend space: pick the bracket around the current speed
                    size_t hi = 1;
                    while (hi + 1 < cs.blend.size() && st.speed > cs.blend[hi].speed) ++hi;
                    const auto& a = cs.blend[hi - 1];
                    const auto& b = cs.blend[hi];
                    const float w = std::clamp((st.speed - a.speed) / std::max(b.speed - a.speed, 1e-3f), 0.0f, 1.0f);
                    if (A.clip(0) != a.clip) { Animator::Play p; p.fade = cs.fade; A.play(0, a.clip, p); }
                    A.setBlend(0, b.clip, w);
                    const float ref = a.speed + (b.speed - a.speed) * w;
                    A.setSpeed(0, cs.speed / strideScale * (locomotionSpeed >= 0.f ? std::max(0.f, st.speed / std::max(ref, 1e-3f)) : std::clamp(st.speed / std::max(ref, 1e-3f), 0.3f, 2.5f)));
                } else if (cs.speedRef > 0) {
                    A.setSpeed(0, cs.speed / strideScale * (locomotionSpeed >= 0.f ? std::max(0.f, st.speed / cs.speedRef) : std::clamp(st.speed / cs.speedRef, 0.3f, 2.5f)));
                }
            } else {
                A.setBlend(0, -1, 0);
            }
        }
        for (size_t i = 0; i < ch.additive.size(); ++i) {
            const AdditiveSpec& ad = ch.additive[i];
            A.setAdditive(int(i), ad.clip, (ad.when == 0 || (state & ad.when)) ? ad.weight : 0.0f);
        }
        // Game-provided weapon intent is read-only presentation, before pose evaluation: the "weaponClipSet"
        // parameter picks a suffix of the look's "weaponClipSets"; clips are Hold<suffix>, Aim<suffix>, Shoot<suffix>.
        if(control&&!st.dead&&!ch.weaponClipSets.empty()){
            auto parameter=[&](const char* name,float fallback){auto it=control->parameters.values.find(name);return it==control->parameters.values.end()?fallback:it->second;};
            int weapon=int(parameter("weaponClipSet",-1));
            if(weapon>=0&&size_t(weapon)<ch.weaponClipSets.size()){
                const bool aiming=parameter("weaponAiming",0)>0;
                const bool shooting=st.eventAge[kProcEvAttack]<.22f;
                std::string clipName=std::string(shooting?"Shoot":aiming?"Aim":"Hold")+ch.weaponClipSets[size_t(weapon)];
                int clip=m.findClip(clipName);
                if(clip>=0){Animator::Play spec;spec.loop=!shooting;spec.fade=.12f;spec.restart=shooting&&fresh(st.eventAge[kProcEvAttack],dt);
                    A.play(1,clip,spec);A.setMask(1,m.findNode("Spine"));}
            }
        }
        A.update(dt);
        emitClipEvents(st, ch, o);
}
};
