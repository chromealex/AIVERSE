import test from 'node:test';
import assert from 'node:assert/strict';
import {readCreatorValue,normalizeCreatorNumber,rgbToHex,hexToRgb,creatorWireValue,activeExpressionCount} from '../src/panels/humanCreatorSchema.ts';
const dna={skin:{melanin:.42,melaninColor:[.52,.34,.25]},expressionRest:[0,.5,0],rig:{optionalBones:['a']}};
test('reads dotted DNA paths including array channels',()=>{
 assert.equal(readCreatorValue(dna,'skin.melanin'),.42);
 assert.equal(readCreatorValue(dna,'expressionRest.1'),.5);
 assert.equal(readCreatorValue(dna,'skin.missing.deep'),undefined);
});
test('numeric fields clamp to native limits and integers snap',()=>{
 const f={key:'skin.melanin',label:'',kind:'number',min:0,max:1,step:.01};
 assert.equal(normalizeCreatorNumber(f,2),1);assert.equal(normalizeCreatorNumber(f,-1),0);assert.equal(normalizeCreatorNumber(f,NaN),null);
 assert.equal(normalizeCreatorNumber({...f,min:4,max:8192,step:1},511.6),512);
});
test('colours round trip through hex',()=>{
 assert.equal(rgbToHex([1,0,.5]),'#ff0080');
 assert.deepEqual(hexToRgb('#ff0080'),[1,0,.502]);assert.equal(hexToRgb('red'),null);
});
test('wire values reject what native validation would reject',()=>{
 assert.deepEqual(creatorWireValue({key:'rig.optionalBones',label:'',kind:'bones'},' a, b ,,'),['a','b']);
 assert.equal(creatorWireValue({key:'id',label:'',kind:'string'},''),null);
 assert.equal(creatorWireValue({key:'seed',label:'',kind:'integer'},-3),null);
 assert.equal(creatorWireValue({key:'eyes.irisColor',label:'',kind:'color'},[1,2]),null);
});
test('counts active expression channels',()=>{
 assert.equal(activeExpressionCount({document:{dna}}),1);assert.equal(activeExpressionCount(null),0);
});
test('face mesh guess takes every head part, never body or clothing',async()=>{
 const {guessFaceMeshes}=await import('../src/panels/humanCreatorSchema.ts');
 assert.deepEqual(guessFaceMeshes(['Ada_FaceMesh_LOD0','Ada_FaceMesh_LOD1','Eyebrows_M_Thin_CardsMesh_Group0_LOD0','Hair_S_Coil_CardsMesh_Group0_LOD0','f_med_nrw_body_LOD0','f_med_nrw_top_shirt_nrm_Cinematic_LOD0','Ada_eyeLeft_LOD0']),
  ['Ada_FaceMesh_LOD0','Eyebrows_M_Thin_CardsMesh_Group0_LOD0','Hair_S_Coil_CardsMesh_Group0_LOD0','Ada_eyeLeft_LOD0']);
 assert.deepEqual(guessFaceMeshes(['body','shirt_top']),[]);
});
test('blend of two looks interpolates within schema limits',async()=>{
 const {blendLooks}=await import('../src/panels/humanCreatorSchema.ts');
 const schema=[{key:'skin.melanin',label:'',min:0,max:1,initial:.4},{key:'body.height',label:'',min:.8,max:1.2,initial:1}];
 const a={version:1,values:{'skin.melanin':.2},materials:{Face:'skin'}},b={version:1,values:{'skin.melanin':.8,'body.height':1.2},materials:{Face:'cloth'}};
 const mid=blendLooks(a,b,.5,schema);
 assert.ok(Math.abs(mid.values['skin.melanin']-.5)<1e-9);assert.ok(Math.abs(mid.values['body.height']-1.1)<1e-9);assert.equal(mid.materials.Face,'cloth');
 assert.deepEqual(blendLooks(a,b,0,schema).values,{'skin.melanin':.2});assert.equal(blendLooks(a,b,-3,schema).materials.Face,'skin');
});
test('face blend circle: archetype weights, regions and limits',async()=>{
 const {blendWeights,blendFace,archetypePoint,FACE_ARCHETYPES}=await import('../src/panels/humanCreatorSchema.ts');
 const w=blendWeights([0,0]);assert.ok(Math.abs(w.reduce((a,b)=>a+b,0)-1)<1e-9);assert.ok(w.every(v=>Math.abs(v-w[0])<1e-9),'centre = equal mix');
 const at=blendWeights(archetypePoint(2));assert.equal(at[2],1);
 const schema=[{key:'width',min:-.3,max:.3},{key:'noseWidth',min:-.3,max:.3},{key:'jawWidth',min:-.3,max:.3}];
 const broad=blendFace(archetypePoint(2),{},schema);assert.equal(broad.width,FACE_ARCHETYPES[2].values.width);
 const noNose=blendFace(archetypePoint(2),{'Нос':0},schema);assert.equal(noNose.noseWidth,undefined);assert.equal(noNose.jawWidth,FACE_ARCHETYPES[2].values.jawWidth);
 const tight=blendFace(archetypePoint(2),{},[{key:'width',min:-.1,max:.1}]);assert.equal(tight.width,.1);
});
test('sculpt zones name strokes the way the artist reads the face',async()=>{
 const {sculptZone}=await import('../src/panels/humanCreatorSchema.ts');
 assert.equal(sculptZone([.5,.5,1]),'Нос');assert.equal(sculptZone([.3,.5,.9]),'Скула слева');
 assert.equal(sculptZone([.7,.6,.9]),'Глаза справа');assert.equal(sculptZone([.5,.15,.9]),'Подбородок');
});
test('viewport pick maps head points to face-blend parts',async()=>{
 const {faceRegionAt}=await import('../src/panels/humanCreatorSchema.ts');
 assert.equal(faceRegionAt([.5,.5,1]),'Нос');assert.equal(faceRegionAt([.3,.5,.9]),'Скулы и овал');
 assert.equal(faceRegionAt([.5,.28,1]),'Рот');assert.equal(faceRegionAt([.5,.15,.9]),'Челюсть');assert.equal(faceRegionAt([.5,.02,.9]),null);
});
test('a part with its own handle blends independently of the rest',async()=>{
 const {blendFace,FACE_ARCHETYPES,archetypePoint}=await import('../src/panels/humanCreatorSchema.ts');
 const schema=[{key:'noseWidth',min:-1,max:1},{key:'jawWidth',min:-1,max:1}];
 const all=Object.fromEntries(['Нос','Глаза','Рот','Челюсть','Брови','Скулы и овал'].map(k=>[k,1]));
 const base=archetypePoint(0),wide=archetypePoint(FACE_ARCHETYPES.findIndex(a=>a.values.noseWidth>0));
 const plain=blendFace(base,all,schema),solo=blendFace(base,all,schema,FACE_ARCHETYPES,{'Нос':wide});
 assert.equal(solo.jawWidth??0,plain.jawWidth??0);assert.notEqual(solo.noseWidth??0,plain.noseWidth??0);
});
test('random look leaves locked parts alone and stays in believable ranges',async()=>{
 const {randomLook}=await import('../src/panels/humanCreatorSchema.ts');
 let seed=1;const rnd=()=>{seed=(seed*16807)%2147483647;return seed/2147483647;};
 const base={'body.height':1,'hair.melanin':.72};
 const out=randomLook(base,['body'],rnd);
 assert.equal(out['body.height'],1);assert.ok(out['hair.melanin']>=.1&&out['hair.melanin']<=.98);assert.ok(out['skin.exposure']>=-.6&&out['skin.exposure']<=.6);
});
test('a Russian description becomes a look draft',async()=>{
 const {describeToLook}=await import('../src/panels/humanCreatorSchema.ts');
 const d=describeToLook('Пожилой рыжий рыбак, обветренная кожа, голубые глаза, широкое лицо, высокий');
 assert.equal(d.values['hair.redness'],.9);assert.equal(d.values['eyes.irisB'],.7);assert.equal(d.values['body.height'],1.1);
 assert.equal(d.face,'broad');assert.ok(d.matched.includes('обветренная кожа'));
 assert.deepEqual(describeToLook('просто человек').matched,[]);
});
test('age control is neutral at 30 and greys and roughens with age',async()=>{
 const {ageLook,lookAge}=await import('../src/panels/humanCreatorSchema.ts');
 assert.equal(ageLook(30)['hair.gray'],0);assert.equal(ageLook(30)['skin.roughness'],.62);
 assert.ok(ageLook(70)['hair.gray']>.7&&ageLook(70)['skin.roughness']>.75);
 assert.ok(Math.abs(lookAge(ageLook(70))-70)<=2);
});

