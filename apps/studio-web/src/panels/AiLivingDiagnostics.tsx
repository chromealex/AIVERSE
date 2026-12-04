import {StudioAlert,StudioSection} from '../ui';

const object=(v:unknown):Record<string,unknown>|null=>v&&typeof v==='object'&&!Array.isArray(v)?v as Record<string,unknown>:null;
const text=(v:unknown)=>typeof v==='string'||typeof v==='number'||typeof v==='boolean'?String(v):'—';
const rows=(v:unknown)=>Array.isArray(v)?v.slice(0,64).map(object).filter((x):x is Record<string,unknown>=>x!==null):[];
const names=['Caution','Sociability','Ambition','Curiosity','Compassion','Discipline'];
const emotions=['Fear','Anger','Joy','Sadness'];
const tiers=['HOT','WARM','COLD'];
const origins=['Experienced','Witnessed','Reported'];
function Values({labels,values}:{labels:string[];values:unknown}){
 if(!Array.isArray(values))return <span>Unavailable</span>;
 return <dl className="studio-runtime__fields">{labels.map((n,i)=><div key={n}><dt>{n}</dt><dd>{text(values[i])} / 1000</dd></div>)}</dl>;
}
export default function AiLivingDiagnostics({data}:{data:Record<string,unknown>}){
 const memory=object(data.episodicMemory),person=object(data.personality),group=object(data.groupPlan),lod=object(data.decisionLod),goal=object(data.planningInput),proposal=object(data.planningProposal),budget=object(data.sharedBudget);
 if(!memory&&!person&&!group&&!lod)return null;
 return <StudioSection title="Living World (read only)">
  {person&&<details open><summary>Personality and current affect</summary>
   {person.valid!==true?<StudioAlert tone="warning">Invalid native profile state.</StudioAlert>:<><Values labels={names} values={person.traits}/><Values labels={emotions} values={person.affect}/></>}
  </details>}
  {memory&&<details><summary>Memory · {text(memory.stored)} / {text(memory.capacity)}</summary>
   {memory.valid!==true?<StudioAlert tone="warning">Invalid native memory state.</StudioAlert>:rows(memory.episodes).map((e,i)=><details key={text(e.id)+':'+i}><summary>Event {text(e.id)} · {typeof e.origin==='number'?origins[e.origin]??'Unknown':'Unknown'} · topic {text(e.topic)}</summary>
    <dl className="studio-runtime__fields">{['subject','source','occurredAt','learnedAt','importance','confidence','effectiveConfidence'].map(k=><div key={k}><dt>{k}</dt><dd>{text(e[k])}</dd></div>)}</dl>
   </details>)}
   <StudioAlert>Historical subject and source IDs are not live entity references.</StudioAlert>
  </details>}
  {goal&&<details open><summary>Planner goal</summary><dl className="studio-runtime__fields">
   <div><dt>Definition</dt><dd>{text(goal.definition)}</dd></div><div><dt>Required facts</dt><dd>{text(goal.goalYes)}</dd></div>
   <div><dt>Excluded facts</dt><dd>{text(goal.goalNo)}</dd></div><div><dt>Sample tick</dt><dd>{text(goal.sampleTick)}</dd></div>
   {proposal&&<div><dt>Latest proposal</dt><dd>{text(proposal.action)} · {text(proposal.status)} · tick {text(proposal.tick)}</dd></div>}
  </dl><StudioAlert>Stored proposal, not proof of command completion.</StudioAlert></details>}
  {group&&<details open><summary>Group plan · {group.current===true?'Current':'Unavailable or expired'}</summary>
   <dl className="studio-runtime__fields"><div><dt>Group</dt><dd>{text(group.groupPacked)}</dd></div><div><dt>Revision</dt><dd>{text(group.revision)}</dd></div>
    {group.current===true&&<><div><dt>Leader</dt><dd>{text(group.leader)}</dd></div><div><dt>Goal</dt><dd>{text(group.goal)}</dd></div><div><dt>Expires at</dt><dd>{text(group.expiresAt)}</dd></div>
     {rows(group.assignments).map((r,i)=><div key={text(r.task)+':'+i}><dt>Task {text(r.task)}</dt><dd>Member {text(r.member)}</dd></div>)}</>}
   </dl></details>}
  {lod&&<details open><summary>Decision LOD · {typeof lod.tier==='number'?tiers[lod.tier]??'Unknown':'Unknown'}</summary>
   <dl className="studio-runtime__fields">{['period','lastGrantTick','promotionPending','sampled','tick'].map(k=><div key={k}><dt>{k}</dt><dd>{text(lod[k])}</dd></div>)}</dl>
  </details>}
  {budget&&<dl className="studio-runtime__fields"><div><dt>Global reserved credits</dt><dd>{text(budget.reservedCredits)} / {text(budget.tickCredits)}</dd></div><div><dt>Global grants</dt><dd>{text(budget.grants)}</dd></div></dl>}
 </StudioSection>;
}
