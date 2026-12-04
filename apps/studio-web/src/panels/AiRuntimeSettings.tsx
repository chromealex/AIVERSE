import {useEffect,useState} from 'react';
import {StudioAlert,StudioButton,StudioCheckbox,StudioField,StudioInput,StudioSection} from '../ui';
import {AI_CHANNELS,readAiSettingsDraft} from '../graphs/aiRuntimeSettings';
import type {AiSettingsDraft} from '../graphs/aiRuntimeSettings';
import type {AiObject} from '../graphs/aiGraphProjection';

export default function AiRuntimeSettings({graph,disabled,onApply}:{
 graph:AiObject;disabled:boolean;onApply:(draft:AiSettingsDraft)=>void;
}){
 const [draft,setDraft]=useState<AiSettingsDraft|null>(null),[error,setError]=useState('');
 useEffect(()=>{
  try{setDraft(readAiSettingsDraft(graph));setError('');}
  catch(e){setDraft(null);setError(e instanceof Error?e.message:String(e));}
 },[graph]);
 const patch=(changes:Partial<AiSettingsDraft>)=>setDraft(old=>old?{...old,...changes}:old);
 return <StudioSection title="Runtime settings">
  {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
  {draft&&<div className="au-stack">
   <StudioField label="Tick credits" htmlFor="ai-tick-credits">
    <StudioInput id="ai-tick-credits" inputMode="numeric" disabled={disabled} value={draft.tickCredits} onChange={e=>patch({tickCredits:e.target.value})}/>
   </StudioField>
   <StudioField label="Desired revisit period (ticks)" htmlFor="ai-period">
    <StudioInput id="ai-period" inputMode="numeric" disabled={disabled} value={draft.desiredPeriod} onChange={e=>patch({desiredPeriod:e.target.value})}/>
   </StudioField>
   <StudioCheckbox label="Use shared channel budget" checked={draft.shared} disabled={disabled} onChange={e=>patch({shared:e.target.checked})}/>
   {draft.shared&&<>
    {AI_CHANNELS.map(channel=><StudioField key={channel} label={channel+' credits per actor'} htmlFor={'ai-cap-'+channel}>
     <StudioInput id={'ai-cap-'+channel} inputMode="numeric" disabled={disabled} value={draft.caps[channel]}
      onChange={e=>patch({caps:{...draft.caps,[channel]:e.target.value}})}/>
    </StudioField>)}
    <StudioAlert>Zero disables a channel. Each visit reserves the sum of caps. These are policy work credits, not CPU milliseconds.</StudioAlert>
   </>}
   <StudioCheckbox label="Configure demonstration capture (opt-in)" checked={draft.capture} disabled={disabled} onChange={e=>patch({capture:e.target.checked})}/>
   {draft.capture&&<>
    <StudioField label="Maximum samples" htmlFor="ai-capture-capacity">
     <StudioInput id="ai-capture-capacity" inputMode="numeric" disabled={disabled} value={draft.capacity} onChange={e=>patch({capacity:e.target.value})}/>
    </StudioField>
    <StudioField label="Authorized action labels" htmlFor="ai-capture-labels" hint="Comma-separated positive action IDs.">
     <StudioInput id="ai-capture-labels" disabled={disabled} value={draft.labels} onChange={e=>patch({labels:e.target.value})}/>
    </StudioField>
    <StudioAlert tone="warning">Configuration alone does not record actions. The project owner must explicitly authorize capture during simulation setup and verify accepted command receipts.</StudioAlert>
   </>}
   <StudioButton disabled={disabled} onClick={()=>onApply(draft)}>Apply settings to draft</StudioButton>
  </div>}
 </StudioSection>;
}
