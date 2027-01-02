// The same as live.fdg
static uint64_t LH; static int trace_, scene_; static void T(const char* n) { if (trace_) printf(" %s\n",n); }
static void F(float x) { if (trace_) printf("   %.9g\n",x); uint32_t u; memcpy(&u,&x,4); if (x!=x) u=2143289344u; LH=(LH^u)*1099511628211ull; }
static void N(int x) { if (trace_) printf("   %d\n",x); LH=(LH^(uint32_t)x)*1099511628211ull; }
static void V3(b3Vec3 v) { F(v.x); F(v.y); F(v.z); }
static void Q4(b3Quat q) { V3(q.v); F(q.s); }
static void T7(b3Transform t) { V3(t.p); Q4(t.q); }
static void M9(b3Matrix3 m) { V3(m.cx); V3(m.cy); V3(m.cz); }
static void B6(b3AABB b) { V3(b.lowerBound); V3(b.upperBound); }
static void MD(b3MassData m) { F(m.mass); V3(m.center); M9(m.inertia); }
static b3Vec3 r3_(void) { float x=rnd(-2.0f,2.0f); float y=rnd(-2.0f,2.0f); float z=rnd(-2.0f,2.0f); return V(x,y,z); }
static b3Transform t_(void) { b3Vec3 p=r3_(); b3Transform t; t.p=b3MulSV(0.25f,p); t.q=qr(); return t; }
#include "access.h"
static int kind_, step_;
static int pick(int n) { return (int)rnd(0.0f,(float)n-0.01f); }
static b3Vec3 at(float s) { float x=rnd(-s,s); float y=rnd(0.0f,s); float z=rnd(-s,s); return V(x,y,z); }
#define KINDS(X) X(0,distance_joint) X(1,motor_joint) X(2,mover_joint) X(3,pogo_joint) X(5,parallel_joint) X(6,prismatic_joint) X(7,revolute_joint) X(8,spherical_joint) X(9,weld_joint) X(10,wheel_joint)
static void change_kind(b3JointId id) { int r=pick(24);
#define X(n,k) if (kind_==n) change_##k(id,r);
KINDS(X)
#undef X
}
static void look_kind(b3JointId id) {
#define X(n,k) if (kind_==n) look_##k(id);
KINDS(X)
#undef X
}
static void act(Scene* s) {
	b3WorldId w=s->world;
	for (int i=0;i<2;i++) {
		int op=pick(20), n=s->bodiesN; if (trace_) printf(" op %d\n",op); if (n<3) return;
		int bi=1+pick(n-1); b3BodyId b=s->bodies[bi];
		if (op==0) {
			b3BodyDef d=b3DefaultBodyDef(); d.type=pick(8)==0?1:2; d.position=at(6.0f); d.linearVelocity=r3_(); d.isBullet=pick(5)==0; b3BodyId c=b3CreateBody(w,&d); PUSH(bodies,c);
			b3ShapeDef e=b3DefaultShapeDef(); e.enableSensorEvents=true; e.enableContactEvents=true; e.isSensor=pick(3)==0;
			b3HullData* h=pick(2)==0?&BOX(0.5f,0.4f,0.3f)->base:s->hulls[pick(3)]; PUSH(shapes,b3CreateHullShape(c,&e,h));
		} else if (op==1&&n>5) { b3DestroyBody(b); s->bodies[bi]=s->bodies[n-1]; s->bodiesN--; }
		else if (op==2) { b3Vec3 j=b3MulSV(3.0f,r3_()); b3Vec3 p=b3Add(b3Body_GetPosition(b),V(0.1f,0.0f,0.0f)); b3Body_ApplyLinearImpulse(b,b3MulSV(100.0f,j),p,pick(2)==0); }
		else if (op==3) { b3Vec3 p=at(6.0f); b3Body_SetTransform(b,p,qr()); }
		else if (op==4) b3Body_SetType(b,pick(3));
		else if (op==5) { if (b3Body_IsEnabled(b)) b3Body_Disable(b); else b3Body_Enable(b); }
		else if (op==6&&s->jointsN>0) { b3JointId j=s->joints[pick(s->jointsN)]; if (b3Joint_IsValid(j)&&pick(4)==0) b3DestroyJoint(j,pick(2)==0); }
		else if (op<=8) change_body(b,pick(CHANGES_BODY));
		else if (op<=10&&s->shapesN>0) { b3ShapeId q=s->shapes[pick(s->shapesN)]; if (b3Shape_IsValid(q)) change_shape(q,pick(CHANGES_SHAPE)); }
		else if (op<=13&&s->jointsN>0) { b3JointId j=s->joints[pick(s->jointsN)]; if (b3Joint_IsValid(j)) { if (pick(3)==0) change_joint(j,pick(CHANGES_JOINT)); else change_kind(j); } }
		else if (op==14&&scene_!=26) { b3ExplosionDef e=b3DefaultExplosionDef(); e.position=at(5.0f); e.radius=3.0f; e.falloff=1.0f; e.impulsePerArea=500.0f; b3World_Explode(w,&e); }
		else if (op==15) { b3BodyId c=s->bodies[1+pick(n-1)]; if (c.index1!=b.index1&&kind_==9) { b3WeldJointDef d=b3DefaultWeldJointDef(); d.base.bodyIdA=b; d.base.bodyIdB=c; d.linearHertz=2.0f; PUSH(joints,b3CreateWeldJoint(w,&d)); } }
		else if (op==16) { b3MotionLocks m={0}; m.linearX=pick(4)==0; m.angularX=pick(3)==0; m.angularY=pick(3)==0; m.angularZ=pick(3)==0; b3Body_SetMotionLocks(b,m); }
		else if (op==17) { b3Transform t; t.p=at(6.0f); t.q=qr(); b3Body_SetTargetTransform(b,t,0.5f,true); }
		else if (op==18&&s->shapesN>0) { b3ShapeId q=s->shapes[pick(s->shapesN)]; if (b3Shape_IsValid(q)) { int r=pick(4);
			if (r==0) { b3Sphere x={V(0,0,0),0.4f}; b3Shape_SetSphere(q,&x); }
			if (r==1) { b3Capsule x={V(0,0,0),V(0,0.5f,0),0.4f}; b3Shape_SetCapsule(q,&x); }
			if (r==2) b3Shape_SetHull(q,s->hulls[1]);
			if (r==3) { b3Filter x; x.categoryBits=2; x.maskBits=(uint64_t)(pick(4)+1); x.groupIndex=pick(3)-1; b3Shape_SetFilter(q,x,pick(2)==0); } } }
		else if (op==19&&s->shapesN>5) { int si=pick(s->shapesN); b3ShapeId q=s->shapes[si]; if (b3Shape_IsValid(q)) { if (pick(3)==0) b3DestroyShape(q,true); } else { s->shapes[si]=s->shapes[s->shapesN-1]; s->shapesN--; } }
	}
}
static void stats(b3TreeStats t) { N(t.nodeVisits); N(t.leafVisits); }
static float ray_(b3ShapeId id,b3Vec3 p,b3Vec3 n,float f,uint64_t m,int tr,int ch,void* c) { N(id.index1); V3(p); V3(n); N(tr); N(ch); if (c) return f; return f>0.5f?f:1.0f; }
static bool hit_(b3ShapeId id,void* c) { N(id.index1); return true; }
static bool yes_(b3ShapeId id,void* c) { return true; }
static b3CollisionPlane planes_[16]; static int planesN;
static bool plane_(b3ShapeId id,const b3PlaneResult* r,int count,void* c) { N(id.index1); for (int i=0;i<count;i++) { V3(r[i].plane.normal); F(r[i].plane.offset); if (planesN<16) planes_[planesN++]=(b3CollisionPlane){.plane=r[i].plane,.pushLimit=1000.0f,.push=0.0f,.clipVelocity=true}; } return true; }
static uint64_t look(Scene* s) {
	b3WorldId w=s->world; LH=77; step_++;
	T("events");
	b3ContactEvents ce=b3World_GetContactEvents(w);
	N(ce.beginCount); for (int i=0;i<ce.beginCount;i++) { N(ce.beginEvents[i].shapeIdA.index1); N(ce.beginEvents[i].shapeIdB.index1); N(ce.beginEvents[i].contactId.index1); }
	N(ce.endCount); for (int i=0;i<ce.endCount;i++) { N(ce.endEvents[i].shapeIdA.index1); N(ce.endEvents[i].shapeIdB.index1); }
	N(ce.hitCount); for (int i=0;i<ce.hitCount;i++) { V3(ce.hitEvents[i].point); V3(ce.hitEvents[i].normal); F(ce.hitEvents[i].approachSpeed); }
	T("sensors"); b3SensorEvents se=b3World_GetSensorEvents(w);
	N(se.beginCount); for (int i=0;i<se.beginCount;i++) { N(se.beginEvents[i].sensorShapeId.index1); N(se.beginEvents[i].visitorShapeId.index1); }
	N(se.endCount); for (int i=0;i<se.endCount;i++) { N(se.endEvents[i].sensorShapeId.index1); N(se.endEvents[i].visitorShapeId.index1); }
	T("moves"); b3BodyEvents be=b3World_GetBodyEvents(w);
	N(be.moveCount); for (int i=0;i<be.moveCount;i++) { N(be.moveEvents[i].bodyId.index1); T7(be.moveEvents[i].transform); N(be.moveEvents[i].fellAsleep); }
	T("joint events"); b3JointEvents je=b3World_GetJointEvents(w);
	N(je.count); for (int i=0;i<je.count;i++) N(je.jointEvents[i].jointId.index1);
	T("all the getters"); look_world(w); int n=s->bodiesN; T("body"); look_body(s->bodies[step_%n]);
	if (s->shapesN>0) { b3ShapeId q=s->shapes[step_%s->shapesN]; if (b3Shape_IsValid(q)) look_shape(q); }
	if (s->jointsN>0) { b3JointId j=s->joints[step_%s->jointsN]; if (b3Joint_IsValid(j)) { look_joint(j); look_kind(j); } }
	T("contacts"); b3ContactData data[16]; int got=b3Body_GetContactData(s->bodies[step_%n],data,16); N(got);
	for (int i=0;i<got;i++) { N(data[i].manifoldCount); for (int j=0;j<data[i].manifoldCount;j++) { const b3Manifold* m=data[i].manifolds+j; V3(m->normal); for (int p=0;p<m->pointCount;p++) { F(m->points[p].totalNormalImpulse); F(m->points[p].separation); N(m->points[p].featureId); } } }
	T("queries"); b3Vec3 from=at(6.0f), to=b3Sub(at(6.0f),V(0,6.0f,0)); b3QueryFilter f=b3DefaultQueryFilter();
	b3RayResult r=b3World_CastRayClosest(w,from,to,f); N(r.hit); if (r.hit) { N(r.shapeId.index1); F(r.fraction); V3(r.point); V3(r.normal); }
	T("ray"); stats(b3World_CastRay(w,from,to,f,ray_,NULL));
	b3AABB area={b3Sub(from,V(1.0f,1.0f,1.0f)),b3Add(from,V(1.0f,1.5f,1.0f))}; T("area"); stats(b3World_OverlapAABB(w,area,f,hit_,NULL));
	b3Vec3 bp[2]={{0,0,0},{0.3f,0.2f,0}}; b3ShapeProxy ball={0}; ball.points=bp; ball.count=2; ball.radius=0.5f;
	T("ball"); stats(b3World_OverlapShape(w,from,&ball,f,hit_,NULL)); T("cast"); stats(b3World_CastShape(w,from,&ball,to,f,ray_,(void*)1));
	b3Capsule walker={V(0,0,0),V(0,1.0f,0),0.4f}; T("mover"); F(b3World_CastMover(w,from,&walker,to,f,yes_,NULL));
	T("planes"); planesN=0; b3World_CollideMover(w,from,&walker,f,plane_,NULL);
	T("solved"); b3PlaneSolverResult so=b3SolvePlanes(V(0.1f,0,0),planes_,planesN); V3(so.delta); N(so.iterationCount); V3(b3ClipVector(V(1.0f,-1.0f,0.5f),planes_,planesN));
	return LH;
}
static bool seen_pair(b3ShapeId a,b3ShapeId b,void* c) { return (a.index1+b.index1)%7!=0; }
static bool holds(b3ShapeId a,b3ShapeId b,b3Pos p,b3Vec3 n,void* c) { return (a.index1+b.index1)%5!=0||n.y>0.5f||n.y< -0.5f; }

