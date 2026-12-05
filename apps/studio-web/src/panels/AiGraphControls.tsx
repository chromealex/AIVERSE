import {useEffect,useState} from 'react';
import {StudioAlert,StudioButton,StudioField,StudioInput,StudioSection,StudioSelect} from '../ui';
import {editAiFact,addGoapAction,deleteGoapAction,appendHtnSubtask,editHtnSubtask,addHtnMethod,deleteHtnMethod,setHtnRoot} from '../graphs/aiGraphEdits';
import type {AiFactPort} from '../graphs/aiGraphEdits';
import type {AiObject} from '../graphs/aiGraphProjection';

export default function AiGraphControls({definition,selected,disabled,onEdit}:{
 definition:AiObject;selected:string;disabled:boolean;onEdit:(edit:(d:AiObject)=>AiObject)=>void;
}){
 const [fact,setFact]=useState('0'),[port,setPort]=useState<AiFactPort>('yes'),[task,setTask]=useState('1');
 useEffect(()=>{setFact('0');setTask('1');},[definition.id,selected]);
 const key=Number(selected.split(':')[1]);
 const validBit=/^(0|[1-9][0-9]?)$/.test(fact)&&Number(fact)<=63;
 const validTask=/^[1-9][0-9]{0,9}$/.test(task)&&Number(task)<=4294967295;
 const isAction=selected.startsWith('action:')&&Number.isSafeInteger(key);
 const method=Array.isArray(definition.methods)?definition.methods.find(m=>m&&typeof m==='object'&&m.id===key):undefined;
 return <StudioSection title="Structure">
  {definition.kind==='goap'?<>
   <div className="au-row" style={{flexWrap:'wrap'}}>
    <StudioButton disabled={disabled} onClick={()=>onEdit(addGoapAction)}>Add action</StudioButton>
    <StudioButton variant="danger" disabled={disabled||!isAction} onClick={()=>onEdit(d=>deleteGoapAction(d,key))}>Delete action</StudioButton>
   </div>
   {isAction&&<>
    <StudioField label="Fact bit (0–63)" htmlFor="ai-fact-bit">
     <StudioInput id="ai-fact-bit" inputMode="numeric" value={fact} disabled={disabled} onChange={e=>setFact(e.target.value)}/>
    </StudioField>
    <StudioSelect aria-label="Fact relation" value={port} disabled={disabled} onChange={e=>setPort(e.target.value as AiFactPort)}>
     <option value="yes">Require true</option><option value="no">Require false</option><option value="set">Set</option><option value="clear">Clear</option>
    </StudioSelect>
    <div className="au-row" style={{flexWrap:'wrap'}}>
     <StudioButton disabled={disabled||!validBit} onClick={()=>onEdit(d=>editAiFact(d,key,Number(fact),port,true))}>Add relation</StudioButton>
     <StudioButton disabled={disabled||!validBit} onClick={()=>onEdit(d=>editAiFact(d,key,Number(fact),port,false))}>Remove relation</StudioButton>
    </div>
   </>}
   <StudioAlert>Select an action to edit fact relations, including facts not yet on the canvas.</StudioAlert>
  </>:definition.kind==='htn'?<>
   <StudioField label="Task ID" htmlFor="ai-htn-task">
    <StudioInput id="ai-htn-task" inputMode="numeric" value={task} disabled={disabled} onChange={e=>setTask(e.target.value)}/>
   </StudioField>
   <div className="au-row" style={{flexWrap:'wrap'}}>
    <StudioButton disabled={disabled||!validTask} onClick={()=>onEdit(d=>addHtnMethod(d,Number(task)))}>Add method</StudioButton>
    <StudioButton disabled={disabled||!validTask} onClick={()=>onEdit(d=>setHtnRoot(d,Number(task)))}>Set root</StudioButton>
   </div>
   {selected.startsWith('method:')&&method&&<>
    <StudioButton disabled={disabled||!validTask} onClick={()=>onEdit(d=>appendHtnSubtask(d,key,Number(task)))}>Append subtask</StudioButton>
    {Array.isArray(method.subtasks)&&method.subtasks.map((id:unknown,i:number)=><div className="au-row" key={i} style={{flexWrap:'wrap'}}>
     <span>{i+1}. Task {String(id)}</span>
     <StudioButton size="sm" disabled={disabled||i===0} onClick={()=>onEdit(d=>editHtnSubtask(d,key,i,'up'))}>Up</StudioButton>
     <StudioButton size="sm" disabled={disabled||i===method.subtasks.length-1} onClick={()=>onEdit(d=>editHtnSubtask(d,key,i,'down'))}>Down</StudioButton>
     <StudioButton size="sm" disabled={disabled} onClick={()=>onEdit(d=>editHtnSubtask(d,key,i,'remove'))}>Remove</StudioButton>
    </div>)}
    <StudioButton variant="danger" disabled={disabled} onClick={()=>onEdit(d=>deleteHtnMethod(d,key))}>Delete method</StudioButton>
   </>}
   <StudioAlert>HTN subtasks execute in authored order. Repeated tasks are permitted; recursion remains subject to native work bounds.</StudioAlert>
  </>:null}
 </StudioSection>;
}
