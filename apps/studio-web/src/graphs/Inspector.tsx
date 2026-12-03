import {useEffect,useRef,useState,useId} from 'react';
import {StudioButton as Button,StudioSelect as Select,StudioAlert,StudioInput as Input} from '../ui';
import {camera,pick,renderer} from './inspectorView';
import type {Anchor,Frame,Settings,Vec} from './inspectorView';
import type {GraphObject} from './nativeGraphAdapters';
import './Inspector.css';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';

type Props={name?:string;doc:GraphObject;edit:(d:GraphObject)=>void;op:(name:string,params:GraphObject)=>Promise<unknown>};
const fmt=(v:number)=>Number(v.toPrecision(5)).toString();
const tools=['line','surface','angle','radius','diameter','point','arrow','label','region','comment'];
const tones=['warning','success','info','danger'];
function Range({label,value,min,max,set}:{label:string;value:number;min:number;max:number;set:(n:number)=>void}){
 return <label>{label}<input type="range" min={min} max={max} step="any" value={value} onChange={e=>set(e.target.valueAsNumber)}/>{fmt(value)}</label>;
}
function Triple({value,set,label}:{value:Vec;set:(v:Vec)=>void;label:string}){
 return <div className="medical-field" role="group" aria-label={label}><span>{label}</span><div className="medical-vector">{value.map((x,i)=><Input key={i} aria-label={label+' '+'XYZ'[i]} type="number" step="0.01" value={x}
  onChange={e=>{const n=e.target.valueAsNumber;if(Number.isFinite(n))set(value.map((v,j)=>i===j?n:v))}}/>)}</div></div>;
}
export default function Inspector({name,doc,edit,op}:Props){
 const s=(doc.inspector??{}) as Settings;
 const update=(delta:Partial<Settings>)=>edit({...doc,inspector:{...s,...delta}});
 const [frame,setFrame]=useState<Frame>(),[error,setError]=useState(''),[gpu,setGpu]=useState('');
 const [yaw,Y]=useState(.52),[pitch,P]=useState(.28),[zoom,Z]=useState(1.35);
 const [time,T]=useState(0),[playing,play]=useState(false),[clip,C]=useState('');
 const [selected,select]=useState(''),[kind,K]=useState('line'),[text,L]=useState(''),[tone,color]=useState('warning');
 const [pending,A]=useState<{anchor:Anchor;point:Vec}[]>([]),[bone,B]=useState(''),[local,offset]=useState([0,0,0]);
 const canvas=useRef<HTMLCanvasElement>(null),view=useRef<ReturnType<typeof renderer>|undefined>(undefined);
 const marker=useId().replace(/:/g,'');
 const clips=(doc.clips??[]) as {id:string;channels:{times:number[]}[]}[];
 const duration=Math.max(.01,...(clips.find(c=>c.id===clip)?.channels.map(c=>c.times.at(-1)??0)??[2]));
 const nodes=(doc.nodes??[]) as {id:string}[];
 const request=useRef(op);request.current=op;
 useEffect(()=>{
  let live=true;
  const id=setTimeout(async()=>{
   try{
    const f=await request.current('modeling_inspector_preview',{document:doc,time,clip}) as Frame;
    if(!f?.parts?.length)throw Error('Add a mesh to inspect this model.');
    if(live){setFrame(f);setError('');}
   }catch(e){if(live){setError(String(e));play(false);}}
  },20);
  return ()=>{live=false;clearTimeout(id)};
 },[doc,time,clip]);
 useEffect(()=>{
  if(!playing||!frame)return;
  const id=setTimeout(()=>T(t=>(t+.05)%duration),50);
  return ()=>clearTimeout(id);
 },[playing,frame,duration]);
 useEffect(()=>{
  try{view.current=renderer(canvas.current!)}catch(e){setGpu(String(e))}
  return ()=>view.current?.dispose();
 },[]);
 const parts=frame?.parts??[],part=parts.find(p=>p.node===selected)??parts[0];
 const cam=camera(parts,yaw,pitch,zoom);
 useEffect(()=>{if(frame)view.current?.draw(frame,cam,s)},[frame,yaw,pitch,zoom,doc]);
 const xy=(p:Vec)=>{const [x,y]=cam.project(p);return [320+320*x,320-320*y]};
 const planes=s.planes??[],marks=s.marks??[],hidden=s.hidden??[];
 const unit=s.unit??'m',scale=unit==='mm'?1000:unit==='cm'?100:1;
 const label=(m:Frame['marks'][number])=>[m.text||m.kind,m.value===undefined?'':m.kind==='angle'?fmt(m.value)+'°':m.kind==='region'?fmt(m.value*scale**2)+' '+unit+'²':fmt(m.value*scale)+' '+unit].join(' ');
 const needed=kind==='line'||kind==='region'?pending.length>=(kind==='line'?2:3):pending.length===(['surface','radius','diameter','arrow'].includes(kind)?2:kind==='angle'?3:1);
 function add(){
  update({marks:[...marks,{kind,text,tone,anchors:pending.map(p=>p.anchor)}]});A([]);L('');
 }
 return <ClinicalWorkspace title="3D Inspector" className="model-inspector" source={name||'Model draft'} inspectorLabel="parameters"
  notice={<>{error&&<StudioAlert tone="danger">{error}</StudioAlert>}{gpu&&<StudioAlert tone="danger">{gpu}</StudioAlert>}</>}
  timeline={<>
   <Select aria-label="Motion" value={clip} onChange={e=>{C(e.target.value);T(0);A([])}}><option value="">Bind pose</option>{clips.map(c=><option key={c.id}>{c.id}</option>)}</Select>
    <Button size="sm" onClick={()=>{A([]);play(!playing)}}>{playing?'Pause':'Play'}</Button>
   <Range label="Time (s)" min={0} max={duration} value={time} set={t=>{play(false);A([]);T(t)}}/>
  </>}
  inspector={<>
  {part&&<>
   <fieldset><legend>Measure</legend>
    <div className="au-row"><Select aria-label="Layer" value={part.node} onChange={e=>select(e.target.value)}>{parts.map(p=><option key={p.node}>{p.node}</option>)}</Select>
    <Select aria-label="Length unit" value={unit} onChange={e=>update({unit:e.target.value})}>{['m','cm','mm'].map(u=><option key={u}>{u}</option>)}</Select></div>
    <dl className="inspect-dimensions">
     {['Width','Height','Depth'].map((key,i)=><div key={key}><dt>{key}</dt><dd>{fmt(part.size[i]*scale)} {unit}</dd></div>)}
     <div><dt>Area</dt><dd>{fmt(part.area*scale**2)} {unit}²</dd></div>
     <div><dt>Volume</dt><dd>{part.volume===null?'Open or inconsistent mesh · no volume':fmt(part.volume*scale**3)+' '+unit+'³'}</dd></div>
    </dl>
   </fieldset>
   <fieldset><legend>X-ray</legend>
    <Range label="Opacity" min={0} max={1} value={s.opacity?.[part.node]??part.alpha} set={a=>update({opacity:{...s.opacity,[part.node]:a}})}/>
    <div className="au-row">
     <Button size="sm" onClick={()=>update({hidden:hidden.includes(part.node)?hidden.filter(n=>n!==part.node):[...hidden,part.node]})}>{hidden.includes(part.node)?'Show':'Hide'}</Button>
     <Button size="sm" onClick={()=>update({isolate:s.isolate===part.node?'':part.node,hidden:hidden.filter(n=>n!==part.node)})}>{s.isolate===part.node?'All layers':'Isolate'}</Button>
     <Button size="sm" aria-pressed={!!s.depth} onClick={()=>update({depth:!s.depth})}>{s.depth?'Base color':'Depth'}</Button>
     <Button size="sm" aria-pressed={!!s.edges} onClick={()=>update({edges:!s.edges})}>{s.edges?'No rims':'Rims'}</Button>
     <Button size="sm" onClick={()=>update({hidden:[],opacity:{},isolate:'',depth:false,edges:false})}>Restore</Button>
    </div>
   </fieldset>
   <fieldset><legend>Section · metres</legend>
   {planes.map((p,i)=>{
    const set=(v:Partial<typeof p>)=>update({planes:planes.map((q,j)=>i===j?{...q,...v}:q)});
    return <div className="medical-fields inspect-plane" key={i}>
     <Triple label="Normal" value={p.normal} set={normal=>set({normal})}/>
     <label className="medical-field">Offset<Input type="number" step=".01" value={p.offset} onChange={e=>set({offset:Number(e.target.value)})}/></label>
     <label className="medical-field">Sweep m/s<Input type="number" step=".01" value={p.speed??0} onChange={e=>set({speed:Number(e.target.value)})}/></label>
     <Button size="sm" onClick={()=>update({planes:planes.filter((_,j)=>i!==j)})}>Remove plane</Button>
    </div>
   })}
   {s.box?.map((b,i)=><Triple key={i} label={i?'Max':'Min'} value={b} set={v=>update({box:s.box?.map((q,j)=>j===i?v:q)})}/>)}
   <div className="au-row">
    <Button size="sm" disabled={planes.length>=6} onClick={()=>update({planes:[...planes,{normal:[0,0,1],offset:(part.min[2]+part.max[2])/2,speed:0}]})}>Add plane</Button>
    <Button size="sm" onClick={()=>update({box:s.box?undefined:[part.min,part.max]})}>{s.box?'Remove box':'Add box'}</Button>
    <Button size="sm" onClick={()=>update({fill:s.fill===false})}>{s.fill===false?'Fill':'Contour only'}</Button>
   </div>
   <output>{part.contour.length/6} segments · {part.caps.length/9} cap triangles</output>
   <Button size="sm" onClick={()=>void navigator.clipboard.writeText(JSON.stringify({node:part.node,contour:part.contour,caps:part.caps}))}>Copy section geometry</Button>
   </fieldset>
  </>}
  <fieldset><legend>Dimensions & notes</legend>
   <div className="au-row"><Select aria-label="Tool" value={kind} onChange={e=>{K(e.target.value);A([])}}>{tools.map(k=><option key={k}>{k}</option>)}</Select>
    <Select aria-label="Color" value={tone} onChange={e=>color(e.target.value)}>{tones.map(k=><option key={k}>{k}</option>)}</Select></div>
   {kind==='surface'&&<span>Approximate path along mesh edges</span>}
   {['radius','diameter'].includes(kind)&&<span>Pick centre, then rim</span>}
   <Input aria-label="Note" placeholder="Label or comment" maxLength={256} value={text} onChange={e=>L(e.target.value)}/>
   <Select aria-label="Bone" value={bone} onChange={e=>B(e.target.value)}><option value="">Attach to node or bone…</option>{nodes.map(n=><option key={n.id}>{n.id}</option>)}</Select>
   {bone&&<><Triple label="Local" value={local} set={offset}/><Button size="sm" disabled={kind==='surface'} onClick={()=>A([...pending,{anchor:{node:bone,local},point:local}])}>Add node anchor</Button></>}
   <div className="au-row"><Button size="sm" disabled={!needed||playing} onClick={add}>Place ({pending.length})</Button><Button size="sm" onClick={()=>A([])}>Clear picks</Button></div>
   {marks.map((m,i)=><div className="au-row" key={i}><output>{frame?.marks[i]?label(frame.marks[i]):m.text||m.kind}</output>
    <Button size="sm" onClick={()=>update({marks:marks.filter((_,j)=>i!==j)})}>Remove</Button></div>)}
  </fieldset>
  </>}>
   <div className="inspect-camera" role="group" aria-label="Camera">
   <Range label="Orbit" min={-3.15} max={3.15} value={yaw} set={Y}/>
   <Range label="Pitch" min={-1.57} max={1.57} value={pitch} set={P}/>
   <Range label="Zoom" min={.25} max={5} value={zoom} set={Z}/>
   </div>
   <div className="inspect-stage">
    <canvas width="960" height="960" aria-label="3D Inspector" ref={canvas} onClick={e=>{
     if(!frame||playing||error)return;
     const r=e.currentTarget.getBoundingClientRect();
     const hit=pick(frame,cam,2*(e.clientX-r.left)/r.width-1,1-2*(e.clientY-r.top)/r.height);
     if(hit){select(hit.anchor.node);A(old=>[...old,hit].slice(0,64))}
    }}/>
    <svg viewBox="0 0 640 640">
     <defs><marker id={marker} markerWidth="8" markerHeight="8" refX="7" refY="4" orient="auto"><path d="M0 0 L8 4 L0 8Z" fill="var(--au-text)"/></marker></defs>
     {frame?.marks.map((m,i)=>{
      const pts=m.points.map(xy),[x,y]=pts.at(-1)!;
      const ink='var(--au-'+(tones.includes(m.tone??'')?m.tone:'warning')+')';
      return <g key={i} fill={ink}>
       <polyline stroke={ink} strokeWidth="2" points={pts.join(' ')} fill={m.kind==='region'?ink:'none'} fillOpacity=".24" markerEnd={m.kind==='arrow'?'url(#'+marker+')':undefined}/>
       {[pts[0],pts.at(-1)!].map(([a,b],j)=><circle key={j} cx={a} cy={b} r="4"/>)}
       <text x={x+9} y={y-9}>{label(m)}</text>
      </g>
     })}
     {pending.map(({point,anchor},i)=>{const [x,y]=xy(point);return 'face' in anchor&&<circle key={i} cx={x} cy={y} r="5" fill="var(--au-success)"/>})}
    </svg>
   </div>
   {frame&&frame.planes.length>0&&<output className="inspect-position">Model space · {Array.from({length:frame.planes.length/4},(_,i)=>
    'Plane '+(i+1)+' · '+fmt(frame.planes[4*i+3]*scale)+' '+unit).join(' / ')}</output>}
   <div className="inspect-note">Pick mesh points in order. Select a layer to inspect it. Use Hide to reach inner surfaces.</div>
 </ClinicalWorkspace>;
}
