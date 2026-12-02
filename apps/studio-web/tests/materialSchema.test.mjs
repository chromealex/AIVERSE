import test from 'node:test';
import assert from 'node:assert/strict';
import {MATERIAL_PRESETS,MATERIAL_EDIT_KEYS,materialFields,materialNames,materialSwatchColor,editablePatch,MACRO_EDIT_KEYS,isMacroField,visibleMacroFields,materialWithMacroInheritance,editMaterialDraft} from '../src/panels/materialSchema.ts';
test('PBR field metadata exactly matches native allowlist',()=>{
 assert.deepEqual(materialFields({}).map(f=>f.key),[...MATERIAL_EDIT_KEYS]);
});
test('draft values override material without mutating source',()=>{
 const source={metallic:.8,roughness:.15};
 const fields=materialFields(source,{roughness:.5});
 assert.equal(fields[0].value,.8);assert.equal(fields[1].value,.5);
 assert.deepEqual(source,{metallic:.8,roughness:.15});
});
test('invalid library entries are excluded',()=>{
 assert.deepEqual(materialNames({library:{gold:{metallic:1},bad:null,z:'string',wood:{}}}),['gold','wood']);
});
test('color swatch clamps invalid channels',()=>{
 assert.equal(materialSwatchColor({color:[1,0,.5]}),'rgb(255 0 128)');
 assert.equal(materialSwatchColor({color:[20,-1,NaN]}),'rgb(255 0 160)');
});
test('patch output strips unsupported fields',()=>{
 assert.deepEqual(editablePatch({roughness:.4,shaderGraph:'unsafe',texture:'0123456789abcdef0123456789abcdef'}),{roughness:.4,texture:'0123456789abcdef0123456789abcdef'});
});

test('creation preset registry stays within native whitelist',()=>{
 assert.deepEqual([...MATERIAL_PRESETS],['matte','metal','glass','triplanar']);
});

test('receiver shadow diffusion defaults to zero and survives authoring patches',()=>{
 const field=materialFields({}).find(f=>f.key==='shadowDiffusion');
 assert.equal(field.value,0);assert.equal(field.min,0);assert.equal(field.max,1);
 assert.equal(materialFields({shadowDiffusion:.025}).find(f=>f.key==='shadowDiffusion').value,.025);
 assert.deepEqual(editablePatch({shadowDiffusion:.125}),{shadowDiffusion:.125});
});
test('subsurface controls default off and retain linear RGB',()=>{
 const fields=materialFields({sssColor:[1,.4,.2],sssStrength:.6});
 assert.equal(fields.find(f=>f.key==='sssStrength')?.value,.6);
 assert.equal(fields.find(f=>f.key==='sssColor')?.value,'1,0.4,0.2');
 assert.equal(materialFields({}).find(f=>f.key==='sssStrength')?.value,0);
 assert.equal(materialFields({}).find(f=>f.key==='sssThickness')?.value,0);
 assert.equal(materialFields({sssThickness:.06}).find(f=>f.key==='sssThickness')?.value,.06);
 assert.deepEqual(editablePatch({sssScale:.4,sssColor:'1,0.4,0.2'}),{sssScale:.4,sssColor:'1,0.4,0.2'});
});

test('texture reference slots share typed asset picker and have string defaults',()=>{
 const keys=['texture','normalMap','emissiveMap','teamMask','metallicRoughnessMap','occlusionMap'];
 const fields=materialFields({});
 for(const key of keys){
  const field=fields.find(f=>f.key===key);
  assert.equal(field?.type,'asset');
  assert.deepEqual(field?.assetKinds,['image']);
  assert.equal(field?.value,'');
 }
 const withPaths=materialFields({texture:'content/textures/stone.png'},{
  texture:'0123456789abcdef0123456789abcdef'
 });
 assert.equal(withPaths.find(f=>f.key==='texture')?.value,'0123456789abcdef0123456789abcdef');
});

test('thin transmission remains independent of the SSS draft',()=>{
 const fields=materialFields({thinTransmission:.35,sssScale:.8},{sssScale:.2});
 assert.equal(fields.find(f=>f.key==='thinTransmission')?.value,.35);
 assert.equal(fields.find(f=>f.key==='sssScale')?.value,.2);
 assert.equal(materialFields({}).find(f=>f.key==='thinTransmission')?.value,0);
 assert.deepEqual(editablePatch({thinTransmission:.35,sssScale:.8}),{thinTransmission:.35,sssScale:.8});
});

