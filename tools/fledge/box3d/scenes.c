// Made by make_scenes.py out of scenes.fdg
#include "box3d/box3d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
static void* make_(const b3DebugShape* s,void* c); static void free_(void* u,void* c); static long long R_s;
static float rnd(float a, float b) { R_s = (R_s*1103515245+12345)%2147483648LL; float f = (float)((R_s/256)%65536)/65535.0f; return a+(b-a)*f; }
typedef struct { b3WorldId world; b3BodyId bodies[20000]; int bodiesN; b3JointId joints[20000]; int jointsN; b3ShapeId shapes[20000]; int shapesN; b3HullData* hulls[16]; int hullsN; } Scene;
#define PUSH(k, x) (s->k[s->k##N++] = (x))
static b3Vec3 V(float x, float y, float z) { return (b3Vec3){x,y,z}; }
static b3ShapeDef sd_; static b3ShapeDef* sdf(void) { sd_ = b3DefaultShapeDef(); return &sd_; }
#define SD sdf()
static b3BoxHull* BOX(float x, float y, float z) { static b3BoxHull h; h = b3MakeBoxHull(x,y,z); return &h; }
static b3JointDef b3DefaultJointDef(void) { return b3DefaultWeldJointDef().base; }
static b3Quat qr(void) { float x=rnd(-1.0f,1.0f); float y=rnd(-1.0f,1.0f); float z=rnd(-1.0f,1.0f); b3Vec3 a=b3Normalize(V(x,y,z)); return b3MakeQuatFromAxisAngle(a, rnd(-3.0f,3.0f)); }
static void build_joints(Scene* s, int kind);
static b3BodyId body(Scene* s, int kind, b3Vec3 p, b3Quat q) {
	__auto_type d = b3DefaultBodyDef();
	d.type = kind;
	d.position = p;
	d.rotation = q;
	__auto_type b = b3CreateBody(s->world, &d);
	PUSH(bodies, b);
	return b;
}
static void shape(Scene* s, b3BodyId b, int kind) {
	__auto_type d = b3DefaultShapeDef();
	d.enableContactEvents = true;
	d.enableHitEvents = true;
	d.enableSensorEvents = true;
	d.baseMaterial.friction = rnd(0.1f, 0.9f);
	d.baseMaterial.restitution = rnd(0.0f, 0.5f);
	d.baseMaterial.rollingResistance = rnd(0.0f, 0.1f);
	if (kind==0) {
		PUSH(shapes, b3CreateSphereShape(b, &d, &(b3Sphere){ .center = V(0.0f, 0.0f, 0.0f), .radius = rnd(0.2f, 0.6f) }));
	} else if (kind==1) {
		PUSH(shapes, b3CreateCapsuleShape(b, &d, &(b3Capsule){ .center1 = V(0.0f, -0.4f, 0.0f), .center2 = V(0.0f, 0.4f, 0.0f), .radius = rnd(0.2f, 0.4f) }));
	} else if (kind==2) {
		__auto_type x = rnd(0.2f, 0.6f);
		__auto_type y = rnd(0.2f, 0.6f);
		__auto_type z = rnd(0.2f, 0.6f);
		PUSH(shapes, b3CreateHullShape(b, &d, &BOX(x, y, z)->base));
	} else {
		PUSH(shapes, b3CreateHullShape(b, &d, s->hulls[kind-3]));
	}
}
static void ground(Scene* s) {
	__auto_type b = body(s, 0, V(0.0f, -1.0f, 0.0f), b3Quat_identity);
	b3CreateHullShape(b, SD, &BOX(30.0f, 1.0f, 30.0f)->base);
}
static void pile(Scene* s, int n, int kinds, float wide, float high) {
	for (int _i = 0; _i < n; _i++) {
		__auto_type x = rnd(-wide, wide);
		__auto_type y = rnd(1.0f, high);
		__auto_type z = rnd(-wide, wide);
		__auto_type q = qr();
		__auto_type b = body(s, 2, V(x, y, z), q);
		shape(s, b, (int)(rnd(0.0f, (float)(kinds)-0.01f)));
	}
}

