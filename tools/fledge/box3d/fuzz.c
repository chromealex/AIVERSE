#include "box3d/box3d.h"
#include "box3d/collision.h"
#include "manifold.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static long long R_s;
static float rnd(float a, float b) { R_s = (R_s*1103515245+12345)%2147483648LL; float f = (float)((R_s/256)%65536)/65535.0f; return a+(b-a)*f; }
static uint64_t H; static int show_;
static void o(float x) { uint32_t u; memcpy(&u,&x,4); H=(H^u)*1099511628211ull; if (show_) printf(" %.17g", x); }
static void n(int x) { H=(H^(uint32_t)x)*1099511628211ull; if (show_) printf(" %d", x); }
static void o3(b3Vec3 v) { o(v.x); o(v.y); o(v.z); }
static b3Vec3 V(float x, float y, float z) { return (b3Vec3){x,y,z}; }
static b3Vec3 r3(float s) { float x=rnd(-s,s); float y=rnd(-s,s); float z=rnd(-s,s); return V(x,y,z); }
static b3Quat qr(void) { b3Vec3 a=b3Normalize(r3(1.0f)); return b3MakeQuatFromAxisAngle(a, rnd(-3.0f,3.0f)); }
static b3Transform xf(float s) { b3Vec3 p=r3(s); if (rnd(0.0f,1.0f)<0.2f) return (b3Transform){p,b3Quat_identity}; return (b3Transform){p,qr()}; }
static b3Sphere sphere(void) { b3Vec3 c=r3(0.2f); return (b3Sphere){c,rnd(0.1f,0.8f)}; }
static b3Capsule capsule(void) { b3Vec3 a=r3(0.8f), b=r3(0.8f); return (b3Capsule){a,b,rnd(0.1f,0.5f)}; }
static b3HullData* hull(void) {
	int kind=(int)rnd(0.0f,4.99f);
	if (kind==0) return b3CreateCylinder(1.0f,0.4f,0.0f,12);
	if (kind==1) return b3CreateCone(1.0f,0.5f,0.2f,10);
	if (kind==2) { b3Vec3 p[64]; int c=8+(int)rnd(0.0f,30.0f); for (int i=0;i<c;i++) p[i]=r3(0.7f); return b3CreateHull(p,c,32); }
	float x=rnd(0.1f,0.8f); float y=rnd(0.1f,0.8f); float z=rnd(0.1f,0.8f);
	b3BoxHull* h=malloc(sizeof(b3BoxHull)); *h=b3MakeBoxHull(x,y,z); return &h->base;
}
static b3Vec3 pp[4][16]; static int ppi;
static b3ShapeProxy proxy(void) { b3Vec3* p=pp[ppi++&3]; int c=1+(int)rnd(0.0f,7.99f); for (int i=0;i<c;i++) p[i]=r3(0.7f); b3ShapeProxy r={0}; r.points=p; r.count=c; r.radius=rnd(0.0f,1.0f)<0.5f?0.0f:rnd(0.0f,0.3f); return r; }
static b3Transform small(b3Transform t) { b3Vec3 d=r3(0.01f); t.p=b3Add(t.p,d); return t; }
static void show(b3LocalManifold* m) {
	n(m->pointCount); if (!m->pointCount) return; o3(m->normal);
	for (int i=0;i<m->pointCount;i++) { b3LocalManifoldPoint* p=m->points+i; o3(p->point); o(p->separation); n((int)((uint32_t)p->pair.owner1*16777216u+p->pair.index1*65536+p->pair.owner2*256+p->pair.index2)); }
}
static void cast_out(b3CastOutput c) { n(c.hit); n(c.iterations); if (c.hit) { o(c.fraction); o3(c.point); o3(c.normal); n(c.triangleIndex); } }
static b3MeshData *torus,*wave; static b3HeightFieldData* field;
static void run(int kind) {
	if (kind==0) {
		b3HullData* h=hull(); n(h->vertexCount); n(h->edgeCount); n(h->faceCount); o(h->volume); o(h->surfaceArea); o(h->innerRadius); o3(h->center);
		o3(h->centralInertia.cx); o3(h->centralInertia.cy); o3(h->centralInertia.cz);
		for (int i=0;i<h->vertexCount;i++) o3(b3GetHullPoints(h)[i]);
		for (int i=0;i<h->faceCount;i++) { o3(b3GetHullPlanes(h)[i].normal); o(b3GetHullPlanes(h)[i].offset); }
		for (int i=0;i<h->edgeCount;i++) { b3HullHalfEdge e=b3GetHullEdges(h)[i]; n(e.next*65536+e.twin*256+e.origin); }
		return;
	}
	if (kind<10) {
		b3Transform t=xf(1.0f), u=small(t); b3LocalManifoldPoint pts[32]; b3LocalManifold mm={0}, *m=&mm; mm.points=pts;
		if (kind==1) { b3Sphere a=sphere(), b=sphere(); b3CollideSpheres(m,32,&a,&b,t); show(m); }
		else if (kind==2) { b3Capsule a=capsule(); b3Sphere b=sphere(); b3CollideCapsuleAndSphere(m,32,&a,&b,t); show(m); }
		else if (kind==3) { b3HullData* a=hull(); b3Sphere b=sphere(); b3SimplexCache c={0}; b3CollideHullAndSphere(m,32,a,&b,t,&c); show(m); b3CollideHullAndSphere(m,32,a,&b,u,&c); show(m); }
		else if (kind==4) { b3Capsule a=capsule(), b=capsule(); b3CollideCapsules(m,32,&a,&b,t); show(m); }
		else if (kind==5) { b3HullData* a=hull(); b3Capsule b=capsule(); b3SimplexCache c={0}; b3CollideHullAndCapsule(m,32,a,&b,t,&c); show(m); b3CollideHullAndCapsule(m,32,a,&b,u,&c); show(m); }
		else if (kind==6) { b3HullData* a=hull(); b3HullData* b=hull(); b3SATCache c={0}; b3CollideHulls(m,32,a,b,t,&c); show(m); n(c.type); n(c.indexA); n(c.indexB); o(c.separation); b3CollideHulls(m,32,a,b,u,&c); show(m); }
		else {
			b3Vec3 v[3]; v[0]=r3(1.5f); v[1]=r3(1.5f); v[2]=r3(1.5f);
			if (kind==7) { b3Sphere b=sphere(); b3CollideTriangleAndSphere(m,32,v,&b); show(m); }
			else if (kind==8) { b3Capsule b=capsule(); b3SimplexCache c={0}; for (int k=0;k<2;k++) { b3CollideTriangleAndCapsule(m,32,v,&b,&c); show(m); } }
			else { b3HullData* b=hull(); b3SATCache c={0}; for (int k=0;k<2;k++) { b3CollideTriangleAndHull(m,32,v[0],v[1],v[2],b,&c,true); show(m); } }
		}
		return;
	}
	if (kind==10) {
		b3DistanceInput i={0}; i.proxyA=proxy(); i.proxyB=proxy(); i.transform=xf(2.0f); i.useRadii=rnd(0.0f,1.0f)<0.5f; b3SimplexCache c={0};
		for (int k=0;k<2;k++) { b3DistanceOutput d=b3ShapeDistance(&i,&c,NULL,0); o3(d.pointA); o3(d.pointB); o3(d.normal); o(d.distance); n(d.iterations); n(d.simplexCount); i.transform=small(i.transform); }
	} else if (kind==11) {
		b3ShapeCastPairInput i={0}; i.proxyA=proxy(); i.proxyB=proxy(); i.transform=xf(3.0f); i.translationB=b3Sub(r3(4.0f),i.transform.p); i.maxFraction=1.0f; i.canEncroach=rnd(0.0f,1.0f)<0.5f; cast_out(b3ShapeCast(&i));
	} else if (kind==12) {
		b3TOIInput i={0}; i.proxyA=proxy(); i.proxyB=proxy(); b3Quat q1=qr(), q2=qr(); b3Vec3 c1=r3(3.0f), c2=r3(3.0f);
		i.sweepA=(b3Sweep){.c2=V(0.1f,0.0f,0.0f),.q1=b3Quat_identity,.q2=b3Quat_identity}; i.sweepB=(b3Sweep){.localCenter=V(0.1f,0.0f,0.0f),.c1=c1,.c2=c2,.q1=q1,.q2=q2}; i.maxFraction=1.0f;
		b3TOIOutput d=b3TimeOfImpact(&i); n(d.state); o(d.fraction); o(d.distance); o3(d.point); o3(d.normal); n(d.distanceIterations); n(d.rootIterations);
	} else if (kind<=17) {
		b3Vec3 p=r3(4.0f), q=r3(4.0f); b3RayCastInput i={p,b3Sub(q,p),1.0f};
		if (kind==13) { b3Sphere s=sphere(); cast_out(b3RayCastSphere(&s,&i)); }
		else if (kind==14) { b3Capsule s=capsule(); cast_out(b3RayCastCapsule(&s,&i)); }
		else if (kind==15) cast_out(b3RayCastHull(hull(),&i));
		else if (kind==16) { b3Mesh j={torus,V(1.0f,1.0f,1.0f)}; cast_out(b3RayCastMesh(&j,&i)); }
		else { i.origin=V(p.x+6.0f,p.y,p.z+6.0f); cast_out(b3RayCastHeightField(field,&i)); }
	} else if (kind<=19) {
		b3Vec3 p=r3(4.0f); b3ShapeCastInput i={0}; i.proxy=proxy(); i.translation=p; i.maxFraction=1.0f;
		if (kind==18) { b3Mesh j={torus,V(1.0f,1.5f,1.0f)}; cast_out(b3ShapeCastMesh(&j,&i)); }
		else { for (int k=0;k<i.proxy.count;k++) ((b3Vec3*)i.proxy.points)[k]=b3Add(i.proxy.points[k],V(6.0f,1.0f,6.0f)); cast_out(b3ShapeCastHeightField(field,&i)); }
	} else if (kind<=21) {
		b3Transform t=xf(2.0f); b3ShapeProxy pr=proxy();
		if (kind==20) { b3Mesh j={torus,V(1.0f,1.0f,1.0f)}; n(b3OverlapMesh(&j,t,&pr)); }
		else { b3Transform w={b3Sub(t.p,V(6.0f,0.0f,6.0f)),b3Quat_identity}; n(b3OverlapHeightField(field,w,&pr)); }
	} else {
		b3Transform t=xf(2.0f); b3Manifold list[64]; memset(list,0,sizeof(list)); b3Mesh j={rnd(0.0f,1.0f)<0.5f?torus:wave,V(1.0f,1.0f,1.0f)}; int count;
		if (kind==22) { b3HullData* b=hull(); count=b3CollideMeshAndHull(list,64,&j,b,t,true,true); } else { b3Sphere b=sphere(); count=b3CollideMeshAndSphere(list,64,&j,&b,t,true,true); }
		n(count); for (int i=0;i<count;i++) { o3(list[i].normal); n(list[i].pointCount); for (int k=0;k<list[i].pointCount;k++) { b3ManifoldPoint* p=list[i].points+k; o3(p->anchorA); o(p->separation); n(p->featureId); n(p->triangleIndex); } }
	}
}
int main(int c, char** a) {
	int kind=atoi(a[1]); show_=atoi(a[4]); torus=b3CreateTorusMesh(16,12,2.0f,0.7f); wave=b3CreateWaveMesh(10,10,1.0f,0.5f,0.1f,0.07f); field=b3CreateWave(12,12,V(1.0f,1.0f,1.0f),0.1f,0.07f,true);
	for (int i=atoi(a[2]);i<atoi(a[3]);i++) { R_s=(long long)i*7919+17; H=14695981039346656037ull; run(kind); if (show_) printf("\n"); printf("%d %llu\n",i,(unsigned long long)H); }
}