test('portrait age survives variations, manual gray and look blending',async()=>{
 const {randomLook,ageLook,lookAge,blendLooks}=await import('../src/panels/humanCreatorSchema.ts');
 for(const seed of [0,.1,.5,.99]){
  const young=randomLook(ageLook(34),[],()=>seed),old=randomLook(ageLook(70),[],()=>seed);
  assert.equal(lookAge(young),34);assert.equal(lookAge(old),70);
  assert.ok(young['hair.gray']<.03&&old['hair.gray']>.65);
 }
 const fixed={...ageLook(34),'portrait.lockGray':1,'hair.gray':.7518,'brows.gray':.2};
 assert.equal(ageLook(70,fixed)['hair.gray'],.7518);
 const next=randomLook(fixed,[],()=>.35);
 assert.equal(next['hair.gray'],.7518);assert.equal(next['brows.gray'],.2);assert.equal(lookAge(next),34);
 const a={version:1,values:fixed,materials:{},hairstyle:'abcdef0123456789abcdef0123456789'};
 const b={version:1,values:{},materials:{}};
 assert.equal(blendLooks(a,b,.1,[]).hairstyle,a.hairstyle);assert.equal(blendLooks(a,b,.9,[]).hairstyle,undefined);
});

import {mergeFaceRegion,presetFace,resetFaceRegion} from '../src/panels/humanCreatorSchema.ts';
test('shape presets preserve portable v1 faces and respect the model binding and explicit neutral',()=>{
 const face={version:1,meshes:['Head'],values:{noseTip:.02},landmarks:[]};
 assert.equal(presetFace({look:{}},'a',face),face);
 assert.equal(presetFace({modelGuid:'a',face:null},'a',face),null);
 assert.equal(presetFace({modelGuid:'a',face},'a',null),face);
 assert.throws(()=>presetFace({modelGuid:'b',face},'a',null));
});
test('resetting nose preserves sculpt and jaw without mutating history',()=>{
 const face={values:{noseTip:.02,noseBridge:.03,chinWidth:.1},landmarks:[{}],meshes:['Head']};
 const next=resetFaceRegion(face,'Нос');
 assert.deepEqual(next.values,{chinWidth:.1});
 assert.equal(next.landmarks,face.landmarks);
 assert.equal(face.values.noseTip,.02);
});