test('additive material modes can be selected and retained in a draft',()=>{
 const alpha=materialFields({}).find(f=>f.key==='alpha');
 for(const mode of ['additive','additive-unweighted']){
  assert.ok(alpha.options.some(option=>option.value===mode));
  assert.equal(materialFields({alpha:mode}).find(f=>f.key==='alpha').value,mode);
  assert.deepEqual(editablePatch({alpha:mode}),{alpha:mode});
 }
});

test('universal subsurface block: preset list and nested field reads',()=>{
 const fields=materialFields({subsurface:{preset:'wax',thickness:.2,transmissionTint:[1,.5,.25],localLights:false}});
 const get=key=>fields.find(f=>f.key===key);
 assert.equal(get('subsurface.preset')?.value,'wax');
 assert.equal(get('subsurface.thickness')?.value,.2);
 assert.equal(get('subsurface.transmissionTint')?.value,'1,0.5,0.25');
 assert.equal(get('subsurface.localLights')?.value,false);
 assert.equal(get('subsurface.mode')?.value,'none');
 assert.equal(materialFields({subsurface:'foliage'}).find(f=>f.key==='subsurface.preset')?.value,'foliage');
 assert.ok(get('subsurface.preset')?.options?.some(o=>o.value==='lampshade'));
 assert.deepEqual(editablePatch({'subsurface.strength':.4,'subsurface.mode':'volume'}),{'subsurface.strength':.4,'subsurface.mode':'volume'});
});

