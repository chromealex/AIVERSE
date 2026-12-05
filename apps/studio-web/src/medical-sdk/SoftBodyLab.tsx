import {useEffect,useRef,useState} from 'react';
import {StudioAlert,StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioTextarea} from '../ui';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import {camera,renderer,type Part} from '../graphs/inspectorView';
import {invoke} from './host';
import './SoftBodyLab.css';

type Material={density:number;kPa:number;viscosity:number;recovery:number;ratio:number;axis:string};
type Doc={cells:number;pin:boolean;selfContact:boolean;depthMm:number;bulkKPa:number;lower:Material;upper:Material;
  hand:string;openDeg:number;closedDeg:number;zeroN:number;gain:number;limitN:number;disconnect:number;finger:[number,number|null][]};
type Frame={points:number[][];probe?:number[];us:number;contacts:number;selfContacts:number;volume:number;force:number;
  vibration:number;enabled:boolean;linked:boolean;reaction:number};
type Report={document:Doc;frames:Frame[];rest:number[][];tetrahedra:number;maxDriftPct:number;peakSpeed:number;
  peakN:number;minRatio:number;recording:string;gpuMaxMm?:number};
function surface(r:Report,f:Frame,layers:boolean){
  const parts:Part[]=[],m=r.document.cells+1,n=m-1;
  const part=(color:number[])=>{
    const p:Part={node:String(parts.length),triangles:[],caps:[],contour:[],color,alpha:1,
      min:[-.04,0,-.04],max:[.04,.14,.04],size:[.08,.14,.08],area:0,volume:null,closed:false};
    parts.push(p);return p;
  };
  const bins=layers?[part([.15,.48,.64]),part([.9,.48,.36])]:
    Array.from({length:16},(_,i)=>part([.1+i*.058,.73-i*.022,.76-i*.04]));
  const displacement=f.points.map((p,i)=>Math.hypot(...p.map((x,j)=>x-r.rest[i][j]))*1000);
  for(const [x,y,z] of [[1,m,m*m],[m,m*m,1],[m*m,1,m]])for(const side of [0,n]){
    for(let u=0;u<n;u++)for(let v=0;v<n;v++){
      const a=u*x+v*y+side*z,b=a+x,c=a+y,d=b+y,ids=[a,b,c,d];
      const bin=layers?Number(ids.reduce((t,i)=>t+r.rest[i][1],0)>=.16):
        Math.min(15,Math.round(ids.reduce((t,i)=>t+displacement[i],0)*.375));
      const p=bins[bin];
      for(const i of side?[a,b,d,a,d,c]:[a,d,b,a,c,d])p.triangles.push(...f.points[i]);
      for(const i of [a,b,b,d,d,c,c,a])p.contour.push(...f.points[i]);
    }
  }
  if(f.probe){
    const probe=part([.65,.77,.92]),center=f.probe;
    const point=(i:number,j:number)=>{
      const a=i*Math.PI/16,b=j*Math.PI/16;
      return [Math.sin(a)*Math.cos(b),Math.cos(a),Math.sin(a)*Math.sin(b)].map((x,k)=>center[k]+x*.03);
    };
    for(let i=0;i<16;i++)for(let j=0;j<32;j++){
      const a=point(i,j),b=point(i+1,j),c=point(i,j+1),d=point(i+1,j+1);
      probe.triangles.push(...a,...c,...d,...a,...d,...b);
    }
  }
  return parts.filter(p=>p.triangles.length);
}
function Preview({r,f}:{r:Report;f:Frame}){
  const canvas=useRef<HTMLCanvasElement>(null),gpu=useRef<ReturnType<typeof renderer>|null>(null);
  const [yaw,turn]=useState(.6),[layers,show]=useState(false),[error,fail]=useState('');
  useEffect(()=>{
    try{gpu.current=renderer(canvas.current!)}catch(e){fail(String(e))}
    return ()=>gpu.current?.dispose();
  },[]);
  useEffect(()=>{
    const parts=surface(r,f,layers);
    gpu.current?.draw({parts,marks:[],planes:[]},camera(parts,yaw,-.35,1.05),{fill:true});
  },[r,f,yaw,layers]);
  return <div className="sb-view medical-fields">
    <div className="sb-row"><Button aria-pressed={layers} onClick={()=>show(!layers)}>{layers?'Show displacement':'Show layers'}</Button>
      {layers?'Blue · lower / Coral · upper':<span>0 mm <i/> 10+ mm</span>}<small>Drag to rotate</small></div>
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    <canvas aria-label="Deformed lattice and spherical probe" ref={canvas} width="760" height="760"
      onPointerDown={e=>e.currentTarget.setPointerCapture(e.pointerId)}
      onPointerMove={e=>{if(e.buttons)turn(y=>y+e.movementX*.012)}}/>
  </div>;
}
export function SoftBodyLab({projectPath,active}:{projectPath:string;active:boolean}){
  const [r,report]=useState<Report>(),[doc,set]=useState<Doc>(),[tab,select]=useState('Mesh'),[layer,choose]=useState<'lower'|'upper'>('upper');
  const [past,back]=useState<Doc[]>([]),[future,forward]=useState<Doc[]>([]),[raw,text]=useState('');
  const [busy,lock]=useState(false),[error,fail]=useState(''),[tick,seek]=useState(0),[playing,play]=useState(false);
  const [reference,hold]=useState<number[]>([]);
  async function run(document?:Doc,options:Record<string,unknown>={},action='apply'){
    if(busy)return;
    lock(true);fail('');play(false);
    try{
      const reply=await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,params:{softBody:{document,...options}}});
      const next=reply.result as Report;
      if(!next?.frames?.length)throw Error('No simulation samples');
      if(r){
        if(action==='undo'){back(past.slice(0,-1));forward([...future,r.document])}
        else if(action==='redo'||JSON.stringify(next.document)!==JSON.stringify(r.document)){
          back([...past.slice(-19),r.document]);forward(action==='redo'?future.slice(0,-1):[]);
        }
      }
      report(next);set(next.document);seek(next.document.finger.length?next.frames.findIndex(f=>f.reaction===next.peakN):50);
    }catch(e){fail(String(e))}finally{lock(false)}
  }
  useEffect(()=>{void run()},[]);
  useEffect(()=>{if(!active)play(false)},[active]);
  const end=(r?.frames.length??1)-1;
  useEffect(()=>{
    if(!playing)return;
    const start=performance.now(),first=tick===end?0:tick;
    let id=0;
    const advance=(now:number)=>{
      const i=Math.min(end,first+Math.floor((now-start)*.12));seek(i);
      if(i===end)play(false);else id=requestAnimationFrame(advance);
    };
    id=requestAnimationFrame(advance);return ()=>cancelAnimationFrame(id);
  },[playing,end]);
  if(!r||!doc)return <div className="soft-body-lab">{error||'Preparing lattice…'}</div>;
  const f=r.frames[Math.max(0,tick)],mat=doc[layer];
  const field=(label:string,v:number,change:(v:number)=>void)=><label>{label}<Input type="number" step="any"
    value={Number.isFinite(v)?v:''} onChange={e=>change(e.target.valueAsNumber)}/></label>;
  const edit=(label:string,key:'depthMm'|'bulkKPa'|'gain'|'zeroN'|'limitN'|'disconnect'|'openDeg'|'closedDeg')=>
    field(label,doc[key],v=>set({...doc,[key]:v}));
  const material=(label:string,key:Exclude<keyof Material,'axis'>)=>field(label,mat[key],v=>set({...doc,[layer]:{...mat,[key]:v}}));
  const high=Math.max(.01,r.peakN,...reference);
  const points=(data:number[])=>data.map((v,i)=>[5+590*i/Math.max(end,reference.length-1),90-80*v/high].join(',')).join(' ');
  const inspector=<fieldset disabled={busy} className="medical-fields">
    <div className="sb-row">{['Mesh','Material','Haptic','Rokoko','Record'].map(t=>
      <Button key={t} aria-pressed={t===tab} onClick={()=>select(t)}>{t}</Button>)}</div>
    {tab==='Mesh'&&<>
      <label>Resolution<Select value={doc.cells} onChange={e=>set({...doc,cells:+e.target.value})}>
        <option value="2">Coarse · 48 tetrahedra</option><option value="4">Fine · 384 tetrahedra</option></Select></label>
      {edit('Probe depth · mm','depthMm')}{edit('Bulk modulus · kPa','bulkKPa')}
      {(['pin','selfContact'] as const).map(k=><Button key={k} aria-pressed={doc[k]} onClick={()=>set({...doc,[k]:!doc[k]})}>
        {k==='pin'?'Fixed base':'Self-contact'} · {doc[k]?'On':'Off'}</Button>)}
    </>}
    {tab==='Material'&&<>
      <label>Layer<Select value={layer} onChange={e=>choose(e.target.value==='upper'?'upper':'lower')}>
        <option value="upper">Upper</option><option value="lower">Lower</option></Select></label>
      {material('Density · kg/m³','density')}{material('Elastic modulus · kPa','kPa')}{material('Viscous damping · 1/s','viscosity')}
      {material('Recovery · 1/s²','recovery')}{material('Fiber stiffness ratio','ratio')}
      <label>Fiber axis<Select value={mat.axis} onChange={e=>set({...doc,[layer]:{...mat,axis:e.target.value}})}>
        {['X','Y','Z'].map(a=><option key={a}>{a}</option>)}</Select></label>
    </>}
    {tab==='Haptic'&&<>
      <strong>Simulator only · 50 ms watchdog</strong>
      {edit('Zero · N','zeroN')}{edit('Gain','gain')}{edit('Force cap · N','limitN')}{edit('Disconnect tick · −1 disables','disconnect')}
      <small>Signal loss latches output off until a new run.</small>
    </>}
    {tab==='Rokoko'&&<>
      <strong>Smartgloves II · input only</strong>
      <small>One actor · JSON v3/v4 · UDP 127.0.0.1:14053 · LZ4 supported on Mac. Bend the index finger during capture.</small>
      <label>Hand<Select value={doc.hand} onChange={e=>set({...doc,hand:e.target.value,finger:[]})}>
        <option value="right">Right</option><option value="left">Left</option></Select></label>
      {edit('Open · °','openDeg')}{edit('Closed · °','closedDeg')}
      <Button onClick={()=>run(doc,{capture:true})}>Capture 2 s</Button>
      <span>{doc.finger.length} samples · {doc.finger.filter(a=>a[1]!=null).length} tracked</span>
      <Button onClick={()=>run({...doc,finger:[]})}>Use demo load</Button>
    </>}
    {tab==='Record'&&<>
      <Button onClick={()=>text(JSON.stringify(r.document))}>Export document</Button>
      <Button onClick={()=>text(r.recording)}>Export AITS1</Button>
      <label>Document or Rokoko JSON array<StudioTextarea rows={5} value={raw} onChange={e=>text(e.target.value)}/></label>
      <label>Read JSON file<Input type="file" accept=".json" onChange={async e=>{
        const file=e.target.files?.[0];if(!file)return;
        if(file.size>8388608){fail('Maximum file size 8 MiB');return}
        text(await file.text());
      }}/></label>
      <Button onClick={()=>{try{const data=JSON.parse(raw);if(Array.isArray(data)){text('');void run(doc,{packets:data})}else void run(data)}catch(e){fail(String(e))}}}>Import JSON</Button>
    </>}
    <div className="sb-row"><Button onClick={()=>run(doc)}>Run CPU</Button><Button onClick={()=>run(doc,{compareGpu:true})}>Compare Metal</Button></div>
    <div className="sb-row"><Button disabled={!past.length} onClick={()=>run(past.at(-1),{},'undo')}>Undo</Button>
      <Button disabled={!future.length} onClick={()=>run(future.at(-1),{},'redo')}>Redo</Button></div>
    <small>Teaching model · no physical output</small>
  </fieldset>;
  return <ClinicalWorkspace title="Soft Body Lab" className="soft-body-lab" source="XPBD · 120 Hz" inspectorLabel="settings" inspector={inspector}
    notice={error?<StudioAlert tone="danger">{error}</StudioAlert>:busy?<span role="status">Processing samples…</span>:undefined}
    timeline={<><Button onClick={()=>play(!playing)}>{playing?'Pause':'Play'}</Button>
      <Input aria-label="Simulation tick" type="range" min="0" max={end} value={tick} onChange={e=>{play(false);seek(+e.target.value)}}/>
      <span>{(f.us/1e6).toFixed(3)} s · {f.contacts} contacts · {f.selfContacts} self-contact nodes</span></>}>
    <div className="sb-row"><strong>{r.tetrahedra} tetrahedra</strong><span>Max drift {r.maxDriftPct.toFixed(3)}%</span>
      <span>Peak {r.peakSpeed.toFixed(3)} m/s</span><span>{r.gpuMaxMm==null?'CPU':'Metal · Δ '+r.gpuMaxMm.toFixed(5)+' mm'}</span></div>
    <Preview r={r} f={f}/>
    <div className="sb-row"><strong>Reaction · {f.reaction.toFixed(3)} N</strong><span>Peak {r.peakN.toFixed(3)} N</span>
      <Button onClick={()=>hold(reference.length?[]:r.frames.map(x=>x.reaction))}>{reference.length?'Clear reference':'Hold curve'}</Button></div>
    <svg viewBox="0 0 600 100" aria-label="Model reaction over time">
      {[10,50,90].map(y=><path key={y} d={'M5 '+y+'H595'} stroke="var(--au-line)"/>)}
      <polyline points={points(reference)} stroke="var(--au-info)" strokeDasharray="5 3" fill="none"/>
      <polyline points={points(r.frames.map(x=>x.reaction))} stroke="var(--au-accent)" strokeWidth="2" fill="none"/>
      <path d={'M'+(5+590*tick/Math.max(end,reference.length-1))+' 5V95'} stroke="currentColor"/>
    </svg>
    <div className="sb-row"><span>Volume {(f.volume*100).toFixed(2)}%</span><span>{f.enabled?'Simulator armed':'Output disabled'}</span>
      <span>{f.force.toFixed(3)} N · index vibration {(f.vibration*100).toFixed(1)}%</span></div>
  </ClinicalWorkspace>;
}
