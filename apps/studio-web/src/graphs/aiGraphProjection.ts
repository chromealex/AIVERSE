import type {GraphView,NodeView,Link,Port} from './graphFramework';
export type AiObject=Record<string,unknown>;
export const aiObject=(v:unknown):v is AiObject=>!!v&&typeof v==='object'&&!Array.isArray(v);
const rows=(v:unknown):AiObject[]=>Array.isArray(v)&&v.every(aiObject)?v:[];
const id=(v:unknown):v is number=>typeof v==='number'&&Number.isInteger(v)&&v>0&&v<=4294967295;
const index=(v:unknown):v is number=>typeof v==='number'&&Number.isInteger(v)&&v>=0&&v<=1023;
const maskBits=(v:unknown):number[]=>{
 if(typeof v!=='string'||!/^(0|[1-9][0-9]{0,19})$/.test(v))return [];
 const n=BigInt(v);if(n>18446744073709551615n)return [];
 const bits:number[]=[];for(let i=0;i<64;i++)if(n&(1n<<BigInt(i)))bits.push(i);return bits;
};
export function aiDefinitions(doc:AiObject):AiObject[]{return rows(doc.definitions);}
export interface AiProjection extends GraphView {notice?:string;entries:Readonly<Record<string,AiObject>>}
export function projectAiDefinition(d:AiObject):AiProjection {
 const nodes:NodeView[]=[],links:Link[]=[],entries:Record<string,AiObject>={};
 const seen=new Set<string>();
 const port=(name:string,multiple=false):Port=>({id:name,type:'ai',multiple});
 const add=(key:string,label:string,inputs:Port[],outputs:Port[],entry?:AiObject)=>{
  if(seen.has(key))throw new Error('Duplicate graph projection identity');
  if(nodes.length>=256)throw new Error('Canvas limit: 256 nodes; use the full JSON editor.');
  seen.add(key);const n=nodes.length;
  nodes.push({id:key,label,x:20+(n%4)*200,y:20+Math.floor(n/4)*144,inputs,outputs});
  if(entry)entries[key]=entry;
 };
 const edge=(from:string,output:string,to:string,input:string)=>{
  if(links.length>=2048)throw new Error('Canvas limit: 2048 links; use the full JSON editor.');
  if(!seen.has(from)||!seen.has(to))return;
  links.push({id:'edge:'+links.length,from,output,to,input});
 };
 try{
  if(d.kind==='tree'){
   const ns=rows(d.nodes);
   ns.forEach((n,i)=>add('node:'+i,String(n.kind??'?')+(n.kind==='intent'?' #'+String(n.action):'')+(i===0?' (root)':''),
    i?[port('parent')]:[],n.kind==='sequence'||n.kind==='selector'?[port('children',true)]:[],n));
   ns.forEach((n,i)=>{if(Array.isArray(n.children))n.children.forEach(c=>{if(index(c))edge('node:'+i,'children','node:'+c,'parent');});});
  }else if(d.kind==='htn'){
   const actions=rows(d.actions),methods=rows(d.methods);
   actions.forEach(a=>{if(id(a.id))add('task:'+a.id,'Action '+a.id,[port('task',true)],[],a);});
   const tasks=new Set<number>();
   methods.forEach(m=>{if(id(m.task))tasks.add(m.task);});
   if(id(d.root))tasks.add(d.root);
   [...tasks].sort((a,b)=>a-b).forEach(t=>{if(!seen.has('task:'+t))add('task:'+t,'Task '+t+(t===d.root?' (root)':''),[port('task',true)],[port('methods',true)]);});
   methods.forEach(m=>{if(id(m.id))add('method:'+m.id,'Method '+m.id,[port('task')],[port('subtasks',true)],m);});
   methods.forEach(m=>{if(!id(m.id))return;if(id(m.task))edge('task:'+m.task,'methods','method:'+m.id,'task');
    if(Array.isArray(m.subtasks))m.subtasks.forEach(t=>{if(id(t))edge('method:'+m.id,'subtasks','task:'+t,'task');});});
  }else if(d.kind==='goap'){
   const actions=rows(d.actions),facts=new Set<number>();
   actions.forEach(a=>{
    if(!id(a.id))return;
    add('action:'+a.id,'Action '+a.id,[port('yes',true),port('no',true)],[port('set',true),port('clear',true)],a);
    const c=aiObject(a.requires)?a.requires:{};
    [...maskBits(c.yes),...maskBits(c.no),...maskBits(a.set),...maskBits(a.clear)].forEach(b=>facts.add(b));
   });
   [...facts].sort((a,b)=>a-b).forEach(b=>add('fact:'+b,'Fact bit '+b,[port('set',true),port('clear',true)],[port('yes',true),port('no',true)]));
   actions.forEach(a=>{if(!id(a.id))return;const key='action:'+a.id,c=aiObject(a.requires)?a.requires:{};
    maskBits(c.yes).forEach(b=>edge('fact:'+b,'yes',key,'yes'));
    maskBits(c.no).forEach(b=>edge('fact:'+b,'no',key,'no'));
    maskBits(a.set).forEach(b=>edge(key,'set','fact:'+b,'set'));
    maskBits(a.clear).forEach(b=>edge(key,'clear','fact:'+b,'clear'));
   });
  }else throw new Error('Unknown planner kind');
  return {nodes,links,entries};
 }catch(e){return {nodes:[],links:[],entries:{},notice:e instanceof Error?e.message:String(e)};}
}
// Edit a selected BT node, GOAP action or HTN method/primitive in an immutable draft.
export function replaceAiEntry(d:AiObject,key:string,value:AiObject):AiObject {
 const [kind,num]=key.split(':'),n=Number(num);
 const field=kind==='node'?'nodes':kind==='method'?'methods':'actions';
 const list=rows(d[field]);
 const at=kind==='node'?n:list.findIndex(v=>v.id===n);
 if(!Number.isInteger(at)||at<0||at>=list.length||
    (kind!=='node'&&value.id!==list[at].id))throw new Error('Selected entry missing or stable ID changed');
 return {...d,[field]:list.map((v,i)=>i===at?value:v)};
}
// Reparent only a BT child. Parent/child order is authored data, not canvas layout.
// Native validation rejects cycles, disconnected nodes and empty composite nodes.
export function connectAiTree(d:AiObject,from:string,to:string):AiObject {
 if(d.kind!=='tree'||!/^node:[0-9]+$/.test(from)||!/^node:[0-9]+$/.test(to))throw new Error('Only BT child edges can be connected');
 const a=Number(from.slice(5)),b=Number(to.slice(5)),ns=rows(d.nodes);
 if(a===b||b===0||!ns[a]||!ns[b]||
    (ns[a].kind!=='sequence'&&ns[a].kind!=='selector'))throw new Error('Invalid parent or child');
 const next=ns.map(n=>Array.isArray(n.children)?{...n,children:n.children.filter(c=>c!==b)}:n);
 const parent=next[a],children=Array.isArray(parent.children)?parent.children:[];
 next[a]={...parent,children:[...children,b]};
 return {...d,nodes:next};
}

