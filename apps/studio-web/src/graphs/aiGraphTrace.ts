import type {StudioAiTrace,StudioAiTraceEvent} from '../types';
import type {AiObject} from './aiGraphProjection';

const plannerKinds=['goap','htn','tree'] as const;
const decimal=(v:unknown):v is string=>typeof v==='string'&&/^(0|[1-9][0-9]{0,19})$/.test(v)&&BigInt(v)<=18446744073709551615n;
export function aiTraceMatches(trace:StudioAiTrace|undefined,definition:AiObject|undefined,hash:unknown):boolean {
 return trace?.status==='captured'&&!!definition&&decimal(hash)&&hash===trace.definitionHash&&
  definition.id===trace.definition&&plannerKinds[trace.plannerKind??-1]===definition.kind;
}
export function aiTraceNode(event:StudioAiTraceEvent,kind:unknown):string|undefined {
 const id=event.id;
 if(!Number.isInteger(id)||id<0||id>4294967295)return;
 if(kind==='tree'&&(event.kind==='tree-enter'||event.kind==='tree-exit')&&id<=1023)return 'node:'+id;
 if(kind==='goap'&&id>0&&(event.kind==='goap-action-rejected'||event.kind==='goap-action-queued'))return 'action:'+id;
 if(kind==='htn'&&id>0){
  if(['htn-task','htn-primitive-rejected','htn-primitive-chosen'].includes(event.kind))return 'task:'+id;
  if(['htn-method-rejected','htn-method-chosen','htn-method-returned'].includes(event.kind))return 'method:'+id;
 }
 // Definition/decision events and GOAP search states are not canvas nodes.
 return;
}
export function projectAiTrace(trace:StudioAiTrace|undefined,definition:AiObject|undefined,hash:unknown,nodeIds:readonly string[],cursor=-1){
 const empty={matched:false,highlighted:[] as string[],heat:{} as Record<string,number>,event:undefined as StudioAiTraceEvent|undefined,events:[] as StudioAiTraceEvent[]};
 if(!aiTraceMatches(trace,definition,hash)||!Array.isArray(trace?.events)||trace.events.length>512)return empty;
 const events=trace.events,allowed=new Set(nodeIds),counts:Record<string,number>={};
 const at=cursor===-1?-1:Math.max(0,Math.min(events.length-1,Number.isInteger(cursor)?cursor:0));
 const end=at<0?events.length:at+1;
 for(let i=0;i<end;i++){
  const key=aiTraceNode(events[i],definition?.kind);
  if(key&&allowed.has(key))counts[key]=(counts[key]??0)+1;
 }
 const peak=Math.max(1,...Object.values(counts));
 const heat=Object.fromEntries(Object.entries(counts).map(([key,count])=>[key,count/peak]));
 const event=at>=0?events[at]:undefined,active=event?aiTraceNode(event,definition?.kind):undefined;
 return {matched:true,highlighted:at<0?Object.keys(counts):active&&allowed.has(active)?[active]:[],heat,event,events};
}
