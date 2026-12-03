const assert=require('node:assert/strict');
const {appearanceRole}=require('./bake_materials.cjs');
for(const [name,expected] of [['Eyebrows_M_Thin','brows'],['Hair_S_Coil','hair'],['Beard','beard'],['Moustache','beard']]){
 for(const suffix of ['','__coverage_core']){
  assert.equal(appearanceRole({kind:'hair',material_name:name+suffix}),expected);
 }
}
for(const [face_slot,expected] of [['eyelashes','lashes'],['teeth','teeth'],['tongue','oral'],['gums','oral']]){
 assert.equal(appearanceRole({kind:'face',face_slot}),expected);
}
assert.equal(appearanceRole({kind:'face',params:{eye_pole_uv:[.5,.5]}}),'eyes');
assert.equal(appearanceRole({kind:'other'}),null);
console.log('VIVID package material roles passed');
