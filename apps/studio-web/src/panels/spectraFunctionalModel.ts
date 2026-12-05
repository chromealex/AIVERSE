// Authoring only; native functional codec is the final validation authority.
export type RecordValue=Record<string,unknown>;
export const isRecord=(v:unknown):v is RecordValue=>!!v&&typeof v==='object'&&!Array.isArray(v);
export const partShapes=['ellipsoid','taperedColumn','sheet','plume','branchSheet','isoFront'] as const;
export const maskShapes=['ellipsoid','box'] as const;
export const curveDefaults={begin:1,peak:1,end:1,peakAt:.5};
export const partDefaults:RecordValue={shape:'ellipsoid',center:[0,0,0],radius:[1,1,1],drift:[0,0,0],acceleration:[0,0,0],
  start:0,duration:1,period:0,strength:{begin:0,peak:1,end:0,peakAt:.25},size:curveDefaults,density:0,temperature:0,emission:[0,0,0],
  noise:0,frequency:3,sheet:{yaw:0,thickness:.12,folds:.35,breakup:.55,rise:2.8,twist:0},taper:.7,bend:0,warp:0,edgePower:2,cooling:0,
  thermalKelvin:0,isoNetwork:0,plumeEdge:0,thermalGain:0,reactionContrast:0,rootFade:0,seed:0,minDetail:0,maskBits:0};
export const maskDefaults:RecordValue={shape:'ellipsoid',center:[0,0,0],radius:[1,1,1],drift:[0,0,0],start:0,duration:120,period:120,strength:curveDefaults,feather:.2,invert:false};
export const transportDefaults={amplitude:0,frequency:2.2,rise:1.5,coupling:0,transitionHeight:.7,transitionWidth:.35,sootYield:0,sootAbsorption:0};
export const definitionDefaults:RecordValue={origin:[0,0,0],drift:[0,0,0],scale:1,timeScale:1,timeOffset:0,strength:curveDefaults,envelopeDuration:1,transport:transportDefaults,globalMaskBits:0,parts:[],masks:[]};
export interface FunctionalDraft {root:RecordValue;asset:RecordValue;definition:RecordValue;parts:RecordValue[];masks:RecordValue[]}
function merge(defaults:RecordValue,raw:RecordValue):RecordValue{
  const result={...structuredClone(defaults),...structuredClone(raw)};
  for(const [k,v] of Object.entries(defaults))if(isRecord(v)&&isRecord(raw[k]))result[k]=merge(v,raw[k]);
  return result;
}
export function readFunctionalDraft(raw:unknown):FunctionalDraft|null{
  if(!isRecord(raw)||raw.format!=='aiverse.spectrafx.functional-volume'||raw.version!==1||!isRecord(raw.asset)||!isRecord(raw.asset.definition))return null;
  const definition=merge(definitionDefaults,raw.asset.definition);
  if(!Array.isArray(raw.asset.definition.parts)||!Array.isArray(definition.parts)||!Array.isArray(definition.masks)||
     definition.parts.length>64||definition.masks.length>16||!definition.parts.every(isRecord)||!definition.masks.every(isRecord))return null;
  return {root:structuredClone(raw),asset:merge({priority:1,level:3,filtered:false},raw.asset),definition,
    parts:definition.parts.map(p=>merge(partDefaults,p)),masks:definition.masks.map(m=>merge(maskDefaults,m))};
}
export function functionalProperties(d:FunctionalDraft):RecordValue{
  return {...d.root,asset:{...d.asset,definition:{...d.definition,parts:d.parts,masks:d.masks}}};
}
export function replaceRecord(d:FunctionalDraft,kind:'asset'|'definition'|'parts'|'masks',index:number,key:string,value:unknown):FunctionalDraft{
  if(kind==='asset'||kind==='definition')return {...d,[kind]:{...d[kind],[key]:value}};
  if(!Number.isInteger(index)||index<0||index>=d[kind].length)return d;
  return {...d,[kind]:d[kind].map((r,i)=>i===index?{...r,[key]:value}:r)};
}
export function addRecord(d:FunctionalDraft,kind:'parts'|'masks',copyIndex=-1):FunctionalDraft{
  const rows=d[kind];if(rows.length>=(kind==='parts'?64:16))return d;
  if(copyIndex!==-1&&(!Number.isInteger(copyIndex)||copyIndex<0||copyIndex>=rows.length))return d;
  const starter=kind==='parts'?{...partDefaults,density:1,duration:5,period:5,strength:curveDefaults}:maskDefaults;
  return {...d,[kind]:[...rows,structuredClone(copyIndex<0?starter:rows[copyIndex])]};
}
export function removeMaskBit(bits:number,index:number):number{
  const lower=(1<<index)-1;
  return ((bits&lower)|((bits>>>(index+1))<<index))>>>0;
}
export function removeRecord(d:FunctionalDraft,kind:'parts'|'masks',index:number):FunctionalDraft{
  if(!Number.isInteger(index)||index<0||index>=d[kind].length)return d;
  const next={...d,[kind]:d[kind].filter((_,i)=>i!==index)};
  if(kind==='masks'){
    next.definition={...d.definition,globalMaskBits:removeMaskBit(Number(d.definition.globalMaskBits),index)};
    next.parts=d.parts.map(p=>({...p,maskBits:removeMaskBit(Number(p.maskBits),index)}));
  }
  return next;
}
export function curveValue(c:RecordValue,t:number):number{
  const peakAt=Number(c.peakAt),begin=Number(c.begin),peak=Number(c.peak),end=Number(c.end);
  if(![peakAt,begin,peak,end,t].every(Number.isFinite)||peakAt<=0||peakAt>=1)return 0;
  t=Math.max(0,Math.min(1,t));const first=t<peakAt;
  let u=first?t/peakAt:(t-peakAt)/(1-peakAt);u=u*u*(3-2*u);
  return first?begin+(peak-begin)*u:peak+(end-peak)*u;
}
export function vector3(v:unknown):number[]|null{return Array.isArray(v)&&v.length===3&&v.every(n=>typeof n==='number'&&Number.isFinite(n))?[...v]:null;}
export function spatialMove(center:unknown,axes:readonly [number,number],dx:number,dy:number):number[]|null{
  const v=vector3(center);if(!v||!Number.isFinite(dx)||!Number.isFinite(dy))return null;
  v[axes[0]]+=dx;v[axes[1]]+=dy;
  return v.every(n=>Math.abs(n)<=10000)?v:null;
}
export function activePartCount(d:FunctionalDraft,seconds:number,level:number):number{
  const t=seconds*Number(d.definition.timeScale)+Number(d.definition.timeOffset);
  return d.parts.filter(p=>{
    const age=t-Number(p.start),period=Number(p.period),duration=Number(p.duration);
    return age>=0&&Number(p.minDetail)<=Math.ceil(level)&&(period>0?age%period:age)<duration;
  }).length;
}

