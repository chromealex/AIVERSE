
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
