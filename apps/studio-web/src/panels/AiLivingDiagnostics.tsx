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
 return <dl className="studio-runtime__fields">{labels.map((n,i)=><div key={n}><dt>{n}</dt><dd>{text(values[i])} / 1000{typeof values[i]==='number'&&Number.isFinite(values[i])&&<progress className="ai-runtime__meter" aria-label={n} max={1000} value={Math.max(0,Math.min(1000,values[i]))}/>}</dd></div>)}</dl>;
}
export default function AiLivingDiagnostics({data}:{data:Record<string,unknown>}){
 const memory=object(data.episodicMemory),person=object(data.personality),group=object(data.groupPlan),lod=object(data.decisionLod),goal=object(data.planningInput),proposal=object(data.planningProposal),budget=object(data.sharedBudget),prediction=object(data.prediction),learning=object(data.onlineLearning),dialogue=object(data.dialogue),story=object(data.emergentStory),intel=object(data.intelligence),organization=object(data.organization),culture=object(data.culture),culturalLearner=object(data.culturalLearner),counterfactual=object(data.counterfactual),creativity=object(data.creativity),llm=object(data.llmBridge),evolution=object(data.evolution),evolutionTrial=object(data.evolutionTrial);
 if(!memory&&!person&&!group&&!lod&&!prediction&&!learning&&!dialogue&&!story&&!intel&&!organization&&!culture&&!culturalLearner&&!counterfactual&&!creativity&&!llm&&!evolution&&!evolutionTrial)return null;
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
  {prediction&&<details open><summary>Prediction · {prediction.sampled===true?(prediction.status===2?'Complete':prediction.status===1?'Budget exceeded':'Invalid'):'Not sampled'}</summary>
   <StudioAlert>Hypothetical outcomes only; not executed commands. {prediction.lastCompletedTick===true&&prediction.revisionMatches===true?'Last completed tick.':'Historical or unsampled result.'}</StudioAlert>
   <dl className="studio-runtime__fields"><div><dt>Evaluation tick</dt><dd>{text(prediction.tick)}</dd></div><div><dt>Work credits</dt><dd>{text(prediction.work)}</dd></div></dl>
   {prediction.valid===true&&rows(prediction.ranked).map((p,i)=><details key={text(p.action)+':'+i}><summary>Action {text(p.action)} · risk-adjusted {text(p.riskAdjustedMilli)} milli-utility</summary>
     <dl className="studio-runtime__fields"><div><dt>Expected utility ×1000</dt><dd>{text(p.expectedMilli)}</dd></div>
     <div><dt>Worst utility</dt><dd>{text(p.worstUtility)}</dd></div><div><dt>Downside probability (‰)</dt><dd>{text(p.downsidePermille)}</dd></div></dl>
   </details>)}
  </details>}
  {learning&&<details open><summary>Online learning · {learning.pending===true?'Awaiting outcome':'Ready'}</summary>
   <StudioAlert>Per-actor experience; frozen model weights are unchanged. Rewards require verified outcomes, not accepted orders alone.</StudioAlert>
   <dl className="studio-runtime__fields">{['capacity','alphaPermille','explorationBonus','timeoutTicks','lastReceipt','pendingAction','acceptedTick'].map(k=><div key={k}><dt>{k}</dt><dd>{text(learning[k])}</dd></div>)}</dl>
   {learning.valid===true&&Array.isArray(learning.values)&&learning.values.slice(0,128).map((v,i)=>{const p=object(v);return p?<details key={i}><summary>Context {text(p.context)} · action {text(p.action)}</summary>
    <dl className="studio-runtime__fields">{['visits','rewardMilli','lastReceipt'].map(k=><div key={k}><dt>{k}</dt><dd>{text(p[k])}</dd></div>)}</dl>
   </details>:null;})}
  </details>}
  {dialogue&&<details open><summary>Dialogue · {dialogue.sampled===true?(['Invalid','Budget exceeded','No eligible choice','Choice proposed'][Number(dialogue.status)]??'Unknown'):'Not sampled'}</summary>
   <StudioAlert>Contextual narrative proposal, not a confirmed spoken line. {dialogue.lastCompletedTick===true&&dialogue.revisionMatches===true?'Last completed tick.':'Historical or unsampled result.'}</StudioAlert>
   <dl className="studio-runtime__fields">{['conversation','turn','listenerPacked','listenerAlive','choice','score','tick','work'].map(k=><div key={k}><dt>{k}</dt><dd>{text(dialogue[k])}</dd></div>)}</dl>
  </details>}
  {story&&<details open><summary>Emergent story · {story.sampled===true?(['Invalid','Budget exceeded','No opportunity','Opportunity proposed'][Number(story.status)]??'Unknown'):'Not sampled'}</summary>
   <StudioAlert>Event-based opportunity, not a confirmed quest or scene start. {story.lastCompletedTick===true&&story.revisionMatches===true?'Last completed tick.':'Historical or consumed result.'}</StudioAlert>
   <dl className="studio-runtime__fields">{['storedEvents','attemptedRules','lastEvent','rule','event','targetId','score','tick','work'].map(k=><div key={k}><dt>{k}</dt><dd>{text(story[k])}</dd></div>)}
    <div><dt>Target kind</dt><dd>{story.targetKind===0?'Scene':story.targetKind===1?'Quest':'—'}</dd></div></dl>
  </details>}
  {intel&&<details open><summary>Intelligence · {intel.sampled===true?(['Invalid','Unknown','Supported','Contradicted','Disputed'][Number(intel.status)]??'Unknown'):'Not sampled'}</summary>
   <StudioAlert>Game-world belief estimate, not objective truth. {intel.lastCompletedTick===true&&intel.revisionMatches===true?'Last completed tick.':'Historical or unsampled assessment.'}</StudioAlert>
   <dl className="studio-runtime__fields">{['evidenceCount','independentRoots','supports','contradicts','unknown','needsVerification','tick'].map(k=><div key={k}><dt>{k}</dt><dd>{text(intel[k])}</dd></div>)}</dl>
  </details>}
  {organization&&<details open><summary>Organization · {organization.valid===true?'Governance':'Invalid state'}</summary>
   <StudioAlert>Offices and scoped authority. Task assignments and ownership remain with their existing owners.</StudioAlert>
   <dl className="studio-runtime__fields">{['organizationPacked','revision','proposedOffice','proposedMember','tick'].map(k=><div key={k}><dt>{k}</dt><dd>{text(organization[k])}</dd></div>)}</dl>
   {rows(organization.offices).map((o,i)=><details key={i}><summary>Office {text(o.id)} · {o.filled===true?'Occupied':'Vacant'} · {o.liveChain===true?'Active authority':'Inactive'}</summary>
    <dl className="studio-runtime__fields">{['parent','occupant','permissions','delegable','effectiveAuthority'].map(k=><div key={k}><dt>{k}</dt><dd>{text(o[k])}</dd></div>)}</dl>
   </details>)}
   {rows(organization.delegations).map((d,i)=><details key={i}><summary>Delegation {text(d.from)} → {text(d.to)} · {d.expired===true?'Expired':'Unexpired'}</summary>
    <dl className="studio-runtime__fields">{['permissions','expiresAt'].map(k=><div key={k}><dt>{k}</dt><dd>{text(d[k])}</dd></div>)}</dl>
   </details>)}
  </details>}
  {culture&&<details open><summary>Culture · generation {text(culture.generation)}</summary>
   <StudioAlert>Authored gameplay practices, not permissions or immutable personality.</StudioAlert>
   <dl className="studio-runtime__fields">{['groupPacked','revision','lastReceipt','learningRate','exchangeRate','teachingRate','adoptAt','retireAt'].map(k=><div key={k}><dt>{k}</dt><dd>{text(culture[k])}</dd></div>)}</dl>
   {rows(culture.norms).map((n,i)=><div key={i}>Norm {text(n.id)} · {text(n.strength)} / 1000 · {n.adopted===true?'Adopted':'Not adopted'}</div>)}
  </details>}
  {culturalLearner&&<details open><summary>Learned cultural preferences · generation {text(culturalLearner.generation)}</summary>
   {rows(culturalLearner.preferences).map((n,i)=><div key={i}>Norm {text(n.id)} · {text(n.strength)} / 1000 · {n.adopted===true?'Adopted':'Not adopted'}</div>)}
  </details>}
  {counterfactual&&<details open><summary>Counterfactual · {text(counterfactual.historySize)} / {text(counterfactual.capacity)} outcomes</summary>
   <StudioAlert>Alternative scores are historical model estimates, not observed outcomes or guaranteed causal improvements. {counterfactual.lastCompletedTick===true&&counterfactual.revisionMatches===true?'Last completed tick.':'Historical or unsampled analysis.'}</StudioAlert>
   <dl className="studio-runtime__fields">{['revision','pending','pendingReceipt','pendingAction','context','model','tick'].map(k=><div key={k}><dt>{k}</dt><dd>{text(counterfactual[k])}</dd></div>)}</dl>
   {rows(counterfactual.summaries).map((a,i)=><details key={i}><summary>Action {text(a.action)} · {text(a.samples)} observed outcomes</summary>
    <dl className="studio-runtime__fields">{['comparisons','meanActualMilli','meanForecastErrorMilli','meanAbsForecastErrorMilli','meanModeledRiskRegretMilli'].map(k=><div key={k}><dt>{k}</dt><dd>{text(a[k])}</dd></div>)}</dl>
   </details>)}
   {rows(counterfactual.history).map((a,i)=><details key={i}><summary>Receipt {text(a.receipt)} · actual utility {text(a.actualMilli)}</summary>
    <dl className="studio-runtime__fields">{['decisionTick','outcomeTick','context','model','actualMilli'].map(k=><div key={k}><dt>{k}</dt><dd>{text(a[k])}</dd></div>)}</dl>
    {['chosen','alternative'].map(key=>{const b=object(a[key]);return b?<dl key={key} className="studio-runtime__fields"><div><dt>{key}</dt><dd>Action {text(b.action)}</dd></div>{['expectedMilli','riskAdjustedMilli','worstUtility','downsidePermille'].map(k=><div key={k}><dt>{k}</dt><dd>{text(b[k])}</dd></div>)}</dl>:null;})}
   </details>)}
  </details>}
  {creativity&&<details open><summary>Creativity · {creativity.sampled===true?(['Invalid','Budget exceeded','No plan','Plans proposed'][Number(creativity.status)]??'Unknown'):'Not sampled'}</summary>
   <StudioAlert>Alternative GOAP sequences are advisory. Each actual action must pass the existing command owner. {creativity.limited===true?'Search limited; alternatives are not exhaustive. ':''}{creativity.lastCompletedTick===true&&creativity.revisionMatches===true?'Last completed tick.':'Historical or unsampled result.'}</StudioAlert>
   <dl className="studio-runtime__fields">{['definition','context','model','historySize','reservedWork','tick'].map(k=><div key={k}><dt>{k}</dt><dd>{text(creativity[k])}</dd></div>)}</dl>
   {rows(creativity.plans).map((p,i)=><details key={i}><summary>Plan {i+1} · score {text(p.score)}</summary>
    <dl className="studio-runtime__fields"><div><dt>Action sequence</dt><dd>{Array.isArray(p.actions)?p.actions.slice(0,16).map(text).join(' → '):'—'}</dd></div>
     <div><dt>Cost</dt><dd>{text(p.cost)}</dd></div><div><dt>Confirmed prior uses</dt><dd>{text(p.visits)}</dd></div></dl>
   </details>)}
  </details>}
  {llm&&<details open><summary>LLM Bridge · {['Idle','Waiting','Ready','Consumed','Expired','Cancelled'][Number(llm.phase)]??'Unknown'}</summary>
   <StudioAlert>External model advice only; the existing game owner validates and executes decisions. No provider payload or credentials are displayed.</StudioAlert>
   <dl className="studio-runtime__fields"><div><dt>Purpose</dt><dd>{['Goal','Dialogue','Strategy'][Number(llm.purpose)]??'—'}</dd></div>{['valid','lastRequest','issuedTick','expiresTick','replyTick','nextRequestTick','factCount','optionCount','revisionMatches'].map(k=><div key={k}><dt>{k}</dt><dd>{text(llm[k])}</dd></div>)}</dl>
  </details>}
  {evolution&&<details open><summary>Evolution · generation {text(evolution.generation)}</summary>
   <StudioAlert>Abstract strategy coefficients, not biological traits. Fitness is measured by confirmed comparable gameplay outcomes; no guaranteed improvement.</StudioAlert>
   <dl className="studio-runtime__fields">{['valid','groupPacked','revision','ready','trialsPerGenome','eliteCount','parentCount','mutationPermille','mutationAmplitude','previousBestMilli','previousMeanMilli'].map(k=><div key={k}><dt>{k}</dt><dd>{text(evolution[k])}</dd></div>)}</dl>
   {rows(evolution.population).map((g,i)=><details key={i}><summary>Strategy {text(g.id)} · trials {text(g.samples)} / {text(evolution.trialsPerGenome)}</summary>
    {typeof g.samples==='number'&&typeof evolution.trialsPerGenome==='number'&&evolution.trialsPerGenome>0&&<progress className="ai-runtime__meter" aria-label={'Strategy '+text(g.id)+' trial progress'} max={evolution.trialsPerGenome} value={Math.max(0,Math.min(g.samples,evolution.trialsPerGenome))}/>}
    {typeof g.meanFitnessMilli==='number'&&Number.isFinite(g.meanFitnessMilli)&&<div className="ai-runtime__fitness" aria-label={'Measured mean fitness '+g.meanFitnessMilli}>
      <span className="ai-runtime__fitness-axis"/><span className={'ai-runtime__fitness-value'+(g.meanFitnessMilli<0?' is-negative':'')} style={{width:Math.min(1000,Math.abs(g.meanFitnessMilli))/20+'%',left:g.meanFitnessMilli<0?(50-Math.min(1000,Math.abs(g.meanFitnessMilli))/20)+'%':'50%'}}/>
    </div>}
    <dl className="studio-runtime__fields"><div><dt>Mean fitness</dt><dd>{text(g.meanFitnessMilli)}</dd></div><div><dt>Coefficients</dt><dd>{Array.isArray(g.genes)?g.genes.slice(0,8).map(text).join(', '):'—'}</dd></div></dl>
   </details>)}
  </details>}
  {evolutionTrial&&<details open><summary>Evolution trial · {evolutionTrial.active===true?'Assigned':'Inactive'}</summary>
   <dl className="studio-runtime__fields">{['valid','assignment','groupPacked','generation','genome','startedTick','current'].map(k=><div key={k}><dt>{k}</dt><dd>{text(evolutionTrial[k])}</dd></div>)}</dl>
  </details>}
  {budget&&<dl className="studio-runtime__fields"><div><dt>Global reserved credits</dt><dd>{text(budget.reservedCredits)} / {text(budget.tickCredits)}</dd></div><div><dt>Global grants</dt><dd>{text(budget.grants)}</dd></div></dl>}
 </StudioSection>;
}
