import {useEffect,useMemo,useRef,useState} from 'react';
import {invoke,nativeConnected} from '../bridge';
import {StudioAlert,StudioButton,StudioEmptyState,StudioField,StudioInput,StudioPanel,StudioSection,StudioSelect,StudioTextarea} from '../ui';
import GraphCanvas from '../graphs/GraphCanvas';
import AiRuntimeSettings from './AiRuntimeSettings';
import AiGraphControls from './AiGraphControls';
import {editAiFact,appendHtnSubtask} from '../graphs/aiGraphEdits';
import {applyAiSettings} from '../graphs/aiRuntimeSettings';
import type {AiSettingsDraft} from '../graphs/aiRuntimeSettings';
import {DraftHistory} from '../graphs/graphFramework';
import type {PortRef} from '../graphs/graphGeometry';
import {aiObject,aiDefinitions,projectAiDefinition,replaceAiEntry,connectAiTree,appendAiTreeLeaf,deleteAiTreeLeaf} from '../graphs/aiGraphProjection';
import type {AiObject} from '../graphs/aiGraphProjection';

const initialGraph=()=>JSON.stringify({schema:1,tickCredits:128,desiredPeriod:1,definitions:[
 {id:1,kind:'goap',stateBudget:32,workBudget:128,actions:[{id:1,cost:1,set:'1'}]}
]},null,2);
const errorText=(e:unknown)=>e instanceof Error?e.message:String(e);
const parsed=(text:string):AiObject=>{const doc:unknown=JSON.parse(text);if(!aiObject(doc))throw new Error('Expected graph object');return doc;};
const reply=(value:unknown):AiObject=>{if(!aiObject(value)||value.ok!==true)throw new Error('Native AI graph operation failed');return value;};

