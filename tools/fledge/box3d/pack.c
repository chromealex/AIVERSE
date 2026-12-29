// The scenes of the tests in box3d.fdg with the C library: prints the numbers for the asserts
#include "box3d/box3d.h"
#include <stdio.h>
#include "physics_world.h"
#include "recording.h"
static b3Vec3 V(float x,float y,float z){return (b3Vec3){x,y,z};}
static b3BodyId add(b3WorldId w,int k,b3Vec3 p,b3Quat q){b3BodyDef d=b3DefaultBodyDef();d.type=k;d.position=p;d.rotation=q;return b3CreateBody(w,&d);}
static b3Quat turn(int i){return b3MakeQuatFromAxisAngle(V(0.6f,0.8f,0),0.7f*(float)i);}
static b3WorldId pile(int g,int n){
 b3WorldDef wd=b3DefaultWorldDef();b3WorldId w=b3CreateWorld(&wd);b3ShapeDef d=b3DefaultShapeDef();b3Vec3 one=V(1,1,1);
 static b3BoxHull gb,bb;gb=b3MakeBoxHull(20,1,20);
 if(g==0)b3CreateHullShape(add(w,0,V(0,-1,0),b3Quat_identity),&d,&gb.base);
 else if(g==1)b3CreateMeshShape(add(w,0,V(0,0,0),b3Quat_identity),&d,b3CreateWaveMesh(12,12,1.0f,0.6f,0.1f,0.07f),one);
 else b3CreateHeightFieldShape(add(w,0,V(-6,0,-6),b3Quat_identity),&d,b3CreateWave(12,12,one,0.1f,0.07f,false));
 bb=b3MakeBoxHull(0.4f,0.3f,0.5f);b3HullData* made[4]={&bb.base,b3CreateCylinder(1.0f,0.4f,0.0f,12),b3CreateCone(1.0f,0.5f,0.2f,10),b3CreateRock(0.5f)};
 for(int i=0;i<n;i++){b3BodyId b=add(w,2,V(1.1f*(float)(i%3)-1.1f,1.5f+0.9f*(float)i,0.9f*(float)(i%2)),turn(i));
  if(i%6==0){b3Sphere s={V(0,0,0),0.4f};b3CreateSphereShape(b,&d,&s);}
  else if(i%6==1){b3Capsule c={V(0,-0.4f,0),V(0,0.4f,0),0.3f};b3CreateCapsuleShape(b,&d,&c);}
  else b3CreateHullShape(b,&d,made[i%6-2]);}
 return w;}
static b3WorldId chain(void){
 b3WorldDef wd=b3DefaultWorldDef();b3WorldId w=b3CreateWorld(&wd);b3BodyId last=add(w,0,V(0,8,0),b3Quat_identity);
 for(int i=0;i<8;i++){b3BodyId b=add(w,2,V(1.0f+(float)i,8,0),b3Quat_identity);b3BoxHull h=b3MakeBoxHull(0.4f,0.2f,0.3f);b3ShapeDef sd=b3DefaultShapeDef();b3CreateHullShape(b,&sd,&h.base);
#define BASE d.base.bodyIdA=last;d.base.bodyIdB=b;d.base.localFrameA=(b3Transform){V(0.5f,0,0),turn(i)};d.base.localFrameB=(b3Transform){V(-0.5f,0,0),turn(i)};
  if(i==0){b3WeldJointDef d=b3DefaultWeldJointDef();BASE d.angularHertz=4;b3CreateWeldJoint(w,&d);}
  else if(i==1){b3RevoluteJointDef d=b3DefaultRevoluteJointDef();BASE d.enableLimit=true;d.lowerAngle=-0.5f;d.upperAngle=0.7f;b3CreateRevoluteJoint(w,&d);}
  else if(i==2){b3SphericalJointDef d=b3DefaultSphericalJointDef();BASE d.enableConeLimit=true;d.coneAngle=0.6f;b3CreateSphericalJoint(w,&d);}
  else if(i==3){b3PrismaticJointDef d=b3DefaultPrismaticJointDef();BASE d.enableLimit=true;d.lowerTranslation=-0.5f;d.upperTranslation=0.7f;b3CreatePrismaticJoint(w,&d);}
  else if(i==4){b3DistanceJointDef d=b3DefaultDistanceJointDef();BASE d.length=0.5f;d.enableSpring=true;d.hertz=2;d.dampingRatio=0.5f;b3CreateDistanceJoint(w,&d);}
  else if(i==5){b3WheelJointDef d=b3DefaultWheelJointDef();BASE d.enableSuspensionSpring=true;d.suspensionHertz=3;d.suspensionDampingRatio=0.7f;b3CreateWheelJoint(w,&d);}
  else if(i==6){b3MotorJointDef d=b3DefaultMotorJointDef();BASE d.linearHertz=3;d.linearDampingRatio=0.7f;d.maxSpringForce=50000;b3CreateMotorJoint(w,&d);}
  else{b3ParallelJointDef d=b3DefaultParallelJointDef();BASE d.hertz=3;d.dampingRatio=0.5f;d.maxTorque=5000;b3CreateParallelJoint(w,&d);}
  last=b;}
 return w;}
static void run(b3WorldId w,int n){for(int i=0;i<n;i++)b3World_Step(w,1.0f/60.0f,4);printf("%llu\n",(unsigned long long)b3HashWorldState(b3GetWorldFromId(w)));}
int main(void){run(pile(0,12),90);run(pile(1,6),90);run(pile(2,6),90);run(chain(),90);}
