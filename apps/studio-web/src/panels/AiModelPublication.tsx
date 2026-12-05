import {useEffect,useRef,useState} from 'react';
import {invoke} from '../bridge';
import {StudioAlert,StudioButton,StudioField,StudioInput,StudioSection,StudioSelect,StudioTextarea} from '../ui';
import {aiObject} from '../graphs/aiGraphProjection';
import type {AiObject} from '../graphs/aiGraphProjection';

export default function AiModelPublication({project,epoch,playing,assetHistoryVersion,onSaved}:{
 project:string;epoch:string;playing:boolean;assetHistoryVersion?:string;onSaved:()=>void;
}){
 const [names,setNames]=useState<string[]>([]),[name,setName]=useState('');
 const [lifetime,setLifetime]=useState(''),[original,setOriginal]=useState<AiObject|null>(null);
 const [loadedName,setLoadedName]=useState(''),[draft,setDraft]=useState('');
 const [data,setData]=useState(''),[epochs,setEpochs]=useState('8'),[rate,setRate]=useState('10');
 const [hash,setHash]=useState(''),[notice,setNotice]=useState(''),[error,setError]=useState('');
 const [busy,setBusy]=useState(false),[stale,setStale]=useState(false);
 const lock=useRef(false),live=useRef(true),version=useRef(assetHistoryVersion);
 useEffect(()=>{live.current=true;return()=>{live.current=false}},[]);
 useEffect(()=>{
  if(version.current!==assetHistoryVersion){version.current=assetHistoryVersion;setStale(true);}
 },[assetHistoryVersion]);
 const op=async(op:string,params:Record<string,unknown>={})=>{
  const result=(await invoke('studio.op',{op,params,expectedProject:project,expectedDocumentEpoch:epoch})).result;
  if(!aiObject(result)||result.ok!==true)throw new Error('Native AI model operation failed');
  return result;
 };
 const run=async(task:()=>Promise<void>)=>{
  if(lock.current)return;lock.current=true;setBusy(true);setError('');setNotice('');
  try{await task();}catch(e){if(live.current)setError(e instanceof Error?e.message:String(e));}
  finally{lock.current=false;if(live.current)setBusy(false);}
 };
 const refresh=async()=>{
  const r=await op('ai_model_list');if(!live.current)return;
  if(!Array.isArray(r.models)||typeof r.projectLifetime!=='string')throw new Error('Invalid model list');
  setNames(r.models.filter((x):x is string=>typeof x==='string'));setLifetime(r.projectLifetime);
 };
 const load=async(value:string)=>{
  const r=await op('ai_model_get',{name:value});if(!live.current)return;
  if(!aiObject(r.model)||!aiObject(r.original))throw new Error('Missing native model');
  setName(value);setLoadedName(value);setOriginal(r.original);setDraft(JSON.stringify(r.model,null,2));
  setHash(String(r.modelHash));setStale(false);
 };
 const parseModel=()=>{const model:unknown=JSON.parse(draft);if(!aiObject(model))throw new Error('Expected model object');return model;};
 const train=()=>void run(async()=>{
  if(playing)return;
  const input:unknown=JSON.parse(data);
  if(!aiObject(input)||!aiObject(input.model)||!aiObject(input.dataset))throw new Error('Paste exported model and dataset JSON');
  const e=Number(epochs),r=Number(rate);
  if(!Number.isInteger(e)||e<1||e>16||!Number.isInteger(r)||r<1||r>100)throw new Error('Invalid training parameters');
  const result=await op('ai_policy_train',{model:input.model,dataset:input.dataset,epochs:e,rate:r});
  if(!live.current)return;
  if(!aiObject(result.model))throw new Error('Missing trained model');
  setDraft(JSON.stringify(result.model,null,2));setHash('');
  setNotice('Training-set matches: '+result.beforeMatches+' → '+result.afterMatches+' / '+result.samples+'. Not held-out evaluation.');
 });
 const publish=()=>void run(async()=>{
  if(playing||stale||!lifetime||!/^[A-Za-z0-9_-]{1,64}$/.test(name))return;
  await op('ai_model_set',{name,model:parseModel(),expected:loadedName===name?original:null,expectedProjectLifetime:lifetime,confirmed:true});
  if(!live.current)return;
  // Publication has committed; report it even if the follow-up read fails.
  onSaved();
  await load(name);await refresh();
  if(live.current)setNotice('Published frozen model. Asset History can undo this publication.');
 });
 const newModel=()=>{setName('');setLoadedName('');setOriginal(null);setDraft('');setHash('');setStale(false);};
 useEffect(()=>{void run(refresh);},[]);
 return <StudioSection title="Frozen AI models">
  <StudioAlert>Train offline, validate, then explicitly publish. Publication never changes a running match; native setup must pin the model hash and action vocabulary.</StudioAlert>
  <div className="au-row" style={{flexWrap:'wrap'}}>
   <StudioSelect aria-label="Published model" disabled={busy||playing} value={loadedName} onChange={e=>{if(e.target.value)void run(()=>load(e.target.value));}}>
    <option value="">Select published model (replaces draft)</option>{names.map(n=><option key={n} value={n}>{n}</option>)}
   </StudioSelect>
   <StudioButton size="sm" disabled={busy||playing} onClick={()=>void run(refresh)}>Refresh list</StudioButton>
   <StudioButton size="sm" disabled={busy||playing} onClick={newModel}>New model (clear draft)</StudioButton>
  </div>
  {stale&&<StudioAlert tone="warning">Asset History changed. Draft preserved. Reload saved model or start a new model before publishing.</StudioAlert>}
  <StudioField label="Dataset and seed (from Runtime)"><StudioTextarea rows={5} value={data} disabled={busy||playing} onChange={e=>setData(e.target.value)}/></StudioField>
  <div className="au-row"><StudioField label="Epochs"><StudioInput value={epochs} disabled={busy||playing} onChange={e=>setEpochs(e.target.value)}/></StudioField>
  <StudioField label="Rate"><StudioInput value={rate} disabled={busy||playing} onChange={e=>setRate(e.target.value)}/></StudioField></div>
  <StudioButton disabled={busy||playing||!data} onClick={train}>Train offline (replace model draft)</StudioButton>
  <StudioField label="Model asset name"><StudioInput value={name} disabled={busy||playing||!!loadedName} onChange={e=>setName(e.target.value)}/></StudioField>
  <StudioField label="Frozen model JSON"><StudioTextarea rows={8} value={draft} disabled={busy||playing} onChange={e=>{setDraft(e.target.value);setHash('');}}/></StudioField>
  <div className="au-row" style={{flexWrap:'wrap'}}>
   <StudioButton disabled={busy||!draft} onClick={()=>void run(async()=>{const r=await op('ai_model_validate',{model:parseModel()});if(live.current)setHash(String(r.modelHash));})}>Validate model</StudioButton>
   <StudioButton variant="primary" disabled={busy||playing||stale||!draft||!lifetime||!/^[A-Za-z0-9_-]{1,64}$/.test(name)} onClick={publish}>Publish frozen model</StudioButton>
  </div>
  {hash&&<StudioAlert>Canonical model hash: {hash}</StudioAlert>}
  {notice&&<StudioAlert>{notice}</StudioAlert>}{error&&<StudioAlert tone="danger">{error}</StudioAlert>}
 </StudioSection>;
}
