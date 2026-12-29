// Made by make_access.py
static void look_body(b3BodyId id) {
	N(b3Body_GetType(id));
	V3(b3Body_GetPosition(id));
	Q4(b3Body_GetRotation(id));
	T7(b3Body_GetTransform(id));
	V3(b3Body_GetLinearVelocity(id));
	V3(b3Body_GetAngularVelocity(id));
	F(b3Body_GetMass(id));
	M9(b3Body_GetLocalRotationalInertia(id));
	F(b3Body_GetInverseMass(id));
	M9(b3Body_GetWorldInverseRotationalInertia(id));
	V3(b3Body_GetLocalCenter(id));
	V3(b3Body_GetWorldCenter(id));
	MD(b3Body_GetMassData(id));
	F(b3Body_GetLinearDamping(id));
	F(b3Body_GetAngularDamping(id));
	F(b3Body_GetGravityScale(id));
	N(b3Body_IsAwake(id));
	N(b3Body_IsSleepEnabled(id));
	F(b3Body_GetSleepThreshold(id));
	F(b3Body_GetSafetyFactor(id));
	N(b3Body_IsEnabled(id));
	N(b3Body_IsBullet(id));
	N(b3Body_IsFastRotationAllowed(id));
	N(b3Body_IsContactRecyclingEnabled(id));
	N(b3Body_GetShapeCount(id));
	N(b3Body_GetJointCount(id));
	N(b3Body_GetContactCapacity(id));
	B6(b3Body_ComputeAABB(id));
	F(b3Body_GetMinExtent(id));
	V3(b3Body_GetMaxExtent(id));
	V3(b3Body_GetMaxExtentOrigin(id));
}
static void change_body(b3BodyId id, int which) {
	if (which==0) { b3Vec3 v0 = r3_(); b3Body_SetLinearVelocity(id, v0); }
	if (which==1) { b3Vec3 v0 = r3_(); b3Body_SetAngularVelocity(id, v0); }
	if (which==2) { b3Vec3 v0 = r3_(); bool v1 = rnd(0.0f, 1.0f)>0.3f; b3Body_ApplyForceToCenter(id, v0, v1); }
	if (which==3) { b3Vec3 v0 = r3_(); bool v1 = rnd(0.0f, 1.0f)>0.3f; b3Body_ApplyTorque(id, v0, v1); }
	if (which==4) { b3Vec3 v0 = r3_(); bool v1 = rnd(0.0f, 1.0f)>0.3f; b3Body_ApplyLinearImpulseToCenter(id, v0, v1); }
	if (which==5) { b3Vec3 v0 = r3_(); bool v1 = rnd(0.0f, 1.0f)>0.3f; b3Body_ApplyAngularImpulse(id, v0, v1); }
	if (which==6) { float v0 = rnd(0.0f, 1.0f); b3Body_SetLinearDamping(id, v0); }
	if (which==7) { float v0 = rnd(0.0f, 1.0f); b3Body_SetAngularDamping(id, v0); }
	if (which==8) { float v0 = rnd(0.0f, 1.0f); b3Body_SetGravityScale(id, v0); }
	if (which==9) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Body_SetAwake(id, v0); }
	if (which==10) { float v0 = rnd(0.0f, 1.0f); b3Body_SetSleepThreshold(id, v0); }
	if (which==11) { float v0 = rnd(0.0f, 1.0f); b3Body_SetSafetyFactor(id, v0); }
	if (which==12) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Body_SetBullet(id, v0); }
	if (which==13) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Body_AllowFastRotation(id, v0); }
	if (which==14) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Body_EnableContactRecycling(id, v0); }
	if (which==15) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Body_EnableHitEvents(id, v0); }
}
#define CHANGES_BODY 16
static void look_shape(b3ShapeId id) {
	N(b3Shape_GetType(id));
	N(b3Shape_IsSensor(id));
	F(b3Shape_GetDensity(id));
	F(b3Shape_GetFriction(id));
	F(b3Shape_GetRestitution(id));
	N(b3Shape_AreSensorEventsEnabled(id));
	N(b3Shape_AreContactEventsEnabled(id));
	N(b3Shape_ArePreSolveEventsEnabled(id));
	N(b3Shape_AreHitEventsEnabled(id));
	N(b3Shape_GetContactCapacity(id));
	N(b3Shape_GetSensorCapacity(id));
	B6(b3Shape_GetAABB(id));
	MD(b3Shape_ComputeMassData(id));
}
static void change_shape(b3ShapeId id, int which) {
	if (which==0) { float v0 = rnd(0.0f, 1.0f); bool v1 = rnd(0.0f, 1.0f)>0.3f; b3Shape_SetDensity(id, v0, v1); }
	if (which==1) { float v0 = rnd(0.0f, 1.0f); b3Shape_SetFriction(id, v0); }
	if (which==2) { float v0 = rnd(0.0f, 1.0f); b3Shape_SetRestitution(id, v0); }
	if (which==3) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Shape_EnableSensorEvents(id, v0); }
	if (which==4) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Shape_EnableContactEvents(id, v0); }
	if (which==5) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Shape_EnablePreSolveEvents(id, v0); }
	if (which==6) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Shape_EnableHitEvents(id, v0); }
	if (which==7) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Shape_EnableMeshPairs(id, v0); }
	if (which==8) { b3Vec3 v0 = r3_(); float v1 = rnd(0.0f, 1.0f); float v2 = rnd(0.0f, 1.0f); float v3 = rnd(1.0f, 3.0f); bool v4 = rnd(0.0f, 1.0f)>0.3f; b3Shape_ApplyWind(id, v0, v1, v2, v3, v4); }
}
#define CHANGES_SHAPE 9
static void look_joint(b3JointId id) {
	N(b3Joint_GetType(id));
	T7(b3Joint_GetLocalFrameA(id));
	T7(b3Joint_GetLocalFrameB(id));
	N(b3Joint_GetCollideConnected(id));
	N(b3Joint_IsAwake(id));
	V3(b3Joint_GetConstraintForce(id));
	V3(b3Joint_GetConstraintTorque(id));
	F(b3Joint_GetLinearSeparation(id));
	F(b3Joint_GetAngularSeparation(id));
	F(b3Joint_GetForceThreshold(id));
	F(b3Joint_GetTorqueThreshold(id));
}
static void change_joint(b3JointId id, int which) {
	if (which==0) { b3Transform v0 = t_(); b3Joint_SetLocalFrameA(id, v0); }
	if (which==1) { b3Transform v0 = t_(); b3Joint_SetLocalFrameB(id, v0); }
	if (which==2) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3Joint_SetCollideConnected(id, v0); }
	if (which==3) { float v0 = rnd(0.5f, 5.0f); float v1 = rnd(0.0f, 1.0f); b3Joint_SetConstraintTuning(id, v0, v1); }
	if (which==4) { float v0 = rnd(0.0f, 1.0f); b3Joint_SetForceThreshold(id, v0); }
	if (which==5) { float v0 = rnd(0.0f, 1.0f); b3Joint_SetTorqueThreshold(id, v0); }
}
#define CHANGES_JOINT 6
static void look_world(b3WorldId id) {
	B6(b3World_GetBounds(id));
	N(b3World_IsSleepingEnabled(id));
	N(b3World_IsContinuousEnabled(id));
	F(b3World_GetRestitutionThreshold(id));
	N(b3World_GetRestitutionIterations(id));
	N(b3World_IsRestitutionPropagationEnabled(id));
	F(b3World_GetHitEventThreshold(id));
	V3(b3World_GetGravity(id));
	F(b3World_GetContactRecycleDistance(id));
	F(b3World_GetMaximumLinearSpeed(id));
	F(b3World_GetIsotropicInertiaTolerance(id));
	N(b3World_IsWarmStartingEnabled(id));
	N(b3World_GetAwakeBodyCount(id));
}
static void change_world(b3WorldId id, int which) {

}
#define CHANGES_WORLD 0
static void look_parallel_joint(b3JointId id) {
	F(b3ParallelJoint_GetSpringHertz(id));
	F(b3ParallelJoint_GetSpringDampingRatio(id));
	F(b3ParallelJoint_GetMaxTorque(id));
}
static void change_parallel_joint(b3JointId id, int which) {
	if (which==0) { float v0 = rnd(0.5f, 5.0f); b3ParallelJoint_SetSpringHertz(id, v0); }
	if (which==1) { float v0 = rnd(0.0f, 1.0f); b3ParallelJoint_SetSpringDampingRatio(id, v0); }
	if (which==2) { float v0 = rnd(0.0f, 1.0f); b3ParallelJoint_SetMaxTorque(id, v0); }
}
#define CHANGES_PARALLEL_JOINT 3
static void look_distance_joint(b3JointId id) {
	F(b3DistanceJoint_GetLength(id));
	N(b3DistanceJoint_IsSpringEnabled(id));
	F(b3DistanceJoint_GetSpringHertz(id));
	F(b3DistanceJoint_GetSpringDampingRatio(id));
	N(b3DistanceJoint_IsLimitEnabled(id));
	F(b3DistanceJoint_GetMinLength(id));
	F(b3DistanceJoint_GetMaxLength(id));
	F(b3DistanceJoint_GetCurrentLength(id));
	N(b3DistanceJoint_IsMotorEnabled(id));
	F(b3DistanceJoint_GetMotorSpeed(id));
	F(b3DistanceJoint_GetMaxMotorForce(id));
	F(b3DistanceJoint_GetMotorForce(id));
}
static void change_distance_joint(b3JointId id, int which) {
	if (which==0) { float v0 = rnd(0.0f, 1.0f); b3DistanceJoint_SetLength(id, v0); }
	if (which==1) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3DistanceJoint_EnableSpring(id, v0); }
	if (which==2) { float v0 = rnd(-1.0f, 0.0f); float v1 = rnd(1.0f, 3.0f); b3DistanceJoint_SetSpringForceRange(id, v0, v1); }
	if (which==3) { float v0 = rnd(0.5f, 5.0f); b3DistanceJoint_SetSpringHertz(id, v0); }
	if (which==4) { float v0 = rnd(0.0f, 1.0f); b3DistanceJoint_SetSpringDampingRatio(id, v0); }
	if (which==5) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3DistanceJoint_EnableLimit(id, v0); }
	if (which==6) { float v0 = rnd(0.0f, 1.0f); float v1 = rnd(1.0f, 3.0f); b3DistanceJoint_SetLengthRange(id, v0, v1); }
	if (which==7) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3DistanceJoint_EnableMotor(id, v0); }
	if (which==8) { float v0 = rnd(0.0f, 1.0f); b3DistanceJoint_SetMotorSpeed(id, v0); }
	if (which==9) { float v0 = rnd(0.0f, 1.0f); b3DistanceJoint_SetMaxMotorForce(id, v0); }
}
#define CHANGES_DISTANCE_JOINT 10
static void look_motor_joint(b3JointId id) {
	V3(b3MotorJoint_GetLinearVelocity(id));
	V3(b3MotorJoint_GetAngularVelocity(id));
	F(b3MotorJoint_GetMaxVelocityForce(id));
	F(b3MotorJoint_GetMaxVelocityTorque(id));
	F(b3MotorJoint_GetLinearHertz(id));
	F(b3MotorJoint_GetLinearDampingRatio(id));
	F(b3MotorJoint_GetAngularHertz(id));
	F(b3MotorJoint_GetAngularDampingRatio(id));
	F(b3MotorJoint_GetMaxSpringForce(id));
	F(b3MotorJoint_GetMaxSpringTorque(id));
}
static void change_motor_joint(b3JointId id, int which) {
	if (which==0) { b3Vec3 v0 = r3_(); b3MotorJoint_SetLinearVelocity(id, v0); }
	if (which==1) { b3Vec3 v0 = r3_(); b3MotorJoint_SetAngularVelocity(id, v0); }
	if (which==2) { float v0 = rnd(1.0f, 3.0f); b3MotorJoint_SetMaxVelocityForce(id, v0); }
	if (which==3) { float v0 = rnd(1.0f, 3.0f); b3MotorJoint_SetMaxVelocityTorque(id, v0); }
	if (which==4) { float v0 = rnd(0.5f, 5.0f); b3MotorJoint_SetLinearHertz(id, v0); }
	if (which==5) { float v0 = rnd(0.0f, 1.0f); b3MotorJoint_SetLinearDampingRatio(id, v0); }
	if (which==6) { float v0 = rnd(0.5f, 5.0f); b3MotorJoint_SetAngularHertz(id, v0); }
	if (which==7) { float v0 = rnd(0.0f, 1.0f); b3MotorJoint_SetAngularDampingRatio(id, v0); }
	if (which==8) { float v0 = rnd(1.0f, 3.0f); b3MotorJoint_SetMaxSpringForce(id, v0); }
	if (which==9) { float v0 = rnd(1.0f, 3.0f); b3MotorJoint_SetMaxSpringTorque(id, v0); }
}
#define CHANGES_MOTOR_JOINT 10
static void look_mover_joint(b3JointId id) {
	V3(b3MoverJoint_GetLinearVelocity(id));
	F(b3MoverJoint_GetMaxVelocityForce(id));
}
static void change_mover_joint(b3JointId id, int which) {
	if (which==0) { b3Vec3 v0 = r3_(); b3MoverJoint_SetLinearVelocity(id, v0); }
	if (which==1) { float v0 = rnd(1.0f, 3.0f); b3MoverJoint_SetMaxVelocityForce(id, v0); }
}
#define CHANGES_MOVER_JOINT 2
static void look_pogo_joint(b3JointId id) {
	F(b3PogoJoint_GetRestLength(id));
	F(b3PogoJoint_GetSpringHertz(id));
	F(b3PogoJoint_GetSpringDampingRatio(id));
	F(b3PogoJoint_GetMaxTensionForce(id));
	F(b3PogoJoint_GetMaxCompressionForce(id));
	V3(b3PogoJoint_GetNormal(id));
	F(b3PogoJoint_GetCurrentLength(id));
	F(b3PogoJoint_GetCurrentSpeed(id));
	F(b3PogoJoint_GetImpulse(id));
}
static void change_pogo_joint(b3JointId id, int which) {
	if (which==0) { float v0 = rnd(0.0f, 1.0f); b3PogoJoint_SetRestLength(id, v0); }
	if (which==1) { float v0 = rnd(0.5f, 5.0f); b3PogoJoint_SetSpringHertz(id, v0); }
	if (which==2) { float v0 = rnd(0.0f, 1.0f); b3PogoJoint_SetSpringDampingRatio(id, v0); }
	if (which==3) { float v0 = rnd(0.0f, 1.0f); b3PogoJoint_SetMaxTensionForce(id, v0); }
	if (which==4) { float v0 = rnd(0.0f, 1.0f); b3PogoJoint_SetMaxCompressionForce(id, v0); }
	if (which==5) { b3Vec3 v0 = r3_(); b3PogoJoint_SetNormal(id, v0); }
}
#define CHANGES_POGO_JOINT 6
static void look_prismatic_joint(b3JointId id) {
	N(b3PrismaticJoint_IsSpringEnabled(id));
	F(b3PrismaticJoint_GetSpringHertz(id));
	F(b3PrismaticJoint_GetSpringDampingRatio(id));
	F(b3PrismaticJoint_GetTargetTranslation(id));
	N(b3PrismaticJoint_IsLimitEnabled(id));
	F(b3PrismaticJoint_GetLowerLimit(id));
	F(b3PrismaticJoint_GetUpperLimit(id));
	N(b3PrismaticJoint_IsMotorEnabled(id));
	F(b3PrismaticJoint_GetMotorSpeed(id));
	F(b3PrismaticJoint_GetMaxMotorForce(id));
	F(b3PrismaticJoint_GetMotorForce(id));
	F(b3PrismaticJoint_GetTranslation(id));
	F(b3PrismaticJoint_GetSpeed(id));
}
static void change_prismatic_joint(b3JointId id, int which) {
	if (which==0) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3PrismaticJoint_EnableSpring(id, v0); }
	if (which==1) { float v0 = rnd(0.5f, 5.0f); b3PrismaticJoint_SetSpringHertz(id, v0); }
	if (which==2) { float v0 = rnd(0.0f, 1.0f); b3PrismaticJoint_SetSpringDampingRatio(id, v0); }
	if (which==3) { float v0 = rnd(0.0f, 1.0f); b3PrismaticJoint_SetTargetTranslation(id, v0); }
	if (which==4) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3PrismaticJoint_EnableLimit(id, v0); }
	if (which==5) { float v0 = rnd(-1.0f, 0.0f); float v1 = rnd(1.0f, 3.0f); b3PrismaticJoint_SetLimits(id, v0, v1); }
	if (which==6) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3PrismaticJoint_EnableMotor(id, v0); }
	if (which==7) { float v0 = rnd(0.0f, 1.0f); b3PrismaticJoint_SetMotorSpeed(id, v0); }
	if (which==8) { float v0 = rnd(0.0f, 1.0f); b3PrismaticJoint_SetMaxMotorForce(id, v0); }
}
#define CHANGES_PRISMATIC_JOINT 9
static void look_revolute_joint(b3JointId id) {
	N(b3RevoluteJoint_IsSpringEnabled(id));
	F(b3RevoluteJoint_GetSpringHertz(id));
	F(b3RevoluteJoint_GetSpringDampingRatio(id));
	F(b3RevoluteJoint_GetTargetAngle(id));
	F(b3RevoluteJoint_GetAngle(id));
	N(b3RevoluteJoint_IsLimitEnabled(id));
	F(b3RevoluteJoint_GetLowerLimit(id));
	F(b3RevoluteJoint_GetUpperLimit(id));
	N(b3RevoluteJoint_IsMotorEnabled(id));
	F(b3RevoluteJoint_GetMotorSpeed(id));
	F(b3RevoluteJoint_GetMotorTorque(id));
	F(b3RevoluteJoint_GetMaxMotorTorque(id));
}
static void change_revolute_joint(b3JointId id, int which) {
	if (which==0) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3RevoluteJoint_EnableSpring(id, v0); }
	if (which==1) { float v0 = rnd(0.5f, 5.0f); b3RevoluteJoint_SetSpringHertz(id, v0); }
	if (which==2) { float v0 = rnd(0.0f, 1.0f); b3RevoluteJoint_SetSpringDampingRatio(id, v0); }
	if (which==3) { float v0 = rnd(0.0f, 1.0f); b3RevoluteJoint_SetTargetAngle(id, v0); }
	if (which==4) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3RevoluteJoint_EnableLimit(id, v0); }
	if (which==5) { float v0 = rnd(-1.0f, 0.0f); float v1 = rnd(1.0f, 3.0f); b3RevoluteJoint_SetLimits(id, v0, v1); }
	if (which==6) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3RevoluteJoint_EnableMotor(id, v0); }
	if (which==7) { float v0 = rnd(0.0f, 1.0f); b3RevoluteJoint_SetMotorSpeed(id, v0); }
	if (which==8) { float v0 = rnd(0.0f, 1.0f); b3RevoluteJoint_SetMaxMotorTorque(id, v0); }
}
#define CHANGES_REVOLUTE_JOINT 9
static void look_spherical_joint(b3JointId id) {
	N(b3SphericalJoint_IsConeLimitEnabled(id));
	F(b3SphericalJoint_GetConeLimit(id));
	F(b3SphericalJoint_GetConeAngle(id));
	N(b3SphericalJoint_IsTwistLimitEnabled(id));
	F(b3SphericalJoint_GetLowerTwistLimit(id));
	F(b3SphericalJoint_GetUpperTwistLimit(id));
	F(b3SphericalJoint_GetTwistAngle(id));
	N(b3SphericalJoint_IsSpringEnabled(id));
	F(b3SphericalJoint_GetSpringHertz(id));
	F(b3SphericalJoint_GetSpringDampingRatio(id));
	Q4(b3SphericalJoint_GetTargetRotation(id));
	N(b3SphericalJoint_IsMotorEnabled(id));
	V3(b3SphericalJoint_GetMotorVelocity(id));
	V3(b3SphericalJoint_GetMotorTorque(id));
	F(b3SphericalJoint_GetMaxMotorTorque(id));
}
static void change_spherical_joint(b3JointId id, int which) {
	if (which==0) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3SphericalJoint_EnableConeLimit(id, v0); }
	if (which==1) { float v0 = rnd(0.0f, 1.0f); b3SphericalJoint_SetConeLimit(id, v0); }
	if (which==2) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3SphericalJoint_EnableTwistLimit(id, v0); }
	if (which==3) { float v0 = rnd(-1.0f, 0.0f); float v1 = rnd(1.0f, 3.0f); b3SphericalJoint_SetTwistLimits(id, v0, v1); }
	if (which==4) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3SphericalJoint_EnableSpring(id, v0); }
	if (which==5) { float v0 = rnd(0.5f, 5.0f); b3SphericalJoint_SetSpringHertz(id, v0); }
	if (which==6) { float v0 = rnd(0.0f, 1.0f); b3SphericalJoint_SetSpringDampingRatio(id, v0); }
	if (which==7) { b3Quat v0 = qr(); b3SphericalJoint_SetTargetRotation(id, v0); }
	if (which==8) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3SphericalJoint_EnableMotor(id, v0); }
	if (which==9) { b3Vec3 v0 = r3_(); b3SphericalJoint_SetMotorVelocity(id, v0); }
	if (which==10) { float v0 = rnd(0.0f, 1.0f); b3SphericalJoint_SetMaxMotorTorque(id, v0); }
}
#define CHANGES_SPHERICAL_JOINT 11
static void look_weld_joint(b3JointId id) {
	F(b3WeldJoint_GetLinearHertz(id));
	F(b3WeldJoint_GetLinearDampingRatio(id));
	F(b3WeldJoint_GetAngularHertz(id));
	F(b3WeldJoint_GetAngularDampingRatio(id));
}
static void change_weld_joint(b3JointId id, int which) {
	if (which==0) { float v0 = rnd(0.5f, 5.0f); b3WeldJoint_SetLinearHertz(id, v0); }
	if (which==1) { float v0 = rnd(0.0f, 1.0f); b3WeldJoint_SetLinearDampingRatio(id, v0); }
	if (which==2) { float v0 = rnd(0.5f, 5.0f); b3WeldJoint_SetAngularHertz(id, v0); }
	if (which==3) { float v0 = rnd(0.0f, 1.0f); b3WeldJoint_SetAngularDampingRatio(id, v0); }
}
#define CHANGES_WELD_JOINT 4
static void look_wheel_joint(b3JointId id) {
	N(b3WheelJoint_IsSuspensionEnabled(id));
	F(b3WheelJoint_GetSuspensionHertz(id));
	F(b3WheelJoint_GetSuspensionDampingRatio(id));
	N(b3WheelJoint_IsSuspensionLimitEnabled(id));
	F(b3WheelJoint_GetLowerSuspensionLimit(id));
	F(b3WheelJoint_GetUpperSuspensionLimit(id));
	N(b3WheelJoint_IsSpinMotorEnabled(id));
	F(b3WheelJoint_GetSpinMotorSpeed(id));
	F(b3WheelJoint_GetMaxSpinTorque(id));
	F(b3WheelJoint_GetSpinSpeed(id));
	F(b3WheelJoint_GetSpinTorque(id));
	N(b3WheelJoint_IsSteeringEnabled(id));
	F(b3WheelJoint_GetSteeringHertz(id));
	F(b3WheelJoint_GetSteeringDampingRatio(id));
	F(b3WheelJoint_GetMaxSteeringTorque(id));
	N(b3WheelJoint_IsSteeringLimitEnabled(id));
	F(b3WheelJoint_GetLowerSteeringLimit(id));
	F(b3WheelJoint_GetUpperSteeringLimit(id));
	F(b3WheelJoint_GetTargetSteeringAngle(id));
	F(b3WheelJoint_GetSteeringAngle(id));
	F(b3WheelJoint_GetSteeringTorque(id));
}
static void change_wheel_joint(b3JointId id, int which) {
	if (which==0) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3WheelJoint_EnableSuspension(id, v0); }
	if (which==1) { float v0 = rnd(0.5f, 5.0f); b3WheelJoint_SetSuspensionHertz(id, v0); }
	if (which==2) { float v0 = rnd(0.0f, 1.0f); b3WheelJoint_SetSuspensionDampingRatio(id, v0); }
	if (which==3) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3WheelJoint_EnableSuspensionLimit(id, v0); }
	if (which==4) { float v0 = rnd(-1.0f, 0.0f); float v1 = rnd(1.0f, 3.0f); b3WheelJoint_SetSuspensionLimits(id, v0, v1); }
	if (which==5) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3WheelJoint_EnableSpinMotor(id, v0); }
	if (which==6) { float v0 = rnd(0.0f, 1.0f); b3WheelJoint_SetSpinMotorSpeed(id, v0); }
	if (which==7) { float v0 = rnd(0.0f, 1.0f); b3WheelJoint_SetMaxSpinTorque(id, v0); }
	if (which==8) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3WheelJoint_EnableSteering(id, v0); }
	if (which==9) { float v0 = rnd(0.5f, 5.0f); b3WheelJoint_SetSteeringHertz(id, v0); }
	if (which==10) { float v0 = rnd(0.0f, 1.0f); b3WheelJoint_SetSteeringDampingRatio(id, v0); }
	if (which==11) { float v0 = rnd(0.0f, 1.0f); b3WheelJoint_SetMaxSteeringTorque(id, v0); }
	if (which==12) { bool v0 = rnd(0.0f, 1.0f)>0.3f; b3WheelJoint_EnableSteeringLimit(id, v0); }
	if (which==13) { float v0 = rnd(-1.0f, 0.0f); float v1 = rnd(1.0f, 3.0f); b3WheelJoint_SetSteeringLimits(id, v0, v1); }
	if (which==14) { float v0 = rnd(0.0f, 1.0f); b3WheelJoint_SetTargetSteeringAngle(id, v0); }
}
#define CHANGES_WHEEL_JOINT 15