static Scene* build(int scene, int seed) {
	R_s = seed;
	__auto_type def = b3DefaultWorldDef();
	
	Scene* s = calloc(1, sizeof(Scene)); def.createDebugShape = make_; def.destroyDebugShape = free_; s->world = b3CreateWorld(&def);
	PUSH(hulls, b3CreateCylinder(1.0f, 0.4f, 0.0f, 12));
	PUSH(hulls, b3CreateCone(1.0f, 0.5f, 0.2f, 10));
	PUSH(hulls, b3CreateRock(0.5f));
	__auto_type ident = V(1.0f, 1.0f, 1.0f);
	if (scene==0) {
		ground(s);
		__auto_type b = body(s, 2, V(0.0f, 3.0f, 0.0f), qr());
		shape(s, b, 2);
	} else if (scene<=6) {
		// one kind of shape each
		ground(s);
		for (int _i = 0; _i < 12; _i++) {
			__auto_type x = rnd(-1.5f, 1.5f);
			__auto_type y = rnd(1.0f, 8.0f);
			__auto_type z = rnd(-1.5f, 1.5f);
			__auto_type q = qr();
			__auto_type b = body(s, 2, V(x, y, z), q);
			shape(s, b, scene-1);
		}
	} else if (scene==7) {
		ground(s);
		pile(s, 60, 6, 2.0f, 14.0f);
	} else if (scene==8) {
		// pyramid
		ground(s);
		for (int i = 0; i < 8; i++) {
			for (int j = i; j < 8; j++) {
				__auto_type b = body(s, 2, V((0.5f*(float)(i)+(float)(j-i)-4.0f)*1.05f, 0.5f+1.05f*(float)(i), 0.0f), b3Quat_identity);
				b3CreateHullShape(b, SD, &BOX(0.5f, 0.5f, 0.5f)->base);
			}
		}
	} else if (scene<=11) {
		__auto_type mesh = scene==9 ? b3CreateGridMesh(20, 20, 1.0f, 1, true) : (scene==10 ? b3CreateWaveMesh(24, 24, 1.0f, 0.6f, 0.1f, 0.07f) : b3CreateTorusMesh(16, 20, 4.0f, 1.5f));
		__auto_type b = body(s, 0, V(0.0f, 0.0f, 0.0f), b3Quat_identity);
		b3CreateMeshShape(b, SD, mesh, ident);
		pile(s, 30, 6, 4.0f, 10.0f);
	} else if (scene==12) {
		__auto_type hf = b3CreateWave(24, 24, V(1.0f, 1.0f, 1.0f), 0.1f, 0.07f, false);
		__auto_type b = body(s, 0, V(-12.0f, 0.0f, -12.0f), b3Quat_identity);
		b3CreateHeightFieldShape(b, SD, hf);
		pile(s, 30, 6, 4.0f, 10.0f);
	} else if (scene==13) {
		// bullets into a thin wall
		ground(s);
		__auto_type w = body(s, 0, V(5.0f, 2.0f, 0.0f), b3Quat_identity);
		b3CreateHullShape(w, SD, &BOX(0.05f, 3.0f, 5.0f)->base);
		for (int i = 0; i < 10; i++) {
			__auto_type y = rnd(0.5f, 4.0f);
			__auto_type z = rnd(-3.0f, 3.0f);
			__auto_type d = b3DefaultBodyDef();
			d.type = 2;
			d.position = V(-5.0f, y, z);
			d.linearVelocity = V(rnd(50.0f, 300.0f), 0.0f, 0.0f);
			d.isBullet = i%2==0;
			__auto_type b = b3CreateBody(s->world, &d);
			PUSH(bodies, b);
			shape(s, b, i%6);
		}
		pile(s, 10, 6, 2.0f, 6.0f);
	} else if (scene==25) {
		// parts of one compound
	static b3CompoundHullDef ch[8]; static b3CompoundSphereDef cs[8]; static b3CompoundCapsuleDef cc[8]; static b3BoxHull boxes[8]; static b3CompoundMeshDef cm;
	b3SurfaceMaterial m = b3DefaultSurfaceMaterial(); static b3SurfaceMaterial ms; ms = m;
	for (int i = 0; i < 8; i++) {
		boxes[i] = b3MakeBoxHull(1.0f, rnd(0.2f, 1.0f), 4.0f);
		ch[i].hull = &boxes[i].base; ch[i].transform = (b3Transform){V((float)i*2.0f-8.0f, 0.0f, -4.0f), b3Quat_identity}; ch[i].material = m;
		cs[i].sphere = (b3Sphere){V((float)i*2.0f-8.0f, 0.0f, 3.0f), 1.0f}; cs[i].material = m;
		cc[i].capsule = (b3Capsule){V((float)i*2.0f-8.0f, 0.0f, 5.0f), V((float)i*2.0f-7.0f, 0.5f, 8.0f), 0.8f}; cc[i].material = m;
	}
	cm.meshData = b3CreateWaveMesh(16, 16, 1.0f, 0.6f, 0.1f, 0.07f); cm.transform = (b3Transform){V(0.0f, -1.5f, 0.0f), b3Quat_identity}; cm.scale = ident; cm.materials = &ms; cm.materialCount = 1;
	b3CompoundDef cd = {0}; cd.hulls = ch; cd.hullCount = 8; cd.spheres = cs; cd.sphereCount = 8; cd.capsules = cc; cd.capsuleCount = 8; cd.meshes = &cm; cd.meshCount = 1;
	b3BodyId b = body(s, 0, V(0.0f, 0.0f, 0.0f), b3Quat_identity);
	b3ShapeDef csd = b3DefaultShapeDef(); PUSH(shapes, b3CreateBakedCompoundShape(b, &csd, b3CreateCompound(&cd)));

		pile(s, 40, 6, 5.0f, 10.0f);
	} else if (scene==26) {
		// moving meshes, some of them collide with each other
		ground(s);
		for (int i = 0; i < 6; i++) {
			__auto_type b = body(s, 2, V((float)(i%3)*3.0f, 2.0f+2.0f*(float)(i), 0.0f), qr());
			__auto_type d = b3DefaultShapeDef();
			__auto_type mesh = i%2==0 ? b3CreateBoxMesh(V(0.0f, 0.0f, 0.0f), V(0.8f, 0.5f, 0.6f), true) : b3CreateTorusMesh(12, 8, 1.0f, 0.4f);
			__auto_type id = b3CreateMeshShape(b, &d, mesh, ident);
b3Shape_EnableMeshPairs(id, true);
			PUSH(shapes, id);
b3Body_SetMassData(b, (b3MassData){500.0f, V(0,0,0), {V(80.0f,0,0),V(0,90.0f,0),V(0,0,100.0f)}});
		}
		pile(s, 10, 6, 2.0f, 12.0f);
	} else if (scene==27) {
		// many bodies on one: more contacts than colours
		ground(s);
		__auto_type b = body(s, 2, V(0.0f, 0.5f, 0.0f), b3Quat_identity);
		b3CreateHullShape(b, SD, &BOX(8.0f, 0.5f, 8.0f)->base);
		pile(s, 120, 6, 6.0f, 8.0f);
	} else if (scene==28) {
		// a kinematic plate that turns
		__auto_type d = b3DefaultBodyDef();
		d.type = 1;
		d.angularVelocity = V(0.1f, 1.0f, 0.0f);
		__auto_type b = b3CreateBody(s->world, &d);
		PUSH(bodies, b);
		b3CreateHullShape(b, SD, &BOX(6.0f, 0.3f, 6.0f)->base);
		pile(s, 40, 6, 4.0f, 10.0f);
	} else {
		build_joints(s, scene-14);
	}
	return s;
}

