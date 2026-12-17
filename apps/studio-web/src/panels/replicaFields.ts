export const fieldTypes=['int','float','bool','string','vec2','vec3','quat'] as const;
export type FieldType=typeof fieldTypes[number];
export const bindings:Record<string,FieldType>={
  'Transform.pos':'vec3','Transform.yaw':'float','Rotation':'quat',
  'LocalTransform.position':'vec3','LocalTransform.scale':'vec3','LocalTransform.rotation':'quat'
};
export type ReplicaField = {
  key:string; read:'server'|'owner'|'public'; write:'server'|'owner';
  visual?:'box'|'sphere';
  target?:string; owner?:string; binding?:string; type?:FieldType;
  min:number; max:number; initial:number|number[]|boolean|string;
};

export function canShowVisual(row:ReplicaField) {
  return !!row.target && row.read==='public' &&
    (row.binding==='Transform.pos'||row.binding==='LocalTransform.position');
}

export function changeType(type:FieldType,binding?:string):Partial<ReplicaField>{
  const initial=type==='quat'?[0,0,0,1]:type==='vec3'?(binding==='LocalTransform.scale'?[1,1,1]:[0,0,0]):
    type==='vec2'?[0,0]:type==='string'?'':type==='bool'?false:0;
  const yaw=binding==='Transform.yaw';
  return {type,binding,initial,min:yaw?0:-100,max:yaw?0.99998:100};
}

export function validateFields(rows:ReplicaField[]) {
  if(!Array.isArray(rows))throw Error('Expected a list of replication fields.');
  const visuals=new Set<string>();
  const groups=new Map<string,{owner:string;keys:Set<string>;members:Set<string>;public:number;ownerBytes:number}>();
  const bytes=new TextEncoder();
  const maxBytes={int:11,float:16,bool:5,string:256,vec2:35,vec3:52,quat:69};
  for(const field of rows){
    if(!field||typeof field.key!=='string'||field.key.length>64||!/^[a-zA-Z0-9_]+\.[a-zA-Z0-9_]+$/.test(field.key))
      throw Error('Use Component.field with up to 64 letters, digits, underscores and one dot.');
    const {target,owner,binding,type='int',min,max,initial,key}=field;
    if((target!==undefined&&(typeof target!=='string'||!/^[a-zA-Z0-9_-]{1,64}$/.test(target)))||
       (owner!==undefined&&(!target||typeof owner!=='string'||bytes.encode(owner).length>64)))
      throw Error('Check entity name and owner ID on '+key);
    const group=groups.get(target??'')??{owner:owner??'',keys:new Set<string>(),members:new Set<string>(),public:2,ownerBytes:2};
    groups.set(target??'',group);
    if(group.owner!==(owner??''))throw Error('Use the same owner ID for every field of '+target);
    if(group.keys.has(key))throw Error('Duplicate field '+key);
    group.keys.add(key);
    if(group.keys.size>32)throw Error('Use up to 32 fields per entity.');
    if(Object.keys(field).some(k=>!['key','read','write','type','target','owner','binding','visual','min','max','initial'].includes(k))||
       !['owner','public','server'].includes(field.read)||!fieldTypes.includes(type)||
       !['owner','server'].includes(field.write)||(field.read==='server'&&field.write!=='server'))
      throw Error('Invalid permissions or properties on '+key);
    if(field.visual!==undefined){
      if(!target||!canShowVisual(field)||!['box','sphere'].includes(field.visual)||visuals.has(target)||min< -1024||max>1024)
        throw Error('Use one public visual position per entity with bounds inside −1024 to 1024.');
      visuals.add(target);
    }
    if(binding!==undefined){
      if(!target||!Object.hasOwn(bindings,binding)||bindings[binding]!==type||group.members.has(binding)||
         Math.max(Math.abs(min),Math.abs(max))>1e12||(binding==='Transform.yaw'&&(min<0||max>=1)))
        throw Error('Check target, unique binding, type and bounds on '+key);
      group.members.add(binding);
    }
    const inRange=(v:unknown)=>typeof v==='number'&&Number.isFinite(Math.fround(v))&&min<=v&&v<=max;
    if(!inRange(min)||!inRange(max))throw Error('Invalid bounds on '+key);
    if(type==='int'&&(![min,initial,max].every(n=>Number.isInteger(n))||min< -2147483648||max>2147483647||!inRange(initial)))
      throw Error('Use signed 32-bit integers with Min ≤ Initial ≤ Max on '+key);
    if(type==='float'&&!inRange(initial))throw Error('Invalid float on '+key);
    if(type==='bool'&&typeof initial!=='boolean')throw Error('Expected a boolean on '+key);
    if(type==='string'&&(typeof initial!=='string'||bytes.encode(JSON.stringify(initial)).length>256))
      throw Error('Use at most 256 encoded JSON bytes on '+key);
    if(type==='quat'||type==='vec2'||type==='vec3'){
      if(!Array.isArray(initial)||initial.length!==(type==='quat'?4:type==='vec3'?3:2)||
         !(type==='quat'?initial.every(v=>typeof v==='number'&&Number.isFinite(Math.fround(v)))&&Math.hypot(...initial)>1e-10:initial.every(inRange)))
        throw Error('Invalid vector or zero rotation on '+key);
    }
    if(field.read!=='server'){
      const channel=field.read==='public'?'public':'ownerBytes';
      group[channel]+=key.length+4+maxBytes[type];
      if(group[channel]>4095)throw Error('Reliable field budget exceeded on '+key);
    }
  }
}

// Replace only the top-level array. Round-tripping the entire scene through
// JS numbers would corrupt large IDs and change unrelated JSON formatting.
export function sceneFields(text:string){
  const scene=JSON.parse(text);
  if(!Array.isArray(scene?.bodies))throw Error('Choose a Place scene with a bodies array.');
  const rows:ReplicaField[]=Object.hasOwn(scene,'replication')?scene.replication:[];
  validateFields(rows);
  let depth=0, start=-1, end=-1, pending=false;
  for(const hit of text.matchAll(/"(?:\\.|[^"\\])*"|[{}\[\]]/g)){
    const token=hit[0];
    if(token[0]==='"'){
      if(depth===1&&JSON.parse(token)==='replication'&&/^\s*:/.test(text.slice(hit.index+token.length))){
        if(start!==-1)throw Error('Duplicate replication section.');
        pending=true;
      }
    }else if(token==='['||token==='{'){
      if(pending){start=hit.index;pending=false;}
      depth++;
    }else{
      depth--;
      if(depth===1&&start!==-1&&end===-1)end=hit.index+1;
    }
  }
  return {rows,replace(next:ReplicaField[]){
    validateFields(next);
    const block=JSON.stringify(next,null,2).replaceAll('\n','\n  ');
    if(start!==-1)return text.slice(0,start)+block+text.slice(end);
    const brace=text.indexOf('{')+1;
    return text.slice(0,brace)+'\n  "replication": '+block+','+text.slice(brace);
  }};
}