static int made_; static void* make_(const b3DebugShape* s,void* c) { return (void*)(intptr_t)++made_; } static void free_(void* u,void* c) {}
static void co_(int k,b3HexColor c) { N(k); N((int)c); }
static void d1(void* u,b3Transform t,b3HexColor c,void* x) { co_(1,c); N((int)(intptr_t)u); T7(t); }
static void d2(b3Vec3 p,b3Vec3 q,b3HexColor c,void* x) { co_(2,c); V3(p); V3(q); }
static void d3(b3Transform t,void* x) { N(3); T7(t); }
static void d4(b3Vec3 p,float r,b3HexColor c,void* x) { co_(4,c); V3(p); F(r); }
static void d5(b3Vec3 p,float r,b3HexColor c,float a,void* x) { d4(p,r,c,x); F(a); }
static void d6(b3Vec3 p,b3Vec3 q,float r,b3HexColor c,float a,void* x) { d2(p,q,c,x); F(r); F(a); }
static void d7(b3AABB b,b3HexColor c,void* x) { d2(b.lowerBound,b.upperBound,c,x); }
static void d8(b3Vec3 e,b3Transform t,b3HexColor c,void* x) { co_(5,c); V3(e); T7(t); }
static void d9(b3Vec3 p,const char* t,b3HexColor c,void* x) { co_(6,c); V3(p); if (trace_) printf("   '%s'\n",t); for (;*t;t++) LH=(LH^(uint64_t)(unsigned char)*t)*1099511628211ull; }
static uint64_t drawn(Scene* s) {
	LH=99; T("drawing"); b3DebugDraw d=b3DefaultDebugDraw(); d.DrawShapeFcn=d1; d.DrawSegmentFcn=d2; d.DrawTransformFcn=d3; d.DrawPointFcn=d4; d.DrawSphereFcn=d5; d.DrawCapsuleFcn=d6; d.DrawBoundsFcn=d7; d.DrawBoxFcn=d8; d.DrawStringFcn=d9;
	int w=step_*40503; float r=step_%5==0?4.0f:500.0f; d.drawingBounds=(b3AABB){{-r,-r,-r},{r,r,r}}; d.forceScale=0.5f; d.jointScale=1.5f;
	d.drawShapes=(w>>0&1)==1; d.drawJoints=(w>>1&1)==1; d.drawJointExtras=(w>>2&1)==1; d.drawBounds=(w>>3&1)==1; d.drawMass=(w>>4&1)==1; d.drawSleep=(w>>5&1)==1; d.drawBodyNames=(w>>6&1)==1; d.drawContacts=(w>>7&1)==1; d.drawAnchorA=(w>>8&1)==1; d.drawGraphColors=(w>>9&1)==1; d.drawContactFeatures=(w>>10&1)==1; d.drawContactNormals=(w>>11&1)==1; d.drawContactForces=(w>>12&1)==1; d.drawIslands=(w>>13&1)==1;
	b3World_Draw(s->world,&d,step_%7==0?2ull:~0ull); return LH;
}