static void build_joints(Scene* s, int kind) {
	ground(s);
	__auto_type last = body(s, 0, V(0.0f, 8.0f, 0.0f), b3Quat_identity);
	for (int i = 0; i < 6; i++) {
		__auto_type b = body(s, 2, V(1.0f+(float)(i), 8.0f, 0.0f), b3Quat_identity);
		shape(s, b, 2);
		__auto_type base = b3DefaultJointDef();
		base.bodyIdA = last;
		base.bodyIdB = b;
		base.localFrameA = (b3Transform){ .p = V(0.5f, 0.0f, 0.0f), .q = qr() };
		base.localFrameB = (b3Transform){ .p = V(-0.5f, 0.0f, 0.0f), .q = base.localFrameA.q };
		__auto_type on = i%2==0;
		if (kind==0) {
			__auto_type d = b3DefaultDistanceJointDef();
			d.base = base;
			d.length = 0.5f;
			d.enableSpring = on;
			d.hertz = 2.0f;
			d.dampingRatio = 0.5f;
			d.enableLimit = on;
			d.minLength = 0.2f;
			d.maxLength = 0.8f;
			d.enableMotor = i==3;
			d.maxMotorForce = 10.0f;
			d.motorSpeed = 1.0f;
			PUSH(joints, b3CreateDistanceJoint(s->world, &d));
		} else if (kind==1) {
			__auto_type d = b3DefaultMotorJointDef();
			d.base = base;
			d.linearVelocity = V(0.1f, 0.2f, 0.0f);
			d.maxVelocityForce = 500.0f;
			d.angularVelocity = V(0.0f, 1.0f, 0.0f);
			d.maxVelocityTorque = 300.0f;
			d.linearHertz = 3.0f;
			d.linearDampingRatio = 0.7f;
			d.maxSpringForce = 50000.0f;
			d.angularHertz = 2.0f;
			d.angularDampingRatio = 0.7f;
			d.maxSpringTorque = 50000.0f;
			PUSH(joints, b3CreateMotorJoint(s->world, &d));
		} else if (kind==2) {
			__auto_type d = b3DefaultMoverJointDef();
			d.base = base;
			d.linearVelocity = V(1.0f, 0.0f, 0.5f);
			d.maxForce = 1000.0f;
			PUSH(joints, b3CreateMoverJoint(s->world, &d));
		} else if (kind==3) {
			__auto_type d = b3DefaultPogoJointDef();
			d.base = base;
			d.normal = V(0.0f, 1.0f, 0.0f);
			d.hertz = 5.0f;
			d.dampingRatio = 0.8f;
			d.restLength = 1.0f;
			d.maxTensionForce = 1000.0f;
			d.maxCompressionForce = 50000.0f;
			PUSH(joints, b3CreatePogoJoint(s->world, &d));
		} else if (kind==4) {
			__auto_type d = b3DefaultFilterJointDef();
			d.base = base;
			PUSH(joints, b3CreateFilterJoint(s->world, &d));
		} else if (kind==5) {
			__auto_type d = b3DefaultParallelJointDef();
			d.base = base;
			d.hertz = 3.0f;
			d.dampingRatio = 0.5f;
			d.maxTorque = 5000.0f;
			PUSH(joints, b3CreateParallelJoint(s->world, &d));
		} else if (kind==6) {
			__auto_type d = b3DefaultPrismaticJointDef();
			d.base = base;
			d.enableSpring = on;
			d.hertz = 2.0f;
			d.dampingRatio = 0.5f;
			d.enableLimit = true;
			d.lowerTranslation = -0.5f;
			d.upperTranslation = 0.7f;
			d.enableMotor = i%3==0;
			d.maxMotorForce = 100.0f;
			d.motorSpeed = 1.0f;
			PUSH(joints, b3CreatePrismaticJoint(s->world, &d));
		} else if (kind==7) {
			__auto_type d = b3DefaultRevoluteJointDef();
			d.base = base;
			d.enableSpring = on;
			d.targetAngle = 0.3f;
			d.hertz = 2.0f;
			d.dampingRatio = 0.5f;
			d.enableLimit = true;
			d.lowerAngle = -0.5f;
			d.upperAngle = 0.7f;
			d.enableMotor = i%3==0;
			d.maxMotorTorque = 100.0f;
			d.motorSpeed = 1.0f;
			PUSH(joints, b3CreateRevoluteJoint(s->world, &d));
		} else if (kind==8) {
			__auto_type d = b3DefaultSphericalJointDef();
			d.base = base;
			d.enableSpring = on;
			d.hertz = 2.0f;
			d.dampingRatio = 0.5f;
			d.targetRotation = qr();
			d.enableConeLimit = true;
			d.coneAngle = 0.6f;
			d.enableTwistLimit = true;
			d.lowerTwistAngle = -0.3f;
			d.upperTwistAngle = 0.4f;
			d.enableMotor = i%3==0;
			d.maxMotorTorque = 100.0f;
			d.motorVelocity = V(1.0f, 0.5f, 0.0f);
			PUSH(joints, b3CreateSphericalJoint(s->world, &d));
		} else if (kind==9) {
			__auto_type d = b3DefaultWeldJointDef();
			d.base = base;
			d.linearHertz = on ? 5.0f : 0.0f;
			d.angularHertz = i%3==0 ? 4.0f : 0.0f;
			d.linearDampingRatio = 0.5f;
			d.angularDampingRatio = 0.5f;
			PUSH(joints, b3CreateWeldJoint(s->world, &d));
		} else {
			__auto_type d = b3DefaultWheelJointDef();
			d.base = base;
			d.enableSuspensionSpring = true;
			d.suspensionHertz = 3.0f;
			d.suspensionDampingRatio = 0.7f;
			d.enableSuspensionLimit = true;
			d.lowerSuspensionLimit = -0.2f;
			d.upperSuspensionLimit = 0.3f;
			d.enableSpinMotor = on;
			d.maxSpinTorque = 200.0f;
			d.spinSpeed = 3.0f;
			d.enableSteering = i%3==0;
			d.steeringHertz = 3.0f;
			d.steeringDampingRatio = 0.7f;
			d.targetSteeringAngle = 0.3f;
			d.maxSteeringTorque = 1000.0f;
			d.enableSteeringLimit = i%3==1;
			PUSH(joints, b3CreateWheelJoint(s->world, &d));
		}
		last = b;
	}
	pile(s, 10, 6, 3.0f, 14.0f);
}