// Orthographic local 3D gizmo projection. Geometry is an authoring guide,
// not a density rendering. Angles are radians, Y is up.
export type Axis2=readonly [number,number];
export type GizmoBasis=readonly [Axis2,Axis2,Axis2];
export function gizmoBasis(yaw:number,pitch:number):GizmoBasis{
  const c=Math.cos(yaw),s=Math.sin(yaw),p=Math.sin(pitch),q=Math.cos(pitch);
  return [[c,p*s],[0,-q],[-s,p*c]];
}
export function gizmoPoint(v:readonly number[],basis:GizmoBasis,scale:number):Axis2{
  return [160+scale*(v[0]*basis[0][0]+v[1]*basis[1][0]+v[2]*basis[2][0]),
          100+scale*(v[0]*basis[0][1]+v[1]*basis[1][1]+v[2]*basis[2][1])];
}
export function gizmoAxisEdit(value:unknown,axis:number,direction:Axis2,scale:number,dx:number,dy:number,radius:boolean):number[]|null{
  const v=vector3(value);
  if(!v||!Number.isInteger(axis)||axis<0||axis>2||![...direction,scale,dx,dy].every(Number.isFinite)||scale<=0)return null;
  const length2=direction[0]*direction[0]+direction[1]*direction[1];
  if(length2<.025)return null; // nearly edge-on axis cannot be dragged reliably
  const delta=(dx*direction[0]+dy*direction[1])/(scale*length2);
  v[axis]=radius?Math.max(.01,Math.min(1000,v[axis]+delta)):Math.max(-10000,Math.min(10000,v[axis]+delta));
  return v;
}
