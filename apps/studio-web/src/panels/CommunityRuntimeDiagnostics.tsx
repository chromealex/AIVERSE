import {StudioAlert,StudioButton,StudioSection} from '../ui';
import './CommunityRuntimeDiagnostics.css';

type Row=Record<string,unknown>;
const obj=(v:unknown):Row|null=>v!==null&&typeof v==='object'&&!Array.isArray(v)?v as Row:null;
const rows=(v:unknown,limit=64):Row[]=>Array.isArray(v)?v.slice(0,limit).map(obj).filter((x):x is Row=>x!==null):[];
const text=(v:unknown)=>typeof v==='string'||typeof v==='number'||typeof v==='boolean'?String(v):'—';
const n=(v:unknown)=>typeof v==='number'&&Number.isFinite(v)?v:0;
const list=(v:unknown)=>Array.isArray(v)?v.slice(0,64).map(text).join(', ')||'None':'—';
const questStatus=['Active','Completed','Failed','Abandoned'];
const journalKind=['Started','Stage reached','Objective progress','Objective done','Completed','Failed','Abandoned','Migrated'];
const dialogueLabels:Record<string,string>={
 'community.delivery.review.prompt':'How should we review the deliveries?',
 'community.delivery.review.acknowledge':'Acknowledge the delivery review.',
 'community.delivery.review.node1':'Share the successful delivery history of node 1.',
 'community.delivery.review.node2':'Share the successful delivery history of node 2.',
};
function EntityLink({value,follow}:{value:unknown;follow:(ref:string)=>void}){
 const ref=obj(value)?.$entityRef;
 return typeof ref==='string'&&/^[1-9][0-9]{0,19}$/.test(ref)?
  <StudioButton onClick={()=>follow(ref)}>Entity {ref}</StudioButton>:<span>{text(value)}</span>;
}
function Metric({label,value}:{label:string;value:unknown}){
 return <div className="community-runtime__metric"><small>{label}</small><strong>{text(value)}</strong></div>;
}
function Meter({label,value,max}:{label:string;value:unknown;max:unknown}){
 const target=n(max),current=n(value);
 return <div className="community-runtime__meter">
  <span>{label}</span><strong>{text(value)} / {text(max)}</strong>
  {target>0&&<progress aria-label={label} max={target} value={Math.max(0,Math.min(current,target))}/>}
 </div>;
}
export default function CommunityRuntimeDiagnostics({components,follow,tick}:{components:Record<string,unknown>;follow:(ref:string)=>void;tick:number}){
 const gather=obj(components.GatherProgress),society=obj(components.CommunitySociety),
  evidence=obj(components.CommunityEvidence),creative=obj(components.CommunityCreativeHistory),
  llm=obj(components.CommunityLlmStrategy),story=obj(components.CommunityStory);
 if(!gather&&!society&&!evidence&&!creative&&!llm&&!story)return null;
 return <StudioSection title="Community · actual runtime">
  <div className="community-runtime">
   <small>Local developer inspection · read only · snapshot tick {tick}. Confirmed owner state is distinct from AI proposals.</small>
   {gather&&<details open><summary>Worker activity</summary>
    <div className="community-runtime__metrics"><Metric label="Accepted trips" value={gather.accepted}/><Metric label="Delivered" value={gather.delivered}/>
    <Metric label="Trip state" value={gather.inFlight===true?'In flight':'Idle / selecting'}/></div>
    <dl className="studio-runtime__fields">
     <div><dt>Selected node</dt><dd>{text(gather.node)}</dd></div>
     {gather.target!==undefined&&<div><dt>Target</dt><dd><EntityLink value={gather.target} follow={follow}/></dd></div>}
     {gather.depot!==undefined&&<div><dt>Community depot</dt><dd><EntityLink value={gather.depot} follow={follow}/></dd></div>}
     <div><dt>Retry at tick</dt><dd>{text(gather.retryAt)}</dd></div>
    </dl>
    {rows(gather.leases).map((l,i)=><div key={i} className="community-runtime__item">Reservation · node {text(l.node)} · expires {text(l.expiresAt)}</div>)}
   </details>}
   {story&&<details open><summary>Community overview, quests &amp; dialogue</summary>
    {story.valid!==true?<StudioAlert tone="warning">Invalid native story state.</StudioAlert>:<>
     <div className="community-runtime__metrics"><Metric label="Live members" value={story.memberCount}/><Metric label="Scenes started" value={story.scenesStarted}/><Metric label="Scene" value={story.inScene===true?'Active':n(story.scenesStarted)>0?'Ended':'Not started'}/></div>
     {story.membersUnavailable===true&&<small>Member scan exceeds display limit.</small>}
     {rows(story.members,16).map((r,i)=><div className="community-runtime__item" key={i}><EntityLink value={r.actor} follow={follow}/><span>Delivered {text(r.delivered)} · accepted {text(r.accepted)} · {r.inFlight===true?'In flight':'Not in flight'}</span></div>)}
     <h4>Quest progress</h4>
     {!rows(story.quests).length&&<small>No committed quest yet.</small>}
     {rows(story.quests).map((q,i)=><div key={i} className="community-runtime__item">
      <strong>Delivery milestone · {questStatus[n(q.status)]??'Unknown'}</strong>
      {rows(q.objectives).map((o,j)=><Meter key={j} label={'Objective '+text(o.id)} value={o.count} max={o.target}/>)}
     </div>)}
     <h4>Confirmed narrative</h4>
     {!rows(story.lines).length&&<small>No narrative line has been entered.</small>}
     {rows(story.lines).map((l,i)=>{
      const choiceKey=text(l.choiceKey);
      const chosen=rows(story.taken).find(t=>t.node===l.node&&t.choice===l.choice);
      return <div key={i} className="community-runtime__item">
       <small>Character {text(l.speaker)} · line entered tick {text(l.tick)}</small>
       <span>{dialogueLabels[text(l.lineKey)]??text(l.lineKey)}</span>
       {n(l.choice)>0?<><strong>{dialogueLabels[choiceKey]??choiceKey}</strong><small>Committed choice · tick {text(chosen?.tick)}</small></>:<small>Awaiting choice</small>}
      </div>;
     })}
     <small>Authored text labels; no generated conversation or voice.</small>
     <details><summary>Quest journal · {text(story.journalCount)} entries (latest 64)</summary>
      {rows(story.journal).slice().reverse().map((j,i)=><div className="community-runtime__item" key={i}>Tick {text(j.tick)} · {journalKind[n(j.kind)]??'Unknown'} · quest {text(j.quest)}{n(j.objective)>0?' · objective '+text(j.objective)+' = '+text(j.value):''}</div>)}
     </details>
    </>}
   </details>}
   {society&&<details open><summary>SOCIETY · knowledge and directed contacts</summary>
    <dl className="studio-runtime__fields">
     <div><dt>Known topics</dt><dd>{list(society.knownTopics)}</dd></div>
     <div><dt>Share scope</dt><dd>{list(society.shareTopics)}</dd></div>
     <div><dt>Receive scope</dt><dd>{list(society.receiveTopics)}</dd></div>
     <div><dt>Sample tick</dt><dd>{text(society.sampledTick)}</dd></div>
    </dl>
    {society.contactsUnavailable===true&&<small>Contact scan exceeds display limit.</small>}
    {rows(society.contacts).map((r,i)=><div key={i} className="community-runtime__item">
     <div className="community-runtime__edge"><EntityLink value={r.source} follow={follow}/><span aria-label="directed contact">→</span><EntityLink value={r.target} follow={follow}/></div>
     <Meter label="Directed trust" value={r.trust} max={1000}/>
     <small>{r.enabled===true&&r.endpointsAlive===true&&r.valid===true?'Enabled contact':'Inactive or invalid contact'}</small>
    </div>)}
   </details>}
   {evidence&&<details><summary>Intelligence evidence · {rows(evidence.evidence).length} retained</summary>
    {evidence.valid!==true?<StudioAlert tone="warning">Invalid evidence state.</StudioAlert>:rows(evidence.evidence).map((r,i)=><div key={i} className="community-runtime__item">
     <strong>Claim {text(r.claim)} · {r.firsthand===true?'Firsthand':'Relayed'}</strong>
     <small>Root {text(r.root)} · historical source {text(r.sourceHistorical)} · observed {text(r.observedTick)} · received {text(r.receivedTick)}</small>
     <Meter label="Original confidence" value={r.confidence} max={1000}/><Meter label="Path credibility" value={r.credibility} max={1000}/>
    </div>)}
   </details>}
   {creative&&<details open><summary>Confirmed creative history</summary>
    {creative.acceptedAction!==undefined&&<div className="community-runtime__item">Accepted trip · action {text(creative.acceptedAction)} · tick {text(creative.acceptedTick)}<EntityLink value={creative.acceptedTarget} follow={follow}/></div>}
    {!rows(creative.completedSequences).length&&<small>No verified completed sequence yet.</small>}
    {rows(creative.completedSequences).map((r,i)=><div key={i} className="community-runtime__item">Actions {list(r.actions)} · {text(r.visits)} confirmed uses · receipt {text(r.receipt)}</div>)}
   </details>}
   {llm&&<details open><summary>LLM strategy cache</summary>
    {llm.cached===true&&n(llm.expiresTick)>tick?<div className="community-runtime__item">Cached preference: node {text(llm.preferredNode)} · expires at {text(llm.expiresTick)}</div>:<small>No unexpired preference.</small>}
    <small>Advisory only. A cached preference is not proof of selection, dispatch or success.</small>
   </details>}
  </div>
 </StudioSection>;
}
