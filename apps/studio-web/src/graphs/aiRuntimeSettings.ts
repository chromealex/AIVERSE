export const AI_CHANNELS=['planning','environment','influence','director','learned','social','negotiation','motivation','group','prediction','dialogue','story','intelligence','organization','culture','counterfactual','creativity','llmBridge','evolution'] as const;
export type AiChannelName=typeof AI_CHANNELS[number];
export interface AiSettingsDraft {
 tickCredits:string; desiredPeriod:string; shared:boolean;
 caps:Record<AiChannelName,string>; capture:boolean; capacity:string; labels:string;
}
type Graph=Record<string,unknown>;
const object=(v:unknown):v is Graph=>!!v&&typeof v==='object'&&!Array.isArray(v);
function integer(text:string,min:number,max:number,label:string):number {
 if(!/^(0|[1-9][0-9]*)$/.test(text))throw new Error(label+': expected an integer');
 const value=Number(text);
 if(!Number.isSafeInteger(value)||value<min||value>max)throw new Error(label+': outside supported range');
 return value;
}
function plannerCost(graph:Graph):number {
 if(!Array.isArray(graph.definitions)||!graph.definitions.length)throw new Error('Missing planner definitions');
 return Math.max(...graph.definitions.map(d=>{
  if(!object(d))throw new Error('Invalid planner definition');
  return integer(String(d.workBudget??4096),1,65536,'Planner work budget');
 }));
}
export function readAiSettingsDraft(graph:Graph):AiSettingsDraft {
 const shared=object(graph.sharedBudget)?graph.sharedBudget:null;
 const capture=object(graph.capture)?graph.capture:null;
 const caps=Object.fromEntries(AI_CHANNELS.map(name=>[name,String(shared?.[name]??(name==='planning'?plannerCost(graph):0))])) as Record<AiChannelName,string>;
 return {tickCredits:String(graph.tickCredits??65536),desiredPeriod:String(graph.desiredPeriod??1),shared:!!shared,caps,
  capture:!!capture,capacity:String(capture?.capacity??4096),labels:Array.isArray(capture?.labels)?capture.labels.join(', '):''};
}
export function applyAiSettings(graph:Graph,draft:AiSettingsDraft):Graph {
 const tickCredits=integer(draft.tickCredits,1,16777216,'Tick credits');
 const desiredPeriod=integer(draft.desiredPeriod,1,65536,'Desired period');
 const required=plannerCost(graph);
 if(required>tickCredits)throw new Error('A planner work budget exceeds tick credits');
 const next:Graph={...graph,tickCredits,desiredPeriod};
 delete next.sharedBudget;delete next.capture;
 if(draft.shared){
  const caps=Object.fromEntries(AI_CHANNELS.map(name=>[name,integer(draft.caps[name],0,131072,name)])) as Record<AiChannelName,number>;
  const total=AI_CHANNELS.reduce((sum,name)=>sum+caps[name],0);
  if(total>tickCredits||caps.planning<required)throw new Error('Channel caps exceed tick credits or cannot admit a planner');
  if((caps.influence>0&&caps.influence<4097)||(caps.learned>0&&caps.learned<32))throw new Error('Influence or learned cap below adapter minimum');
  const saved:Record<string,number>={...caps};
  if(!caps.motivation)delete saved.motivation;
  if(!caps.group)delete saved.group;
  if(!caps.prediction)delete saved.prediction;
  if(!caps.dialogue)delete saved.dialogue;
  if(!caps.story)delete saved.story;
  if(!caps.intelligence)delete saved.intelligence;
  if(!caps.organization)delete saved.organization;
  if(!caps.culture)delete saved.culture;
  if(!caps.counterfactual)delete saved.counterfactual;
  if(!caps.creativity)delete saved.creativity;
  if(!caps.llmBridge)delete saved.llmBridge;
  if(!caps.evolution)delete saved.evolution;
  next.sharedBudget=saved;
 }
 if(draft.capture){
  const capacity=integer(draft.capacity,1,4096,'Capture capacity');
  const labels=draft.labels.split(',').map(s=>integer(s.trim(),1,4294967295,'Action label')).sort((a,b)=>a-b);
  if(labels.length>32||new Set(labels).size!==labels.length)throw new Error('Expected 1–32 unique action labels');
  next.capture={capacity,labels};
 }
 return next;
}
