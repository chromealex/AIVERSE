import {StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioTextarea as Text} from '../ui';
import GraphCanvas from '../graphs/GraphCanvas';
import type {GraphView} from '../graphs/graphFramework';
import {importVoice,type Network,type Edge} from './PatientView';

type Choice={text:string;to:number;min:number;trust:number;credit:number};
type Line={line:string;x:number;y:number;emotion:string;gesture:string;fact:number;voice:string;choices:Choice[]};
export type Case={character?:import('./PatientCharacter').PatientActor;name:string;bio:string;facts:string[];trust:number;pass:number;criteria:{title:string;points:number}[];nodes:Line[];
  pulse:{variables:{name:string;min:number;max:number;initial:number;drift:number}[];links:(Edge&{gain:number})[];inputs:number[][]};neuron:Network};
type Props={draft:Case;change:(c:Case)=>void;index:number;select:(n:number)=>void;busy:boolean;fail:(s:string)=>void;apply:()=>void};
const end=():Choice=>({text:'End interview',to:-1,min:0,trust:0,credit:-1});
const blank=():Line=>({line:'New response',x:30,y:20,emotion:'neutral',gesture:'face',fact:-1,voice:'',choices:[end()]});
export const fresh=():Case=>({name:'New patient',bio:'Fictional teaching case',trust:40,pass:1,facts:['New fact'],
  criteria:[{title:'Invite a question',points:1}],nodes:[{...blank(),choices:[{...end(),credit:0}]}],
  pulse:{variables:[{name:'Signal',min:0,max:100,initial:50,drift:0}],links:[],inputs:[]},
  neuron:{nodes:['brain','cord'],links:[{from:0,to:1,delay:12}],source:0,start:0}});