test('local blending applies only the chosen zone, including neutral weights',()=>{
 const before={chinWidth:.12,noseTip:.02,browHeight:.04};
 assert.deepEqual(mergeFaceRegion(before,{noseBridge:.03,chinWidth:-.07},'Нос'),
   {chinWidth:.12,browHeight:.04,noseBridge:.03});
 assert.equal(before.noseTip,.02);
});

import * as skin from '../src/panels/humanCreatorSchema.ts';
test('skin variants retain complexion and do not repeat before wrapping',()=>{
 const values={'skinGen.seed':0,'skinGen.amount':.37,'skinGen.tone':.6};
 const seen=new Set();
 for(let i=0;i<65536;i++){
   const patch=skin.nextSkinPattern(values);
   assert.equal(patch['skinGen.amount'],.37);
   assert.equal(patch['skinGen.tone'],undefined);
   values['skinGen.seed']=patch['skinGen.seed'];
   seen.add(values['skinGen.seed']);
 }
 assert.equal(seen.size,65536);
 assert.equal(values['skinGen.seed'],0);
 assert.equal(skin.skinFinish('Матовая',0)['skinGen.amount'],.65);
 assert.equal(skin.skinFinish('С веснушками',.9)['skinGen.seed'],undefined);
 assert.equal(skin.randomLook(values,['skin'])['skinGen.seed'],0);
});
test('blending two skin patterns chooses a discrete seed',()=>{
 const a={values:{'skinGen.seed':7},materials:{}},b={values:{'skinGen.seed':18},materials:{}};
 const fields=[{key:'skinGen.seed',initial:1,min:0,max:65535}];
 assert.equal(skin.blendLooks(a,b,.49,fields).values['skinGen.seed'],7);
 assert.equal(skin.blendLooks(a,b,.51,fields).values['skinGen.seed'],18);
});

