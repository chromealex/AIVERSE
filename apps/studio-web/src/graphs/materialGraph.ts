import type {GraphView,NodeView,Link} from './graphFramework';
import type {MaterialData,MaterialPatch,MaterialKey} from '../panels/materialSchema';
import {materialFields} from '../panels/materialSchema.ts';

export const textureChannels=[
 ['texture','Albedo'],['normalMap','Normal'],['metallicRoughnessMap','Metallic / roughness'],['occlusionMap','Occlusion'],['emissiveMap','Emission'],['teamMask','Team mask']
] as const;
export type TextureChannel=typeof textureChannels[number][0];
export type TextureOutput='color'|'normal'|'mask';
export const generatedChannel:Record<TextureOutput,TextureChannel>={color:'texture',normal:'normalMap',mask:'teamMask'};
export function materialGraph(name:string,material:MaterialData,patch:MaterialPatch={}):GraphView {
 const effective:MaterialData={...material,...patch},nodes:NodeView[]=[],links:Link[]=[];
 const macroHeight=materialFields(material,patch).find(f=>f.key==='aiverseMacro.heightTexture')?.value;
 const macroMode=materialFields(material,patch).find(f=>f.key==='aiverseMacro.mode')?.value;
 nodes.push({id:'material',label:name,x:560,y:150,inputs:[
  ...textureChannels.map(([id])=>({id,type:'texture'})),{id:'aiverseMacro.heightTexture',type:'texture'},{id:'factors',type:'pbr'},{id:'shader',type:'shader'},{id:'base',type:'material'}
 ],outputs:[{id:'surface',type:'material'}]});
 textureChannels.forEach(([id,label],i)=>{
  const value=effective[id];if(typeof value!=='string'||!value)return;
  const nodeId='texture:'+id;
  nodes.push({id:nodeId,label,x:30,y:30+i*90,inputs:[],outputs:[{id:'image',type:'texture'}]});
  links.push({id:nodeId,from:nodeId,output:'image',to:'material',input:id});
 });
 if(typeof macroHeight==='string'&&macroHeight&&(macroMode==='off'||macroMode==='normalHeight')){
  const id='texture:aiverseMacro.heightTexture';
  nodes.push({id,label:'MACRO height map',x:30,y:30+textureChannels.length*90,inputs:[],outputs:[{id:'image',type:'texture'}]});
  links.push({id,from:id,output:'image',to:'material',input:'aiverseMacro.heightTexture'});
 }
 nodes.push({id:'factors',label:'PBR factors',x:300,y:30,inputs:[],outputs:[{id:'value',type:'pbr'}]});
 links.push({id:'factors',from:'factors',output:'value',to:'material',input:'factors'});
 if(effective.shaderGraph&&typeof effective.shaderGraph==='object'){
  const shaderNodes='nodes' in effective.shaderGraph ? effective.shaderGraph.nodes : null;
  const textures=new Set<string>();
  if(Array.isArray(shaderNodes)){
   for(const sample of shaderNodes){
    if(sample?.op==='sampleTexture' && typeof sample.texture==='string' && sample.texture)textures.add(sample.texture);
   }
  }
  let y=Math.max(-60,...nodes.filter(node=>node.x===30).map(node=>node.y))+90;
  const inputs=Array.from(textures,(path,index)=>{
   const id='shaderTexture:'+path,port='texture'+(index+1);
   nodes.push({id,label:path,x:30,y,inputs:[],outputs:[{id:'image',type:'texture'}]});
   links.push({id,from:id,output:'image',to:'shader',input:port});
   y+=90;
   return {id:port,type:'texture'};
  });
  nodes.push({id:'shader',label:'Embedded shader snapshot',x:300,y:130,inputs,outputs:[{id:'value',type:'shader'}]});
  links.push({id:'shader',from:'shader',output:'value',to:'material',input:'shader'});
 }
 if(typeof effective.base==='string'&&effective.base){
  nodes.push({id:'base',label:effective.base,x:300,y:Math.max(230,180+links.filter(link=>link.to==='shader').length*28),inputs:[],outputs:[{id:'value',type:'material'}]});
  links.push({id:'base',from:'base',output:'value',to:'material',input:'base'});
 }
 return {nodes,links};
}
export interface TextureRecipe {pattern:string;output:TextureOutput;seed:number;size:number;scale:number;name:string}
export function textureRecipeParams(recipe:TextureRecipe,patterns:readonly string[]):Record<string,unknown>{
 if(!patterns.includes(recipe.pattern)||!['color','normal','mask'].includes(recipe.output)||
 !Number.isSafeInteger(recipe.seed)||recipe.seed<0||!Number.isSafeInteger(recipe.size)||recipe.size<8||recipe.size>2048||
 !Number.isFinite(recipe.scale)||recipe.scale<=0||recipe.scale>256||!/^[A-Za-z0-9_-]{1,64}$/.test(recipe.name))throw new Error('Invalid texture recipe');
 return {pattern:recipe.pattern,output:recipe.output,seed:recipe.seed,size:recipe.size,scale:recipe.scale,path:'content/textures/'+recipe.name+'.png',overwrite:false};
}
export function textureChannelForOutput(output:TextureOutput):MaterialKey{return generatedChannel[output];}