test('MACRO is off by default and has grouped conditional fields',()=>{
 const fields=materialFields({});
 const get=key=>fields.find(f=>f.key==='aiverseMacro.'+key);
 assert.equal(get('mode').value,'off');
 assert.equal(get('tileMetres').value,'1,1');
 assert.equal(get('maxDetail').integer,true);
 assert.deepEqual(visibleMacroFields(fields).map(f=>f.key),['aiverseMacro.mode']);
 const granular=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular'}));
 assert.ok(granular.some(f=>f.key==='aiverseMacro.grain.seed'));
 assert.equal(granular.find(f=>f.key==='aiverseMacro.grain.layoutVersion').value,1);
 assert.equal(visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.layoutVersion':2})).find(f=>f.key==='aiverseMacro.grain.layoutVersion').value,2);
 const faceted=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.layoutVersion':3})).find(f=>f.key==='aiverseMacro.grain.layoutVersion');
 assert.equal(faceted.value,3);assert.equal(faceted.max,10);
 const packed=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.layoutVersion':4})).find(f=>f.key==='aiverseMacro.grain.layoutVersion');
 assert.equal(packed.value,4);
 const pore=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.layoutVersion':7}));
 assert.equal(pore.find(f=>f.key==='aiverseMacro.grain.layoutVersion').value,7);
 const flake=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.layoutVersion':9,'aiverseMacro.grain.minAspect':1}));
 assert.equal(flake.find(f=>f.key==='aiverseMacro.grain.layoutVersion').value,9);
 assert.equal(flake.find(f=>f.key==='aiverseMacro.grain.minAspect').value,1);
 const fibres=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.layoutVersion':6,'aiverseMacro.appearance.pattern':'fibresV'}));
 assert.equal(fibres.find(f=>f.key==='aiverseMacro.grain.layoutVersion').value,6);
 const pattern=fibres.find(f=>f.key==='aiverseMacro.appearance.pattern');
 assert.equal(pattern.value,'fibresV');
 assert.ok(['sedimentLight','sedimentDark'].every(id=>pattern.options.some(option=>option.value===id)));
 const optics=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'normal','aiverseMacro.appearance.roughnessVariation':.5,'aiverseMacro.appearance.anisotropy':.8}));
 assert.equal(optics.find(f=>f.key==='aiverseMacro.appearance.roughnessVariation').value,.5);
 assert.equal(optics.find(f=>f.key==='aiverseMacro.appearance.anisotropy').value,.8);
 assert.equal(optics.find(f=>f.key==='aiverseMacro.appearance.anisotropy').max,1);
 const dielectric=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'normal','aiverseMacro.appearance.dielectricIor':1.31,'aiverseMacro.appearance.diffuseCoupling':.65}));
 assert.equal(dielectric.find(f=>f.key==='aiverseMacro.appearance.dielectricIor').value,1.31);
 assert.equal(dielectric.find(f=>f.key==='aiverseMacro.appearance.dielectricIor').max,2.5);
 assert.equal(dielectric.find(f=>f.key==='aiverseMacro.appearance.diffuseCoupling').value,.65);
 const slab=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'normal','aiverseMacro.maxDetail':1,'aiverseMacro.transmission.strength':1,'aiverseMacro.transmission.ior':1.31}));
 assert.equal(slab.find(f=>f.key==='aiverseMacro.transmission.ior').value,1.31);
 assert.equal(slab.find(f=>f.key==='aiverseMacro.transmission.thicknessMetres').value,.005);
 assert.ok(!granular.some(f=>f.key.startsWith('aiverseMacro.transmission.')));
 const coated=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.coating.kind':'snow','aiverseMacro.coating.coverage':.65}));
 assert.equal(coated.find(f=>f.key==='aiverseMacro.coating.kind').value,'snow');
 assert.equal(coated.find(f=>f.key==='aiverseMacro.coating.coverage').value,.65);
 assert.equal(coated.find(f=>f.key==='aiverseMacro.coating.thicknessMetres').max,.05);
 assert.equal(coated.find(f=>f.key==='aiverseMacro.coating.scaleMetres').min,1/65536);
 assert.equal(granular.find(f=>f.key==='aiverseMacro.grain.microShadowStrength').value,0);
 const shaded=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'granular','aiverseMacro.grain.microShadowStrength':.65})).find(f=>f.key==='aiverseMacro.grain.microShadowStrength');
 assert.equal(shaded.value,.65);assert.equal(shaded.max,1);
 assert.equal(granular.find(f=>f.key==='aiverseMacro.heightTexture').type,'asset');
 const height=visibleMacroFields(materialFields({}, {'aiverseMacro.mode':'normalHeight'}));
 assert.equal(height.find(f=>f.key==='aiverseMacro.heightTexture').type,'asset');
 assert.ok(!height.some(f=>f.key==='aiverseMacro.grain.seed'));
 assert.deepEqual(fields.filter(f=>isMacroField(f.key)).map(f=>f.key),[...MACRO_EDIT_KEYS]);
});
test('MACRO preserves exact uint64 seed and nearest inherited block',()=>{
 const base={aiverseMacro:{version:1,mode:'granular',tileMetres:[.125,.25],grain:{seed:'18446744073709551615',cellMetres:.0005}}};
 const child={base:'base',roughness:.5};
 const effective=materialWithMacroInheritance(child,{base});
 const fields=materialFields(effective,{'aiverseMacro.grain.cellMetres':.001});
 const get=key=>fields.find(f=>f.key==='aiverseMacro.'+key)?.value;
 assert.equal(get('mode'),'granular');
 assert.equal(get('tileMetres'),'0.125,0.25');
 assert.equal(get('grain.seed'),'18446744073709551615');
 assert.equal(get('grain.cellMetres'),.001);
 assert.equal(child.aiverseMacro,undefined);
 const off={base:'base',aiverseMacro:{version:1,mode:'off'}};
 assert.equal(visibleMacroFields(materialFields(materialWithMacroInheritance(off,{base})))[0].value,'off');
 assert.deepEqual(editablePatch({'aiverseMacro.grain.seed':'18446744073709551615','aiverseMacro.appearance.strength':.3,'aiverseMacro.version':2,'aiverseMacro.unknown':1}),{'aiverseMacro.grain.seed':'18446744073709551615','aiverseMacro.appearance.strength':.3});
 const cyclic={base:'self'};
 assert.equal(materialWithMacroInheritance(cyclic,{self:cyclic}),cyclic);
});

test('MACRO mode changes remove only incompatible pending height reference',()=>{
 const draft={'aiverseMacro.mode':'normalHeight','aiverseMacro.heightTexture':'asset-guid','aiverseMacro.maxDetail':3};
 const next=editMaterialDraft(draft,'aiverseMacro.mode','granular');
 assert.deepEqual(next,{...draft,'aiverseMacro.mode':'granular'});
 assert.equal(editMaterialDraft(next,'aiverseMacro.mode','normal')['aiverseMacro.heightTexture'],undefined);
 assert.equal(draft['aiverseMacro.heightTexture'],'asset-guid');
 assert.equal(editMaterialDraft(draft,'aiverseMacro.mode','off')['aiverseMacro.heightTexture'],'asset-guid');
 assert.equal(MACRO_EDIT_KEYS.length,37);
 const own={use:'other',base:'base'};
 const base={aiverseMacro:{version:1,mode:'normal',tileMetres:[1,1]}};
 const other={aiverseMacro:{version:1,mode:'off'}};
 assert.equal(materialWithMacroInheritance(own,{base,other}).aiverseMacro,base.aiverseMacro);
});