export function CaseGraph({draft,change,index,select,busy}:Props){
  const view:GraphView={
    nodes:draft.nodes.map((n,i)=>({id:String(i+1),label:(i+1)+' · '+n.line.slice(0,18),x:n.x,y:n.y,
      inputs:i?[{id:'in',type:'reply',multiple:true}]:[],outputs:n.choices.map((_,j)=>({id:String(j+1),type:'reply'}))})),
    links:draft.nodes.flatMap((n,i)=>n.choices.flatMap((a,j)=>a.to<0?[]:[{id:i+'-'+j,from:String(i+1),to:String(a.to+1),output:String(j+1),input:'in'}]))};
  return <div className="vp-graph"><GraphCanvas label="Interview graph" view={view} selected={String(index+1)} moveLimit={6000} disabled={busy}
    onSelect={id=>select(Math.max(0,+id-1))}
    onMove={(id,x,y)=>change({...draft,nodes:draft.nodes.map((n,i)=>i===+id-1?{...n,x:Math.max(0,Math.round(x)),y:Math.max(0,Math.round(y))}:n)})}
    onConnect={(a,b)=>change({...draft,nodes:draft.nodes.map((n,i)=>i===+a.node-1?{...n,choices:n.choices.map((c,j)=>j===+a.port-1?{...c,to:+b.node-1}:c)}:n)})}/></div>;
}
export function CaseEditor({draft:d,change,index,select,busy,fail,apply}:Props){
  const node=d.nodes[index];
  const patch=(p:Partial<Case>)=>change({...d,...p});
  const line=(p:Partial<Line>)=>patch({nodes:d.nodes.map((n,i)=>i===index?{...n,...p}:n)});
  const choice=(j:number,p:Partial<Choice>)=>line({choices:node.choices.map((c,i)=>i===j?{...c,...p}:c)});
  const number=(title:string,value:number,set:(v:number)=>void)=><label>{title}<Input type="number" value={Number.isFinite(value)?value:''} onChange={e=>set(e.target.valueAsNumber)}/></label>;
  const option=(title:string,value:string,values:string[],set:(v:string)=>void)=><label>{title}<Select value={value} onChange={e=>set(e.target.value)}>
    {values.map(x=><option key={x}>{x}</option>)}</Select></label>;
  return <>
    <div className="vp-row"><Button onClick={apply}>Apply as new run</Button><Button onClick={()=>{select(0);change(fresh())}}>New case</Button></div>
    <small>Applying changes starts a fresh interview. Undo restores the previous branches.</small>
    <label>Patient name<Input value={d.name} onChange={e=>patch({name:e.target.value})}/></label>
    <label>Biography<Text rows={3} value={d.bio} onChange={e=>patch({bio:e.target.value})}/></label>
    {number('Initial trust',d.trust,trust=>patch({trust}))}
    <label>Selected reply<Select value={index} onChange={e=>select(+e.target.value)}>{d.nodes.map((n,i)=><option key={i} value={i}>{i+1} · {n.line.slice(0,22)}</option>)}</Select></label>
    <label>Patient reply<Text rows={3} value={node.line} onChange={e=>line({line:e.target.value,voice:''})}/></label>
    {option('Emotion',node.emotion,['neutral','smile','fear','surprise','angry','sad','disgust'],emotion=>line({emotion}))}
    {option('Gesture',node.gesture,['face','away','offer'],gesture=>line({gesture}))}
    <label>Reveal fact<Select value={node.fact} onChange={e=>line({fact:+e.target.value,voice:''})}>
      <option value="-1">None</option>{d.facts.map((s,i)=><option key={i} value={i}>{s}</option>)}</Select></label>
    <label>Recorded reply · up to 10 s<Input type="file" accept="audio/*" disabled={busy} onChange={async e=>{
      const file=e.target.files?.[0];if(!file)return;
      try{const voice=await importVoice(file);line({voice})}catch(err){fail(String(err))}
    }}/></label>
    {node.voice&&<Button onClick={()=>line({voice:''})}>Remove voice</Button>}
    {node.choices.map((a,j)=><div key={j} className="vp-card medical-fields">
      <label>Question {j+1}<Text rows={2} value={a.text} onChange={e=>choice(j,{text:e.target.value})}/></label>
      <label>Next reply<Select value={a.to} onChange={e=>choice(j,{to:+e.target.value})}><option value="-1">Finish</option>
        {d.nodes.map((n,i)=>i!==index&&i>0&&<option key={i} value={i}>{i+1} · {n.line.slice(0,14)}</option>)}</Select></label>
      <Button disabled={d.nodes.length>=48} onClick={()=>{
        const to=d.nodes.length;
        patch({nodes:[...d.nodes.map((n,i)=>i===index?{...n,choices:n.choices.map((c,k)=>k===j?{...c,to}:c)}:n),
          {...blank(),x:Math.min(5900,node.x+300),y:Math.min(5900,node.y+j*210)}]});select(to);
      }}>Connect new reply</Button>
      {number('Minimum trust',a.min,min=>choice(j,{min}))}{number('Trust change',a.trust,trust=>choice(j,{trust}))}
      <label>Criterion<Select value={a.credit} onChange={e=>choice(j,{credit:+e.target.value})}><option value="-1">None</option>
        {d.criteria.map((v,i)=><option key={i} value={i}>{v.title}</option>)}</Select></label>
      <Button disabled={node.choices.length===1} onClick={()=>line({choices:node.choices.filter((_,i)=>i!==j)})}>Remove question</Button>
    </div>)}
    <Button disabled={node.choices.length>=8} onClick={()=>line({choices:[...node.choices,end()]})}>Add question</Button>
    <Button disabled={!index} onClick={()=>{
      select(0);patch({nodes:d.nodes.filter((_,i)=>i!==index).map(n=>({...n,choices:n.choices.map(a=>({...a,to:a.to===index?-1:a.to>index?a.to-1:a.to}))}))});
    }}>Delete reply</Button>
    <strong>Facts and assessment</strong>
    {d.facts.map((s,i)=><label key={i}>Fact {i+1}<Text rows={2} value={s} onChange={e=>patch({facts:d.facts.map((v,k)=>i===k?e.target.value:v),
      nodes:d.nodes.map(n=>n.fact===i?{...n,voice:''}:n)})}/></label>)}
    <Button disabled={d.facts.length>=32} onClick={()=>patch({facts:[...d.facts,'New fact']})}>Add fact</Button>
    {d.criteria.map((s,i)=><div className="medical-fields" key={i}><label>Criterion {i+1}<Input value={s.title}
      onChange={e=>patch({criteria:d.criteria.map((v,k)=>i===k?{...v,title:e.target.value}:v)})}/></label>
      {number('Points',s.points,points=>patch({criteria:d.criteria.map((v,k)=>i===k?{...v,points}:v)}))}</div>)}
    <Button disabled={d.criteria.length>=32} onClick={()=>patch({criteria:[...d.criteria,{title:'New criterion',points:1}]})}>Add criterion</Button>
    {number('Pass score',d.pass,pass=>patch({pass}))}
  </>;
}
