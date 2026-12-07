import { useEffect, useRef, useState } from 'react';
import { invoke } from '../bridge';
import type { StudioMarkupHistoryEntry, StudioMarkupHistoryResult } from '../types';
import { StudioAlert, StudioButton, StudioEmptyState, StudioField, StudioInput, StudioSelect, StudioTextarea } from '../ui';
import { filterMarkupHistory, type MarkupArchiveFilter } from './markupHistoryFilter';
import './MarkupHistoryPanel.css';

type OpenRecord={id:string;surface:'game'|'scene';text:string;image:string;finalImage?:string};
type Action='historyOpen'|'historyDelete'|'historyCopyText'|'historyExport'|'historyAgentReview';
type AgentReview={recordId:string;id:string;prompt:string};
const isId=(value:unknown):value is string=>typeof value==='string'&&/^[0-9a-f]{64}$/.test(value);
const isImage=(value:unknown):value is string=>typeof value==='string'&&value.startsWith('data:image/png;base64,');
function openRecord(result:StudioMarkupHistoryResult,id:string):OpenRecord {
  if(result.historyId!==id||(result.historySurface!=='game'&&result.historySurface!=='scene')||
    typeof result.text!=='string'||!isImage(result.image)||
    (result.finalImage!==undefined&&!isImage(result.finalImage)))
    throw Error('Invalid local MARKUP record');
  return {id,surface:result.historySurface,text:result.text,image:result.image,finalImage:result.finalImage};
}
export default function MarkupHistoryPanel({project,connected,showAgent}:{project:string;connected:boolean;showAgent:()=>void}) {
  const [rows,setRows]=useState<StudioMarkupHistoryEntry[]>([]);
  const [query,setQuery]=useState('');
  const [filter,setFilter]=useState<MarkupArchiveFilter>('all');
  const [record,setRecord]=useState<OpenRecord|null>(null);
  const [agentReview,setAgentReview]=useState<AgentReview|null>(null);
  const [agentClient,setAgentClient]=useState<'codex'|'claude-code'>('codex');
  const [submitted,setSubmitted]=useState(false);
  const [busy,setBusy]=useState(false),[error,setError]=useState(''),[message,setMessage]=useState('');
  const [loaded,setLoaded]=useState(false);
  const generation=useRef(0);
  const pending=useRef(false);
  useEffect(()=>{
    const token=++generation.current;
    pending.current=false;
    setBusy(false);setRows([]);setRecord(null);setAgentReview(null);setSubmitted(false);setLoaded(false);setError('');setMessage('');
    if(project&&connected){
      pending.current=true;setBusy(true);
      void invoke('studio.markupHistory',{expectedProject:project,action:'historyList'})
        .then(result=>{
          if(token!==generation.current)return;
          if(!Array.isArray(result.history))throw Error('Local MARKUP history unavailable');
          setRows(result.history.slice(0,32).filter(row=>isId(row.id)));
          setLoaded(true);
        })
        .catch(e=>{if(token===generation.current)setError(String(e));})
        .finally(()=>{if(token===generation.current){pending.current=false;setBusy(false);}});
    }
    return ()=>{++generation.current;pending.current=false;};
  },[project,connected]);
  const run=async(action:Action|'historyList',id='')=>{
    if(!project||!connected||pending.current)return;
    if(action!=='historyList'&&!isId(id))return;
    const token=generation.current;
    pending.current=true;setBusy(true);setError('');setMessage('');
    if(action==='historyOpen')setRecord(null);
    if(action==='historyOpen'||action==='historyList'||action==='historyDelete'||action==='historyAgentReview'){
      setAgentReview(null);setSubmitted(false);
    }
    try{
      const result=action==='historyList'
        ?await invoke('studio.markupHistory',{expectedProject:project,action})
        :await invoke('studio.markupHistory',{expectedProject:project,action,historyId:id});
      if(token!==generation.current)return;
      if(action==='historyList'){
        if(!Array.isArray(result.history))throw Error('Local MARKUP history unavailable');
        const next=result.history.slice(0,32).filter(row=>isId(row.id));
        setRows(next);setLoaded(true);
        setRecord(old=>old&&next.some(row=>row.id===old.id&&row.surface!=='invalid')?old:null);
      }else if(action==='historyOpen'){
        setRecord(openRecord(result,id));
      }else if(action==='historyAgentReview'){
        if(result.historyId!==id||typeof result.agentReviewId!=='string'||!result.agentReviewId||
           typeof result.agentPrompt!=='string'||!result.agentPrompt||
           new TextEncoder().encode(result.agentPrompt).length>20000)
          throw Error('Invalid MARKUP agent request review');
        setAgentReview({recordId:id,id:result.agentReviewId,prompt:result.agentPrompt});
      }else if(!result.cancelled){
        if(action==='historyDelete'){
          setRows(old=>old.filter(row=>row.id!==id));setRecord(old=>old?.id===id?null:old);
        }
        setMessage(result.message??'');
      }
    }catch(e){if(token===generation.current)setError(String(e));}
    finally{if(token===generation.current){pending.current=false;setBusy(false);}}
  };
  const submitAgent=async()=>{
    if(!project||!connected||pending.current||!record||!agentReview||agentReview.recordId!==record.id)return;
    const token=generation.current,review=agentReview;
    pending.current=true;setBusy(true);setError('');setMessage('');setSubmitted(false);
    try{
      const result=await invoke('studio.markupHistory',{expectedProject:project,action:'historyAgentStart',
        historyId:review.recordId,agentReviewId:review.id,client:agentClient});
      if(token!==generation.current)return;
      if(!result.cancelled){
        if(result.agentSubmitted!==true||result.historyId!==review.recordId)
          throw Error('Agent submission could not be confirmed');
        setSubmitted(true);setMessage(result.message??'Request submitted; verification pending.');
      }
    }catch(e){if(token===generation.current)setError(String(e));}
    finally{if(token===generation.current){setAgentReview(null);pending.current=false;setBusy(false);}}
  };
  if(!project||!connected)return <StudioEmptyState title="MARKUP History" description="Open a project in native Studio to browse its saved local feedback. No game session is required."/>;
  const visible=filterMarkupHistory(rows,query,filter);
  return <section className="markup-history" aria-busy={busy} aria-label="Local MARKUP history">
    <div className="au-stack markup-history__tools">
      <strong>Local feedback and verified changes</strong>
      <span className="markup-history__hint">Read-only archive. Opening a record does not restore or mutate the simulation.</span>
      <StudioField label="Search summary or record ID"><StudioInput aria-label="Search summary or record ID" value={query} maxLength={256} placeholder="Search feedback" onChange={e=>setQuery(e.target.value)}/></StudioField>
      <div className="au-row markup-history__actions">
        <StudioSelect aria-label="Filter MARKUP records" value={filter} onChange={e=>setFilter(e.target.value as MarkupArchiveFilter)}>
          <option value="all">All records</option><option value="game">Game</option><option value="scene">Scene</option>
          <option value="comparison">Comparisons</option><option value="invalid">Damaged records</option>
        </StudioSelect>
        <StudioButton size="sm" disabled={busy} onClick={()=>void run('historyList')}>Refresh</StudioButton>
        <span className="markup-history__hint">{visible.length} / {rows.length} records</span>
      </div>
      {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
      {message&&<StudioAlert>{message}</StudioAlert>}
      {busy&&<span role="status">Reading local archive…</span>}
    </div>
    <div className="markup-history__body">
      <div className="markup-history__list" aria-label="Saved feedback">
        {visible.map(row=><div className="markup-history__row" key={row.id}>
          <StudioButton disabled={busy||row.surface==='invalid'} aria-pressed={record?.id===row.id}
            onClick={()=>void run('historyOpen',row.id)}>
            <span className="markup-history__summary"><strong>{row.surface==='invalid'?'Damaged':row.comparison?'Comparison':row.surface==='game'?'Game':'Scene'} · {row.id.slice(0,8)}</strong>
              <span>{row.summary}</span></span>
          </StudioButton>
          <StudioButton size="sm" disabled={busy} onClick={()=>void run('historyDelete',row.id)}>Delete</StudioButton>
        </div>)}
        {loaded&&!visible.length&&<p className="markup-history__hint">No matching records.</p>}
      </div>
      <div className="markup-history__detail">
        {record?<div className="au-stack">
          <strong>{record.surface==='game'?'Game':'Scene'} · {record.id.slice(0,12)}</strong>
          <div className="au-row markup-history__actions">
            <StudioButton size="sm" disabled={busy} onClick={()=>void run('historyCopyText',record.id)}>Copy text</StudioButton>
            <StudioButton disabled={busy} onClick={()=>void run('historyExport',record.id)}>Export feedback bundle</StudioButton>
            <StudioButton variant="primary" disabled={busy} onClick={()=>void run('historyAgentReview',record.id)}>Prepare agent request</StudioButton>
          </div>
          <div className="markup-history__images">
            <figure><figcaption>{record.finalImage?'Before · reviewed annotation':'Reviewed annotation'}</figcaption><img src={record.image} alt="Archived reviewed MARKUP annotation"/></figure>
            {record.finalImage&&<figure><figcaption>Final · verified result or restored frame</figcaption><img src={record.finalImage} alt="Archived verified final MARKUP frame"/></figure>}
          </div>
          <StudioTextarea aria-label="Archived feedback text" readOnly rows={10} value={record.text}/>
          {agentReview?.recordId===record.id&&<div className="au-stack">
            <StudioAlert>Review the exact request before sending. Only this archived text is included; images must be shared separately using the exported bundle.</StudioAlert>
            <StudioTextarea aria-label="Reviewed MARKUP agent request" readOnly rows={12} value={agentReview.prompt}/>
            <div className="au-row markup-history__actions">
              <StudioSelect aria-label="Agent client" disabled={busy} value={agentClient}
                onChange={e=>setAgentClient(e.target.value==='claude-code'?'claude-code':'codex')}>
                <option value="codex">Codex</option><option value="claude-code">Claude Code</option>
              </StudioSelect>
              <StudioButton variant="primary" disabled={busy} onClick={()=>void submitAgent()}>Send reviewed request</StudioButton>
              <StudioButton disabled={busy} onClick={()=>setAgentReview(null)}>Cancel review</StudioButton>
            </div>
          </div>}
          {submitted&&<div className="au-stack">
            <StudioAlert>Request submitted, not verified or fixed. Inspect the existing Agent panel for live output.</StudioAlert>
            <StudioButton disabled={busy} onClick={showAgent}>Open Agent panel</StudioButton>
          </div>}
          <span className="markup-history__hint">Export writes the archived redacted text and PNG images to a user-selected JSON file. Nothing is sent to an agent automatically.</span>
        </div>:<StudioEmptyState title="Select a record" description="Open an archived remark or comparison to inspect the reviewed evidence."/>}
      </div>
    </div>
  </section>;
}
