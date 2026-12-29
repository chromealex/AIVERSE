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
