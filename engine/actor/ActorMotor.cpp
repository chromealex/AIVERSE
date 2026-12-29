#include "ActorModule.h"
#include "engine/mechanics/LocomotionMap.h"
#include "engine/core/FixedMath.h"
#include "engine/fledge/Call.h"

namespace nemi::actor {
Vec3 direction(Real yaw,Real pitch) {
    auto cp=fxCosTurns(pitch);return {fxSinTurns(yaw)*cp,fxSinTurns(pitch),fxCosTurns(yaw)*cp};
}
namespace {
// Of body_walk.fdg: how the list of numbers lies, the marks of a body and the questions.
struct WalkNumbers {
    Vec3 pos,velocity;Real yaw,pitch;MotorConfig config;Real dt,limit;
    Vec3 from,way,half;Real fraction;Vec3 normal;
};
struct WalkModes : WalkNumbers {
    Vec3 ground,anchor;Real ropeLength;Vec2 wish,facing;Real speed;Vec3 wall,toAnchor;
};
static_assert(sizeof(MotorConfig)==8*sizeof(Real)&&sizeof(WalkNumbers)==31*sizeof(Real)&&sizeof(WalkModes)==49*sizeof(Real));
enum WalkMarks : int32_t { WalkGrounded=1,WalkCrouched=2,WalkProne=4,WalkClimbing=8,WalkDowned=16,WalkCeiling=32,WalkOnRope=64,WalkMayRope=128,
    WalkAtWall=256,WalkRopeThere=512,WalkRopeThrown=1024,WalkRopeLeft=2048 };
enum WalkQuestion : int32_t { WalkSweep,WalkRoom,WalkPolicy };

struct Walk {
    WalkNumbers& n;const world::SpatialWorld& world;uint32_t hitId=0;
    bool answer(int32_t kind) {
        if(kind==WalkRoom)return world.blocked({n.from,n.way});
        const auto hit=world.cast(n.from,n.way,n.half);
        if(!hit.hit)return false;
        n.fraction=hit.fraction;n.normal=hit.normal;hitId=hit.id;return true;
    }
};
template<class N> fledge::detail::Items numbers(N& n){return {&n,sizeof(N)/sizeof(Real),sizeof(Real)};}
bool stays(const MotorBody& a){return a.health<=0||a.vehicle||a.frozen;}
void given(WalkNumbers& n,const MotorBody& a,const MotorConfig& c,Real dt,Real limit){n.pos=a.pos;n.yaw=a.yaw;n.pitch=a.pitch;n.config=c;n.dt=dt;n.limit=limit;}
int32_t marks(const MotorBody& a){return a.grounded*WalkGrounded|a.crouched*WalkCrouched|a.prone*WalkProne|a.climbing*WalkClimbing|a.downed*WalkDowned;}
void taken(MotorBody& a,const WalkNumbers& n,int32_t marks) {
    a.pos=n.pos;a.velocity=n.velocity;a.grounded=(marks&WalkGrounded)!=0;a.crouched=(marks&WalkCrouched)!=0;a.prone=(marks&WalkProne)!=0;
}
}
void moveBody(MotorBody& a,const Input& in,const MotorConfig& c,const world::SpatialWorld& w,Real dt,Real limit) {
    if(stays(a))return;
    a.yaw=in.yaw;a.pitch=in.pitch;
    WalkNumbers n;given(n,a,c,dt,limit);n.velocity=a.velocity;
    Walk walk{n,w};
    const fledge::detail::SmallMemory memory;
    taken(a,n,fledge::detail::pick<Real>(nemi_fdg_body_walk,nemi_fdg_body_walk_float)(numbers(n),marks(a),in.forward,in.right,int32_t(in.buttons),
        {[](void* own,int32_t kind,int32_t){return static_cast<Walk*>(own)->answer(kind);},&walk}));
}
void io(Archive& a,LocomotionBody& l){lib::mechanics::io(a,l.state);a(l.anchor,l.groundNormal,l.buttons,l.life,l.anchored,l.ceiling);}
bool valid(const LocomotionBody& l){
    auto inside=[](Vec3 v,Real m){return fxAbs(v.x)<=m&&fxAbs(v.y)<=m&&fxAbs(v.z)<=m;};
    return lib::mechanics::valid(l.state)&&inside(l.anchor,100000_fx)&&inside(l.groundNormal,2_fx)&&(l.buttons&~kButtonBits)==0&&
        l.anchored==(l.state.mode==lib::mechanics::LocomotionMode::Grapple);
}
void hashLocomotionBody(Hasher& h,const LocomotionBody& l){
    lib::mechanics::hashLocomotion(h,l.state);h.v3(l.anchor);h.v3(l.groundNormal);h.u32(l.buttons);h.u32(l.life);h.u32(uint32_t(l.anchored)|uint32_t(l.ceiling)<<1);
}
namespace {
// Tells the policy what the body wants and touches; the policy gives the velocity.
struct WalkByModes : Walk {
    WalkModes& all;MotorBody& a;LocomotionBody& l;const Input& in;const lib::mechanics::LocomotionModeConfig& modes;const world::LocomotionMap* contacts;
    uint32_t previous;
    bool policy(int32_t marks) {
        using namespace lib::mechanics;
        const uint32_t buttons=in.buttons;const bool crouch=(marks&WalkCrouched)!=0,prone=(marks&WalkProne)!=0;
        // The motor's speed, jump and gravity drive the policy's ground/air core; the rest comes from rules `locomotion`.
        auto config=modes;config.motion.groundSpeed=config.motion.airSpeed=fxMin(all.speed,100_fx);config.motion.jumpSpeed=n.config.jumpSpeed;config.motion.gravity=n.config.gravity;
        LocomotionInput li;li.wish=all.wish;li.facing=all.facing;
        li.jumpPressed=(buttons&Jump)&&!crouch&&!prone;
        li.dashPressed=(buttons&Dash)&&!(previous&Dash);
        li.jumpHeld=(buttons&Glide)!=0;
        auto& e=li.env;e.grounded=a.grounded;e.groundNormal=a.grounded?l.groundNormal:Vec3{Real{},1_fx,Real{}};e.ceiling=l.ceiling;
        if(contacts){
            contacts->sample(e,world,config,a.pos,n.config.radius);
            if(crouch&&l.state.mode!=LocomotionMode::Ledge)e.ledge=false;
            if(e.ledge){
                li.grabPressed=in.action==Action::Interact;
                li.dropPressed=crouch;
                // Leave clearance for fixed-point rounding on the rise before sweeping forward.
                if(l.state.mode==LocomotionMode::Ledge) e.ledgeHeight+=Real::fromRatio(1,1000);
            }
            if(e.waterDepth>Real{}){
                li.vertical=crouch?-1_fx:(buttons&Jump)?1_fx:0_fx;
                if(l.state.mode==LocomotionMode::Swim)li.jumpPressed=li.jumpPressed&&!(previous&Jump);
            }
        }
        if(marks&WalkAtWall){e.wallContact=true;e.wallId=int64_t(hitId);e.contactNormal=all.wall;}
        if(marks&WalkRopeThere){e.grappleAnchor=true;e.grappleOffset=all.toAnchor;}
        li.grapplePressed=(marks&WalkRopeThrown)!=0;li.grappleReleased=(marks&WalkRopeLeft)!=0;
        const auto result=stepLocomotion(config,l.state,li,l.state.initialized?l.state.lastTick+1:1,n.dt);
        if(!result)return false;   // rejected report (out-of-range geometry): stand still, state untouched
        l.anchored=result->mode==LocomotionMode::Grapple;
        if(!l.anchored)all.anchor={};
        n.velocity=result->velocity;return true;
    }
};
}
void moveBodyModes(MotorBody& a,LocomotionBody& l,const Input& in,const MotorConfig& c,const lib::mechanics::LocomotionModeConfig& modes,const world::SpatialWorld& w,Real dt,Real limit,const world::LocomotionMap* contacts) {
    if(stays(a))return;
    if(l.life!=a.life){l=LocomotionBody{};l.life=a.life;}   // a new life starts a new locomotion state
    a.yaw=in.yaw;a.pitch=in.pitch;
    const uint32_t previous=l.buttons;l.buttons=in.buttons;
    WalkModes n;given(n,a,c,dt,limit);n.velocity=l.state.motion.velocity;n.ground=l.groundNormal;n.anchor=l.anchor;n.ropeLength=modes.grappleMaxLength;
    const bool onRope=l.anchored&&l.state.mode==lib::mechanics::LocomotionMode::Grapple;
    WalkByModes walk{{n,w},n,a,l,in,modes,contacts,previous};
    const fledge::detail::SmallMemory memory;
    const int32_t left=fledge::detail::pick<Real>(nemi_fdg_body_walk_by,nemi_fdg_body_walk_by_float)(numbers(n),
        marks(a)|l.ceiling*WalkCeiling|onRope*WalkOnRope|modes.grappleEnabled*WalkMayRope,in.forward,in.right,int32_t(in.buttons),int32_t(previous),
        {[](void* own,int32_t kind,int32_t marks){auto& walk=*static_cast<WalkByModes*>(own);return kind==WalkPolicy?walk.policy(marks):walk.answer(kind);},&walk});
    taken(a,n,left);
    l.anchor=n.anchor;l.groundNormal=n.ground;l.ceiling=(left&WalkCeiling)!=0;
}
Command command(uint8_t slot,const Input& i) {
    Command c;c.type=kInputCommand;c.player=slot;c.seq=i.sequence;
    c.args={i.forward,i.right,q16(i.yaw),q16(i.pitch),int64_t(i.buttons),int64_t(i.viewTick),int64_t(i.action),int64_t(i.argument)};return c;
}
bool decodeInput(const Command& c,Input& out) {
    if(c.type!=kInputCommand||c.args.size()!=8||!c.units.empty()||c.target.valid())return false;
    const auto& a=c.args;
    if(a[0]<-1000||a[0]>1000||a[1]<-1000||a[1]>1000||a[2]<0||a[2]>=kQ16One ||
       a[3]<-kQ16One/4+64||a[3]>kQ16One/4-64||a[4]<0||(a[4]&~int64_t(kButtonBits))!=0||((a[4]&224)>>5)>4||a[5]<0||a[5]>UINT32_MAX||a[6]<0||a[6]>int64_t(Action::Vault)||a[7]<0||a[7]>UINT32_MAX)return false;
    out={int32_t(a[0]),int32_t(a[1]),fromQ16(a[2]),fromQ16(a[3]),uint32_t(a[4]),uint32_t(a[5]),c.seq,Action(a[6]),uint32_t(a[7])};return true;
}
void io(Archive& a,Input& i){a(i.forward,i.right,i.yaw,i.pitch,i.buttons,i.viewTick,i.sequence,i.action,i.argument);}
void io(Archive& a,CharacterSnapshot& p) {
    a(p.slot,p.team,p.pos,p.velocity,p.yaw,p.pitch,p.health,p.ammo,p.reserve,p.kills,p.reloadUntil,p.nextFire,p.respawnAt,
      p.lastInputTick,p.lastSequence,p.life,p.weaponIndex,p.storedAmmo,p.storedReserve,p.shots,p.hits,p.switchUntil,p.fireHeld,p.grounded,p.crouched,p.input,p.armor,p.money,p.owned,p.attachments,p.recoil,p.aiming,p.prone,p.downed,p.climbing,p.frozen,p.bleedUntil,p.blindUntil,p.vehicle,p.lastDamage,p.activeAction,p.actionUntil,p.actionTarget,p.actionOrigin,p.bag);
}
void ioMelee(Archive& a,CharacterSnapshot& p) {
    a(p.melee.attack,p.melee.queued,p.melee.started,p.melee.queuedAt,p.melee.lastTick,p.melee.initialized,p.melee.hitTargets,
      p.parryUntil,p.staggerUntil,p.lockTarget,p.blockHeld,p.meleeHasTip,p.meleeTip);
}
}
