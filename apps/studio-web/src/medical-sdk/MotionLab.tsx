import {useEffect,useRef,useState} from 'react';
import {Trace} from '../panels/TimeSeriesView';
import {invoke} from './host';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import {StudioButton as Button,StudioSelect as Select,StudioTextarea,StudioAlert} from '../ui';
import {camera,renderer,type Part} from '../graphs/inspectorView';
import {decodeSurfaces,present,type Surfaces} from '../panels/AnatomySurfaces';
import './MotionLab.css';

type Points=Record<string,number[]>;
type Config={floorY?:number;confidence?:number;smoothing?:number;scale?:number;massKg?:number;origin?:number[];source?:string;maxGapMs?:number};
type Session={version:1;virtual?:boolean;settings:Config;streams:unknown[]};
type Sample={us:number;joints:Points;skin?:Points;angles:Record<string,number>;lost?:string[];limited?:string[];
  confidence:Record<string,number>;center?:number[];supportN?:number;'contact.L'?:boolean;'contact.R'?:boolean;
  signals:Record<string,{unit:string;value?:number;quality:string}>;
  segments?:{id:string;lengthM:number;massKg:number;axis:number[]}[]};
type Report={session:Session;frames:Sample[];streams:{id:string;kind:string;offsetUs:number;residualUs:number;
  synchronized:boolean;missing:number;samples:number}[]};
const fixed=(v:number|undefined,d=1)=>v==null?'—':v.toFixed(d);
const links=['shoulder.L elbow.L wrist.L','shoulder.R elbow.R wrist.R','hip.L knee.L ankle.L',
  'hip.R knee.R ankle.R','hip.L shoulder.L shoulder.R hip.R hip.L'];
const inputKinds=['camera','body','vr'];
const tone=[.73,.42,.29];
function Mirror({meshes,report,index,reference,flip,joint,showTrack}:{meshes:Surfaces;report:Report;index:number;
  reference?:Sample;flip:boolean;joint:string;showTrack:boolean}){
  const canvas=useRef<HTMLCanvasElement>(null),gpu=useRef<ReturnType<typeof renderer>|null>(null);
  const [error,fail]=useState(''),[yaw,turn]=useState(0),[pitch,tilt]=useState(0),[zoom,magnify]=useState(1);
  const [pan,move]=useState([0,0]);
  const sample=report.frames[index];
  const cam=camera([{min:[-.62,0,-.1],max:[.62,1.8,.1]} as Part],yaw,pitch,zoom*1.12);
  cam.center[0]+=pan[0];cam.center[1]+=pan[1];
  const project=(p:number[])=>{const [x,y]=cam.project(p);return [50*(1+x),50*(1-y)]};
  useEffect(()=>{
    try{gpu.current=renderer(canvas.current!)}catch(e){fail(String(e))}
    return ()=>gpu.current?.dispose();
  },[]);
  useEffect(()=>{
    if(!gpu.current)return;
    const parts:Part[]=Object.entries(sample.skin??{}).map(([node,world])=>({node,world,alpha:1,
      triangles:[],caps:[],contour:[],color:tone,min:[0,0,0],max:[1,1,1],size:[1,1,1],area:0,volume:null,closed:false}));
    const frame=present({parts,marks:[],planes:[]},parts.map(p=>({id:p.node,layer:'skin'})),meshes,'body',false,tone,0);
    gpu.current.draw(frame,cam,{fill:true});
  },[meshes,sample,yaw,pitch,zoom,pan]);
  const marker=(p:number[]|undefined,color:string,r:number,key:string)=>{
    if(!p)return null;
    const [cx,cy]=project(p);
    return <circle key={key} cx={cx} cy={cy} r={r} fill={color}/>;
  };
  const line=(path:(number[]|undefined)[])=>path.map((p,i)=>p?
    (i&&path[i-1]?'L':'M')+project(p).join(','):'').join(' ');
  return <>
    <div className="ml-viewport" onPointerDown={e=>e.currentTarget.setPointerCapture(e.pointerId)}
      onPointerMove={e=>{if(!e.currentTarget.hasPointerCapture(e.pointerId))return;
        if(e.shiftKey)move(([x,y])=>[x-e.movementX*.003,y+e.movementY*.003]);
        else {turn(v=>v+e.movementX*.012);tilt(v=>Math.max(-1.5,Math.min(1.5,v+e.movementY*.012)))}}}>
      <div style={{transform:flip?'scaleX(-1)':'none'}}>
        <canvas width={800} height={800} ref={canvas} aria-label="Body mirror"/>
        <svg viewBox="0 0 100 100" aria-label="Joint positions">
          {reference&&links.map(path=><path key={path} d={line(path.split(' ').map(id=>reference.joints[id]))}
            stroke="#95b7ff" strokeWidth=".6" fill="none" strokeDasharray="1 .5"/>)}
          {showTrack&&<path d={line(report.frames.slice(0,index+1).map(f=>f.joints[joint]))} stroke="#60dbc8" strokeWidth=".46" fill="none"/>}
          {Object.entries(sample.joints).map(([id,p])=>marker(p,id===joint?'#fff':'#60dbc8',id===joint?.9:.42,id))}
          {marker(sample.center,'#ffbc61',.84,'COM')}
        </svg>
      </div>
      <span>{flip?'L':'R'}</span><span>{flip?'R':'L'}</span>
    </div>
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    <div className="ml-row"><label>Zoom<input type="range" aria-label="Zoom" min=".4" max="2.5" step=".05" value={zoom} onChange={e=>magnify(e.target.valueAsNumber)}/></label>
      <Button onClick={()=>{turn(0);tilt(0);magnify(1);move([0,0])}}>Reset view</Button></div>
    <small>Drag to orbit · Shift + drag to pan · Orange = estimated center of mass</small>
    <small>BodyParts3D © The Database Center for Life Science · CC BY 4.0</small>
  </>;
}