import {portraits,blendPortrait} from '../src/panels/humanPortraitPresets.ts';
test('portrait library keeps sculpt, age, body and model links and respects independent locks',()=>{
 const look={version:1,materials:{Face:'skin'},hairstyle:'abc',values:{'portrait.age':61,'body.height':1.1,'skinGen.seed':77,'hair.gray':.5}};
 const face={version:1,meshes:['Head'],landmarks:[{}],values:{jawWidth:.02}};
 assert.equal(new Set(portraits.map(p=>p.name)).size,14);
 assert.equal(new Set(portraits.map(p=>p.region)).size,7);
 for(const p of portraits){
   const schema=Object.keys({...p.skin,...p.hair,...p.iris}).map(key=>({key,initial:0}));
   const faceSchema=Object.keys({...face.values,...p.face}).map(key=>({key,min:-1,max:1}));
   const info={schema,faceSchema};
   const full=blendPortrait(p,look,face,info,[],1);
   assert.deepEqual(full.face.values,p.face);
   assert.equal(full.face.landmarks,face.landmarks);
   assert.equal(full.look.hairstyle,look.hairstyle);
   assert.equal(full.look.values['body.height'],1.1);
   assert.equal(full.look.values['portrait.age'],61);
   assert.equal(full.look.values['hair.gray'],.5);
   assert.equal(full.look.values['eyes.irisB'],p.iris['eyes.irisB']);
   assert.equal(full.look.values['hair.melanin'],p.hair['hair.melanin']);
   assert.equal(blendPortrait(p,look,face,info,[],.4).look.values['skinGen.seed'],77);
   for(const [part,patch] of [['skin',p.skin],['eyes',p.iris],['hair',p.hair]]){
     const locked=blendPortrait(p,look,face,info,[part],1);
     for(const k of Object.keys(patch))assert.equal(locked.look.values[k],look.values[k]);
   }
   assert.equal(blendPortrait(p,look,null,info,['face'],1).face,null);
   assert.throws(()=>blendPortrait(p,look,null,info,[],1));
   assert.throws(()=>blendPortrait(p,look,face,info,[],NaN));
 }
});

import {headFamilies,headRecipe,refreshPortraitLook} from '../src/panels/headLibrary.ts';
test('head geometry blends stay in one topology and use named targets',()=>{
 assert.equal(Object.values(headFamilies).flatMap(Object.keys).length,14);
 const r=headRecipe('Female','iris','ama',.25,'clay');
 assert.deepEqual(r.face.identities,{iris:.75,ama:.25});
 assert.deepEqual(r.look.materials,{});
 assert.equal(r.path,'VividHeads/Female/clay.gltf');
 assert.deepEqual(headRecipe('Male','ren','ren',.5,'short').face.identities,{ren:1});
 assert.throws(()=>headRecipe('Male','ren','iris',.5,'short'));
 assert.throws(()=>headRecipe('Female','iris','ama',NaN,'clay'));
 assert.equal(headRecipe('Male','luca','ren',.5,'bare').look.materials.Hair,undefined);
});

