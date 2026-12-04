import {useEffect,useMemo,useRef,useState} from 'react';
import {invoke,nativeConnected} from '../bridge';
import {StudioAlert,StudioButton,StudioEmptyState,StudioField,StudioInput,StudioPanel,StudioSection,StudioSelect,StudioTextarea} from '../ui';
import GraphCanvas from '../graphs/GraphCanvas';
import AiRuntimeSettings from './AiRuntimeSettings';
import AiLivingProfiles from './AiLivingProfiles';
import AiModelPublication from './AiModelPublication';
import StrategicDiplomacyPanel from './StrategicDiplomacyPanel';
import AiGraphControls from './AiGraphControls';
import {editAiFact,appendHtnSubtask} from '../graphs/aiGraphEdits';
import {applyAiSettings} from '../graphs/aiRuntimeSettings';
import type {AiSettingsDraft} from '../graphs/aiRuntimeSettings';
import {DraftHistory} from '../graphs/graphFramework';
import type {PortRef} from '../graphs/graphGeometry';
import {aiObject,aiDefinitions,projectAiDefinition,replaceAiEntry,connectAiTree,appendAiTreeLeaf,deleteAiTreeLeaf} from '../graphs/aiGraphProjection';
import type {AiObject} from '../graphs/aiGraphProjection';
import type {LiveRef} from './livePlay';
import type {StudioAiTrace} from '../types';
import {projectAiTrace} from '../graphs/aiGraphTrace';

const initialGraph=()=>JSON.stringify({schema:1,tickCredits:128,desiredPeriod:1,definitions:[
 {id:1,kind:'goap',stateBudget:32,workBudget:128,actions:[{id:1,cost:1,set:'1'}]}
]},null,2);
const errorText=(e:unknown)=>e instanceof Error?e.message:String(e);
const parsed=(text:string):AiObject=>{const doc:unknown=JSON.parse(text);if(!aiObject(doc))throw new Error('Expected graph object');return doc;};
const reply=(value:unknown):AiObject=>{if(!aiObject(value)||value.ok!==true)throw new Error('Native AI graph operation failed');return value;};

