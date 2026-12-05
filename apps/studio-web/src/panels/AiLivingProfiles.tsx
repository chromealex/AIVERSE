import {useEffect,useState} from 'react';
import {StudioAlert,StudioButton,StudioField,StudioInput,StudioSection,StudioSelect,StudioEmptyState} from '../ui';
import {aiObject} from '../graphs/aiGraphProjection';
import type {AiObject} from '../graphs/aiGraphProjection';

const traits=['Caution','Sociability','Ambition','Curiosity','Compassion','Discipline'];
type Draft={id:string;traits:string[];recoveryPerTick:string;capacity:string;decayInterval:string;decayPerInterval:string};
const fresh=(id:string):Draft=>({id,traits:traits.map(()=> '500'),recoveryPerTick:'1',capacity:'32',decayInterval:'1000',decayPerInterval:'1'});
function integer(text:string,min:number,max:number,label:string){
 if(!/^(0|[1-9][0-9]*)$/.test(text)||!Number.isSafeInteger(Number(text))||Number(text)<min||Number(text)>max)
  throw new Error(label+': expected integer '+min+'–'+max);
 return Number(text);
}
function decode(graph:AiObject):Draft[]{
 const rows=graph.livingProfiles;
 if(rows===undefined)return [];
 if(!Array.isArray(rows)||rows.length>256)throw new Error('Invalid profiles');
 return rows.map(p=>{
  if(!aiObject(p)||!aiObject(p.memory)||!Array.isArray(p.traits)||p.traits.length!==6)throw new Error('Invalid profile');
  return {id:String(p.id),traits:p.traits.map(String),recoveryPerTick:String(p.recoveryPerTick),
   capacity:String(p.memory.capacity),decayInterval:String(p.memory.decayInterval),decayPerInterval:String(p.memory.decayPerInterval)};
 });
}
export default function AiLivingProfiles({graph,disabled,onApply}:{graph:AiObject;disabled:boolean;onApply:(profiles:unknown[])=>void}){
 const [rows,setRows]=useState<Draft[]>([]),[index,setIndex]=useState(0),[error,setError]=useState('');
 useEffect(()=>{try{setRows(decode(graph));setIndex(0);setError('');}catch(e){setRows([]);setError(String(e));}},[graph]);
 const selected=rows[index];
 const change=(patch:Partial<Draft>)=>setRows(old=>old.map((row,i)=>i===index?{...row,...patch}:row));
 const add=()=>{const used=new Set(rows.map(r=>r.id));let id=1;while(used.has(String(id)))++id;setRows([...rows,fresh(String(id))]);setIndex(rows.length);};
 const apply=()=>{try{
  const values=rows.map(p=>({id:integer(p.id,1,4294967295,'Profile ID'),
   traits:p.traits.map((v,i)=>integer(v,0,1000,traits[i])),recoveryPerTick:integer(p.recoveryPerTick,0,1000,'Recovery'),
   memory:{capacity:integer(p.capacity,1,64,'Capacity'),decayInterval:integer(p.decayInterval,1,4294967295,'Decay interval'),decayPerInterval:integer(p.decayPerInterval,0,1000,'Decay')}}));
  if(new Set(values.map(v=>v.id)).size!==values.length)throw new Error('Duplicate profile ID');
  setError('');onApply(values);
 }catch(e){setError(e instanceof Error?e.message:String(e));}};
 return <StudioSection title="Living World profiles">
  <StudioAlert>Setup templates. Bind a profile ID in your native project configuration. Applying edits changes the graph draft only; saving does not change running NPCs.</StudioAlert>
  {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
  <div className="au-stack">
   <StudioButton disabled={disabled||rows.length>=256} onClick={add}>Add profile</StudioButton>
   {rows.length>0?<StudioField label="Profile"><StudioSelect disabled={disabled} value={String(index)} onChange={e=>setIndex(Number(e.target.value))}>
    {rows.map((p,i)=><option key={i} value={i}>Profile #{p.id}</option>)}
   </StudioSelect></StudioField>:<StudioEmptyState title="No authored profiles"/>}
   {selected&&<>
    <StudioField label="Profile ID"><StudioInput inputMode="numeric" disabled={disabled} value={selected.id} onChange={e=>change({id:e.target.value})}/></StudioField>
    {traits.map((label,i)=><StudioField key={label} label={label+' (0–1000)'}><StudioInput inputMode="numeric" disabled={disabled} value={selected.traits[i]}
      onChange={e=>change({traits:selected.traits.map((v,k)=>k===i?e.target.value:v)})}/></StudioField>)}
    {([{key:'recoveryPerTick',label:'Emotional recovery per tick (0–1000)'},{key:'capacity',label:'Memory capacity (1–64)'},{key:'decayInterval',label:'Memory decay interval (ticks)'},{key:'decayPerInterval',label:'Confidence decay per interval (0–1000)'}] as const).map(f=><StudioField key={f.key} label={f.label}>
      <StudioInput inputMode="numeric" disabled={disabled} value={selected[f.key]} onChange={e=>change({[f.key]:e.target.value})}/>
    </StudioField>)}
    <StudioButton disabled={disabled} onClick={()=>{setRows(rows.filter((_,i)=>i!==index));setIndex(0);}}>Remove profile from draft editor</StudioButton>
   </>}
   <StudioButton disabled={disabled} onClick={apply}>Apply profiles to graph draft</StudioButton>
  </div>
 </StudioSection>;
}