// Append a condition or intent leaf to an existing composite. Native validation
// remains the authority for the selected action and resulting topology.
export function appendAiTreeLeaf(d:AiObject,parentKey:string,leaf:AiObject):AiObject {
 const parent=Number(parentKey.slice(5)),ns=rows(d.nodes);
 if(d.kind!=='tree'||!/^node:[0-9]+$/.test(parentKey)||!ns[parent]||ns.length>=1024||
    (ns[parent].kind!=='sequence'&&ns[parent].kind!=='selector')||
    (leaf.kind!=='condition'&&leaf.kind!=='intent'))throw new Error('Select a composite and a valid leaf');
 const next=ns.map((n,i)=>i===parent?{...n,children:[...(Array.isArray(n.children)?n.children:[]),ns.length]}:n);
 return {...d,nodes:[...next,leaf]};
}
// Only non-root leaves can be removed. Remap every index and refuse leaving
// their parent empty; deleting a subtree is an explicit full-document edit.
export function deleteAiTreeLeaf(d:AiObject,key:string):AiObject {
 const at=Number(key.slice(5)),ns=rows(d.nodes);
 if(d.kind!=='tree'||!/^node:[0-9]+$/.test(key)||at===0||!ns[at]||
    (ns[at].kind!=='condition'&&ns[at].kind!=='intent'))throw new Error('Select a non-root leaf');
 const next=ns.filter((_,i)=>i!==at).map(n=>{
  if(!Array.isArray(n.children))return n;
  const children=n.children.filter(c=>c!==at).map(c=>typeof c==='number'&&c>at?c-1:c);
  if(!children.length)throw new Error('Cannot leave a composite without children');
  return {...n,children};
 });
 return {...d,nodes:next};
}
