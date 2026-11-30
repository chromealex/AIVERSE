// Offline MetaHuman companion package in SOURCE units (no preview reframing, no node renames), for
// engine hosts that keep the UE skeleton names (museum hall 6, renderbench). Shares every material /
// groom / morph step with prepare_full_character.cjs (Studio's Ada package): bake_materials.cjs,
// attach_grooms.cjs, repair_morph_normals.cjs. Writes <out>/model.glb (images embedded),
// appearance.json (VIVID material roles), manifest.json (HumanImportManifest v1) and provenance.json.
//
// Usage: node package_metahuman.cjs <tooling> <source.glb> <mh_materials.json> <maps-dir> <new-out-dir>
//   <maps-dir> holds the companion "textures/*.png" the spec names (github.com/creategamecharacters/
//   metahuman-to-glb, docs/<...>/characters/<name>/). tooling: @gltf-transform/core@4.2.1,
//   @gltf-transform/extensions@4.2.1, draco3dgltf@1.5.7, sharp@0.34.5.
const fs=require('node:fs');
const path=require('node:path');
const crypto=require('node:crypto');
const {createRequire}=require('node:module');
const ROLE=(spec)=>spec.kind==='skin'?'skin':spec.kind==='hair'?'hair':spec.kind==='cloth'?'cloth':
  spec.face_slot==='eyelashes'?'lashes':spec.params&&spec.params.eye_pole_uv?'eyes':null;
async function packageMetaHuman(tooling,source,materialsPath,maps,destination) {
  if(fs.existsSync(destination))throw Error('Output exists: '+destination);
  const load=createRequire(path.join(path.resolve(tooling),'package.json'));
  const {NodeIO}=load('@gltf-transform/core');
  const {ALL_EXTENSIONS}=load('@gltf-transform/extensions');
  const draco=load('draco3dgltf');
  const io=new NodeIO().registerExtensions(ALL_EXTENSIONS).registerDependencies({
    'draco3d.decoder':await draco.createDecoderModule()});
  const doc=await io.read(source);
  for(const ext of doc.getRoot().listExtensionsUsed())
    if(ext.extensionName==='KHR_draco_mesh_compression'||ext.extensionName==='EXT_meshopt_compression')ext.dispose();
  const root=doc.getRoot();
  const mapping=JSON.parse(fs.readFileSync(materialsPath,'utf8'));
  const baked=await require('./bake_materials.cjs').bakeMaterials(doc,mapping,maps,load('sharp'));
  // Inverted blink normal deltas on the lids (seen on the cinematic companion face): same repair as Studio.
  const faceNode=root.listNodes().find(n=>n.getSkin()&&/(?:^|_)FaceMesh/i.test(n.getMesh()?.getName()||''));
  let blink=null;
  if(faceNode&&faceNode.getMesh().listPrimitives().some(p=>/head_shader/.test(p.getMaterial()?.getName()||''))) {
    const targets=faceNode.getMesh().getExtras()?.targetNames||[];
    if(targets.includes('eyeBlinkLeft')&&targets.includes('eyeBlinkRight'))
      blink=require('./repair_morph_normals.cjs').repairMorphNormals(doc,faceNode.getMesh(),
        m=>/head_shader/.test(m?.getName()||''),['eyeBlinkLeft','eyeBlinkRight']);
  }
  // Rigid groom cards follow the face skin's head joint (bind preserved).
  const head=faceNode?.getSkin().listJoints().find(n=>n.getName()==='head');
  const groomBindings=[];
  if(head)for(const node of root.listNodes())
    if(node.getMesh()&&!node.getSkin()&&/hair_|eyebrows_|beard_|mustache_|goatee_|fuzz/i.test(node.getMesh().getName()))
      groomBindings.push(require('./attach_grooms.cjs').attachRigidGroom(doc,node,head));
  const materials={};
  for(const mat of root.listMaterials()) {
    const spec=mapping.materials.find(m=>m.material_name===mat.getName().replace(/__coverage_core$/,''));
    const role=spec&&ROLE(spec);
    if(role)materials[mat.getName()]=role;
  }
  fs.mkdirSync(destination+'.partial',{recursive:true});
  const out=destination+'.partial';
  await io.write(path.join(out,'model.glb'),doc);
  const hash=f=>crypto.createHash('sha256').update(fs.readFileSync(f)).digest('hex');
  const provenance={tool:'tools/vivid-dna-import/package_metahuman.cjs',source:path.basename(source),sha256:hash(source),
    materialsSha256:hash(materialsPath),units:'source (no preview frame)',bakedMaterials:baked,groomBindings,blinkNormals:blink,
    licence:'MetaHuman (c) Epic Games, Inc.; companion conversion github.com/creategamecharacters/metahuman-to-glb (MIT)',
    limitations:['No full RigLogic evaluation','Card grooms (no strands)','Portable approximation of UE skin/eye/hair shaders']};
  const files={'appearance.json':{version:1,values:{},materials},
    'manifest.json':{version:1,model:'model.glb',appearance:'appearance.json',authoredHair:true},
    'provenance.json':provenance};
  for(const [name,value] of Object.entries(files))fs.writeFileSync(path.join(out,name),JSON.stringify(value,null,1));
  fs.renameSync(out,destination);
  return provenance;
}
module.exports={packageMetaHuman};
if(require.main===module) {
  const [tooling,source,materialsPath,maps,destination]=process.argv.slice(2);
  if(!destination){console.error('Usage: node package_metahuman.cjs <tooling> <source.glb> <mh_materials.json> <maps-dir> <new-out-dir>');process.exit(2);}
  packageMetaHuman(tooling,source,materialsPath,maps,destination)
    .then(p=>console.log(JSON.stringify({baked:p.bakedMaterials.length,grooms:p.groomBindings.length,blink:!!p.blinkNormals})))
    .catch(e=>{console.error(e.message||e);process.exitCode=1;});
}
