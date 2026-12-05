import {useEffect,useRef,useState} from 'react';
import {StudioAlert,StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioTextarea} from '../ui';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import GraphCanvas from '../graphs/GraphCanvas';
import type {GraphView} from '../graphs/graphFramework';
import {camera,type Part} from '../graphs/inspectorView';
import {invoke} from './host';
import './RehabLab.css';

type Pose=Record<string,number[]>;
type Step={kind:'Calibrate'|'Show'|'Repeat'|'Rest'|'Feedback';x:number;y:number;target?:number;count?:number;seconds?:number};
type Plan={min:number;max:number;step:number;nodes:Step[]};
type Recording={name:string;session:{virtual?:boolean;streams:unknown[]};notes:{tick:number;text:string}[]};
type Book={version:1;reference:number;current:number;history:Recording[];graph:Plan;joint:string;alignment:string};
type Frame={us:number;joints:Pose;angle?:number;delta?:number;break?:boolean;speed?:number;asymmetry?:number;sway?:number;
  reference:{us:number;joints?:Pose;angle?:number};supportN?:number;deviations:Record<string,number>;
  node:number;remaining?:number;cue?:string;reps:number;target?:number;feedback:string};
type Stats={duration:number;valid:number;samples:number;min?:number;max?:number;range?:number;peakSpeed?:number;meanAsymmetry?:number;swayMm?:number};
type Report={workbook:Book;frames:Frame[];summaries:Stats[];rmsMm?:number;durationRatio:number;outcome:string;repetitions:number};
const fmt=(v?:number,d=1)=>v==null?'—':v.toFixed(d);
const bones=['shoulder.L elbow.L wrist.L','shoulder.R elbow.R wrist.R',
  'hip.L knee.L ankle.L','hip.R knee.R ankle.R','shoulder.L hip.L hip.R shoulder.R shoulder.L'];