test('refresh binds missing mouth roles without overwriting artist choices',()=>{
 const actor=headRecipe('Female','iris','ama',0,'waves',true).look;
 const old={version:1,materials:{Teeth:'oral'},values:{'mouth.enamel':.68,'mouth.wetness':.82}};
 const updated=refreshPortraitLook(old,actor);
 assert.deepEqual(updated.materials,{Teeth:'oral',Tongue:'oral'});
 assert.equal(updated.values['mouth.enamel'],.68);
 assert.equal(updated.values['mouth.wetness'],.82);
 assert.deepEqual(old.materials,{Teeth:'oral'});
 assert.deepEqual(refreshPortraitLook(old,headRecipe('Male','ren','ren',0,'bare').look).materials,old.materials);
});

test('oral controls target only textured actors with mouth geometry',()=>{
 for(const actor of [false,true])for(const style of ['clay','bare','waves','bob','long','short','curls']){
   const {look}=headRecipe('Male','ren','luca',.5,style,actor);
   const bound=actor && style!=='clay';
   assert.equal(look.materials.Teeth,bound?'teeth':undefined);
   assert.equal(look.materials.Tongue,bound?'oral':undefined);
 }
});

test('clothed actors use the same identities, their own rig and authored eye atlas',()=>{
 const a=headRecipe('Female','iris','ama',.5,'waves',true);
 assert.equal(a.path,'VividActors/Female/iris-waves.gltf');
 assert.deepEqual(a.face.identities,{iris:.5,ama:.5});
 assert.equal(a.look.materials.Outfit,'cloth');
 assert.equal(a.look.materials.Eyes,'eyes');
 assert.equal(a.look.values['eyes.bakedIris'],0);
 assert.ok(a.look.values['eyes.pupilSize'] < a.look.values['eyes.irisSize']);
 assert.ok(a.look.values['eyes.irisB'] > a.look.values['eyes.irisR']);
 const other=headRecipe('Female','ama','iris',0,'bare');
 assert.equal(other.look.materials.Eyes,'eyes');
 assert.ok(other.look.values['brows.coverage'] > a.look.values['brows.coverage']);
 assert.ok(other.look.values['brows.melanin'] > a.look.values['brows.melanin']);
 assert.equal(a.look.values['lashes.coverage'],.78);
 assert.ok(other.look.values['eyes.irisB'] < other.look.values['eyes.irisR']);
 assert.equal(a.look.values['eyes.centerV'],.703);
 assert.equal(a.look.values['hair.diffuseDetail'],.9);
 assert.equal(a.look.values['skin.normal'],1.1);
 assert.equal(a.look.values['hair.shineWidth'],.32);
 assert.equal(a.look.values['hair.shine'],.15);
 assert.ok(a.look.values['eyes.pupilSize'] < .4*a.look.values['eyes.irisSize']);
 assert.ok(a.look.values['eyes.scleraLightness'] >= .5 && a.look.values['eyes.redness'] > .15);
 assert.ok(a.look.values['eyes.tearFilm'] < .55 && a.look.values['eyes.roughness'] >= .3);
 const bust=headRecipe('Female','iris','ama',.5,'bare');
 for(const key of ['skin.complexion','skin.vividLips','skin.normal','skin.scatterMm','eyes.lidShadow','brows.fibreDetail']){
   assert.ok(bust.look.values[key]>0);
   assert.equal(bust.look.values[key],a.look.values[key]);
 }
 assert.deepEqual(headRecipe('Female','iris','ama',0,'clay',true).look.values,{});
 assert.equal(headRecipe('Male','ren','luca',0,'clay',true).look.materials.Skin,undefined);
 assert.equal(headRecipe('Female','iris','ama',0,'bare').look.materials.Outfit,undefined);
});

import {patientAppearance} from '../src/medical-sdk/patientAppearance.ts';
test('patient transfer keeps a blended identity and drops unavailable project bindings',()=>{
 const {look,face}=headRecipe('Female','iris','ama',.25,'waves',true);
 const saved={name:'sample',modelGuid:'local',look,face};
 assert.deepEqual(patientAppearance(saved,[{guid:'local'}]),{name:'sample',guid:'local',look,face});
 assert.deepEqual(patientAppearance(saved,[{guid:'other'}]),{name:'sample',look});
 assert.deepEqual(patientAppearance({name:'old',look},[]),{name:'old',look});
});
