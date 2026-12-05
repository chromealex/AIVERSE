import {useEffect,useRef,useState} from 'react';
import {StudioAlert,StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioTextarea as Text} from '../ui';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import {invoke} from './host';
import './HospitalLab.css';

type Room={id:string;name:string;x:number;z:number;floor:number;clearance:number};
type Edge={id:string;kind:string;from:string;to:string;closed:boolean;width:number;depth?:number};
type Layout={name:string;rooms:Room[];edges:Edge[];resources:{id:string;room:string;kind:string;start:number;end:number}[]};
type Journey={from:string;to:string;mode:string};
type Camera={width:number;height:number;eye:number[];target:number[];fov:number;variation:number;floor:number;occluders:{min:number[];max:number[]}[]};
type Document={version:1;layout:Layout;journey:Journey;flow:{seed:number;count:number;horizon:number;interval:number;peakStart:number;peakEnd:number;service:number;evacuate:number};camera:Camera};
type Route={reachable:boolean;reason:string;ticks:number;legs:{edge:string;from:string;to:string;ticks:number}[];excluded:{edge:string;reason:string}[]};
type Flow={admitted:number;finished:number;evacuated:number;blocked:number;maxQueue:number;peak:number;free:number;held:number;capacity:number;
  tracks:number[][];series:number[][];rooms:{personTicks:number}[];resources:{id:string;busyTicks:number;held:boolean}[]};
