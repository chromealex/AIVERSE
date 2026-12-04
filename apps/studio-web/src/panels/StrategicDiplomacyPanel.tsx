import {useEffect,useRef,useState} from 'react';
import {invoke} from '../bridge';
import {StudioAlert,StudioButton,StudioField,StudioInput,StudioSection,StudioSelect,StudioTextarea} from '../ui';
import {aiObject} from '../graphs/aiGraphProjection';
import type {AiObject} from '../graphs/aiGraphProjection';

const records=(v:unknown):AiObject[]=>Array.isArray(v)?v.filter(aiObject):[];
const obj=(v:unknown):AiObject=>aiObject(v)?v:{};
const n=(v:unknown)=>typeof v==='number'&&Number.isSafeInteger(v)?v:0;
const t=(v:unknown)=>typeof v==='string'?v:'';
const yn=(v:unknown)=>v===true?'Yes':'No';
const treatyKinds=['peace','nonAggression','openBorders','tradePact','alliance','vassal'] as const;
const eventNames=['Signed','Broken','War declared','Peace made','Rejected','Accepted'];
type Action='offer'|'accept'|'reject'|'cancel'|'break'|'war'|'deal'|'endDeal';
type Payment={giver:number;resource:string;amount:string;perRound:string};
type Campaign={token:string;available:boolean;state:AiObject;diplomacy:AiObject;canBotPlay:boolean};
function parseCampaign(v:unknown):Campaign{
 if(!aiObject(v)||v.ok!==true||typeof v.token!=='string'||typeof v.available!=='boolean')throw new Error('Invalid campaign response');
 if(v.available&&(!aiObject(v.state)||!aiObject(v.diplomacy)))throw new Error('Missing campaign state');
 return {token:v.token,available:v.available,state:obj(v.state),diplomacy:obj(v.diplomacy),canBotPlay:v.canBotPlay===true};
}
const whole=(s:string,max:number)=>{if(!/^(0|[1-9][0-9]*)$/.test(s)||Number(s)>max)throw new Error('Invalid integer payment or duration');return Number(s);};
export default function StrategicDiplomacyPanel({project,epoch,playing}:{project:string;epoch:string;playing:boolean}){
 const [campaign,setCampaign]=useState<Campaign|null>(null),[busy,setBusy]=useState(false),[error,setError]=useState(''),[notice,setNotice]=useState('');
 const [source,setSource]=useState<'file'|'inline'>('file'),[file,setFile]=useState('strategic.json'),[definition,setDefinition]=useState(''),[replace,setReplace]=useState(false);
 const [other,setOther]=useState(0),[action,setAction]=useState<Action>('offer'),[treaty,setTreaty]=useState<string>('nonAggression');
 const [payments,setPayments]=useState<Payment[]>([]),[duration,setDuration]=useState('0'),[exportText,setExportText]=useState('');
 const [confirmed,setConfirmed]=useState(false);
 const alive=useRef(true),lock=useRef(false);
 useEffect(()=>{alive.current=true;return()=>{alive.current=false};},[]);
 const run=async(task:()=>Promise<void>)=>{
  if(lock.current)return;lock.current=true;setBusy(true);setError('');setNotice('');
  try{await task();}catch(e){if(alive.current)setError(e instanceof Error?e.message:String(e));}
  finally{lock.current=false;if(alive.current)setBusy(false);}
 };
 const op=async(op:string,params:AiObject={})=>parseCampaign((await invoke('studio.op',{op,params,expectedProject:project,expectedDocumentEpoch:epoch})).result);
 const adopt=(next:Campaign)=>{
  if(!alive.current)return;
  setCampaign(next);setReplace(false);setConfirmed(false);setExportText('');
  setOther(0);setPayments([]);setDuration('0');
 };
 const refresh=()=>void run(async()=>adopt(await op('strategic_campaign_state')));
 useEffect(()=>{refresh();},[]);
 const apply=(kind:string,params:AiObject={})=>void run(async()=>{
  if(playing||!campaign)return;
  const next=await op('strategic_campaign_apply',{expectedToken:campaign.token,confirmed:true,action:kind,...params});
  adopt(next);if(alive.current)setNotice('Campaign operation applied by native owner.');
 });
 const state=campaign?.state??{},view=campaign?.diplomacy??{},terms=obj(view.terms);
 const current=n(state.current),round=n(state.turn),winner=n(state.winner);
 const factions=records(view.factions),pairs=records(view.pairs),pending=records(terms.pending),contracts=records(terms.contracts),hierarchy=records(terms.overlords);
 const resources=Array.isArray(view.resources)?view.resources.filter((v):v is string=>typeof v==='string'):[];
 const name=(id:unknown)=>t(factions.find(f=>f.id===id)?.name)||'Faction '+String(id);
 const pair=pairs.find(p=>(n(p.a)===current&&n(p.b)===other)||(n(p.b)===current&&n(p.a)===other));
 const request=pending.find(p=>(n(p.from)===current&&n(p.to)===other)||(n(p.to)===current&&n(p.from)===other));
 const contract=contracts.find(c=>(n(c.from)===current&&n(c.to)===other)||(n(c.to)===current&&n(c.from)===other));
 const term=records(pair?.treaties).find(x=>x.kind===treaty);
 const isOffer=request?.kind==='offer'||request?.kind==='deal';
 const enabled=campaign?.available&&view.enabled===true;
 const writable=!!enabled&&!playing&&!busy&&!winner;
 const paymentMode=action==='deal'||(action==='offer'&&treaty==='vassal');
 const orderAllowed=!!pair&&other!==current&&(
  action==='accept'||action==='reject'?!!request&&isOffer&&request.to===current&&request.accepted!==true:
  action==='cancel'?!!request&&request.from===current&&request.accepted!==true:
  request?false:action==='break'?term?.canBreak===true:
  action==='war'?pair.canWar===true:action==='endDeal'?!!contract&&contract.tribute!==true:
  action==='deal'?!contract:!term
 );
 const queue=()=>void run(async()=>{
  if(!writable||!confirmed||!orderAllowed||!campaign)return;
  const order:AiObject={action,other};
  if(action==='offer'||action==='break')order.treaty=treaty;
  if(paymentMode){
   if(!payments.length)throw new Error('Add at least one payment');
   order.items=payments.map(p=>({giver:p.giver,resource:p.resource,amount:whole(p.amount,1000000),perRound:whole(p.perRound,1000000)}));
   if(action==='deal')order.duration=whole(duration,100);
  }
  const next=await op('strategic_campaign_apply',{expectedToken:campaign.token,confirmed:true,action:'diplomacy',order});
  adopt(next);if(alive.current)setNotice('Request queued. Signing or settlement occurs at the campaign round boundary.');
 });
 const changePayment=(index:number,patch:Partial<Payment>)=>{setPayments(old=>old.map((p,i)=>i===index?{...p,...patch}:p));setConfirmed(false);};
 const paymentText=(items:unknown)=>records(items).map(p=>name(p.giver)+' → '+t(p.resource)+': '+n(p.amount)+' now, '+n(p.perRound)+' / round').join('; ');
 return <div className="au-stack">
  <StudioSection title="Campaign session">
   <StudioAlert>Local campaign sandbox, separate from Play. The native owner is authoritative. Refresh before acting; all mutations check the exact reviewed campaign token. Export does not write project files.</StudioAlert>
   <div className="au-row" style={{flexWrap:'wrap'}}>
    <StudioButton disabled={busy} onClick={refresh}>Refresh state</StudioButton>
    <StudioSelect aria-label="Campaign source" value={source} disabled={busy||playing} onChange={e=>{setSource(e.target.value==='inline'?'inline':'file');setReplace(false);}}>
     <option value="file">Project JSON file</option><option value="inline">Paste campaign JSON</option>
    </StudioSelect>
   </div>
   {source==='file'?<StudioField label="Project-relative campaign file"><StudioInput value={file} disabled={busy||playing} onChange={e=>{setFile(e.target.value);setReplace(false);}}/></StudioField>:
    <StudioField label="Campaign definition or exported save"><StudioTextarea rows={7} value={definition} disabled={busy||playing} onChange={e=>{setDefinition(e.target.value);setReplace(false);}}/></StudioField>}
   {campaign?.available&&<label><input type="checkbox" checked={replace} onChange={e=>setReplace(e.target.checked)} disabled={busy||playing}/> Replace current campaign session (export first if needed)</label>}
   <StudioButton disabled={!campaign||busy||playing||(campaign.available&&!replace)||(source==='file'?!file.trim():!definition.trim())}
    onClick={()=>{if(source==='file')apply('load',{file});else{try{const def:unknown=JSON.parse(definition);if(!aiObject(def))throw new Error('Expected campaign object');apply('load',{def});}catch(e){setError(e instanceof Error?e.message:String(e));}}}}>Load campaign</StudioButton>
   {campaign?.available&&<>
    <div className="au-row" style={{flexWrap:'wrap'}}><strong>Round {round} · {name(current)}</strong>{winner>0&&<span>Winner: {name(winner)}</span>}</div>
    <div className="au-row" style={{flexWrap:'wrap'}}>
     <StudioButton disabled={busy||playing||!!winner} onClick={()=>apply('endTurn')}>End current turn</StudioButton>
     <StudioButton disabled={busy||playing||!!winner||!campaign.canBotPlay} onClick={()=>apply('botTurn')}>Play one AI turn</StudioButton>
     <StudioButton disabled={busy} onClick={()=>setExportText(JSON.stringify(state,null,2))}>Export save JSON</StudioButton>
    </div>
    {!!exportText&&<StudioField label="Canonical campaign save (copy to a JSON file)"><StudioTextarea readOnly rows={8} value={exportText}/></StudioField>}
   </>}
  </StudioSection>
  {playing&&<StudioAlert tone="warning">Stop Play before changing the campaign sandbox.</StudioAlert>}
  {error&&<StudioAlert tone="danger">{error} — refresh before retrying.</StudioAlert>}
  {notice&&<StudioAlert tone="success">{notice}</StudioAlert>}
  {campaign?.available&&!enabled&&<StudioAlert>Diplomacy is not enabled by this campaign definition. Add its optional diplomacy block before loading.</StudioAlert>}
  {enabled&&<>
   <StudioSection title="Factions and treasury">
    <div style={{overflowX:'auto'}}><table style={{width:'100%',textAlign:'left'}}><thead><tr><th>Faction</th><th>Control</th><th>Army units</th><th>Territory</th><th>Treasury</th></tr></thead>
     <tbody>{factions.map(f=><tr key={n(f.id)}><td>{name(f.id)}{f.id===current?' (current)':''}</td><td>{f.active!==true?'Inactive':f.ai===true?'AI':'Manual'}</td>
      <td>{n(f.military)}</td><td>{n(f.territory)}</td><td>{Object.entries(obj(records(state.players)[n(f.id)-1]?.resources)).map(([r,v])=>r+': '+String(v)).join(' · ')}</td></tr>)}</tbody></table></div>
   </StudioSection>
   <StudioSection title="Relations and treaties">
    <div style={{overflowX:'auto'}}><table style={{width:'100%',textAlign:'left'}}><thead><tr><th>Pair</th><th>Relation</th><th>Treaties</th><th>Passage</th><th>Trade route</th></tr></thead>
    <tbody>{pairs.map(p=><tr key={String(p.a)+':'+String(p.b)}><td>{name(p.a)} / {name(p.b)}</td>
     <td>{n(p.relation)}</td><td>{records(p.treaties).map(x=>t(x.kind)+' @'+n(x.since)).join(', ')||'—'}{n(p.truceUntil)>round?' · truce until '+n(p.truceUntil):''}</td><td>{yn(p.passage)}</td><td>{yn(p.route)}</td></tr>)}</tbody></table></div>
   </StudioSection>
   <StudioSection title="Current-seat diplomatic order">
    <StudioField label="Other faction"><StudioSelect value={other||''} disabled={!writable} onChange={e=>{setOther(Number(e.target.value));setPayments([]);setConfirmed(false);}}>
     <option value="">Select faction</option>{factions.filter(f=>f.id!==current&&f.active===true).map(f=><option key={n(f.id)} value={n(f.id)}>{name(f.id)}</option>)}
    </StudioSelect></StudioField>
    <StudioField label="Action"><StudioSelect value={action} disabled={!writable} onChange={e=>{setAction(e.target.value as Action);setPayments([]);setConfirmed(false);}}>
     {['offer','accept','reject','cancel','break','war','deal','endDeal'].map(a=><option key={a} value={a}>{a}</option>)}
    </StudioSelect></StudioField>
    {(action==='offer'||action==='break')&&<StudioField label="Treaty"><StudioSelect value={treaty} disabled={!writable} onChange={e=>{setTreaty(e.target.value);setPayments([]);setConfirmed(false);}}>
     {treatyKinds.map(v=><option key={v} value={v}>{v}</option>)}
    </StudioSelect></StudioField>}
    {request&&<StudioAlert>Pending {t(request.kind)} {t(request.treaty)}: {name(request.from)} → {name(request.to)}. {request.accepted===true?'Accepted; awaiting round boundary.':'Awaiting recipient or AI evaluation.'} {paymentText(request.items)}{n(request.duration)>0?' · '+n(request.duration)+' installments':''}</StudioAlert>}
    {paymentMode&&<>
     <StudioAlert>{action==='deal'?'Each payment is debited from its giver. Duration counts installments including signing. Use zero for one-off deals.':'The recipient is the subject; tribute is recurring to the proposer.'}</StudioAlert>
     {action==='deal'&&<StudioField label="Installments (0–100)"><StudioInput value={duration} disabled={!writable} onChange={e=>{setDuration(e.target.value);setConfirmed(false);}}/></StudioField>}
     {payments.map((p,i)=><div key={i} className="au-stack" style={{border:'1px solid var(--au-border, #555)',padding:8}}>
      <StudioField label="Giver"><StudioSelect value={p.giver} disabled={!writable||action!=='deal'} onChange={e=>changePayment(i,{giver:Number(e.target.value)})}><option value={current}>{name(current)}</option><option value={other}>{name(other)}</option></StudioSelect></StudioField>
      <StudioField label="Resource"><StudioSelect value={p.resource} disabled={!writable} onChange={e=>changePayment(i,{resource:e.target.value})}>{resources.map(r=><option key={r} value={r}>{r}</option>)}</StudioSelect></StudioField>
      <div className="au-row"><StudioField label="At signing"><StudioInput value={p.amount} disabled={!writable||action!=='deal'} onChange={e=>changePayment(i,{amount:e.target.value})}/></StudioField>
      <StudioField label="Per round"><StudioInput value={p.perRound} disabled={!writable} onChange={e=>changePayment(i,{perRound:e.target.value})}/></StudioField></div>
      <StudioButton disabled={!writable} onClick={()=>{setPayments(old=>old.filter((_,k)=>k!==i));setConfirmed(false);}}>Remove payment</StudioButton>
     </div>)}
     <StudioButton disabled={!writable||!other||!resources.length||payments.length>=32} onClick={()=>{setPayments(old=>[...old,{giver:action==='deal'?current:other,resource:resources[0],amount:'0',perRound:'1'}]);setConfirmed(false);}}>Add payment</StudioButton>
    </>}
    <label><input type="checkbox" checked={confirmed} disabled={!writable||!orderAllowed} onChange={e=>setConfirmed(e.target.checked)}/> Review and authorize this exact current-seat request</label>
    <StudioButton variant="primary" disabled={!writable||!confirmed||!orderAllowed||(paymentMode&&!payments.length)} onClick={queue}>Queue diplomatic order</StudioButton>
   </StudioSection>
   <StudioSection title="Pending requests and economic obligations">
    {pending.length?pending.map(p=><div key={String(p.from)+':'+String(p.to)}>{name(p.from)} → {name(p.to)} · {t(p.kind)} {t(p.treaty)} · round {n(p.created)} · {p.accepted===true?'consented':'queued'} {paymentText(p.items)}</div>):<div>No pending requests.</div>}
    {contracts.length?contracts.map(c=><div key={String(c.from)+':'+String(c.to)}>{name(c.from)} / {name(c.to)} · {c.tribute===true?'Tribute':n(c.remaining)+' installments left'} · {paymentText(c.items)}</div>):<div>No active resource contracts.</div>}
    {hierarchy.map(h=><div key={n(h.subject)}>{name(h.subject)} is subject to {name(h.lord)}</div>)}
   </StudioSection>
   <StudioSection title="Last round receipts">
    {records(terms.lastEvents).map((e,i)=><div key={i}>{eventNames[n(e.kind)]??'Policy event'} · {name(e.a)} / {name(e.b)} · {t(e.treaty)} · {n(e.value)}</div>)}
    {records(terms.paymentReceipts).map((r,i)=><div key={'payment:'+i}>{name(r.from)} / {name(r.to)} · {r.tribute===true?'Tribute':'Deal'} · {r.paid===true?'Paid':'Unpaid'} · {n(r.remaining)} remaining</div>)}
    {!records(terms.lastEvents).length&&!records(terms.paymentReceipts).length&&<div>No receipts for the last round.</div>}
   </StudioSection>
  </>}
 </div>;
}