const plots={angle:'Angle · °',speed:'Angular speed · °/s',asymmetry:'Side difference · °',sway:'Horizontal COM step · mm',supportN:'Plate Y · N'};
function Plot({frames,tick,metric}:{frames:Frame[];tick:number;metric:keyof typeof plots}){
  const data=frames.map(f=>f[metric]),ref=frames.map(f=>metric==='angle'?f.reference.angle:undefined);
  const values=[...data,...ref].filter((v):v is number=>v!=null);
  const high=Math.max(1,...values),x=(i:number)=>6+588*frames[i].us/frames.at(-1)!.us;
  const path=(vs:(number|undefined)[])=>vs.map((v,i)=>v==null?'':(vs[i-1]==null||frames[i].break?'M':'L')+x(i)+' '+(94-84*v/high)).join(' ');
  return <div className="rh-card"><div className="rh-row"><strong>{plots[metric]}</strong>
    <span>{metric==='supportN'?'Instrument channel':'Calculated'} · {fmt(data[tick])}</span><small>0 – {fmt(high)}</small></div>
    {values.length?<svg viewBox="0 0 600 100" aria-label={plots[metric]}>
      {[10,52,94].map(y=><path key={y} d={'M6 '+y+'H594'} stroke="var(--au-line)"/>)}
      <path d={path(ref)} fill="none" stroke="var(--au-info)" strokeDasharray="6 4" strokeWidth="3"/>
      <path d={path(data)} fill="none" stroke="var(--au-accent)" strokeWidth="2"/>
      <path d={'M'+x(tick)+' 4V98'} stroke="currentColor"/></svg>:<small>No samples</small>}
  </div>;
}
function Comparison({frames,tick,joint,side}:{frames:Frame[];tick:number;joint:string;side:boolean}){
  const sample=frames[tick];
  const cam=camera([{min:[-.55,0,-.1],max:[.55,1.8,.1]} as Part],side?Math.PI/2:0,0,1.08);
  const project=(p:number[])=>{const [x,y]=cam.project(p);return [200+200*x,200-200*y]};
  const line=(points:(number[]|undefined)[])=>points.map((p,i)=>p?(points[i-1]?'L':'M')+project(p).join(','):'').join(' ');
  const trace=joint.replace('shoulder','wrist').replace('elbow','wrist').replace('knee','ankle');
  return <div className="rh-card rh-pose">
    <div className="rh-row"><span>Reference · dashed</span><strong>Current · solid</strong></div>
    <svg viewBox="0 0 400 400" aria-label="Aligned pose and trajectories">
      {Array.from({length:9},(_,i)=><path key={i} stroke="var(--au-line)" d={'M0 '+50*i+'h400 M'+50*i+' 0v400'}/>)}
      {[true,false].map(ref=>{
        const pose=ref?sample.reference.joints:sample.joints;
        const left=pose?.['shoulder.L'],right=pose?.['shoulder.R'];
        const neck=left&&right?left.map((v,j)=>(v+right[j])/2):undefined;
        const head=pose?.head&&project(pose.head);
        return <g key={String(ref)} fill="none" stroke={ref?'var(--au-info)':'var(--au-accent)'} strokeDasharray={ref?'6 5':undefined}>
          <path strokeWidth="2" opacity=".7" d={line(frames.slice(0,tick+1).map(f=>f.break?undefined:(ref?f.reference.joints:f.joints)?.[trace]))}/>
          {head&&<circle cx={head[0]} cy={head[1]} r={16} strokeWidth={3}/>}
          <path strokeWidth={3} d={line([neck,pose?.head])}/>
          {bones.map(chain=><path key={chain} strokeWidth={ref?5:3} d={line(chain.split(' ').map(id=>pose?.[id]))}/>)}
        </g>;
      })}
      {Object.entries(sample.joints).map(([id,p])=>{
        const [cx,cy]=project(p),mm=sample.deviations[id];
        return <circle key={id} cx={cx} cy={cy} r={id===joint?7:4} stroke={id===joint?'white':'none'}
          fill={mm==null?'var(--au-text-muted)':mm>50?'var(--au-danger)':mm>20?'var(--au-warning)':'var(--au-accent)'}>
          <title>{id} · {fmt(mm)} mm</title></circle>;
      })}
    </svg>
    <small>Trail · {trace}　≤20 mm　<span className="rh-mid">&gt;20–50 mm</span>　<span className="rh-high">&gt;50 mm</span>　Grey · unavailable</small>
  </div>;
}
function projection(nodes:Step[]):GraphView{
  return {nodes:nodes.map((s,i)=>({id:String(i+1),label:(i+1)+' · '+s.kind,x:s.x,y:s.y,
    inputs:i?[{id:'in',type:'step'}]:[],outputs:i+1<nodes.length?[{id:'next',type:'step'}]:[],
    values:s.kind==='Repeat'?[s.count!,s.target!]:s.seconds!=null?[s.seconds]:[]})),
    links:nodes.slice(1).map((_,i)=>({id:'e'+i,from:String(i+1),to:String(i+2),output:'next',input:'in'}))};
}
function arrange(nodes:Step[]){
  return nodes.map((s,i)=>({...s,x:20+176*i,y:48}));
}
const tabs=['Compare','Balance','Exercise','History'] as const;
export function RehabLab({projectPath,active}:{projectPath:string;active:boolean}){
  const [report,set]=useState<Report>(),[busy,wait]=useState(false),lock=useRef(false);
  const [error,fail]=useState(''),[tick,seek]=useState(0),[playing,play]=useState(false);
  const [past,undo]=useState<Book[]>([]),[future,redo]=useState<Book[]>([]);
  const [tab,open]=useState<typeof tabs[number]>('Compare'),[side,rotate]=useState(false);
  const [draft,edit]=useState<Plan>(),[selected,select]=useState(0);
  const [note,write]=useState(''),[text,source]=useState('');
  const book=report?.workbook;
  async function run(next?:Book,action:'edit'|'undo'|'redo'|'open'='edit'){
    if(lock.current)return;
    lock.current=true;wait(true);play(false);fail('');
    try{
      const response=await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,params:{rehab:{workbook:next}}});
      const result=response.result as Report;
      if(!result?.frames?.length)throw Error('Medical SDK 1.2 or newer required');
      if(action==='open'){undo([]);redo([]);source('')}
      else if(book){
        undo(action==='undo'?past.slice(0,-1):[...past.slice(-5),book]);
        redo(action==='undo'?[...future,book]:action==='redo'?future.slice(0,-1):[]);
      }
      const b=result.workbook;
      seek(action==='open'||b.current!==book?.current?0:Math.min(tick,result.frames.length-1));
      set(result);edit(b.graph);select(0);write('');
    }catch(e){fail('⚠ Changes not applied. '+String(e))}finally{wait(false);lock.current=false}
  }
  useEffect(()=>{void run(undefined,'open')},[]);
  useEffect(()=>{if(!active)play(false)},[active]);
  useEffect(()=>{
    if(!playing||!active||!report)return;
    const start=performance.now(),frames=report.frames,first=frames[tick].us;
    let i=tick,handle=0;
    function advance(now:number){
      while(i+1<frames.length&&frames[i+1].us<=first+(now-start)*1000)i++;
      seek(i);if(i+1===frames.length)play(false);else handle=requestAnimationFrame(advance);
    }
    handle=requestAnimationFrame(advance);return ()=>cancelAnimationFrame(handle);
  },[playing,active,report]);
  if(!book||!report||!draft)return <div className="medical-fields">{error||'Loading paired recordings…'}<Button disabled={busy} onClick={()=>run(undefined,'open')}>Reload example</Button></div>;
  const f=report.frames[tick],current=book.history[book.current],end=report.frames.length-1;
  const dirty=draft!==book.graph,locked=busy||dirty;
  const step=draft.nodes[selected]??draft.nodes[0];
  function patch(i:number,values:Partial<Step>){
    edit(p=>p&&({...p,nodes:p.nodes.map((s,k)=>i===k?{...s,...values}:s)}));
  }
  function changeNodes(nodes:Step[],i:number){
    edit({...draft!,nodes:arrange(nodes)});select(i);
  }
  function load(add:boolean){
    try{
      const data=JSON.parse(text);
      if(!data||typeof data!=='object'||Array.isArray(data))throw Error('Expected a JSON object');
      if(add){
        const history=[...book!.history,{name:'Session '+(book!.history.length+1),session:data,notes:[]}];
        void run({...book!,current:history.length-1,history});
      }else void run(data,'open');
    }catch(e){fail('⚠ Import failed. Check the JSON. '+String(e))}
  }
  const updateNotes=(notes:Recording['notes'])=>run({...book,history:book.history.map((item,i)=>i===book.current?{...item,notes}:item)});
  const numeric=(label:string,value:number,onChange:(n:number)=>void)=><label>{label}
    <Input type="number" step="any" value={Number.isFinite(value)?value:''} onChange={e=>onChange(e.target.valueAsNumber)}/></label>;
  const picker=(role:'reference'|'current')=><label>{role==='current'?'Current recording':'Reference recording'}
    <Select value={book[role]} disabled={locked} onChange={e=>run({...book,[role]:+e.target.value})}>
      {book.history.map((item,i)=><option key={i} disabled={i===book[role==='current'?'reference':'current']} value={i}>{i+1} · {item.name} {item.session.virtual?'(Virtual)':''}</option>)}
    </Select></label>;
  const inspector=<fieldset disabled={busy} className="medical-fields">
    {picker('reference')}{picker('current')}
    <Button disabled={locked} onClick={()=>run({...book,current:book.reference,reference:book.current})}>Swap recordings</Button>
    <label>Joint<Select disabled={locked} value={book.joint} onChange={e=>run({...book,joint:e.target.value})}>
      {['shoulder.L','shoulder.R','elbow.L','elbow.R','knee.L','knee.R'].map(id=><option key={id}>{id}</option>)}</Select></label>
    <label>Time alignment<Select disabled={locked} value={book.alignment} onChange={e=>run({...book,alignment:e.target.value})}>
      <option value="phase">Match duration</option><option value="elapsed">Elapsed time</option></Select></label>
    {tab==='Exercise'&&<>
      <strong>Specialist limits · °</strong>
      {numeric('Minimum',draft.min,min=>edit({...draft,min}))}
      {numeric('Maximum',draft.max,max=>edit({...draft,max}))}
      {numeric('Increase per repeat',draft.step,step=>edit({...draft,step}))}
      <label>Selected step<Select value={selected} onChange={e=>select(+e.target.value)}>
        {draft.nodes.map((node,i)=><option key={i} value={i}>{i+1} · {node.kind}</option>)}</Select></label>
      {step.kind==='Repeat'&&<>{numeric('Target · °',step.target!,target=>patch(selected,{target}))}
        {numeric('Repetitions',step.count!,count=>patch(selected,{count}))}</>}
      {step.seconds!=null&&numeric('Duration · s',step.seconds,seconds=>patch(selected,{seconds}))}
      <Button disabled={!dirty} onClick={()=>run({...book,graph:draft})}>Apply exercise</Button>
      <Button disabled={!dirty} onClick={()=>{edit(book.graph);select(0);fail('')}}>Discard edits</Button>
    </>}
    {tab==='History'&&<>
      <label>Note at {fmt(f.us/1e6,2)} s<StudioTextarea rows={2} maxLength={500} value={note} onChange={e=>{play(false);write(e.target.value)}}/></label>
      <Button disabled={locked||!note.trim()} onClick={()=>updateNotes([...current.notes,{tick,text:note.trim()}])}>Add note</Button>
      <label>Local JSON<StudioTextarea rows={4} value={text} onChange={e=>source(e.target.value)}/></label>
      <label>Read JSON file<Input type="file" accept=".json,application/json" onChange={async e=>{
        const file=e.target.files?.[0];if(!file)return;
        try{if(file.size>8388608)throw Error('Maximum 8 MiB');source(await file.text())}catch(e){fail('⚠ '+String(e))}
      }}/></label>
      <Button disabled={locked||!text||book.history.length>=8} onClick={()=>load(true)}>Append Motion Lab session</Button>
      <Button disabled={locked} onClick={()=>source(JSON.stringify(book))}>Export workbook</Button>
      <Button disabled={locked||!text} onClick={()=>load(false)}>Open workbook</Button>
      <Button disabled={locked} onClick={()=>source(JSON.stringify({joint:book.joint,alignment:book.alignment,
        current:book.current,reference:book.reference,limits:book.graph,summaries:report.summaries,rmsMm:report.rmsMm,
        durationRatio:report.durationRatio,outcome:report.outcome,repetitions:report.repetitions,
        annotations:book.history.map(item=>item.notes)}))}>Export summary</Button>
      <small>Copy JSON to a local file. Workbooks include raw recordings and notes. Summaries exclude recordings and cannot be reopened. Use de-identified data only.</small>
    </>}
    <div className="rh-row"><Button disabled={locked||!past.length} onClick={()=>run(past.at(-1),'undo')}>Undo</Button>
      <Button disabled={locked||!future.length} onClick={()=>run(future.at(-1),'redo')}>Redo</Button></div>
  </fieldset>;
  return <ClinicalWorkspace title="Rehab Lab" source={current.session.virtual?'Virtual recording · Teaching only':'Recording · Teaching only'}
    className="rehab-lab" inspector={inspector} inspectorLabel="Inspector"
    notice={error?<StudioAlert tone="danger">{error}</StudioAlert>:busy?<small role="status">Analyzing recordings…</small>:undefined}
    timeline={<><Button disabled={busy} onClick={()=>{if(!playing&&tick===end)seek(0);play(!playing)}}>{playing?'Pause':'Play'}</Button>
      <Input type="range" aria-label="Replay frame" min="0" max={end} value={tick} onChange={e=>{play(false);seek(+e.target.value)}}/>
      <span>Current {fmt(f.us/1e6,2)} s · Ref {f.reference.joints?fmt(f.reference.us/1e6,2)+' s':'—'}</span></>}>
    <div className="rh-row">{tabs.map(t=><Button key={t} disabled={dirty&&t!=='Exercise'} aria-pressed={tab===t} onClick={()=>open(t)}>{t}</Button>)}</div>
    {tab==='Compare'&&<>
      <div className="rh-row"><strong>{book.joint} · {fmt(f.angle)}°</strong>
        <span>Δ {fmt(f.delta)}° · {fmt(f.deviations[book.joint])} mm</span>
        <Button aria-pressed={side} onClick={()=>rotate(!side)}>{side?'Front view':'Side view'}</Button></div>
      <div className="rh-grid"><Comparison frames={report.frames} tick={tick} joint={book.joint} side={side}/>
        <div className="medical-fields"><div className="rh-card">
          <small>Duration ratio · current / reference</small><strong>{fmt(report.durationRatio,2)}×</strong>
          <small>Pose RMS · matched joints</small><strong>{fmt(report.rmsMm)} mm</strong>
          <small>Calibrated world coordinates · dashed reference</small></div>
          <Plot frames={report.frames} tick={tick} metric="angle"/>
          <Plot frames={report.frames} tick={tick} metric="speed"/></div></div>
    </>}
    {(tab==='History'||tab==='Balance')&&<>
      <strong>Calculated · {book.joint}</strong>
      <div className="rh-grid">{report.summaries.map((s,i)=><div className="rh-card" key={i}>
        <strong>{i+1} · {book.history[i].name} {i===book.current?'· Current':i===book.reference?'· Reference':''}</strong>
        <span>{fmt(s.duration,2)} s · {s.valid}/{s.samples} valid</span>
        <span>Range {fmt(s.range)}° · {fmt(s.min)}° to {fmt(s.max)}°</span>
        <span>Peak {fmt(s.peakSpeed)} °/s · Mean L/R difference {fmt(s.meanAsymmetry)}°</span>
        <span>Horizontal COM path {fmt(s.swayMm)} mm</span>
        {tab==='History'&&i!==book.reference&&i!==book.current&&<Button disabled={locked} onClick={()=>run({...book,
          reference:book.reference-Number(i<book.reference),current:book.current-Number(i<book.current),history:book.history.filter((_,k)=>k!==i)})}>Remove recording {i+1}</Button>}
        {tab==='History'&&<Button disabled={locked||i===book.current} onClick={()=>run({...book,current:i,reference:i===book.reference?book.current:book.reference})}>Review {i+1}</Button>}
      </div>)}</div>
    </>}
    {tab==='Balance'&&<>
      <div className="rh-grid">{(Object.keys(plots) as (keyof typeof plots)[]).map(metric=><Plot key={metric} frames={report.frames} tick={tick} metric={metric}/>)}</div>
      <small>COM is the estimated center of mass. Horizontal travel includes intentional movement. Plate Y is a synchronized instrument channel, simulated in the example.</small>
    </>}
    {tab==='Exercise'&&<>
      <div className="rh-row"><strong>{dirty?'Unapplied edits':book.graph.nodes[f.node].kind}</strong>
        <span>{f.cue??f.feedback}{f.remaining!=null?' · '+fmt(f.remaining,2)+' s':''} · {f.reps} reps · target {fmt(f.target)}° · actual {fmt(f.angle)}°</span></div>
      <div className="rh-graph"><GraphCanvas label="Exercise sequence" view={projection(draft.nodes)} moveLimit={6000} selected={String(selected+1)}
        disabled={busy} highlighted={dirty?[]:[String(f.node+1)]} onSelect={id=>select(Math.max(0,Number(id)-1))}
        onMove={(id,x,y)=>patch(+id-1,{x:Math.max(0,Math.min(x,6000)),y:Math.max(0,Math.min(y,6000))})}/></div>
      <div className="rh-row">{(['Repeat','Rest','Show'] as const).map(kind=><Button key={kind} disabled={busy||draft.nodes.length>=32} onClick={()=>{
        const nodes=draft.nodes.slice(),i=Math.max(2,Math.min(selected+1,nodes.length-1));
        nodes.splice(i,0,{kind,x:0,y:0,...(kind==='Repeat'?{count:1,target:draft.max}:{seconds:1})});changeNodes(nodes,i);
      }}>Insert {kind}</Button>)}
      <Button disabled={busy||selected<2||selected===draft.nodes.length-1} onClick={()=>changeNodes(draft.nodes.filter((_,i)=>i!==selected),selected-1)}>Remove step</Button></div>
      <small>Insert after selection. The graph follows the numbered links. Calibration captures the starting angle. A rep must reach the target and return. Limits stop replay scoring. Feedback below uses the applied graph.</small>
      <div className="rh-grid"><Comparison frames={report.frames} tick={tick} joint={book.joint} side={side}/>
        <Plot frames={report.frames} tick={tick} metric="angle"/></div>
      <strong>Session result · {report.outcome} · {report.repetitions} completed</strong>
    </>}
    {tab==='History'&&<><strong>Current notes · {current.name}</strong>
      {current.notes.length===0&&<small>No notes on this recording</small>}
      {current.notes.map((item,i)=><div key={i} className="rh-row">
        <Button onClick={()=>{play(false);seek(item.tick)}}>{fmt(report.frames[item.tick].us/1e6,2)} s · {item.text}</Button>
        <Button disabled={locked} onClick={()=>updateNotes(current.notes.filter((_,k)=>k!==i))}>Delete note</Button></div>)}</>}
  </ClinicalWorkspace>;
}
