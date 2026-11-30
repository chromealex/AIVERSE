const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const {createRequire}=require('node:module');
const {bakeMaterials,linear,srgb,coverageDownscale,MAX_COVERAGE_SIZE}=require('./bake_materials.cjs');
(async()=>{
 const [tooling,tempRoot]=process.argv.slice(2);
 const load=createRequire(path.resolve(tooling,'package.json'));
 const {Document}=load('@gltf-transform/core');const sharp=load('sharp');
 const dir=fs.mkdtempSync(path.join(tempRoot,'vivid-material-test-'));
 // Deliberately different R and A: coverage must come from R, not input alpha.
 const source=Buffer.from([0,70,80,255,128,90,100,0]);
 await sharp(source,{raw:{width:2,height:1,channels:4}}).png().toFile(path.join(dir,'mask.png'));
 const doc=new Document();
 const hair=doc.createMaterial('hair'),cloth=doc.createMaterial('cloth');
 const lash=doc.createMaterial('eyelashes');
 const positions=doc.createAccessor().setType('VEC3').setArray(new Float32Array(9));
 const primitive=doc.createPrimitive().setMaterial(hair).setAttribute('POSITION',positions);
 const mesh=doc.createMesh().addPrimitive(primitive);
 await bakeMaterials(doc,{materials:[
  {material_name:'hair',kind:'hair',textures:{alpha_r:'mask.png'},params:{alpha_channel:'r',roughness:.6}},
  {material_name:'eyelashes',kind:'face_accessory',textures:{alpha:'mask.png',basecolor:'must-not-read.png'},params:{base_color:[.05,.04,.03,1],roughness:.7}},
  {material_name:'cloth',kind:'cloth',textures:{mask:'mask.png'},params:{mask_channel:'r',diffuse_color_1:[.1,.2,.3,1],diffuse_color_2:[.8,.7,.6,1],roughness:.7,metallic:0}}
 ]},dir,sharp);
 const h=await sharp(hair.getBaseColorTexture().getImage()).raw().toBuffer();
 assert.deepEqual([...h],[Math.round(srgb(70/255)*255),Math.round(srgb(80/255)*255),255,0,Math.round(srgb(90/255)*255),Math.round(srgb(100/255)*255),255,128]);
 assert.equal(hair.getAlphaMode(),'BLEND');
 assert.equal(lash.getAlphaMode(),'BLEND');
 assert.deepEqual([...await sharp(lash.getBaseColorTexture().getImage()).raw().toBuffer()],[255,255,255,0,255,255,255,128]);
 assert.equal(mesh.listPrimitives().length,2);
 const core=mesh.listPrimitives()[1];
 assert.equal(core.getAttribute('POSITION'),positions);
 assert.equal(core.getMaterial().getAlphaMode(),'MASK');
 assert.equal(core.getMaterial().getAlphaCutoff(),.5);
 // Own image for the alpha-tested core (coverage-preserving mips), same pixels as the blended fringe.
 assert.notEqual(core.getMaterial().getBaseColorTexture(),hair.getBaseColorTexture());
 assert.deepEqual(Buffer.from(core.getMaterial().getBaseColorTexture().getImage()),Buffer.from(hair.getBaseColorTexture().getImage()));
 const c=await sharp(cloth.getBaseColorTexture().getImage()).raw().toBuffer();
 for(let i=0;i<3;i++) {
  assert.equal(c[i],Math.round(srgb([.1,.2,.3][i])*255));
  assert.equal(c[4+i],Math.round(srgb([.1,.2,.3][i]+([.8,.7,.6][i]-[.1,.2,.3][i])*128/255)*255));
 }
 for(const v of [0,.01,.3,.8,1])assert.ok(Math.abs(linear(srgb(v))-v)<1e-6);
 // Path validation tested with a real material rather than relying on decoder errors.
 const unsafe=new Document();unsafe.createMaterial('hair');
 await assert.rejects(()=>bakeMaterials(unsafe,{materials:[{material_name:'hair',kind:'hair',textures:{alpha_r:'../outside.png'},params:{}}]},dir,sharp),/Unsafe texture path/);
 const alphaDoc=new Document();const alphaLash=alphaDoc.createMaterial('eyelashes');
 await sharp(Buffer.from([255,255,255,0,255,255,255,128]),{raw:{width:2,height:1,channels:4}}).png().toFile(path.join(dir,'alpha-coverage.png'));
 await bakeMaterials(alphaDoc,{materials:[{material_name:'eyelashes',kind:'face_accessory',textures:{alpha:'alpha-coverage.png'},params:{base_color:[.05,.04,.03,1],roughness:.7}}]},dir,sharp);
 assert.deepEqual([...await sharp(alphaLash.getBaseColorTexture().getImage()).raw().toBuffer()],[255,255,255,0,255,255,255,128]);
 const eyeDoc=new Document();const ocular=eyeDoc.createMaterial('eyeshell'),wet=eyeDoc.createMaterial('eyeEdge');
 await bakeMaterials(eyeDoc,{materials:[{material_name:'eyeshell',face_slot:'eye_occlusion',params:{}},{material_name:'eyeEdge',face_slot:'wet',params:{}}]},dir,sharp);
 const shell=await sharp(ocular.getBaseColorTexture().getImage()).raw().toBuffer();
 assert.ok(shell[(20*256+128)*4+3]>shell[(160*256+128)*4+3]+60,'lid shadow must fade into opening');
 assert.equal(ocular.getAlphaMode(),'BLEND');assert.ok(ocular.getBaseColorTexture());assert.ok(wet.getBaseColorFactor()[3]<.1);assert.equal(wet.getMetallicFactor(),0);
 const lid=eyeDoc.createMaterial('lid');
 await bakeMaterials(eyeDoc,{materials:[{material_name:'lid',face_slot:'cartilage',params:{}}]},dir,sharp);
 assert.equal(lid.getMetallicFactor(),0);assert.ok(lid.getRoughnessFactor()>=.75);assert.ok(lid.getBaseColorFactor()[0]<.2);
 const atlas=Buffer.alloc(32*32*4);
 for(let y=0;y<32;y++)for(let x=0;x<32;x++){const k=(y*32+x)*4;atlas[k]=x<16?40:220;atlas[k+1]=100;atlas[k+2]=255;atlas[k+3]=255;}
 await sharp(atlas,{raw:{width:32,height:32,channels:4}}).png().toFile(path.join(dir,'iris.png'));
 const eye=eyeDoc.createMaterial('iris');
 await bakeMaterials(eyeDoc,{materials:[{material_name:'iris',textures:{basecolor:'iris.png'},params:{eye_pole_uv:[.5,.5],iris_radius_in:.131,iris_radius_out:.146,pupil_radius_in:.022,pupil_radius_out:.046,iris_color:[.176,.077,.045],iris_dark:[.036,.015,0],sclera_color:[.92,.9,.86],vein_color:[.62,.18,.15]}}]},dir,sharp);
 const pixels=await sharp(eye.getBaseColorTexture().getImage()).raw().toBuffer();
 const red=(u,v)=>pixels[(Math.floor(v*2048)*2048+Math.floor(u*2048))*4];
 assert.ok(red(.5,.5)<12,'pupil must remain dark');
 assert.ok(red(.58,.5)-red(.42,.5)>40,'B radial mask must not erase authored R fibers');
 assert.equal(eye.getExtras().aiverseEye.version,1);assert.equal(eye.getExtras().aiverseEye.ior,1.376);
 // UE 5.7 companion form: hair coverage by params.alpha_stem (textures/<stem>.png), lash card material
 // named only by face_slot, bare UE texture names (no file) ignored.
 fs.mkdirSync(path.join(dir,'textures'),{recursive:true});
 await sharp(source,{raw:{width:2,height:1,channels:4}}).png().toFile(path.join(dir,'textures','Card_Attribute.png'));
 const stemDoc=new Document();const stemHair=stemDoc.createMaterial('Hair_CardMat'),stemLash=stemDoc.createMaterial('Face.001_LashMat');
 await bakeMaterials(stemDoc,{materials:[
  {material_name:'Hair_CardMat',kind:'hair',params:{alpha_channel:'r',alpha_stem:'Card_Attribute',ignore_gltf_map:true,roughness:.55},textures:{alpha:'Card_RootUVSeedCoverage'}},
  {material_name:'Face.001_LashMat',kind:'face_accessory',face_slot:'eyelashes',params:{base_color:[.05,.04,.03,1],roughness:.55},textures:{alpha:'textures/Card_Attribute.png'}}
 ]},dir,sharp);
 assert.equal([...await sharp(stemHair.getBaseColorTexture().getImage()).raw().toBuffer()][7],128,'stem coverage R -> alpha');
 assert.equal(stemLash.getAlphaMode(),'BLEND');assert.ok(stemLash.getBaseColorTexture(),'face_slot eyelashes baked');
 await assert.rejects(()=>bakeMaterials(new Document(),{materials:[]},dir,sharp).then(()=>{const d=new Document();d.createMaterial('h');
  return bakeMaterials(d,{materials:[{material_name:'h',kind:'hair',params:{alpha_stem:'../x'},textures:{}}]},dir,sharp);}),/Coverage texture missing/);
 console.log('PASS: 5.7 alpha_stem coverage, face_slot lashes, unsafe stem rejected');
 // UE clothing layer stack + colour calibration: 64x1 strip, quarters = A colour 1 | A colour 2 (G) |
 // layer B (mask B) | layer C (AO alpha). The glTF map holds the exported look: per-quarter flat colours
 // with a garbage spike texel at every quarter border (smeared padding) that the median must ignore.
 {
  const W=64,mask=Buffer.alloc(W*4),aoMap=Buffer.alloc(W*4),old=Buffer.alloc(W*4);
  const look=[[20,20,20],[230,160,40],[250,200,60],[180,175,170]];
  for(let x=0;x<W;x++){
   const q=x>>4;
   mask[x*4+1]=q===1?255:0;mask[x*4+2]=q===2?255:0;mask[x*4+3]=255;
   aoMap[x*4]=255;aoMap[x*4+3]=q===3?255:0;
   const spike=(x&15)===15;
   for(let c=0;c<3;c++)old[x*4+c]=spike?(c?0:255):look[q][c];old[x*4+3]=255;
  }
  await sharp(mask,{raw:{width:W,height:1,channels:4}}).png().toFile(path.join(dir,'layers_mask.png'));
  await sharp(aoMap,{raw:{width:W,height:1,channels:4}}).png().toFile(path.join(dir,'layers_ao.png'));
  const d=new Document(),m=d.createMaterial('jacket');
  m.setBaseColorTexture(d.createTexture('old').setMimeType('image/png').setImage(await sharp(old,{raw:{width:W,height:1,channels:4}}).png().toBuffer()));
  const report=await bakeMaterials(d,{materials:[{material_name:'jacket',kind:'cloth',
   textures:{mask:'layers_mask.png',ao:'layers_ao.png'},
   params:{diffuse_color_1:[.2,.2,.2,1],diffuse_color_2:[.8,.6,.1,1],mask_channel:'g',ao_channel:'r',ao_amount:.85,roughness:.7,
    layers:[{texture:'mask',channel:'b',color:[.8,.6,.1]},{texture:'ao',channel:'a',color:[.5,.5,.5]}],calibrate_colors_from_gltf:true}}]},dir,sharp);
  const out=await sharp(m.getBaseColorTexture().getImage()).raw().toBuffer();
  for(let q=0;q<4;q++)for(let x=q*16;x<q*16+16;x++)for(let c=0;c<3;c++)
   assert.ok(Math.abs(out[x*4+c]-look[q][c])<=1,`layer ${q} texel ${x} channel ${c}: ${out[x*4+c]} != ${look[q][c]}`);
  assert.ok(report.some(r=>r.calibration&&r.calibration.length===4),'calibration reported');
  // Uncalibrated: authored colours, layer C over A by AO alpha.
  const d2=new Document(),m2=d2.createMaterial('jacket');
  await bakeMaterials(d2,{materials:[{material_name:'jacket',kind:'cloth',textures:{mask:'layers_mask.png',ao:'layers_ao.png'},
   params:{diffuse_color_1:[.2,.2,.2,1],diffuse_color_2:[.8,.6,.1,1],mask_channel:'g',ao_amount:0,roughness:.7,
    layers:[{texture:'ao',channel:'a',color:[.5,.5,.5]}]}}]},dir,sharp);
  const o2=await sharp(m2.getBaseColorTexture().getImage()).raw().toBuffer();
  assert.equal(o2[50*4],Math.round(srgb(.5)*255));assert.equal(o2[2*4],Math.round(srgb(.2)*255));
  await assert.rejects(()=>{const d3=new Document();d3.createMaterial('j');return bakeMaterials(d3,{materials:[{material_name:'j',kind:'cloth',
   textures:{mask:'layers_mask.png'},params:{diffuse_color_1:[0,0,0,1],diffuse_color_2:[1,1,1,1],layers:[{texture:'ao',channel:'a',color:[1,1,1]}]}}]},dir,sharp);},/Cloth layer needs/);
  console.log('PASS: cloth layer stack (mask G/B, AO alpha), colour calibration ignores padding spikes, missing layer map rejected');
 }
 {
  // Thin strands (1 texel, varying opacity, irregular spacing) downscaled 4x: plain averaging leaves no
  // alpha-tested texel; the coverage-preserving downscale keeps about the source fraction.
  const W=256,px=Buffer.alloc(W*W*4);let seed=7;const rnd=()=>(seed=(seed*1103515245+12345)%2147483648)/2147483648;
  for(let x=0;x<W;x+=3+Math.floor(rnd()*9))for(let y=0;y<W;y++){const k=(y*W+x)*4;px[k]=px[k+1]=px[k+2]=200;px[k+3]=Math.round(140+115*rnd());}
  const r=await coverageDownscale(sharp,px,W,W,64);
  assert.equal(r.width,64);assert.equal(r.height,64);
  let boxCovered=0;for(let y=0;y<64;y++)for(let x=0;x<64;x++){let a=0;for(let dy=0;dy<4;dy++)for(let dx=0;dx<4;dx++)a+=px[((y*4+dy)*W+x*4+dx)*4+3];boxCovered+=a/16>=128;}
  assert.equal(boxCovered,0,'plain box filter loses every strand');
  assert.ok(r.before>0.1&&r.after>=0.8*r.before&&r.after<=1.6*r.before,`coverage ${r.before} -> ${r.after}`);
  assert.equal(MAX_COVERAGE_SIZE,2048);
  console.log('PASS: coverage-preserving downscale of a thin-strand atlas');
 }
 console.log('PASS: fractional red coverage, blended lashes, shared masked hair core, cloth linear-sRGB colours, unsafe path rejection, iris contrast and matte eyelid cartilage');
})().catch(e=>{console.error(e);process.exitCode=1;});
