// Browser-only material authoring schema. Native MaterialOps remains authoritative.
export type FieldValue=string|number|boolean;
export type MaterialData=Record<string,unknown>;
export interface MaterialPublicationAsset {path:string;present:boolean;metadataPresent:boolean;guidMatches:boolean;hashMatches?:boolean;recoverable?:boolean}
export interface MaterialPublication {name:string;status:string;finalizable?:boolean;quarantinable?:boolean;retryable?:boolean;assets:MaterialPublicationAsset[]}
export interface MaterialLibrary {library:Record<string,MaterialData>;files?:Record<string,string>;pendingPublications?:MaterialPublication[];quarantinedPublications?:{id:string;name?:string;restorable:boolean;reason?:string}[];publicationInspectionError?:string}
export const MATERIAL_EDIT_KEYS=[
  'metallic','roughness','thinTransmission','shadowDiffusion','sssStrength','sssScale','sssThickness','sssColor','cutoff','teamStrength','occlusionStrength',
  'emissiveStrength','normalScale','uvScale','uvOffset','doubleSided','unlit','castShadow',
  'receiveShadow','vertexColors','alpha','team','description',
  'texture','normalMap','emissiveMap','teamMask','metallicRoughnessMap','occlusionMap',
  'subsurface.preset','subsurface.mode','subsurface.strength','subsurface.thinTransmission','subsurface.transmissionTint',
  'subsurface.color','subsurface.wrap','subsurface.backlight','subsurface.thickness','subsurface.mfp',
  'subsurface.anisotropy','subsurface.ior','subsurface.localLights','subsurface.ambientTransmission'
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
  editable:true; min?:number; max?:number; step?:number;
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
 {key:'subsurface.ambientTransmission',label:'Sky light through thin sheets',type:'boolean'}
];
const defaults:Record<MaterialKey,FieldValue>={
 metallic:0,roughness:1,thinTransmission:0,shadowDiffusion:0,sssStrength:0,sssScale:.5,sssThickness:0,sssColor:'1,1,1',cutoff:.5,teamStrength:1,occlusionStrength:1,
 emissiveStrength:0,normalScale:1,uvScale:'1,1',uvOffset:'0,0',doubleSided:false,unlit:false,castShadow:true,
 receiveShadow:true,vertexColors:false,alpha:'opaque',team:'none',description:'',
 texture:'',normalMap:'',emissiveMap:'',teamMask:'',metallicRoughnessMap:'',occlusionMap:'',
 'subsurface.preset':'','subsurface.mode':'none','subsurface.strength':0,'subsurface.thinTransmission':0,
 'subsurface.transmissionTint':'1,1,1','subsurface.color':'1,1,1','subsurface.wrap':.5,'subsurface.backlight':0,
 'subsurface.thickness':0,'subsurface.mfp':.1,'subsurface.anisotropy':0,'subsurface.ior':1,
 'subsurface.localLights':true,'subsurface.ambientTransmission':true
};
// "subsurface.<field>" reads the nested block (a bare preset name means {preset}).
function subsurfaceValue(material:MaterialData,key:string):unknown{
 if(!key.startsWith('subsurface.'))return material[key];
 const raw=material.subsurface, field=key.slice(11);
 const block:Record<string,unknown>=typeof raw==='string'?{preset:raw}:(raw&&typeof raw==='object'&&!Array.isArray(raw)?raw as Record<string,unknown>:{});
 const value=block[field];
 return Array.isArray(value)?value.join(','):value;
}
export function materialFields(material:MaterialData,patch:MaterialPatch={}):MaterialField[]{
 return fields.map(field=>{
  const source=field.key.startsWith('subsurface.') ? subsurfaceValue(material,field.key) :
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
export function editablePatch(patch:MaterialPatch):MaterialPatch{
 const out:MaterialPatch={};
 for(const key of MATERIAL_EDIT_KEYS){const v=patch[key];if(v!==undefined)out[key]=v;}
 return out;
}