export default function AiGraphPanel({project,epoch,playing,onSaved}:{
 project:string;epoch?:string;playing:boolean;onSaved:()=>void;
}){
 const [names,setNames]=useState<string[]>([]),[name,setName]=useState(''),[lifetime,setLifetime]=useState('');
 const [original,setOriginal]=useState<AiObject|null>(null),[baseline,setBaseline]=useState(''),[draft,setDraft]=useState('');
 const [definition,setDefinition]=useState(0),[selected,setSelected]=useState(''),[entryText,setEntryText]=useState('');
 const [positions,setPositions]=useState<Record<string,{x:number;y:number}>>({}),[pending,setPending]=useState<PortRef|null>(null);
 const [busy,setBusy]=useState(false),[error,setError]=useState(''),[status,setStatus]=useState('');
 const history=useRef(new DraftHistory('')),generation=useRef(0),locked=useRef(false);
 const dirty=draft!==baseline;
 const canEdit=!!project&&!!epoch&&!playing&&!busy;
 const op=async(op:string,params:Record<string,unknown>={})=>reply((await invoke('studio.op',{
  op,params,expectedProject:project,expectedDocumentEpoch:epoch
 })).result);
 const run=async(task:(current:()=>boolean)=>Promise<void>)=>{
  if(locked.current)return;locked.current=true;setBusy(true);setError('');setStatus('');
  const token=generation.current,current=()=>generation.current===token;
  try{await task(current);}catch(e){if(current())setError(errorText(e));}
  finally{if(current()){locked.current=false;setBusy(false);}}
 };
 const reset=(text:string,expected:AiObject|null)=>{
  setOriginal(expected);setBaseline(text);setDraft(text);history.current=new DraftHistory(text);
  setDefinition(0);setSelected('');setPositions({});setPending(null);setEntryText('');
 };
 const refresh=async(current:()=>boolean)=>{
  const result=await op('ai_graph_list');
  if(!current())return;
  if(!Array.isArray(result.graphs)||typeof result.projectLifetime!=='string')throw new Error('Invalid native list');
  setNames(result.graphs.filter((v):v is string=>typeof v==='string'));setLifetime(result.projectLifetime);
 };
 const load=async(asset:string,current:()=>boolean)=>{
  const r=await op('ai_graph_get',{name:asset});if(!current())return;
  if(!aiObject(r.graph)||!aiObject(r.original))throw new Error('Native graph missing');
  setName(asset);reset(JSON.stringify(r.graph,null,2),r.original);
 };
 useEffect(()=>{
  const token=++generation.current;locked.current=false;setBusy(false);setNames([]);setName('');setLifetime('');
  reset('',null);setError('');setStatus('');
  if(project&&epoch&&nativeConnected())void run(refresh);
  return()=>{if(generation.current===token)generation.current++;};
 },[project,epoch]);
 const edit=(text:string)=>{setDraft(history.current.push(text));setStatus('');setPending(null);};
 const model=useMemo(()=>{
  try{const doc=parsed(draft),defs=aiDefinitions(doc);return {doc,defs,active:defs[definition]};}
  catch{return null;}
 },[draft,definition]);
 const view=useMemo(()=>model?.active?projectAiDefinition(model.active):{nodes:[],links:[],entries:{},notice:undefined},[model]);
 const visible=useMemo(()=>({...view,nodes:view.nodes.map(n=>({...n,...positions[n.id]}))}),[view,positions]);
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
 const validate=()=>void run(async current=>{
  await op('ai_graph_validate',{text:draft});if(current())setStatus('Native validation passed. No file written.');
 });
 const save=()=>void run(async current=>{
  if(!name||!lifetime||playing)return;
  const saved=await op('ai_graph_set',{name,text:draft,expected:original,expectedProjectLifetime:lifetime});
  if(!current())return;
  await load(name,current);if(!current())return;
  await refresh(current);if(current()){setStatus(saved.historyRecorded===true?'Saved. Undo/Redo is available in History → Assets.':'Saved and read back. No new saved-history entry.');onSaved();}
 });
 return <StudioPanel title="AI Graph" eyebrow="UNIVERSAL AI">
  {!project||!epoch||!nativeConnected()?<StudioEmptyState title="Open a native project" description="AI graph authoring requires the native Workspace bridge."/>:
   <div className="au-stack">
    <StudioSection title="Project assets">
     <div className="au-row" style={{flexWrap:'wrap'}}>
      <StudioSelect aria-label="Saved AI graph" value={original?name:''} disabled={busy||dirty} onChange={e=>{const value=e.target.value;if(value)void run(c=>load(value,c));}}>
       <option value="">Select saved graph</option>{names.map(n=><option key={n} value={n}>{n}</option>)}
      </StudioSelect>
      <StudioButton size="sm" disabled={busy||dirty} onClick={()=>void run(refresh)}>Refresh</StudioButton>
      <StudioButton size="sm" disabled={busy||dirty||!original} onClick={()=>void run(c=>load(name,c))}>Reload saved</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||dirty} onClick={()=>{setName('');reset('',null);edit(initialGraph());}}>New graph</StudioButton>
     </div>
     <StudioField label="Asset name" htmlFor="ai-asset-name" hint="Letters, digits, underscore or hyphen.">
      <StudioInput id="ai-asset-name" disabled={!canEdit||!!original} value={name} onChange={e=>setName(e.target.value)}/>
     </StudioField>
     <div className="au-row" style={{flexWrap:'wrap'}}>
      <StudioButton size="sm" disabled={busy||!draft} onClick={validate}>Validate</StudioButton>
      <StudioButton size="sm" variant="primary" disabled={!canEdit||!draft||!dirty||!lifetime||!/^[A-Za-z0-9_-]{1,64}$/.test(name)} onClick={save}>Save</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||!history.current.canUndo()} onClick={()=>{setDraft(history.current.undo());setPending(null);}}>Undo draft</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||!history.current.canRedo()} onClick={()=>{setDraft(history.current.redo());setPending(null);}}>Redo draft</StudioButton>
      <StudioButton size="sm" disabled={!canEdit||!dirty} onClick={()=>reset(baseline,original)}>Discard draft</StudioButton>
     </div>
    </StudioSection>
    {playing&&<StudioAlert tone="warning">Stop Play before editing or saving AI assets.</StudioAlert>}
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    {status&&<StudioAlert tone="success">{status}</StudioAlert>}
    {draft&&<>
     <StudioSection title="Graph">
      <StudioSelect aria-label="AI definition" value={definition} disabled={busy} onChange={e=>{setDefinition(Number(e.target.value));setSelected('');setPending(null);setPositions({});}}>
       {model?.defs.map((d,i)=><option key={i} value={i}>{String(d.kind)} · #{String(d.id)}</option>)}
      </StudioSelect>
      {view.notice&&<StudioAlert tone="warning">{view.notice}</StudioAlert>}
      {visible.nodes.length>0&&<GraphCanvas view={visible} selected={selected} label="AI planning graph" enhancedNavigation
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
     <StudioSection title="Full authored document">
      <StudioTextarea aria-label="Full AI graph JSON" spellCheck={false} rows={16} disabled={!canEdit} value={draft} onChange={e=>edit(e.target.value)}/>
      <StudioAlert>Draft Undo/Redo is local. Changes to existing saved graphs use History → Assets in native Studio; reload the saved graph after history navigation. First creation and standalone MCP saves are not reversible here. Read stored AI decisions in Runtime; graph-linked execution tracing is separate.</StudioAlert>
     </StudioSection>
    </>}
   </div>}
 </StudioPanel>;
}