export default function AiGraphPanel({project,epoch,assetHistoryVersion,playing,liveSelection,onSaved}:{
 project:string;epoch?:string;assetHistoryVersion?:string;playing:boolean;liveSelection?:LiveRef|null;onSaved:()=>void;
}){
 const [workspace,setWorkspace]=useState<'graph'|'campaign'>('graph');
 const [names,setNames]=useState<string[]>([]),[name,setName]=useState(''),[lifetime,setLifetime]=useState('');
 const [original,setOriginal]=useState<AiObject|null>(null),[baseline,setBaseline]=useState(''),[draft,setDraft]=useState('');
 const [definitionHashes,setDefinitionHashes]=useState<AiObject>({});
 const [savedConflict,setSavedConflict]=useState('');
 const observedAssetVersion=useRef<string|undefined>(undefined);
 const [traceState,setTraceState]=useState<{scope:string;trace?:StudioAiTrace;error?:string}|null>(null);
 const [traceBusy,setTraceBusy]=useState(false),[traceCursor,setTraceCursor]=useState(-1);
 const traceLock=useRef(false),traceGeneration=useRef(0);
 const traceRef=liveSelection?.ref??'',traceEpoch=liveSelection?.epoch??'';
 const traceScope=playing&&project&&traceRef&&traceEpoch&&(!liveSelection?.refs||liveSelection.refs.length===1)?JSON.stringify([project,traceEpoch,traceRef]):'';
 const traceScopeRef=useRef(traceScope);traceScopeRef.current=traceScope;
 const trace=traceState?.scope===traceScope?traceState.trace:undefined;
 const traceError=traceState?.scope===traceScope?traceState.error:undefined;
 const [definition,setDefinition]=useState(0),[selected,setSelected]=useState(''),[entryText,setEntryText]=useState('');
 const [positions,setPositions]=useState<Record<string,{x:number;y:number}>>({}),[pending,setPending]=useState<PortRef|null>(null);
 const [busy,setBusy]=useState(false),[error,setError]=useState(''),[status,setStatus]=useState('');
 const history=useRef(new DraftHistory('')),generation=useRef(0),locked=useRef(false);
 const dirty=draft!==baseline;
 const canEdit=!!project&&!!epoch&&!playing&&!busy;
 const op=async(op:string,params:Record<string,unknown>={})=>reply((await invoke('studio.op',{
  op,params,expectedProject:project,expectedDocumentEpoch:epoch
 })).result);
 const run=async(task:(current:()=>boolean)=>Promise<unknown>)=>{
  if(locked.current)return;locked.current=true;setBusy(true);setError('');setStatus('');
  const token=generation.current,current=()=>generation.current===token;
  try{await task(current);}catch(e){if(current())setError(errorText(e));}
  finally{if(current()){locked.current=false;setBusy(false);}}
 };
 const reset=(text:string,expected:AiObject|null,hashes:AiObject={})=>{
  setSavedConflict('');setDefinitionHashes(hashes);setOriginal(expected);setBaseline(text);setDraft(text);history.current=new DraftHistory(text);
  setDefinition(0);setSelected('');setPositions({});setPending(null);setEntryText('');
 };
 const refresh=async(current:()=>boolean)=>{
  const result=await op('ai_graph_list');
  if(!current())return;
  if(!Array.isArray(result.graphs)||typeof result.projectLifetime!=='string')throw new Error('Invalid native list');
  const list=result.graphs.filter((v):v is string=>typeof v==='string');
  setNames(list);setLifetime(result.projectLifetime);return list;
 };
 const load=async(asset:string,current:()=>boolean)=>{
  const r=await op('ai_graph_get',{name:asset});if(!current())return;
  if(!aiObject(r.graph)||!aiObject(r.original))throw new Error('Native graph missing');
  setName(asset);reset(JSON.stringify(r.graph,null,2),r.original,aiObject(r.definitionHashes)?r.definitionHashes:{});
 };
 useEffect(()=>{
  const token=++generation.current;locked.current=false;setBusy(false);setNames([]);setName('');setLifetime('');
  observedAssetVersion.current=assetHistoryVersion;
  reset('',null);setError('');setStatus('');
  if(project&&epoch&&nativeConnected())void run(refresh);
  return()=>{if(generation.current===token)generation.current++;};
 },[project,epoch]);
 // Reconcile on the native history version, never discard an unsaved draft
 // silently. A clean removed graph retains its name so Redo can reopen it.
 const syncSaved=async(current:()=>boolean,discard=false)=>{
  const list=await refresh(current);if(!current()||!list||!name)return;
  if(!list.includes(name)){
   if(dirty&&!discard){
    if(original)setSavedConflict('Saved graph was removed by history. Copy your draft or discard it before reloading.');
    else setSavedConflict('');
    return;
   }
   reset('',null);setStatus('Graph is not currently saved. Redo creation to reopen it.');return;
  }
  const r=await op('ai_graph_get',{name});if(!current())return;
  if(!aiObject(r.graph)||!aiObject(r.original))throw new Error('Native graph missing');
  const next=JSON.stringify(r.graph,null,2);
  if(dirty&&!discard){
   if(!original||JSON.stringify(r.original)!==JSON.stringify(original)||next!==baseline)
    setSavedConflict('Saved graph changed. Your unsaved draft is preserved; discard and reload before saving.');
   else setSavedConflict('');
   return;
  }
  if(discard||!original||next!==baseline||JSON.stringify(r.original)!==JSON.stringify(original)){
   reset(next,r.original,aiObject(r.definitionHashes)?r.definitionHashes:{});
   setStatus('Saved graph synchronized with Asset History.');
  }else setSavedConflict('');
 };
 useEffect(()=>{
  if(!project||!epoch||!assetHistoryVersion||busy||locked.current||!nativeConnected()||
     observedAssetVersion.current===assetHistoryVersion)return;
  observedAssetVersion.current=assetHistoryVersion;
  void run(syncSaved);
 },[project,epoch,assetHistoryVersion,busy]);
 // Status polling never arms capture. Runtime and AI Graph read the same native
 // one-shot source. Scope and request generation fence delayed IPC responses.
 useEffect(()=>{
  let live=true,inFlight=false;
  if(!traceScope)return;
  const refresh=async()=>{
   if(!live||inFlight||traceLock.current)return;inFlight=true;
   const token=traceGeneration.current;
   try{
    const r=await invoke('studio.gameInspect',{expectedProject:project,epoch:traceEpoch,ref:traceRef,traceAction:'status'});
    if(live&&traceScopeRef.current===traceScope&&token===traceGeneration.current){
     if(r.epoch!==traceEpoch||r.ref!==traceRef)throw new Error('Runtime trace scope changed');
     setTraceState({scope:traceScope,trace:r.aiTrace});
    }
   }catch(e){if(live&&traceScopeRef.current===traceScope&&token===traceGeneration.current)setTraceState({scope:traceScope,error:errorText(e)});}
   finally{inFlight=false;}
  };
  void refresh();const timer=window.setInterval(()=>void refresh(),750);
  return()=>{live=false;window.clearInterval(timer);};
 },[traceScope,project,traceEpoch,traceRef]);
 useEffect(()=>{setTraceCursor(-1);},[traceScope,trace?.status,trace?.tick,trace?.definitionHash]);
 const commandTrace=async(action:'start'|'stop'|'break'|'continue'|'step',breakpoint?:{breakDefinition:number;breakHash:string;breakKind:'tree-enter'|'goap-action-queued'|'htn-task'|'htn-method-chosen';breakId:number})=>{
  if(!traceScope||traceLock.current)return;
  traceLock.current=true;setTraceBusy(true);
  const token=++traceGeneration.current;
  setTraceState({scope:traceScope});setTraceCursor(-1);
  try{
   const r=await invoke('studio.gameInspect',{expectedProject:project,epoch:traceEpoch,ref:traceRef,traceAction:action,...breakpoint});
   if(traceScopeRef.current===traceScope&&token===traceGeneration.current){
    if(r.epoch!==traceEpoch||r.ref!==traceRef)throw new Error('Runtime trace scope changed');
    setTraceState({scope:traceScope,trace:r.aiTrace});
   }
  }catch(e){if(traceScopeRef.current===traceScope&&token===traceGeneration.current)setTraceState({scope:traceScope,error:errorText(e)});}
  finally{traceLock.current=false;setTraceBusy(false);}
 };
 const edit=(text:string)=>{setDraft(history.current.push(text));setStatus('');setPending(null);};
 const model=useMemo(()=>{
  try{const doc=parsed(draft),defs=aiDefinitions(doc);return {doc,defs,active:defs[definition]};}
  catch{return null;}
 },[draft,definition]);
 const view=useMemo(()=>model?.active?projectAiDefinition(model.active):{nodes:[],links:[],entries:{},notice:undefined},[model]);
 const visible=useMemo(()=>({...view,nodes:view.nodes.map(n=>({...n,...positions[n.id]}))}),[view,positions]);
 const overlay=useMemo(()=>projectAiTrace(
  playing&&!dirty&&!savedConflict&&original?trace:undefined,model?.active,
  definitionHashes[String(model?.active?.id)],view.nodes.map(n=>n.id),traceCursor
 ),[playing,dirty,savedConflict,original,trace,model,definitionHashes,view,traceCursor]);
 const bpHash=definitionHashes[String(model?.active?.id)];
 const bpKind=model?.active?.kind==='tree'&&selected.startsWith('node:')?'tree-enter':
  model?.active?.kind==='goap'&&selected.startsWith('action:')?'goap-action-queued':
  model?.active?.kind==='htn'&&selected.startsWith('task:')?'htn-task':
  model?.active?.kind==='htn'&&selected.startsWith('method:')?'htn-method-chosen':undefined;
 const bpId=Number(selected.split(':')[1]);
 const bp:{breakDefinition:number;breakHash:string;breakKind:NonNullable<typeof bpKind>;breakId:number}|undefined=bpKind&&typeof bpHash==='string'&&typeof model?.active?.id==='number'&&Number.isInteger(bpId)&&view.nodes.some(n=>n.id===selected)?
  {breakDefinition:model.active.id,breakHash:bpHash,breakKind:bpKind,breakId:bpId}:undefined;
 const entry=(view.entries as Readonly<Record<string,AiObject>>)[selected];
 useEffect(()=>setEntryText(entry?JSON.stringify(entry,null,2):''),[entry]);
 const editDefinition=(change:(d:AiObject)=>AiObject)=>{
  if(!canEdit||!model?.active)return;
  // Validate raw draft before structured edits so browser parsing cannot hide
  // duplicate fields or noncanonical numeric literals from the native owner.
  void run(async current=>{
   const checked=await op('ai_graph_validate',{text:draft});if(!current())return;
   if(!aiObject(checked.graph))throw new Error('Native graph missing');
   const defs=aiDefinitions(checked.graph),activeId=model.active.id;
   const at=defs.findIndex(d=>d.id===activeId);
   if(at<0)throw new Error('Definition no longer present');
   const next={...checked.graph,definitions:defs.map((d,i)=>i===at?change(d):d)};
   const validated=await op('ai_graph_validate',{text:JSON.stringify(next)});if(!current())return;
   if(!aiObject(validated.graph))throw new Error('Native graph missing');
   edit(JSON.stringify(validated.graph,null,2));setDefinition(at);
   const updated=aiDefinitions(validated.graph)[at];
   if(!updated||updated.kind==='tree'||!projectAiDefinition(updated).nodes.some(n=>n.id===selected))setSelected('');
   setPositions({});
   setStatus('Native-validated draft edited; no file written.');
  });
 };
 const connect=(from:PortRef,to:PortRef)=>{
  if(model?.active?.kind==='tree'&&from.port==='children'&&to.port==='parent')
   editDefinition(d=>connectAiTree(d,from.node,to.node));
  else if(model?.active?.kind==='goap'){
   if(from.node.startsWith('fact:')&&to.node.startsWith('action:')&&(to.port==='yes'||to.port==='no')&&from.port===to.port){
    const port=to.port;editDefinition(d=>editAiFact(d,Number(to.node.slice(7)),Number(from.node.slice(5)),port,true));
   }else if(from.node.startsWith('action:')&&to.node.startsWith('fact:')&&(from.port==='set'||from.port==='clear')&&from.port===to.port){
    const port=from.port;editDefinition(d=>editAiFact(d,Number(from.node.slice(7)),Number(to.node.slice(5)),port,true));
   }else setError('Connect a compatible fact relation.');
  }else if(model?.active?.kind==='htn'&&from.node.startsWith('method:')&&to.node.startsWith('task:')&&from.port==='subtasks'&&to.port==='task')
   editDefinition(d=>appendHtnSubtask(d,Number(from.node.slice(7)),Number(to.node.slice(5))));
  else setError('Unsupported graph relation. Use the structure controls.');
 };
 const editSettings=(settings:AiSettingsDraft)=>void run(async current=>{
  if(!canEdit)return;
  const checked=await op('ai_graph_validate',{text:draft});if(!current())return;
  if(!aiObject(checked.graph))throw new Error('Native graph missing');
  const next=applyAiSettings(checked.graph,settings);
  const validated=await op('ai_graph_validate',{text:JSON.stringify(next)});if(!current())return;
  if(!aiObject(validated.graph))throw new Error('Native graph missing');
  edit(JSON.stringify(validated.graph,null,2));setStatus('Native-validated runtime settings added to draft.');
 });
 const editLivingProfiles=(profiles:unknown[])=>void run(async current=>{
  if(!canEdit||savedConflict)return;
  const checked=await op('ai_graph_validate',{text:draft});if(!current())return;
  if(!aiObject(checked.graph))throw new Error('Native graph missing');
  const next={...checked.graph,livingProfiles:profiles};
  const validated=await op('ai_graph_validate',{text:JSON.stringify(next)});if(!current())return;
  if(!aiObject(validated.graph))throw new Error('Native graph missing');
  edit(JSON.stringify(validated.graph,null,2));setStatus('Native-validated Living World profiles added to draft.');
 });
 const validate=()=>void run(async current=>{
  await op('ai_graph_validate',{text:draft});if(current())setStatus('Native validation passed. No file written.');
 });
 const save=()=>void run(async current=>{
  if(!name||!lifetime||playing||savedConflict)return;
  const saved=await op('ai_graph_set',{name,text:draft,expected:original,expectedProjectLifetime:lifetime});
  if(!current())return;
  await load(name,current);if(!current())return;
  await refresh(current);if(current()){setStatus(saved.historyRecorded===true?'Saved. Undo/Redo is available in History → Assets.':'Saved and read back. No new saved-history entry.');onSaved();}
 });
 return <StudioPanel title="AI Graph" eyebrow="UNIVERSAL AI">
  {!project||!epoch||!nativeConnected()?<StudioEmptyState title="Open a native project" description="AI graph authoring requires the native Workspace bridge."/>:
   <div className="au-stack">
    <div className="au-row">
     <StudioButton variant={workspace==='graph'?'primary':'secondary'} onClick={()=>setWorkspace('graph')}>AI graphs & models</StudioButton>
     <StudioButton variant={workspace==='campaign'?'primary':'secondary'} onClick={()=>setWorkspace('campaign')}>Campaign diplomacy</StudioButton>
    </div>
    {workspace==='campaign'?<StrategicDiplomacyPanel key={JSON.stringify([project,epoch])} project={project} epoch={epoch} playing={playing}/>:<div className="au-stack">
    <StudioSection title="Project assets">
     <div className="au-row" style={{flexWrap:'wrap'}}>
      <StudioSelect aria-label="Saved AI graph" value={original?name:''} disabled={busy||dirty} onChange={e=>{const value=e.target.value;if(value)void run(c=>load(value,c));}}>
       <option value="">Select saved graph</option>{names.map(n=><option key={n} value={n}>{n}</option>)}
      </StudioSelect>
      <StudioButton size="sm" disabled={busy} onClick={()=>void run(syncSaved)}>Refresh</StudioButton>
      <StudioButton size="sm" disabled={busy||(!savedConflict&&dirty)||!name} onClick={()=>void run(c=>syncSaved(c,true))}>{savedConflict?'Discard draft and reload':'Reload saved'}</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||dirty} onClick={()=>{setName('');reset('',null);edit(initialGraph());}}>New graph</StudioButton>
     </div>
     <StudioField label="Asset name" htmlFor="ai-asset-name" hint="Letters, digits, underscore or hyphen.">
      <StudioInput id="ai-asset-name" disabled={!canEdit||!!original} value={name} onChange={e=>{setName(e.target.value);if(!original)setSavedConflict('');}}/>
     </StudioField>
     <div className="au-row" style={{flexWrap:'wrap'}}>
      <StudioButton size="sm" disabled={busy||!draft} onClick={validate}>Validate</StudioButton>
      <StudioButton size="sm" variant="primary" disabled={!canEdit||!draft||!dirty||!lifetime||!!savedConflict||!/^[A-Za-z0-9_-]{1,64}$/.test(name)} onClick={save}>Save</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||!history.current.canUndo()} onClick={()=>{setDraft(history.current.undo());setPending(null);}}>Undo draft</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||!history.current.canRedo()} onClick={()=>{setDraft(history.current.redo());setPending(null);}}>Redo draft</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||!dirty} onClick={()=>{if(savedConflict)void run(c=>syncSaved(c,true));else reset(baseline,original,definitionHashes);}}>Discard draft</StudioButton>
     </div>
    </StudioSection>
    <AiModelPublication project={project} epoch={epoch} playing={playing} assetHistoryVersion={assetHistoryVersion} onSaved={onSaved}/>
    {playing&&<StudioAlert tone="warning">Stop Play before editing or saving AI assets.</StudioAlert>}
    {savedConflict&&<StudioAlert tone="warning">{savedConflict}</StudioAlert>}
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    {status&&<StudioAlert tone="success">{status}</StudioAlert>}
    {draft&&<>
     <StudioSection title="Graph">
      <StudioSelect aria-label="AI definition" value={definition} disabled={busy} onChange={e=>{setDefinition(Number(e.target.value));setSelected('');setPending(null);setPositions({});}}>
       {model?.defs.map((d,i)=><option key={i} value={i}>{String(d.kind)} · #{String(d.id)}</option>)}
      </StudioSelect>
      {view.notice&&<StudioAlert tone="warning">{view.notice}</StudioAlert>}
      {playing&&<div className="au-stack">
       <StudioAlert>{traceScope?'Live entity '+traceRef+' · diagnostic search/traversal, not committed actions.':'Select one live entity in Hierarchy to observe its AI graph.'}</StudioAlert>
       <div className="au-row" style={{flexWrap:'wrap'}}>
        <StudioButton size="sm" disabled={!traceScope||traceBusy||dirty||!!savedConflict||!original} onClick={()=>void commandTrace('start')}>Capture next evaluation</StudioButton>
        <StudioButton size="sm" disabled={!traceScope||traceBusy||!trace||['idle','unavailable'].includes(trace.status)} onClick={()=>void commandTrace('stop')}>Clear capture</StudioButton>
        <StudioButton size="sm" disabled={!traceScope||traceBusy||dirty||!!savedConflict||!original||!bp||!trace?.breakpointSupported} onClick={()=>{if(bp)void commandTrace('break',bp);}}>Break on selected node</StudioButton>
        <StudioButton size="sm" disabled={traceBusy||!trace?.breakpointPaused} onClick={()=>void commandTrace('continue')}>Continue</StudioButton>
        <StudioButton size="sm" disabled={traceBusy||!trace?.breakpointPaused} onClick={()=>void commandTrace('step')}>Step one tick</StudioButton>
       </div>
       {traceError&&<StudioAlert tone="danger">{traceError}</StudioAlert>}
       {trace?.status==='armed'&&<StudioAlert>{trace.breakpoint?'One-shot breakpoint armed: '+trace.breakpoint.kind+' #'+trace.breakpoint.id+'. Waiting for a matching evaluation.':'Waiting for a scheduled planner evaluation.'} Resume Play or step the paused game.</StudioAlert>}
       {trace?.breakpoint?.hit&&<StudioAlert tone="success">Breakpoint hit: {trace.breakpoint.kind} #{trace.breakpoint.id}. {trace.breakpointPaused?'Paused at the completed tick.':'Historical hit; no active pause.'} The full tick, including owner command validation, completed. Arm again for another hit.</StudioAlert>}
       <small>Breakpoints observe BT entry, GOAP queued candidate, HTN task visit or chosen method. They do not halt halfway through a planner or command. Continue consumes this one-shot hit; normal Game controls remain available.</small>
       {trace?.status==='expired'&&<StudioAlert>No evaluation captured within the planning window.</StudioAlert>}
       {trace?.status==='invalidated'&&<StudioAlert>Capture invalidated by restore or replacement.</StudioAlert>}
       {trace?.status==='captured'&&!overlay.matched&&<StudioAlert tone="warning">Trace definition #{trace.definition} does not match this saved definition/version. No nodes highlighted. Select the matching saved asset and definition; discard unsaved drafts first.</StudioAlert>}
       {overlay.matched&&<>
        <StudioAlert>Tick {trace?.tick} · revision {trace?.revision} · definition #{trace?.definition} · {overlay.events.length} events{trace?.truncated?' (truncated)':''}. Final proposed action: {trace?.decision?.action??'—'}; {['Found','Unreachable','Budget exceeded','Invalid'][trace?.decision?.status??3]}{trace?.decision?.waiting?' · Waiting':''}.</StudioAlert>
        <div className="au-row" style={{flexWrap:'wrap'}}>
         <StudioButton size="sm" disabled={traceCursor===-1} onClick={()=>setTraceCursor(-1)}>All events</StudioButton>
         <StudioButton size="sm" disabled={traceCursor<=0} onClick={()=>setTraceCursor(i=>Math.max(0,i-1))}>Previous event</StudioButton>
         <StudioButton size="sm" disabled={!overlay.events.length||traceCursor>=overlay.events.length-1} onClick={()=>setTraceCursor(i=>Math.min(overlay.events.length-1,i+1))}>{traceCursor===-1?'Inspect first event':'Next event'}</StudioButton>
        </div>
        {overlay.event&&<small>Event {traceCursor+1}/{overlay.events.length}: {overlay.event.kind} · ID {overlay.event.id} · related {overlay.event.related} · status {overlay.event.status} · facts {overlay.event.facts} · cost {overlay.event.cost}</small>}
        <small>Node shading shows recorded visits; outline marks the current event (or all visited nodes in All events). GOAP states and summary events have no canvas node.</small>
       </>}
      </div>}
      {visible.nodes.length>0&&<GraphCanvas view={visible} selected={selected} highlighted={overlay.highlighted} heat={overlay.heat} label="AI planning graph" enhancedNavigation
       disabled={busy} readOnly={playing} pendingOutput={pending}
       onOutput={setPending} onInput={to=>{if(pending)connect(pending,to);}} onConnect={connect}
       onCancel={()=>setPending(null)} onSelect={setSelected}
       onMove={(id,x,y)=>setPositions(p=>({...p,[id]:{x,y}}))}/>}
      {entry&&model?.active?.kind==='tree'&&<div className="au-row" style={{flexWrap:'wrap'}}>
       {(entry.kind==='sequence'||entry.kind==='selector')&&<>
        <StudioButton size="sm" disabled={!canEdit} onClick={()=>editDefinition(d=>appendAiTreeLeaf(d,selected,{kind:'condition',condition:{yes:'0',no:'0'}}))}>Add condition</StudioButton>
        <StudioButton size="sm" disabled={!canEdit||!Array.isArray(model.active.actions)||!model.active.actions.length} onClick={()=>editDefinition(d=>{
         const actions=Array.isArray(d.actions)?d.actions:[];const a=actions[0];
         if(!aiObject(a)||typeof a.id!=='number')throw new Error('Define an action first');
         return appendAiTreeLeaf(d,selected,{kind:'intent',action:a.id});
        })}>Add intent</StudioButton>
       </>}
       {(entry.kind==='condition'||entry.kind==='intent')&&selected!=='node:0'&&<StudioButton size="sm" variant="danger" disabled={!canEdit} onClick={()=>editDefinition(d=>deleteAiTreeLeaf(d,selected))}>Delete leaf</StudioButton>}
      </div>}
      {entry&&<StudioField label={'Selected entry: '+selected}>
       <StudioTextarea aria-label="Selected entry JSON" rows={6} disabled={!canEdit} value={entryText} onChange={e=>setEntryText(e.target.value)}/>
       <StudioButton size="sm" disabled={!canEdit} onClick={()=>editDefinition(d=>replaceAiEntry(d,selected,parsed(entryText)))}>Apply entry draft</StudioButton>
      </StudioField>}
      {model?.active&&(model.active.kind==='goap'||model.active.kind==='htn')&&<AiGraphControls definition={model.active} selected={selected} disabled={!canEdit} onEdit={editDefinition}/>}
      <StudioAlert>BT child links, GOAP fact links and HTN subtask links are editable. Positions are local preview only.</StudioAlert>
     </StudioSection>
     {model&&<AiRuntimeSettings graph={model.doc} disabled={!canEdit} onApply={editSettings}/>}
     {model&&<AiLivingProfiles graph={model.doc} disabled={!canEdit||!!savedConflict} onApply={editLivingProfiles}/>}
     <StudioSection title="Full authored document">
      <StudioTextarea aria-label="Full AI graph JSON" spellCheck={false} rows={16} disabled={!canEdit} value={draft} onChange={e=>edit(e.target.value)}/>
      <StudioAlert>Draft Undo/Redo is local. Changes to existing saved graphs use History → Assets in native Studio; reload the saved graph after history navigation. New graphs created in native Studio also use Asset History; Undo removes the graph and Redo restores it. Clean drafts synchronize after native history navigation; changed drafts are preserved and blocked from saving until reconciled. History-enabled standalone MCP shares the same persistent timeline. Runtime and AI Graph share an explicit one-shot trace. Graph overlay requires a matching native definition hash and an unedited saved draft.</StudioAlert>
     </StudioSection>
    </>}
   </div>}
   </div>}
 </StudioPanel>;
}
