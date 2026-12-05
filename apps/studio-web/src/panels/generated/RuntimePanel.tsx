import { useEffect, useId, useRef, useState } from 'react';
import type { StudioSnapshot, StudioRuntimePage, StudioRuntimeEntity, StudioRuntimeOwnership, StudioRuntimeEditField, StudioAiTrace, StudioAiDataset } from '../../types';
import {invoke,nativeConnected} from '../../bridge';
import {StudioPanel,StudioSection,StudioBadge,StudioAlert,StudioEmptyState,StudioField,StudioInput,StudioButton,StudioListRow,StudioTextarea} from '../../ui';
import './RuntimePanel.css';
import AiLivingDiagnostics from '../AiLivingDiagnostics';
import CommunityRuntimeDiagnostics from '../CommunityRuntimeDiagnostics';

function Value({value,depth=0,follow}:{value:unknown;depth?:number;follow:(ref:string)=>void}) {
  if(value===null || typeof value!=='object')return <span>{String(value??'—')}</span>;
  if(depth>10)return <span>Nested data exceeds display depth</span>;
  const record=value as Record<string,unknown>;
  const exact=typeof record.$entityRef==='string'&&/^[1-9][0-9]{0,19}$/.test(record.$entityRef)?record.$entityRef:
    typeof record.$entity==='number'&&Number.isSafeInteger(record.$entity)&&record.$entity>0?String(record.$entity):null;
  if(exact)return <StudioButton onClick={()=>follow(exact)}>{String(record.label||('Entity '+exact))}</StudioButton>;
  if('$entity' in record||'$entityRef' in record)return <span>Reference unavailable (invalid or unsafe precision)</span>;
  const entries=Object.entries(value);
  if(!entries.length)return <span>{Array.isArray(value)?'[]':'{}'}</span>;
  return <dl className="studio-runtime__fields">{entries.slice(0,200).map(([key,item])=><div key={key}>
    <dt>{key}</dt><dd>{item && typeof item==='object'
      ?<details><summary>{Array.isArray(item)?`${item.length} items`:'Fields'}</summary><Value value={item} depth={depth+1} follow={follow}/></details>
      :<Value value={item} depth={depth+1} follow={follow}/>}</dd>
  </div>)}{entries.length>200 && <div><dt>More</dt><dd>{entries.length-200} additional fields</dd></div>}</dl>;
}

