import type {AiObject} from './aiGraphProjection';

const rows=(v:unknown):AiObject[]=>{
 if(!Array.isArray(v)||!v.every(x=>!!x&&typeof x==='object'&&!Array.isArray(x)))throw new Error('Invalid collection');
 return v as AiObject[];
};
const uint=(n:unknown):n is number=>typeof n==='number'&&Number.isInteger(n)&&n>0&&n<=4294967295;
const bits=(v:unknown):bigint=>{
 if(v===undefined)return 0n;
 if(typeof v!=='string'||!/^(0|[1-9][0-9]{0,19})$/.test(v)||BigInt(v)>18446744073709551615n)throw new Error('Invalid fact mask');
 return BigInt(v);
};
const find=(list:AiObject[],id:number)=>{
 const n=list.findIndex(a=>a.id===id);
 if(n<0)throw new Error('Unknown stable ID');
 return n;
};
const nextId=(list:AiObject[]):number=>{
 const used=new Set(list.map(a=>a.id));
 for(let id=1;id<=list.length+1;id++)if(!used.has(id))return id;
 throw new Error('No available ID');
};
export type AiFactPort='yes'|'no'|'set'|'clear';
export function editAiFact(d:AiObject,action:number,bit:number,port:AiFactPort,enabled:boolean):AiObject {
 if(d.kind!=='goap'||!uint(action)||!Number.isInteger(bit)||bit<0||bit>63||
    !['yes','no','set','clear'].includes(port))throw new Error('Invalid GOAP fact edge');
 const actions=rows(d.actions),at=find(actions,action),a=actions[at],mask=1n<<BigInt(bit);
 const change=(v:unknown)=>String(enabled?bits(v)|mask:bits(v)&~mask);
 let next:AiObject;
 if(port==='yes'||port==='no'){
  const c=a.requires===undefined?{}:a.requires;
  if(!c||typeof c!=='object'||Array.isArray(c))throw new Error('Invalid preconditions');
  const req=c as AiObject;
  const opposite=port==='yes'?'no':'yes';
  if(enabled&&(bits(req[opposite])&mask))throw new Error('Conflicting fact precondition');
  next={...a,requires:{...req,[port]:change(req[port])}};
 }else{
  const opposite=port==='set'?'clear':'set';
  if(enabled&&(bits(a[opposite])&mask))throw new Error('Conflicting fact effect');
  next={...a,[port]:change(a[port])};
 }
 return {...d,actions:actions.map((x,i)=>i===at?next:x)};
}
export function addGoapAction(d:AiObject):AiObject {
 if(d.kind!=='goap')throw new Error('Select GOAP');
 const actions=rows(d.actions);
 if(actions.length>=1024)throw new Error('Action limit');
 return {...d,actions:[...actions,{id:nextId(actions),cost:1,requires:{yes:'0',no:'0'},set:'0',clear:'0'}]};
}
export function deleteGoapAction(d:AiObject,action:number):AiObject {
 if(d.kind!=='goap'||!uint(action))throw new Error('Invalid GOAP action');
 const actions=rows(d.actions),at=find(actions,action);
 return {...d,actions:actions.filter((_,i)=>i!==at)};
}
function knownTask(d:AiObject,task:number):boolean {
 return uint(task)&&(rows(d.actions).some(a=>a.id===task)||rows(d.methods).some(m=>m.task===task));
}
export function appendHtnSubtask(d:AiObject,method:number,task:number):AiObject {
 if(d.kind!=='htn'||!knownTask(d,task))throw new Error('Unknown HTN task');
 const methods=rows(d.methods),at=find(methods,method),m=methods[at];
 if(!Array.isArray(m.subtasks)||m.subtasks.length>=64)throw new Error('Subtask limit');
 return {...d,methods:methods.map((x,i)=>i===at?{...m,subtasks:[...m.subtasks as unknown[],task]}:x)};
}
export function editHtnSubtask(d:AiObject,method:number,index:number,operation:'remove'|'up'|'down'):AiObject {
 if(d.kind!=='htn')throw new Error('Select HTN');
 const methods=rows(d.methods),at=find(methods,method),m=methods[at];
 if(!Array.isArray(m.subtasks)||!Number.isInteger(index)||index<0||index>=m.subtasks.length)throw new Error('Unknown subtask position');
 const tasks=[...m.subtasks];
 if(operation==='remove')tasks.splice(index,1);
 else{
  const target=index+(operation==='up'?-1:operation==='down'?1:0);
  if(target===index||target<0||target>=tasks.length)throw new Error('Invalid subtask move');
  [tasks[index],tasks[target]]=[tasks[target],tasks[index]];
 }
 return {...d,methods:methods.map((x,i)=>i===at?{...m,subtasks:tasks}:x)};
}
export function addHtnMethod(d:AiObject,task:number):AiObject {
 if(d.kind!=='htn'||!uint(task)||rows(d.actions).some(a=>a.id===task))throw new Error('Select a compound task ID');
 const methods=rows(d.methods);
 if(methods.length>=1024)throw new Error('Method limit');
 return {...d,methods:[...methods,{id:nextId(methods),task,requires:{yes:'0',no:'0'},subtasks:[]}]};
}
export function deleteHtnMethod(d:AiObject,method:number):AiObject {
 if(d.kind!=='htn')throw new Error('Select HTN');
 const methods=rows(d.methods),at=find(methods,method),next=methods.filter((_,i)=>i!==at);
 const candidate={...d,methods:next};
 if(!knownTask(candidate,d.root as number)||next.some(m=>!Array.isArray(m.subtasks)||m.subtasks.some(t=>!knownTask(candidate,t))))
  throw new Error('Method deletion would orphan a task reference');
 return candidate;
}
export function setHtnRoot(d:AiObject,task:number):AiObject {
 if(d.kind!=='htn'||!knownTask(d,task))throw new Error('Unknown HTN root task');
 return {...d,root:task};
}
