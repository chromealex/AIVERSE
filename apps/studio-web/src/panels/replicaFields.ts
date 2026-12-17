export type ReplicaField = {
  key:string; read:'server'|'owner'|'public'; write:'server'|'owner';
  min:number; max:number; initial:number;
};

export function validateFields(rows:ReplicaField[]) {
  if(!Array.isArray(rows)||rows.length>32)throw Error('Use up to 32 fields per player.');
  const seen=new Set<string>();
  for(const field of rows){
    if(!field||typeof field.key!=='string'||field.key.length>64||!/^[a-zA-Z0-9_]+\.[a-zA-Z0-9_]+$/.test(field.key))
      throw Error('Use Component.field with up to 64 letters, digits, underscores and one dot.');
    if(seen.has(field.key))throw Error('Duplicate field '+field.key);
    seen.add(field.key);
    if(Object.keys(field).length!==6||!['owner','public','server'].includes(field.read)||
       !['owner','server'].includes(field.write)||(field.read==='server'&&field.write!=='server'))
      throw Error('Invalid permissions or extra properties on '+field.key);
    if(![field.min,field.initial,field.max].every(n=>Number.isInteger(n)&&n>=-2147483648&&n<=2147483647)||
       field.min>field.initial||field.initial>field.max)
      throw Error('Use signed 32-bit integers with Min ≤ Initial ≤ Max on '+field.key);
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