function EditableVital({field,detail,projectPath}:{field:StudioRuntimeEditField;detail:StudioRuntimeEntity;projectPath:string}){
  const uid=useId();
  const [draft,setDraft]=useState(String(field.value)),[pending,setPending]=useState(false);
  const [error,setError]=useState(''),[notice,setNotice]=useState('');
  const live=useRef(true),lock=useRef(false);
  useEffect(()=>{live.current=true;return()=>{live.current=false}},[]);
  const valid=/^[0-9]{1,9}(\.[0-9]{1,7})?$/.test(draft)&&Number(draft)>=field.min&&Number(draft)<=field.max;
  async function apply(){
    if(!valid||lock.current)return;
    lock.current=true;setPending(true);setError('');setNotice('');
    try{
      const result=await invoke('studio.gameEdit',{expectedProject:projectPath,epoch:detail.epoch,ref:detail.ref,
        expectedTick:detail.tick,field:field.id,expectedRaw:field.raw,value:draft});
      if(live.current)setNotice('Applied: '+result.field.value);
    }catch(e){if(live.current)setError(e instanceof Error?e.message:String(e));}
    finally{lock.current=false;if(live.current)setPending(false);}
  }
  return <div className="au-stack">
    <StudioField label={field.title} htmlFor={uid} hint={'Current '+field.value+' · allowed '+field.min+'–'+field.max}>
      <StudioInput id={uid} inputMode="decimal" value={draft} maxLength={17} disabled={pending}
        onChange={e=>{setDraft(e.target.value);setError('');setNotice('')}}/>
    </StudioField>
    <StudioButton disabled={!valid||pending||Number(draft)===field.value} onClick={()=>void apply()}>Apply to running game</StudioButton>
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    {notice&&<StudioAlert>{notice}</StudioAlert>}
  </div>;
}
function AiTraceView({trace}:{trace:StudioAiTrace|undefined}){
  const [offset,setOffset]=useState(0);
  const events=trace?.events??[];
  useEffect(()=>setOffset(0),[trace?.tick,trace?.definitionHash,trace?.entityPacked]);
  if(!trace)return <StudioEmptyState title="AI trace unavailable in this native build"/>;
  if(trace.status!=='captured')return <StudioAlert>{trace.status==='armed'?'Waiting for the next scheduled evaluation (up to 120 planning ticks).':trace.status==='expired'?'No scheduled evaluation captured within the window.':trace.status==='invalidated'?'Trace invalidated by restore or a new capture.':trace.status==='idle'?'Capture one actual planner evaluation on demand.':'Local AI trace unavailable.'}</StudioAlert>;
  const kinds=['GOAP','HTN','Behavior Tree'];
  return <div className="au-stack">
    <StudioAlert>{kinds[trace.plannerKind??-1]??'AI'} · definition {trace.definition} · tick {trace.tick} · revision {trace.revision}. {trace.truncated?'Trace truncated; final decision retained separately.':''}</StudioAlert>
    <small>Definition hash {trace.definitionHash} · action {trace.decision?.action} · status {['Found','Unreachable','Budget exceeded','Invalid'][trace.decision?.status??3]} · cost {trace.decision?.cost}{trace.decision?.waiting?' · Waiting':''}</small>
    <dl className="studio-runtime__fields">{events.slice(offset,offset+40).map((event,index)=><div key={offset+index}>
      <dt>{offset+index+1}. {event.kind}</dt><dd>ID {event.id} · related {event.related} · status {event.status} · facts {event.facts} · cost {event.cost}</dd>
    </div>)}</dl>
    <div className="studio-runtime__paging"><StudioButton disabled={offset===0} onClick={()=>setOffset(Math.max(0,offset-40))}>Previous</StudioButton>
    <span>{events.length?offset+1:0}–{Math.min(offset+40,events.length)} / {events.length}</span>
    <StudioButton disabled={offset+40>=events.length} onClick={()=>setOffset(offset+40)}>Next</StudioButton></div>
  </div>;
}
function AiDatasetExport({projectPath,epoch,tick}:{projectPath:string;epoch:string;tick:number}){
  const [snapshot,setSnapshot]=useState<StudioAiDataset|null>(null);
  const [busy,setBusy]=useState(false),[error,setError]=useState(''),[copied,setCopied]=useState(false);
  const live=useRef(true),lock=useRef(false);
  useEffect(()=>{live.current=true;return()=>{live.current=false}},[]);
  const request=async()=>{
    if(lock.current)return;
    lock.current=true;setBusy(true);setError('');setCopied(false);
    try{
      const data=await invoke('studio.gameAiDataset',{expectedProject:projectPath,epoch,expectedTick:tick});
      if(data.epoch!==epoch||data.tick!==tick)throw new Error('Dataset scope changed');
      if(live.current)setSnapshot(data);
    }catch(e){if(live.current){setError(String(e));setSnapshot(null);}}
    finally{lock.current=false;if(live.current)setBusy(false);}
  };
  const payload=snapshot?.dataset&&snapshot.seedModel?JSON.stringify({dataset:snapshot.dataset,model:snapshot.seedModel},null,2):'';
  return <StudioSection title="AI training dataset">
    <small>Session-wide, owner-opted-in accepted action samples. Pause the local game before export. Seed model is untrained; training happens offline.</small>
    <StudioButton disabled={busy} onClick={()=>void request()}>Read training dataset</StudioButton>
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    {snapshot&&<StudioAlert>{snapshot.available?`Snapshot tick ${snapshot.tick}: ${snapshot.count??0}/${snapshot.capacity??0} samples. ${snapshot.reason??''}`:snapshot.reason??'Capture unavailable'}</StudioAlert>}
    {payload&&<>
      <StudioButton onClick={()=>{void navigator.clipboard.writeText(payload).then(()=>{if(live.current)setCopied(true)}).catch(()=>{if(live.current)setError('Clipboard unavailable; select and copy the JSON below.')});}}>Copy dataset and seed</StudioButton>
      {copied&&<small>Copied detached export.</small>}
      <StudioTextarea aria-label="Exported AI dataset and seed model" value={payload} readOnly rows={8}/>
      <small>Pass model and dataset to ai_policy_train with epochs (1–16) and rate (1–100). The export is not installed into the game.</small>
    </>}
  </StudioSection>;
}
type Selection={epoch:string;ref:string};
function Ownership({value}:{value:StudioRuntimeOwnership|undefined}){
  if(!value)return <StudioEmptyState title="Ownership diagnostics unavailable in this native build"/>;
  return <dl className="studio-runtime__fields">
    <div><dt>Stable ID</dt><dd>{value.stableId??'Not assigned'}</dd></div>
    <div><dt>Ledger status</dt><dd>{value.state}</dd></div>
    <div><dt>Ownership cell XYZ</dt><dd>{value.cell?.join(', ')??'—'}</dd></div>
    <div><dt>Ledger revision</dt><dd>{value.revision??'—'}</dd></div>
    <div><dt>Dormant marker</dt><dd>{value.dormantMarker?'Present':'Absent'}</dd></div>
  </dl>;
}
export default function RuntimePanel({snapshot}:{snapshot:StudioSnapshot|null}){
  const projectPath=snapshot?.project.path??'';
  return <RuntimeBody key={projectPath} projectPath={projectPath}/>;
}
function RuntimeBody({projectPath}:{projectPath:string}) {
  const uid=useId();
  const [page,setPage]=useState<StudioRuntimePage|null>(null);
  const [selected,setSelected]=useState<Selection|null>(null);
  const [back,setBack]=useState<Selection[]>([]),[componentQuery,setComponentQuery]=useState('');
  const [detail,setDetail]=useState<StudioRuntimeEntity|null>(null);
  const [error,setError]=useState('');
  const [traceBusy,setTraceBusy]=useState(false),[traceError,setTraceError]=useState('');
  const traceLock=useRef(false),traceRequest=useRef(0);
  useEffect(()=>{setTraceError('');++traceRequest.current;},[selected?.epoch,selected?.ref]);
  const [query,setQuery]=useState(''),[offset,setOffset]=useState(0);
  const connected=nativeConnected();
  useEffect(()=>{
    let live=true,inFlight=false;
    const refresh=async()=>{
      if(!connected || !projectPath || inFlight)return;inFlight=true;
      try {
        const next=await invoke('studio.gameEntities',{offset,limit:50,query,expectedProject:projectPath});
        if(!live)return;setPage(next);
        setBack(old=>next.active?old.filter(item=>item.epoch===next.epoch):[]);
        if(selected && next.active && selected.epoch===next.epoch) {
          try{const value=await invoke('studio.gameInspect',{...selected,expectedProject:projectPath,traceAction:'status'});if(live){setDetail(value);setError('');}}
          catch(e){if(live){setError(String(e));setSelected(null);setDetail(null);}}
        }else {setSelected(null);setDetail(null);if(!selected)setError('');}
      }catch(e){if(live){setError(String(e));setPage(null);setDetail(null);}}
      finally{inFlight=false;}
    };
    void refresh();const timer=window.setInterval(()=>void refresh(),750);
    return ()=>{live=false;window.clearInterval(timer);};
  },[connected,offset,query,selected?.epoch,selected?.ref,projectPath]);
  const choose=(ref:string)=>{
    if(!page?.active||selected?.ref===ref&&selected.epoch===page.epoch)return;
    if(selected?.epoch===page.epoch)setBack(old=>[...old,selected].slice(-32));
    setSelected({epoch:page.epoch,ref});setDetail(null);setComponentQuery('');setError('');
  };
  const goBack=()=>{
    const prior=back[back.length-1];
    if(prior&&prior.epoch===page?.epoch){
      setBack(old=>old.slice(0,-1));setSelected(prior);setDetail(null);setComponentQuery('');setError('');
    }
  };
  async function traceAction(action:'start'|'stop'){
    if(!selected||traceLock.current)return;
    const request=++traceRequest.current;
    traceLock.current=true;setTraceBusy(true);setTraceError('');
    try{
      const result=await invoke('studio.gameInspect',{...selected,expectedProject:projectPath,traceAction:action});
      if(request===traceRequest.current)setDetail(old=>old?.epoch===result.epoch&&old.ref===result.ref?{...old,aiTrace:result.aiTrace}:old);
    }catch(e){if(request===traceRequest.current)setTraceError(String(e));}
    finally{traceLock.current=false;setTraceBusy(false);}
  }
  const components=Object.entries(detail?.components??{}).filter(([name])=>name.toLowerCase().includes(componentQuery.toLowerCase()));
  const selectedRow=page?.rows.find(row=>row.ref===selected?.ref);
  return <StudioPanel title="Runtime" className="studio-panel-runtime" subtitle="Entity Debugger · local paused edits"
    actions={<StudioBadge>{page?.active?`Tick ${page.tick}`:'Stopped'}</StudioBadge>}>
    <div className="au-stack">
      {error && <StudioAlert tone="danger">{error}</StudioAlert>}
      {!projectPath?<StudioEmptyState title="Open a project"/>:!connected?<StudioEmptyState title="Native Studio required"/>:!page?.active?<StudioEmptyState title={page?"No running match":"No runtime snapshot"} description="Start a local game in Game to inspect its live entities and components."/>:<>
        <AiDatasetExport key={page.epoch} projectPath={projectPath} epoch={page.epoch} tick={page.tick}/>
        <StudioField label="Search live entities" htmlFor={uid+"-search"} hint="t:type, p:owner, c:component, #index, ref:runtime-ref, sid:stable-id, cell:x,y,z (ownership)">
          <StudioInput id={uid+"-search"} type="search" value={query} maxLength={256} onChange={e=>{setQuery(e.target.value);setOffset(0);}}/>
        </StudioField>
        <div className="studio-runtime__list" role="list" aria-label="Live entities">
          {page.rows.map(row=><StudioListRow key={row.ref} label={row.name} meta={`${row.kind} · player ${row.owner} · ${row.components.length} catalogued components${row.ownership?.stableId?" · SID "+row.ownership.stableId:""}` }
            selected={selected?.ref===row.ref && selected.epoch===page.epoch} onClick={()=>choose(row.ref)}/>)}
        </div>
        {!page.rows.length && <StudioEmptyState title="No matching entities" description="Change the filter or return to an earlier page. Only entities in the runtime model are searched; absent stable IDs are not classified here."/>}
        <div className="studio-runtime__paging"><StudioButton disabled={offset===0} onClick={()=>setOffset(Math.max(0,offset-50))}>Previous</StudioButton>
          <span>{page.total?offset+1:0}–{Math.min(offset+50,page.total)} / {page.total}</span>
          <StudioButton disabled={offset+50>=page.total} onClick={()=>setOffset(offset+50)}>Next</StudioButton></div>
        <StudioButton disabled={!back.length||back[back.length-1].epoch!==page.epoch} onClick={goBack}>Back to previous entity</StudioButton>
        {selected && !detail && <StudioBadge>Reading entity…</StudioBadge>}
        {detail && <>
          <StudioSection title={`Runtime ref ${detail.ref}`} actions={<StudioBadge>Tick {detail.tick}</StudioBadge>}>
            <small>Session epoch {detail.epoch}. Runtime references are not persistent IDs.</small>
            <Ownership value={detail.ownership}/>
            {selectedRow?.parent&&<StudioButton onClick={()=>choose(selectedRow.parent)}>Inspect parent</StudioButton>}
            {detail.ownership?.stableId&&<StudioButton onClick={()=>{setQuery('sid:'+detail.ownership!.stableId);setOffset(0)}}>Find by stable ID</StudioButton>}
            {detail.ownership?.cell&&detail.ownership.state==='live-record'&&<StudioButton onClick={()=>{setQuery('cell:'+detail.ownership!.cell!.join(','));setOffset(0)}}>Find entities in ownership cell</StudioButton>}
          </StudioSection>
          <CommunityRuntimeDiagnostics components={detail.components} follow={choose} tick={detail.tick}/>
          <StudioSection title="AI diagnostics (read only)">
            {!detail.aiDiagnostics?<StudioEmptyState title="AI diagnostics unavailable in this native build"/>:
             !detail.aiDiagnostics.available?<StudioEmptyState title="No AI decision state on this entity"/>:<>
              <StudioAlert>{detail.aiDiagnostics.scope} Completed tick: {detail.aiDiagnostics.completedTick??"none"}.</StudioAlert>
              <AiLivingDiagnostics data={detail.aiDiagnostics}/>
              <details><summary>Raw native AI diagnostics</summary><Value value={detail.aiDiagnostics} follow={choose}/></details>
             </>}
          </StudioSection>
          <StudioSection title="AI execution trace">
            <StudioAlert>Read-only diagnostic capture. Start while playing or step the paused game. No live graph mutation or command replay.</StudioAlert>
            <StudioButton disabled={traceBusy||!detail.aiDiagnostics?.planningInput} onClick={()=>void traceAction('start')}>Capture next AI evaluation</StudioButton>
            <StudioButton disabled={traceBusy||!detail.aiTrace||['idle','unavailable'].includes(detail.aiTrace.status)} onClick={()=>void traceAction('stop')}>Clear capture</StudioButton>
            {traceError&&<StudioAlert tone="danger">{traceError}</StudioAlert>}
            <AiTraceView trace={detail.aiTrace}/>
          </StudioSection>
          <StudioSection title="Runtime edits">
            <StudioAlert tone="warning">Temporary local debugging only. Does not edit the scene or record replay commands. Stop or restart discards this session's changes.</StudioAlert>
            {detail.runtimeDebugEdited&&<StudioBadge tone="warning">Session modified outside replay</StudioBadge>}
            {!detail.runtimeEditAvailable?<StudioEmptyState title="Pause the local game in Studio to edit"/>:
              !detail.runtimeFields?.length?<StudioEmptyState title="No owner-approved fields for this entity"/>:
              detail.runtimeFields.map(field=><EditableVital key={detail.epoch+':'+detail.ref+':'+detail.tick+':'+field.id+':'+field.raw}
                field={field} detail={detail} projectPath={projectPath}/>)}
          </StudioSection>
          <StudioSection title={`Components (${components.length}/${Object.keys(detail.components).length})`}>
            <StudioField label="Filter inspected components" htmlFor={uid+"-component"}>
              <StudioInput id={uid+"-component"} value={componentQuery} type="search" onChange={e=>setComponentQuery(e.target.value)}/>
            </StudioField>
            {!components.length&&<StudioEmptyState title="No matching inspected components"/>}
            {components.map(([name,value])=><details key={detail.epoch+':'+detail.ref+':'+name} className="studio-runtime__component" open>
              <summary>{name}</summary><Value value={value} follow={choose}/>
              {detail.componentSchemas?.[name]!==undefined&&<details><summary>Native schema</summary><Value value={detail.componentSchemas[name]} follow={choose}/></details>}
            </details>)}
          </StudioSection>
          {detail.stats && <StudioSection title="Effective stats"><Value value={detail.stats} follow={choose}/></StudioSection>}
        </>}
      </>}
    </div>
  </StudioPanel>;
}
