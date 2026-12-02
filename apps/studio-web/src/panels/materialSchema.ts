// Browser-only material authoring schema. Native MaterialOps remains authoritative.
export type FieldValue=string|number|boolean;
export type MaterialData=Record<string,unknown>;
export interface MaterialPublicationAsset {path:string;present:boolean;metadataPresent:boolean;guidMatches:boolean;hashMatches?:boolean;recoverable?:boolean}
export interface MaterialPublication {name:string;status:string;finalizable?:boolean;quarantinable?:boolean;retryable?:boolean;assets:MaterialPublicationAsset[]}
export interface MaterialLibrary {library:Record<string,MaterialData>;files?:Record<string,string>;pendingPublications?:MaterialPublication[];quarantinedPublications?:{id:string;name?:string;restorable:boolean;reason?:string}[];publicationInspectionError?:string}
export const MACRO_EDIT_KEYS=['aiverseMacro.mode','aiverseMacro.tileMetres','aiverseMacro.maxDetail','aiverseMacro.maxDisplacementMetres','aiverseMacro.heightTexture','aiverseMacro.density','aiverseMacro.grain.seed','aiverseMacro.grain.cellMetres','aiverseMacro.grain.minDiameter','aiverseMacro.grain.maxDiameter','aiverseMacro.grain.maxHeight','aiverseMacro.grain.minAspect','aiverseMacro.grain.layoutVersion','aiverseMacro.grain.microShadowStrength','aiverseMacro.appearance.strength','aiverseMacro.appearance.chroma','aiverseMacro.appearance.firstScaleMetres','aiverseMacro.appearance.minScaleMetres','aiverseMacro.appearance.persistence','aiverseMacro.appearance.maxOctaves','aiverseMacro.appearance.grainMix','aiverseMacro.appearance.grainTint','aiverseMacro.appearance.pattern','aiverseMacro.appearance.roughnessVariation','aiverseMacro.appearance.anisotropy','aiverseMacro.appearance.dielectricIor','aiverseMacro.appearance.diffuseCoupling','aiverseMacro.transmission.strength','aiverseMacro.transmission.ior','aiverseMacro.transmission.thicknessMetres','aiverseMacro.transmission.absorptionR','aiverseMacro.transmission.absorptionG','aiverseMacro.transmission.absorptionB','aiverseMacro.coating.kind','aiverseMacro.coating.coverage','aiverseMacro.coating.thicknessMetres','aiverseMacro.coating.scaleMetres'] as const;
export const MATERIAL_EDIT_KEYS=[
  'metallic','roughness','thinTransmission','shadowDiffusion','sssStrength','sssScale','sssThickness','sssColor','cutoff','teamStrength','occlusionStrength',
  'emissiveStrength','normalScale','uvScale','uvOffset','doubleSided','unlit','castShadow',
  'receiveShadow','vertexColors','alpha','team','description',
  'texture','normalMap','emissiveMap','teamMask','metallicRoughnessMap','occlusionMap',
  'subsurface.preset','subsurface.mode','subsurface.strength','subsurface.thinTransmission','subsurface.transmissionTint',
  'subsurface.color','subsurface.wrap','subsurface.backlight','subsurface.thickness','subsurface.mfp',
  'subsurface.anisotropy','subsurface.ior','subsurface.localLights','subsurface.ambientTransmission',
  ...MACRO_EDIT_KEYS
] as const;
// Presets of engine/assets/materials/subsurface-presets.json (MCP material_subsurface_catalog lists their values).
export const SUBSURFACE_PRESETS=['foliage','grass','skin','wax','marble','jade','snow','ice','cloth_thin','paper','lampshade','plastic','fruit'] as const;
export type MaterialKey=typeof MATERIAL_EDIT_KEYS[number];
export const MATERIAL_PRESETS=['matte','metal','glass','triplanar'] as const;
export type MaterialPreset=typeof MATERIAL_PRESETS[number];
export type MaterialPatch=Partial<Record<MaterialKey,FieldValue>>;
export interface MaterialField {
  key:MaterialKey; label:string; type:'text'|'number'|'boolean'|'asset'; value:FieldValue;
  assetKinds?: Array<'image'>;
  editable:true; min?:number; max?:number; step?:number; integer?:boolean;
  description?:string;
  options?:Array<{label:string;value:string|number}>;
}
const fields:Array<Omit<MaterialField,'value'|'editable'>>=[
 {key:'metallic',label:'Metallic',type:'number',min:0,max:1,step:.01},
 {key:'roughness',label:'Roughness',type:'number',min:0,max:1,step:.01},
 {key:'thinTransmission',label:'Thin transmission',type:'number',min:0,max:1,step:.01,
  description:'Diffuse light passing through thin leaves or cloth. PBR only; 0 disables it.'},
 {key:'shadowDiffusion',label:'Shadow diffusion (world units)',type:'number',min:0,max:1,step:.005,
  description:'Extra received sun-shadow softness. 0 preserves the original shadow; Medium/High shadows only.'},
 {key:'sssStrength',label:'SSS strength',type:'number',min:0,max:1,step:.01,
  description:'Artistic subsurface glow. 0 disables it.'},
 {key:'sssScale',label:'SSS spread',type:'number',min:0,max:1,step:.01,
  description:'Wider edge lighting and stronger backlight at higher values.'},
 {key:'sssThickness',label:'SSS transmission depth (world units)',type:'number',min:0,max:1,step:.005,
  description:'Maximum depth that passes sunlight. 0 keeps artistic backlight; try 0.03–0.08 for fingers.'},
 {key:'sssColor',label:'SSS color (linear RGB)',type:'text',
  description:'Three values from 0 to 1, separated by commas.'},
 {key:'cutoff',label:'Alpha cutoff',type:'number',min:0,max:1,step:.01},
 {key:'teamStrength',label:'Team strength',type:'number',min:0,max:1,step:.01},
 {key:'occlusionStrength',label:'Occlusion strength',type:'number',min:0,max:1,step:.01},
 {key:'emissiveStrength',label:'Emissive strength',type:'number',min:0,max:100,step:.1},
 {key:'normalScale',label:'Normal scale',type:'number',min:0,max:16,step:.1},
 {key:'uvScale',label:'UV scale (U,V)',type:'text',description:'Two finite values separated by a comma, e.g. 2,2.'},
 {key:'uvOffset',label:'UV offset (U,V)',type:'text',description:'Two finite values separated by a comma, e.g. 0,0.'},
 {key:'doubleSided',label:'Double sided',type:'boolean'},
 {key:'unlit',label:'Unlit',type:'boolean'},
 {key:'castShadow',label:'Cast shadow',type:'boolean'},
 {key:'receiveShadow',label:'Receive shadow',type:'boolean'},
 {key:'vertexColors',label:'Vertex colors',type:'boolean'},
 {key:'alpha',label:'Alpha mode',type:'text',options:[{label:'Opaque',value:'opaque'},{label:'Mask',value:'mask'},{label:'Blend',value:'blend'},{label:'Additive (alpha weighted)',value:'additive'},{label:'Additive (unweighted)',value:'additive-unweighted'}]},
 {key:'team',label:'Team tint',type:'text',options:[{label:'None',value:'none'},{label:'Tint',value:'tint'},{label:'Mask',value:'mask'},{label:'Alpha',value:'alpha'},{label:'Vertex',value:'vertex'}]},
 {key:'description',label:'Description',type:'text'},
 {key:'texture',label:'Albedo texture',type:'asset',assetKinds:['image']},
 {key:'normalMap',label:'Normal map',type:'asset',assetKinds:['image']},
 {key:'emissiveMap',label:'Emission map',type:'asset',assetKinds:['image']},
 {key:'teamMask',label:'Team mask',type:'asset',assetKinds:['image']},
 {key:'metallicRoughnessMap',label:'Metallic / roughness map',type:'asset',assetKinds:['image']},
 {key:'occlusionMap',label:'Occlusion map',type:'asset',assetKinds:['image']},
 // Universal subsurface block (docs/subsurface.md): any material, any feature.
 {key:'subsurface.preset',label:'Subsurface preset',type:'text',
  options:[{label:'(none)',value:''},...SUBSURFACE_PRESETS.map(p=>({label:p,value:p}))],
  description:'Starting values from the preset catalog; the fields below override them.'},
 {key:'subsurface.mode',label:'Subsurface mode',type:'text',
  options:[{label:'None',value:'none'},{label:'Wrap',value:'wrap'},{label:'Thin sheet',value:'thin'},{label:'Volume',value:'volume'}]},
 {key:'subsurface.strength',label:'Subsurface strength',type:'number',min:0,max:4,step:.01,description:'Wrapped diffuse scattering.'},
 {key:'subsurface.thinTransmission',label:'Transmission (thin)',type:'number',min:0,max:1,step:.01,
  description:'Fraction of diffuse light leaving through the far side (leaves, paper, cloth).'},
 {key:'subsurface.transmissionTint',label:'Transmission tint (linear RGB)',type:'text',description:'r,g,b from 0 to 4.'},
 {key:'subsurface.color',label:'Scatter color (linear RGB)',type:'text',description:'r,g,b from 0 to 4.'},
 {key:'subsurface.wrap',label:'Wrap width',type:'number',min:0,max:1,step:.01},
 {key:'subsurface.backlight',label:'Backlight',type:'number',min:0,max:8,step:.01,description:'Backlight amount relative to strength.'},
 {key:'subsurface.thickness',label:'Thickness (world units)',type:'number',min:0,max:100,step:.005,
  description:'Volume: maximum light path through the object; also the path for lamps.'},
 {key:'subsurface.mfp',label:'Mean free path (world units)',type:'number',min:.0001,max:10,step:.001,
  description:'Shorter paths absorb more light in volume mode.'},
 {key:'subsurface.anisotropy',label:'Forward scattering (g)',type:'number',min:-.95,max:.95,step:.01},
 {key:'subsurface.ior',label:'IOR (Fresnel loss)',type:'number',min:1,max:3,step:.01},
 {key:'subsurface.localLights',label:'Lamps shine through',type:'boolean'},
 {key:'subsurface.ambientTransmission',label:'Sky light through thin sheets',type:'boolean'},
 // MACRO: one existing material profile, never a separate mesh asset.
 {key:'aiverseMacro.mode',label:'Mode',type:'text',options:[{label:'Off',value:'off'},{label:'Normal map',value:'normal'},{label:'Normal + height',value:'normalHeight'},{label:'Granular',value:'granular'}],description:'Requires a compatible opaque PBR normal map; unsupported paths keep their fallback.'},
 {key:'aiverseMacro.tileMetres',label:'Texture repeat (U,V metres)',type:'text',description:'Physical size of one transformed UV repeat, not object size.'},
 {key:'aiverseMacro.maxDetail',label:'Maximum detail (MACRO 1–3)',type:'number',min:1,max:3,step:1,integer:true},
 {key:'aiverseMacro.maxDisplacementMetres',label:'Relief limit (m)',type:'number',min:1e-12,max:10,step:0.0001},
 {key:'aiverseMacro.heightTexture',label:'Height map (linear R)',type:'asset',assetKinds:['image'],description:'Choose an existing image asset. Periodic linear height data, not a normal map.'},
 {key:'aiverseMacro.density',label:'Grain density',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.grain.seed',label:'Grain seed (uint64)',type:'text',description:'Unsigned decimal 64-bit integer; kept as text to avoid rounding.'},
 {key:'aiverseMacro.grain.cellMetres',label:'Cell size (m)',type:'number',min:0.000001,max:1000,step:0.00001},
 {key:'aiverseMacro.grain.minDiameter',label:'Minimum diameter (m)',type:'number',min:1e-12,max:2000,step:0.00001},
 {key:'aiverseMacro.grain.maxDiameter',label:'Maximum diameter (m)',type:'number',min:1e-12,max:2000,step:0.00001},
 {key:'aiverseMacro.grain.maxHeight',label:'Maximum grain height (m)',type:'number',min:0,max:2000,step:0.00001},
 {key:'aiverseMacro.grain.minAspect',label:'Minimum grain aspect',type:'number',min:1e-12,max:1,step:0.01},
 {key:'aiverseMacro.grain.layoutVersion',label:'Shape layout (1–10)',type:'number',min:1,max:10,step:1,integer:true,description:'1: original. 2: varied. 3: facets. 4: packed facets. 5/6: fibres U/V (aspect 0.02–0.25). 7: porous rim. 8: hexagonal crystal. 9: sixfold branched snowflake. 10: dense overlapping facets. Layouts 8/9 require aspect 1. For 4–9, maximum diameter/length must fit the cell.'},
 {key:'aiverseMacro.grain.microShadowStrength',label:'Grain micro-shadow strength',type:'number',min:0,max:1,step:0.01,description:'Short-range analytical visibility of direct sunlight. 0 retains the original material; no baked AO or depth changes.'},
 {key:'aiverseMacro.appearance.strength',label:'Procedural color strength',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.appearance.chroma',label:'Color variation',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.appearance.firstScaleMetres',label:'Coarsest color scale (m)',type:'number',min:1e-12,max:1000,step:0.00001},
 {key:'aiverseMacro.appearance.minScaleMetres',label:'Finest color scale (m)',type:'number',min:1e-12,max:1000,step:1e-8},
 {key:'aiverseMacro.appearance.persistence',label:'Octave persistence',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.appearance.maxOctaves',label:'Maximum color octaves',type:'number',min:1,max:24,step:1,integer:true},
 {key:'aiverseMacro.appearance.grainMix',label:'Grain-local color mix',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.appearance.grainTint',label:'Grain pigment mix',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.appearance.pattern',label:'Microstructure color pattern',type:'text',options:[{label:'Isotropic',value:'isotropic'},{label:'Fibres U',value:'fibresU'},{label:'Fibres V',value:'fibresV'},{label:'Brushed U',value:'brushedU'},{label:'Brushed V',value:'brushedV'},{label:'Light sediment',value:'sedimentLight'},{label:'Dark sediment',value:'sedimentDark'}],description:'Canonical UV pattern for color, micro-roughness and the reflection axis; independent of analytic geometry.'},
 {key:'aiverseMacro.appearance.roughnessVariation',label:'Micro-roughness variation',type:'number',min:0,max:1,step:0.01,description:'Coherent physical-scale variation of the authored roughness. Does not change color or depth.'},
 {key:'aiverseMacro.appearance.anisotropy',label:'Directional sun reflection',type:'number',min:0,max:1,step:0.01,description:'Anisotropic GGX direct-sun lobe along the selected U/V pattern. Environment and local lights retain existing isotropic models.'},
 {key:'aiverseMacro.appearance.dielectricIor',label:'Microstructure dielectric IOR',type:'number',min:0,max:2.5,step:0.01,description:'0 retains base PBR. Otherwise 1.00–2.50; resolved dielectric Fresnel only, not transparent refraction.'},
 {key:'aiverseMacro.appearance.diffuseCoupling',label:'Dielectric diffuse coupling',type:'number',min:0,max:1,step:0.01,description:'Bounded interface attenuation of existing direct diffuse. No extra light, volume scattering or background transmission.'},
 {key:'aiverseMacro.transmission.strength',label:'Slab transmission',type:'number',min:0,max:1,step:0.01,description:'Opt-in screen-space slab. Requires Normal mode, maximum detail 1, Alpha Blend and a single-sided nonmetallic PBR material.'},
 {key:'aiverseMacro.transmission.ior',label:'Slab IOR',type:'number',min:1,max:2.5,step:0.01},
 {key:'aiverseMacro.transmission.thicknessMetres',label:'Slab thickness (m)',type:'number',min:0,max:1,step:0.0001},
 {key:'aiverseMacro.transmission.absorptionR',label:'Red absorption (1/m)',type:'number',min:0,max:10000,step:0.1},
 {key:'aiverseMacro.transmission.absorptionG',label:'Green absorption (1/m)',type:'number',min:0,max:10000,step:0.1},
 {key:'aiverseMacro.transmission.absorptionB',label:'Blue absorption (1/m)',type:'number',min:0,max:10000,step:0.1},
 {key:'aiverseMacro.coating.kind',label:'Surface coating',type:'text',options:[{label:'None',value:'none'},{label:'Wet',value:'wet'},{label:'Dust',value:'dust'},{label:'Rust',value:'rust'},{label:'Snow',value:'snow'}],description:'One effective opaque coating over the substrate. Does not add physical geometry or combine with slab transmission.'},
 {key:'aiverseMacro.coating.coverage',label:'Nominal coating coverage',type:'number',min:0,max:1,step:0.01},
 {key:'aiverseMacro.coating.thicknessMetres',label:'Optical coating thickness (m)',type:'number',min:0,max:0.05,step:0.00001},
 {key:'aiverseMacro.coating.scaleMetres',label:'Coverage patch scale (m)',type:'number',min:1/65536,max:1,step:0.00001}
];
const defaults:Record<MaterialKey,FieldValue>={
 metallic:0,roughness:1,thinTransmission:0,shadowDiffusion:0,sssStrength:0,sssScale:.5,sssThickness:0,sssColor:'1,1,1',cutoff:.5,teamStrength:1,occlusionStrength:1,
 emissiveStrength:0,normalScale:1,uvScale:'1,1',uvOffset:'0,0',doubleSided:false,unlit:false,castShadow:true,
 receiveShadow:true,vertexColors:false,alpha:'opaque',team:'none',description:'',
 texture:'',normalMap:'',emissiveMap:'',teamMask:'',metallicRoughnessMap:'',occlusionMap:'',
 'subsurface.preset':'','subsurface.mode':'none','subsurface.strength':0,'subsurface.thinTransmission':0,
 'subsurface.transmissionTint':'1,1,1','subsurface.color':'1,1,1','subsurface.wrap':.5,'subsurface.backlight':0,
 'subsurface.thickness':0,'subsurface.mfp':.1,'subsurface.anisotropy':0,'subsurface.ior':1,
 'subsurface.localLights':true,'subsurface.ambientTransmission':true,
 'aiverseMacro.mode':"off",
 'aiverseMacro.tileMetres':"1,1",
 'aiverseMacro.maxDetail':3,
 'aiverseMacro.maxDisplacementMetres':0.002,
 'aiverseMacro.heightTexture':"",
 'aiverseMacro.density':1,
 'aiverseMacro.grain.seed':"0",
 'aiverseMacro.grain.cellMetres':0.0005,
 'aiverseMacro.grain.minDiameter':0.00015,
 'aiverseMacro.grain.maxDiameter':0.00045,
 'aiverseMacro.grain.maxHeight':0.0002,
 'aiverseMacro.grain.minAspect':0.65,
 'aiverseMacro.grain.layoutVersion':1,
 'aiverseMacro.grain.microShadowStrength':0,
 'aiverseMacro.appearance.strength':0,
 'aiverseMacro.appearance.chroma':0.25,
 'aiverseMacro.appearance.firstScaleMetres':0.002,
 'aiverseMacro.appearance.minScaleMetres':1e-7,
 'aiverseMacro.appearance.persistence':0.75,
 'aiverseMacro.appearance.maxOctaves':16,
 'aiverseMacro.appearance.grainMix':0.65,
 'aiverseMacro.appearance.grainTint':0.5,
 'aiverseMacro.appearance.pattern':'isotropic',
 'aiverseMacro.appearance.roughnessVariation':0,
 'aiverseMacro.appearance.anisotropy':0,
 'aiverseMacro.appearance.dielectricIor':0,
 'aiverseMacro.appearance.diffuseCoupling':0,
 'aiverseMacro.transmission.strength':0,
 'aiverseMacro.transmission.ior':1.5,
 'aiverseMacro.transmission.thicknessMetres':0.005,
 'aiverseMacro.transmission.absorptionR':0,
 'aiverseMacro.transmission.absorptionG':0,
 'aiverseMacro.transmission.absorptionB':0,
 'aiverseMacro.coating.kind':'none',
 'aiverseMacro.coating.coverage':0,
 'aiverseMacro.coating.thicknessMetres':0.001,
 'aiverseMacro.coating.scaleMetres':0.01
};
// "subsurface.<field>" reads the nested block (a bare preset name means {preset}).
function subsurfaceValue(material:MaterialData,key:string):unknown{
 if(!key.startsWith('subsurface.'))return material[key];
 const raw=material.subsurface, field=key.slice(11);
 const block:Record<string,unknown>=typeof raw==='string'?{preset:raw}:(raw&&typeof raw==='object'&&!Array.isArray(raw)?raw as Record<string,unknown>:{});
 const value=block[field];
 return Array.isArray(value)?value.join(','):value;
}
function record(value:unknown):value is MaterialData{
 return !!value&&typeof value==='object'&&!Array.isArray(value);
}
// The shared runtime resolves the whole MACRO block from the nearest
// authored layer. Do not deep-merge nested fields across base materials.
export function materialWithMacroInheritance(material:MaterialData,library:Record<string,MaterialData>):MaterialData{
 let current=material;
 const visited=new Set<MaterialData>();
 for(let depth=0;depth<=8;depth++){
  if(visited.has(current))break;
  visited.add(current);
  if(Object.prototype.hasOwnProperty.call(current,'aiverseMacro'))
   return current===material?material:{...material,aiverseMacro:current.aiverseMacro};
  // Library-name references use the existing native 'base' chain.
  const base=current.base;
  if(typeof base!=='string'||!record(library[base]))break;
  current=library[base];
 }
 return material;
}
function macroValue(material:MaterialData,key:string):unknown{
 const raw=material.aiverseMacro;
 if(!record(raw))return undefined;
 const parts=key.slice(13).split('.');
 let value:unknown=raw;
 for(const part of parts)value=record(value)?value[part]:undefined;
 if(key==='aiverseMacro.mode'&&value===undefined)return 'normal';
 if(key==='aiverseMacro.grain.seed'&&typeof value==='number')
  return Number.isSafeInteger(value)&&value>=0?String(value):undefined;
 return Array.isArray(value)?value.join(','):value;
}
export function isMacroField(key:string):boolean{return key.startsWith('aiverseMacro.');}
export function visibleMacroFields(fields:MaterialField[]):MaterialField[]{
 const mode=fields.find(f=>f.key==='aiverseMacro.mode')?.value;
 return fields.filter(f=>{
  if(!isMacroField(f.key))return false;
  if(f.key==='aiverseMacro.mode')return true;
  if(mode==='off'||mode===undefined)return false;
  if(f.key==='aiverseMacro.heightTexture')return mode==='normalHeight'||mode==='granular';
  if(f.key.startsWith('aiverseMacro.transmission.'))return mode==='normal';
  if(f.key==='aiverseMacro.density'||f.key.startsWith('aiverseMacro.grain.')||
     f.key==='aiverseMacro.appearance.grainMix'||f.key==='aiverseMacro.appearance.grainTint')return mode==='granular';
  return true;
 });
}
export function materialFields(material:MaterialData,patch:MaterialPatch={}):MaterialField[]{
 return fields.map(field=>{
  const source=isMacroField(field.key)?macroValue(material,field.key):
   field.key.startsWith('subsurface.') ? subsurfaceValue(material,field.key) :
   (field.key==='sssColor'||field.key==='uvScale'||field.key==='uvOffset')&&Array.isArray(material[field.key])
   ? (material[field.key] as unknown[]).join(',') : material[field.key];
  const expected=field.type==='text'||field.type==='asset'?'string':field.type;
  const valid=typeof source===expected&&(typeof source!=='number'||Number.isFinite(source));
  const value=patch[field.key]??(valid?source as FieldValue:defaults[field.key]);
  return {...field,value,editable:true};
 });
}
export function materialNames(data:MaterialLibrary):string[]{
 return Object.entries(data.library)
  .filter(([,entry])=>typeof entry==='object'&&entry!==null&&!Array.isArray(entry))
  .map(([name])=>name).sort((a,b)=>a.localeCompare(b));
}
export function materialSwatchColor(material:MaterialData):string{
 const raw=material.color;
 if(!Array.isArray(raw)||raw.length<3)return 'rgb(147 167 196)';
 const rgb=raw.slice(0,3).map(value=>typeof value==='number'&&Number.isFinite(value)
  ? Math.round(Math.max(0,Math.min(1,value))*255):160);
 return `rgb(${rgb.join(' ')})`;
}
export function editMaterialDraft(patch:MaterialPatch,key:MaterialKey,value:FieldValue):MaterialPatch{
 const next={...patch,[key]:value};
 if(key==='aiverseMacro.mode'&&value==='normal')
  delete next['aiverseMacro.heightTexture'];
 return next;
}
export function editablePatch(patch:MaterialPatch):MaterialPatch{
 const out:MaterialPatch={};
 for(const key of MATERIAL_EDIT_KEYS){const v=patch[key];if(v!==undefined)out[key]=v;}
 return out;
}