export function MotionLab({projectPath,active}:{projectPath:string;active:boolean}){
  const [report,setReport]=useState<Report>(),[index,seek]=useState(0),[playing,play]=useState(false);
  const [error,fail]=useState(''),[busy,wait]=useState(false),[mirror,flip]=useState(false);
  const [joint,select]=useState('wrist.L'),[track,show]=useState(true),[reference,pin]=useState<Sample>();
  const [tab,open]=useState('Tracking'),[text,edit]=useState(''),[draft,configure]=useState<Config>({});
  const [channel,choose]=useState('demo-plate.y');
  const [past,undo]=useState<Session[]>([]),[future,redo]=useState<Session[]>([]);
  const surfaces=useRef<Surfaces>(new Map()),lock=useRef(false);
  const [latency,measure]=useState(0);
  const current=report?.frames[index];
  async function run(session?:Session,action:'open'|'edit'|'undo'|'redo'='open'){
    if(lock.current)return;
    lock.current=true;wait(true);play(false);fail('');
    const call=async(params:Record<string,unknown>)=>(await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,params})).result;
    try{
      if(!surfaces.current.size)surfaces.current=decodeSurfaces((await call({surfaces:true}) as {binary:string}).binary);
      const start=performance.now();
      const next=await call({motion:{session}}) as Report;
      if(!next?.frames?.length)throw Error('This plugin does not support motion sessions.');
      measure(performance.now()-start);
      if(action==='open'){undo([]);redo([]);pin(undefined);seek(0);edit('')}
      else if(report){
        undo(action==='undo'?past.slice(0,-1):[...past.slice(-7),report.session]);
        redo(action==='undo'?[...future,report.session]:action==='redo'?future.slice(0,-1):[]);
        seek(Math.min(index,next.frames.length-1));
      }
      setReport(next);configure(next.session.settings);
    }catch(e){fail(String(e))}finally{wait(false);lock.current=false}
  }
  useEffect(()=>{void run()},[]);
  useEffect(()=>{if(!active)play(false)},[active]);
  useEffect(()=>{
    if(!playing||!active||!report)return;
    const frames=report.frames,start=performance.now(),first=frames[index].us;
    let cursor=index,handle=0;
    function tick(now:number){
      const us=first+(now-start)*1000;
      while(cursor+1<frames.length&&frames[cursor+1].us<=us)++cursor;
      seek(cursor);
      if(cursor===frames.length-1)play(false);else handle=requestAnimationFrame(tick);
    }
    handle=requestAnimationFrame(tick);
    return ()=>cancelAnimationFrame(handle);
  },[playing,active,report]);
  const range=(key:'scale'|'smoothing'|'massKg'|'confidence'|'maxGapMs'|'floorY',title:string,def:number,min:number,max:number,step:number)=>
    <label>{title} · {draft[key]??def}<input type="range" aria-label={title} value={draft[key]??def}
      min={min} max={max} step={step} onChange={e=>configure({...draft,[key]:e.target.valueAsNumber})}/></label>;
  function calibrate(){
    const l=current?.joints['hip.L'],r=current?.joints['hip.R'];
    if(!l||!r||!report)return;
    const cfg=report.session.settings;
    const origin=l.map((x,i)=>((x+r[i])/2-[0,.89,-.02][i])/(cfg.scale??1)+(cfg.origin?.[i]??0));
    configure({...draft,origin});
  }
  const sources=report?.streams.filter(s=>inputKinds.includes(s.kind))??[];
  const ids=Object.keys(current?.signals??{});
  const signal=ids.includes(channel)?channel:ids[0];
  const load=()=>{try{const doc=JSON.parse(text);if(!doc?.streams)throw Error('Expected session streams');void run(doc)}catch(e){fail(String(e))}};
  const inspector=<>
    <div className="ml-tabs">{['Tracking','Kinetics','Sensors','Session'].map(t=><Button key={t} size="sm" aria-pressed={t===tab} onClick={()=>open(t)}>{t}</Button>)}</div>
    {tab==='Tracking'&&<>
      {!!sources.length&&<label>Pose source<Select value={draft.source} onChange={e=>configure({...draft,source:e.target.value})}>
        {sources.map(s=><option key={s.id}>{s.id}</option>)}</Select></label>}
      {range('confidence','Min confidence',.6,0,1,.01)}
      {range('smoothing','New sample weight',.65,.01,1,.01)}
      {range('scale','Scale',1,.05,4,.01)}
      {range('massKg','Model mass · kg',70,1,250,1)}
      {range('floorY','Floor height · m',0,-2,2,.01)}
      {range('maxGapMs','Max gap · ms',150,1,2000,1)}
      <Button disabled={!current?.joints['hip.L']||!current.joints['hip.R']} onClick={calibrate}>Center on hips</Button>
      <small>Origin · {(draft.origin??[0,0,0]).map(x=>fixed(x,2)).join(' / ')} m</small>
      <Button variant="primary" disabled={!report||busy} onClick={()=>report&&run({...report.session,settings:draft},'edit')}>Apply calibration</Button>
      <div className="ml-row"><Button disabled={!past.length||busy} onClick={()=>run(past.at(-1),'undo')}>Undo</Button>
        <Button disabled={!future.length||busy} onClick={()=>run(future.at(-1),'redo')}>Redo</Button></div>
    </>}
    {tab==='Kinetics'&&current&&<>
      <strong>Segment estimates</strong>
      {Object.entries(current.angles??{}).map(([id,v])=><div key={id}>{id} · {fixed(v)}° {current.limited?.includes(id)?' · IK limited':''}</div>)}
      <div>Center · {current.center?.map(x=>fixed(x,3)).join(' / ')??'—'} m</div>
      <div>Floor proximity · {['L','R'].map(side=>{const v=current[side==='L'?'contact.L':'contact.R'];return side+' '+(v==null?'—':v?'yes':'no')}).join(' · ')}</div>
      <div>Plate Y · {fixed(current.supportN)} N</div>
      {current.segments?.map(s=><small key={s.id}>{s.id} · {fixed(s.lengthM,3)} m · {fixed(s.massKg)} kg<br/>Axis {s.axis.map(x=>fixed(x,2)).join(' / ')}</small>)}
    </>}
    {tab==='Sensors'&&<>
      <strong>Clock correction</strong>
      {report?.streams.map(s=><div key={s.id}>{s.id} · {fixed(s.offsetUs/1000,2)} ms<br/>
        <small>{s.samples} samples · {s.missing} missing · residual {fixed(s.residualUs/1000,2)} ms {s.synchronized?'':' · unsynchronized'}</small></div>)}
      <strong>Channels</strong>
      {Object.entries(current?.signals??{}).map(([id,v])=><div key={id}>{id} · {fixed(v.value,3)} {v.unit} <small>{v.quality}</small></div>)}
    </>}
    {tab==='Session'&&<>
      <small>Local JSON · Only use de-identified recordings. Export includes raw measurements.</small>
      <StudioTextarea aria-label="Session JSON" rows={7} value={text} onChange={e=>edit(e.target.value)}/>
      <label>Import JSON file<input type="file" accept=".json,application/json" onChange={async e=>{
        const file=e.target.files?.[0];if(!file)return;
        if(file.size>4194304){fail('Session exceeds 4 MiB');return}
        try{edit(await file.text())}catch(e){fail(String(e))}
      }}/></label>
      <Button disabled={!text||busy} onClick={load}>Open recording</Button>
      <Button disabled={!report||!text||busy} onClick={()=>{
        try{
          const data=JSON.parse(text);if(!report||!Array.isArray(data.streams))throw Error('Expected session streams');
          void run({...report.session,virtual:false,streams:[...report.session.streams,...data.streams]},'edit');
        }catch(e){fail(String(e))}
      }}>Merge streams</Button>
      <Button disabled={!report||busy} onClick={()=>edit(JSON.stringify(report?.session))}>Export recording</Button>
      <Button disabled={busy} onClick={()=>run()}>Virtual sources</Button>
      <small>Analysis round trip · {fixed(latency)} ms</small>
    </>}
  </>;
  return <ClinicalWorkspace title="Motion Lab" className="motion-lab" source={report?.session.virtual?'Virtual recording':'Recording'}
    inspector={inspector} inspectorLabel="Inspector" notice={error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    timeline={report&&current&&<>
      <Button disabled={busy||report.frames.length<2} onClick={()=>{if(!playing&&index===report.frames.length-1)seek(0);play(!playing)}}>{playing?'Pause':'Play'}</Button>
      <input type="range" aria-label="Motion time" min={0} max={report.frames.length-1} value={index} onChange={e=>{play(false);seek(e.target.valueAsNumber)}}/>
      <span>{fixed((current.us-report.frames[0].us)/1e6,2)} s · {index+1}/{report.frames.length}</span></>}>
    {busy&&<small role="status">Analyzing recording…</small>}
    {current&&report&&<>
      <div className="ml-row">
        <Button aria-pressed={mirror} onClick={()=>flip(!mirror)}>Mirror</Button>
        <Button aria-pressed={track} onClick={()=>show(!track)}>Trail</Button>
        <Button aria-pressed={!!reference} onClick={()=>pin(reference?undefined:current)}>{reference?'Clear reference':'Pin reference'}</Button>
        <Select aria-label="Tracked joint" value={joint} onChange={e=>select(e.target.value)}>
          {Array.from(new Set(['wrist.L','wrist.R',...report.frames.flatMap(f=>Object.keys(f.confidence))])).map(id=><option key={id}>{id}</option>)}
        </Select>
      </div>
      <div className="ml-row"><strong>{joint} · {current.joints[joint]?fixed(current.confidence[joint]*100,0)+'%':'Signal lost'}</strong>
        {!!current.lost?.length&&<span className="ml-warn">Missing chain · {current.lost.join(', ')}</span>}
        {reference&&<small>Reference · {fixed((reference.us-report.frames[0].us)/1e6,2)} s</small>}</div>
      <div className="ml-analysis"><div className="medical-fields">
      {sources.length>0?<Mirror meshes={surfaces.current} report={report} index={index} reference={reference} flip={mirror} joint={joint} showTrack={track}/>:
        <StudioAlert title="Signals only">Open Sensors to inspect these channels.</StudioAlert>}
      </div>
      {signal&&<div className="medical-fields ml-signals"><label>Signal<Select aria-label="Signal" value={signal} onChange={e=>choose(e.target.value)}>
        {ids.map(id=><option key={id}>{id}</option>)}</Select></label>
        <Trace times={report.frames.map(f=>f.us)} cursor={index} channel={{id:signal,source:signal.split('.')[0],
          unit:current.signals[signal].unit,readings:report.frames.map(f=>{
            const v=f.signals[signal];return v?.value==null?null:{raw:String(Math.round(v.value*65536)),recorded:v.quality==='recorded'}
          })}}/>
        <small>Aligned to session time · {report.frames.length} frames</small>
        <small>Teaching model · Segment masses and floor proximity are estimates. No joint loads inferred.</small>
      </div>}
      </div>
    </>}
  </ClinicalWorkspace>;
}