type Lab={streams:{seed:number;input:string}[];layouts:{name:string;layout:Layout;meanWait:number|null;meanFinished:number;meanBlocked:number;p95Queue:number;personTicks:number[]}[]};
type Capture={metadata:{tick:number;images:{width:number;height:number}[];annotations:{id:number;keypoints:number[];bbox:number[]}[]};files:Record<string,string>};
type Reply={document:Document;route:Route;flow?:Flow;lab?:Lab};
const tabs=['Routes','Flow','Simulation Lab','Synthetic','Files'];
const save=(name:string,value:unknown)=>{
  const a=document.createElement('a'),url=URL.createObjectURL(new Blob([JSON.stringify(value,null,2)],{type:'application/json'}));
  a.href=url;a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(url),30000);
};
function FloorPlan({layout,floor,route,heat,tracks,tick}:{layout:Layout;floor:number;route?:Route;heat?:number[];tracks?:number[][];tick:number}){
  const rooms=layout.rooms.filter(r=>r.floor===floor);
  if(!rooms.length)return <small>No rooms on this floor</small>;
  const peak=Math.max(1,...(heat??[]));
  const ox=Math.min(...rooms.map(r=>r.x)),oz=Math.min(...rooms.map(r=>r.z));
  const x=(r:Room)=>100+190*(r.x-ox),y=(r:Room)=>66+126*(r.z-oz);
  const steps=new Set(route?.legs.map(l=>l.edge)),ids=new Set(route?.legs.flatMap(l=>[l.from,l.to]));
  return <svg className="hs-map" role="img" aria-label="Floor plan" viewBox={'0 0 '+(Math.max(...rooms.map(x))+100)+' '+(Math.max(...rooms.map(y))+66)}>
    {rooms.map(r=>{
      const used=ids.has(r.id),value=heat?.[layout.rooms.indexOf(r)];
      const features=layout.edges.filter(e=>e.kind!=='door'&&(e.from===r.id||e.to===r.id));
      return <g key={r.id} transform={'translate('+x(r)+' '+y(r)+')'}>
        <rect x="-75" y="-44" width="150" height="88" rx="9" fill={used?'var(--au-active)':'var(--au-panel-raised)'} stroke={used?'var(--au-accent)':'var(--au-line)'} strokeWidth="1.5"/>
        {value!=null&&<rect x="-74" y="-43" width="148" height="86" rx="8" fill="var(--au-accent)" opacity={.04+.38*value/peak}/>}
        <text textAnchor="middle" y="-8" fontSize="14" fontWeight="600" fill="var(--au-text)">{r.name.slice(0,18)}</text>
        <text textAnchor="middle" y="15" fontSize="12" fill={used?'var(--au-accent)':'var(--au-text-muted)'}>{value!=null?value+' person·s':features.length?features.map(e=>e.kind+(e.closed?' ×':' ↕')).join(' '):r.clearance+' cm clear'}</text>
        <title>{r.name} · {r.id}</title>
      </g>;
    })}
    {layout.edges.map(e=>{
      const a=rooms.find(r=>r.id===e.from),b=rooms.find(r=>r.id===e.to);
      if(!a||!b)return null;
      const dx=Math.sign(x(b)-x(a))*75,dy=Math.sign(y(b)-y(a))*44;
      return <g key={e.id}><path d={'M'+(x(a)+dx)+' '+(y(a)+dy)+' L'+(x(b)-dx)+' '+(y(b)-dy)}
        stroke={e.closed?'var(--au-danger)':steps.has(e.id)?'var(--au-accent)':'var(--au-line)'} strokeWidth={steps.has(e.id)?4:2} strokeDasharray={e.closed?'4 4':undefined}/>
        {e.closed&&<text x={(x(a)+x(b))/2} y={(y(a)+y(b))/2+5} textAnchor="middle" fill="var(--au-danger)">×</text>}</g>;
    })}
    {tracks?.filter(p=>p[1]===tick&&Math.floor(p[3]/350)===floor).map(p=><circle key={p[0]} r="4.5"
      cx={100+190*(p[2]/400-.5-ox)} cy={66+126*(p[4]/400-.5-oz)} fill="var(--au-warning)" stroke="var(--au-canvas)">
      <title>Visitor {p[0]}</title></circle>)}
  </svg>;
}
function Plot({flow,tick}:{flow:Flow;tick:number}){
  const x=(i:number)=>10+620*i/(flow.series.length-1),peak=Math.max(flow.peak,1);
  return <div className="hs-card medical-fields"><strong>Occupancy and waiting queue</strong>
    <svg viewBox="0 0 640 146" aria-label="Occupancy series">
      {[0,.5,1].map(f=><path key={f} d={'M10 '+(136-f*126)+'H630'} stroke="var(--au-line)"/>)}
      {[1,2].map(k=><polyline key={k} fill="none" stroke={k===1?'var(--au-accent)':'var(--au-warning)'} strokeWidth="2"
        points={flow.series.map(a=>x(a[0])+','+(136-126*a[k]/peak)).join(' ')}/>)}
      <path d={'M'+x(tick)+' 6V140'} stroke="var(--au-text)"/>
    </svg>
    <div className="hs-row"><strong>{flow.series[tick][1]} present</strong><span className="hs-wait">{flow.series[tick][2]} waiting</span>
      <span>{flow.series[tick][3]} travelling</span><span>{flow.series[tick][4]} in service</span></div>
  </div>;
}
function CaptureView({frame}:{frame:Capture}){
  const [layer,show]=useState('rgb.png'),[labels,overlay]=useState(true);
  const m=frame.metadata,{width,height}=m.images[0];
  return <>
    <div className="hs-row">{['rgb.png','normals.png','ids.png','mask.png'].map(n=><Button key={n} aria-pressed={layer===n} onClick={()=>show(n)}>{n}</Button>)}
      <Button aria-pressed={labels} onClick={()=>overlay(!labels)}>Landmarks</Button></div>
    <svg className="hs-map" viewBox={'0 0 '+width+' '+height} aria-label="Synchronized frame">
      <image width={width} height={height} href={'data:image/png;base64,'+frame.files[layer]}/>
      {labels&&m.annotations.map(a=><g key={a.id}>
        <rect x={a.bbox[0]} y={a.bbox[1]} width={a.bbox[2]} height={a.bbox[3]} fill="none" stroke="var(--au-accent)" strokeWidth=".65"/>
        {a.keypoints.map((v,i,k)=>i%3===0&&k[i+2]===2?<circle key={i} cx={v} cy={k[i+1]} r="1" fill="var(--au-warning)"/>:null)}
      </g>)}
    </svg>
    <strong>Tick {m.tick} · {width} × {height} · {m.annotations.length} visible</strong>
    <small>VIVID reference figures · masks contain numeric class values 0–4. Depth is measured in metres along the camera axis.</small>
    <div className="hs-row">{Object.entries(frame.files).map(([name,bytes])=><a key={name} download={name}
      href={'data:application/octet-stream;base64,'+bytes}>{name}</a>)}</div>
    <div className="hs-row"><Button onClick={()=>save('coco.json',m)}>Save COCO</Button>
      <Button onClick={()=>save('frame-'+m.tick+'.json',frame)}>Save all channels</Button></div>
  </>;
}
export function HospitalLab({projectPath}:{projectPath:string}){
  const [data,report]=useState<Reply>(),[tab,open]=useState('Routes'),[busy,lock]=useState(false),[error,fail]=useState('');
  const [past,back]=useState<Document[]>([]),[future,forward]=useState<Document[]>([]),[raw,write]=useState('');
  const [floor,level]=useState(0),[edge,select]=useState(0),[tick,seek]=useState(6),[repeats,repeat]=useState(2);
  const [index,choose]=useState(0),[frame,capture]=useState<Capture>(),[draft,edit]=useState<Document>();
  const guard=useRef(false);
  async function run(action:string,document?:Document,history='edit'){
    if(guard.current)return;
    guard.current=true;lock(true);fail('');
    try{
      const result=(await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,
        params:{hospital:{action,document,tick:action==='flow'?document?.flow.horizon:Math.min(tick,document?.flow?.horizon??tick),repeats}}})).result;
      if(action==='capture'){
        const shot=result as Capture;
        if(!shot.files?.['rgb.png'])throw Error('Missing capture channels');
        capture(shot);return;
      }
      const next=result as Reply;
      if(!next?.document?.layout||!next.route)throw Error('Medical SDK 1.5 required');
      if(data&&JSON.stringify(next.document)!==JSON.stringify(data.document)){
        back(history==='undo'?past.slice(0,-1):[...past.slice(-9),data.document]);
        forward(history==='undo'?[...future,data.document]:history==='redo'?future.slice(0,-1):[]);
        capture(undefined);
      }
      report(next);edit(next.document);choose(0);seek(Math.min(tick,next.document.flow.horizon));
      select(Math.max(0,Math.min(edge,next.document.layout.edges.length-1)));
      if(!next.document.layout.rooms.some(r=>r.floor===floor))level(next.document.layout.rooms[0].floor);
      if(tab==='Files')write(JSON.stringify(next.document,null,2));
    }catch(e){fail(String(e))}finally{guard.current=false;lock(false)}
  }
  useEffect(()=>{void run('route')},[]);
  if(!data||!draft)return <div className="hospital-lab">{error||'Loading hospital…'}</div>;
  const doc=data.document,{route,flow,lab}=data,plan=doc.layout,link=plan.edges[edge],choice=lab?.layouts[index];
  const viewing=tab==='Simulation Lab'&&choice?choice.layout:plan;
  const floors=[...new Set(viewing.rooms.map(r=>r.floor))].sort((a,b)=>a-b);
  const options=plan.rooms.map(r=><option key={r.id} value={r.id}>{r.name} · L{r.floor+1}</option>);
  const change=(patch:Partial<Journey>)=>run('route',{...doc,journey:{...doc.journey,...patch}});
  const modify=(patch:Partial<Edge>)=>run('route',{...doc,layout:{...plan,edges:plan.edges.map((e,i)=>i===edge?{...e,...patch}:e)}});
  const update=(patch:Partial<Camera>)=>{capture(undefined);edit({...draft,camera:{...draft.camera,...patch}})};
  const fields={seed:'Seed',count:'Generated arrivals',horizon:'Duration · s',interval:'Arrival interval · s',peakStart:'Peak starts',peakEnd:'Peak ends',service:'Service · s',evacuate:'Evacuation · −1 off'};
  const inspector=<fieldset className="medical-fields" disabled={busy}>
    <div className="hs-row">{tabs.map(t=><Button key={t} aria-pressed={t===tab} onClick={()=>{
      open(t);fail('');edit(doc);if(t==='Files')write(JSON.stringify(doc,null,2));if(t==='Synthetic')capture(undefined);
    }}>{t}</Button>)}</div>
    {tab==='Routes'&&<>
      {(['from','to'] as const).map(k=><label key={k}>{k==='from'?'Start':'Destination'}<Select value={doc.journey[k]} onChange={e=>change({[k]:e.target.value})}>{options}</Select></label>)}
      <label>Mobility<Select value={doc.journey.mode} onChange={e=>change({mode:e.target.value})}>
        <option value="walk">Walking</option><option value="wheelchair">Wheelchair</option><option value="stretcher">Stretcher</option></Select></label>
      {link&&<><label>Connection<Select value={edge} onChange={e=>select(+e.target.value)}>
        {plan.edges.map((item,i)=><option value={i} key={item.id}>{item.id}</option>)}</Select></label>
        <Button onClick={()=>modify({closed:!link.closed})}>{link.closed?'Reopen connection':'Close connection'}</Button>
        <label>Width · {link.width} cm<Input type="number" min="1" max="400" key={link.id+link.width} defaultValue={link.width}
          onBlur={e=>{if(+e.target.value!==link.width)void modify({width:+e.target.value})}}/></label>
        {link.kind==='lift'&&<label>Cabin depth · cm<Input type="number" min="1" max="400" key={link.id+'depth'+link.depth} defaultValue={link.depth}
          onBlur={e=>{if(+e.target.value!==link.depth)void modify({depth:+e.target.value})}}/></label>}</>}
    </>}
    {(tab==='Flow'||tab==='Simulation Lab')&&<>
      <div className="hs-grid">{Object.entries(fields).map(([name,title])=>{
        const k=name as keyof typeof fields;
        return <label key={name}>{title}<Input type="number" value={draft.flow[k]} onChange={e=>edit({...draft,flow:{...draft.flow,[k]:+e.target.value}})}/></label>;
      })}</div>
      {tab==='Simulation Lab'&&<label>Paired runs<Input type="number" min="1" max="12" value={repeats} onChange={e=>repeat(+e.target.value)}/></label>}
      {tab==='Flow'?<Button onClick={()=>run('flow',draft)}>Run flow</Button>:<Button onClick={()=>run('compare',draft)}>Compare layouts</Button>}
      <small>Files edits rooms, shifts, appointments, resources and custom layout sets. Changes apply when you run the experiment.</small>
    </>}
    {tab==='Synthetic'&&<>
      <label>Capture tick<Input type="number" min="0" max={doc.flow.horizon} value={tick} onChange={e=>{seek(Math.max(0,Math.min(doc.flow.horizon,+e.target.value)));capture(undefined)}}/></label>
      <label>Floor<Select value={draft.camera.floor} onChange={e=>update({floor:+e.target.value})}>{floors.map(f=><option key={f} value={f}>Level {f+1}</option>)}</Select></label>
      {(['eye','target'] as const).map(k=><div key={k} className="medical-fields"><strong>{k==='eye'?'Camera':'Target'} · m</strong>
        <div className="medical-vector">{draft.camera[k].map((v,i)=><label key={i}>{'XYZ'[i]}<Input type="number" step=".1" value={v}
          onChange={e=>update({[k]:draft.camera[k].map((x,j)=>i===j?+e.target.value:x)})}/></label>)}</div></div>)}
      <label>Vertical FOV · °<Input type="number" value={draft.camera.fov} onChange={e=>update({fov:+e.target.value})}/></label>
      <label>Appearance and light seed<Input type="number" value={draft.camera.variation} onChange={e=>update({variation:+e.target.value})}/></label>
      <Button onClick={()=>update({occluders:draft.camera.occluders?.length?[]:[{min:[4,0,3],max:[6.3,1.65,3.12]}]})}>{draft.camera.occluders?.length?'Remove screens':'Add screen'}</Button>
      <Button onClick={()=>run('capture',draft)}>Capture frame</Button>
      <Button onClick={()=>run('route',draft)}>Save camera to plan</Button>
    </>}
    {tab==='Files'&&<>
      <Button onClick={()=>save('hospital.json',doc)}>Save plan</Button>
      <label>Load local plan<Input type="file" accept=".json" onChange={async e=>{
        const f=e.target.files?.[0];if(f&&f.size<=2000000)write(await f.text());else fail('Maximum 2 MB');
      }}/></label>
      <Button onClick={()=>{try{void run('route',JSON.parse(raw))}catch(e){fail(String(e))}}}>Apply JSON</Button>
      <Button onClick={()=>run('route')}>Load example</Button>
      <small>Use synthetic inputs only. Applying a plan replaces the current configuration.</small>
    </>}
    <div className="hs-row"><Button disabled={!past.length} onClick={()=>run('route',past.at(-1),'undo')}>Undo</Button>
      <Button disabled={!future.length} onClick={()=>run('route',future.at(-1),'redo')}>Redo</Button></div>
  </fieldset>;
  return <ClinicalWorkspace title="Hospital Lab" className="hospital-lab" source={plan.name} inspectorLabel="controls" inspector={inspector}
    notice={busy?<small role="status">Calculating…</small>:error?<StudioAlert tone="danger">{error}</StudioAlert>:undefined}
    timeline={tab==='Flow'&&flow?<><span>Tick {tick}</span><Input aria-label="Flow tick" type="range" min="0" max={flow.series.length-1} value={tick} onChange={e=>seek(+e.target.value)}/></>:undefined}>
    {tab==='Files'?<label>Hospital plan · JSON<Text rows={25} value={raw} onChange={e=>write(e.target.value)}/></label>:
      tab==='Synthetic'?frame?<CaptureView frame={frame}/>:<div className="hs-card medical-fields"><strong>Capture a completed tick</strong>
        <span>Choose a camera and a tick to export aligned images, masks, tracks and COCO keypoints.</span></div>:<>
        <div className="hs-row">{floors.map(f=><Button key={f} aria-pressed={floor===f} onClick={()=>level(f)}>Level {f+1}</Button>)}
          {tab==='Routes'&&<strong>{route.reachable?route.ticks+' s · '+route.legs.length+' segments':'No accessible route'}</strong>}</div>
        {tab==='Flow'&&flow&&<Plot flow={flow} tick={tick}/>}
        <FloorPlan floor={floor} layout={viewing} tick={tick} tracks={tab==='Flow'?flow?.tracks:undefined} route={tab==='Routes'?route:undefined}
          heat={tab==='Flow'?flow?.rooms.map(r=>r.personTicks):tab==='Simulation Lab'?choice?.personTicks:undefined}/>
        {tab==='Routes'&&<>
          {route.reason&&<StudioAlert tone="danger">{route.reason}</StudioAlert>}
          <div className="hs-row">{route.legs.map(s=><span className="hs-card" key={s.edge}>{s.from} → {s.to} · {s.edge} · {s.ticks}s</span>)}</div>
          {route.excluded.map(e=><small key={e.edge}>{e.edge} · {e.reason}</small>)}
          <strong>Resources on level {floor+1}</strong>
          {plan.resources.filter(r=>plan.rooms.some(p=>p.floor===floor&&p.id===r.room)).map(r=><span key={r.id}>{r.id} · {r.room} · {r.start}–{r.end} s</span>)}
        </>}
        {tab==='Flow'&&(flow?<>
          <strong>End of run · {flow.admitted} admitted · {flow.finished} finished · {flow.evacuated} evacuated · {flow.blocked} blocked</strong>
          <span>Peak {flow.peak} · longest queue {flow.maxQueue} · {flow.free} free + {flow.held} held = {flow.capacity} units</span>
          <div className="hs-grid">{flow.resources.map(r=><span key={r.id} className="hs-card">{r.id} · {r.busyTicks} s busy</span>)}</div>
          <Button onClick={()=>save('flow.json',flow)}>Save flow report</Button></>:<small>Run flow to display queues, occupancy and resource usage.</small>)}
        {tab==='Simulation Lab'&&(lab?<>
          <div className="hs-row"><strong>{lab.layouts.length} layouts · {lab.streams.length} shared arrival streams</strong><Button onClick={()=>save('comparison.json',lab)}>Save comparison</Button></div>
          <small>Mean wait per admitted person · completed visits per run · 95th percentile of peak queue size</small>
          {lab.layouts.map((l,i)=><Button key={i} aria-pressed={i===index} onClick={()=>{choose(i);level(l.layout.rooms[0].floor)}}>
            {l.name} · {l.meanWait??'—'} s · {l.meanFinished} completed · P95 {l.p95Queue} · {l.meanBlocked} blocked</Button>)}
        </>:<small>Compare service locations on the same arrival schedule for each seed.</small>)}
      </>}
  </ClinicalWorkspace>;
}