#include "live.h"
#include "physics_world.h"
#include "recording.h"

static uint64_t mix(uint64_t h, float x) { uint32_t u; memcpy(&u,&x,4); if (x!=x) u=2143289344u; return (h^u)*1099511628211ull; }
static uint64_t state(Scene* s, int show) {
	uint64_t h = 14695981039346656037ull;
	for (int i = 0; i < s->bodiesN; i++) {
		b3BodyId b = s->bodies[i];
		b3Vec3 p = b3Body_GetPosition(b); b3Quat q = b3Body_GetRotation(b);
		b3Vec3 v = b3Body_GetLinearVelocity(b), w = b3Body_GetAngularVelocity(b);
		int awake = b3Body_IsAwake(b);
		float xs[13] = {p.x,p.y,p.z,q.v.x,q.v.y,q.v.z,q.s,v.x,v.y,v.z,w.x,w.y,w.z};
		for (int k = 0; k < 13; k++) h = mix(h, xs[k]);
		h = (h^(uint64_t)awake)*1099511628211ull;
		if (show) printf("  %d %.17g %.17g %.17g v %.17g %.17g %.17g w %.17g %.17g %.17g %d\n", i,p.x,p.y,p.z,v.x,v.y,v.z,w.x,w.y,w.z,awake);
	}
	return h;
}
int main(int c, char** a) {
	int scene = atoi(a[1]), steps = atoi(a[3]), show = atoi(a[4]);
	Scene* s = build(scene, atoi(a[2]));
	int ops=c>5?atoi(a[5]):0; kind_=scene>=14&&scene<=24?scene-14:-1;
	scene_=scene; b3World_SetPreSolveCallback(s->world,holds,NULL); b3World_SetCustomFilterCallback(s->world,seen_pair,NULL);
	printf("start %llu\n", (unsigned long long)state(s, show==0));
	for (int i = 0; i < steps; i++) {
		trace_=(ops==2||ops==7)&&i+1>=show;
		if (ops) act(s);
		b3World_Step(s->world, 1.0f/60.0f, 4);
		uint64_t h = state(s, ops!=2&&ops!=7&&i+1>=show);
		if (ops==7) h^=drawn(s)*3; if (ops) h^=look(s)^b3HashWorldState(b3GetWorldFromId(s->world));
		printf("%d %llu\n", i+1, (unsigned long long)h);
	}
}
