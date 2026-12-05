import {useState,useRef,useEffect,type PointerEvent} from 'react';
import {StudioAlert,StudioButton,StudioInput,StudioSelect} from '../ui';
import {addRecord,activePartCount,curveValue,functionalProperties,isRecord,maskShapes,partShapes,
  readFunctionalDraft,removeRecord,replaceRecord,spatialMove,vector3,type FunctionalDraft,type RecordValue} from './spectraFunctionalModel';
import SpectraFunctionalGizmo from './SpectraFunctionalGizmo';
import './SpectraFunctionalInspector.css';

type Change=(key:string,value:unknown)=>void;
function NumberEdit({label,value,disabled,change}:{label:string;value:unknown;disabled:boolean;change:(n:number)=>void}){
  const [editing,setEditing]=useState<string|null>(null);
  const text=editing??String(value),n=Number(text),valid=text.trim()!==''&&Number.isFinite(n);
  return <label className="sf-field"><span>{label}</span><StudioInput aria-label={label} type="number" step="any"
    disabled={disabled} value={text} aria-invalid={!valid} onChange={e=>{setEditing(e.target.value);const v=Number(e.target.value);if(e.target.value.trim()&&Number.isFinite(v))change(v);}}
    onBlur={()=>setEditing(null)}/></label>;
}
function Curve({value,label,disabled,change}:{value:RecordValue;label:string;disabled:boolean;change:(v:RecordValue)=>void}){
  const max=Math.max(1,...['begin','peak','end'].map(k=>Number(value[k])||0));
  const points=Array.from({length:65},(_,i)=>`${8+i*304/64},${92-84*curveValue(value,i/64)/max}`).join(' ');
  return <details className="sf-group" open><summary>{label} curve</summary>
    <svg className="sf-curve" viewBox="0 0 320 104" role="img" aria-label={label+' smoothstep curve'}>
      <path d="M8 8V92H312 M8 50H312" fill="none" stroke="var(--au-line-strong)"/>
      <polyline points={points} fill="none" stroke="var(--au-accent)" strokeWidth="2"/>
      <circle cx={8+304*Number(value.peakAt)} cy={92-84*Number(value.peak)/max} r="4" fill="var(--au-accent)"/>
      <text x="8" y="102">0</text><text x="305" y="102">1</text>
    </svg>
    <div className="sf-fields">{['begin','peak','end','peakAt'].map(k=><NumberEdit key={k} label={k} value={value[k]} disabled={disabled} change={n=>change({...value,[k]:n})}/>)}</div>
    <label className="sf-field"><span>Peak time</span><input type="range" min=".001" max=".999" step=".001" value={Number(value.peakAt)} disabled={disabled}
      onChange={e=>change({...value,peakAt:Number(e.target.value)})}/></label>
  </details>;
}
function Fields({record,disabled,change,omit=[]}:{record:RecordValue;disabled:boolean;change:Change;omit?:string[]}){
  return <div className="sf-fields">{Object.entries(record).filter(([k])=>!omit.includes(k)).map(([k,v])=>{
    if(k==='strength'||k==='size')return isRecord(v)?<Curve key={k} label={k} value={v} disabled={disabled} change={n=>change(k,n)}/>:null;
    if(isRecord(v))return <details key={k} className="sf-group"><summary>{k}</summary><Fields record={v} disabled={disabled} change={(key,n)=>change(k,{...v,[key]:n})}/></details>;
    if(typeof v==='number')return <NumberEdit key={k} label={k} value={v} disabled={disabled} change={n=>change(k,n)}/>;
    if(typeof v==='boolean')return <label className="sf-field" key={k}><span>{k}</span><input type="checkbox" checked={v} disabled={disabled} onChange={e=>change(k,e.target.checked)}/></label>;
    if(k==='shape'&&typeof v==='string')return <label key={k} className="sf-field"><span>Shape</span><StudioSelect disabled={disabled} value={v} onChange={e=>change(k,e.target.value)}>
      {(Object.hasOwn(record,'feather')?maskShapes:partShapes).map(s=><option key={s}>{s}</option>)}</StudioSelect></label>;
    const xyz=vector3(v);
    if(xyz)return <fieldset className="sf-vector" key={k}><legend>{k}</legend>{xyz.map((n,i)=><NumberEdit key={i} label={'XYZ'[i]} value={n} disabled={disabled} change={val=>change(k,xyz.map((x,j)=>i===j?val:x))}/>)}</fieldset>;
    return <small key={k}>Unsupported field {k}: repair in full graph JSON.</small>;
  })}</div>;
}
function MaskLinks({masks,bits,disabled,change}:{masks:RecordValue[];bits:unknown;disabled:boolean;change:(bits:number)=>void}){
  return <fieldset className="sf-masklinks"><legend>Mask references</legend>{masks.length?masks.map((m,i)=><label key={i}><input type="checkbox" disabled={disabled}
    checked={!!(Number(bits)&(1<<i))} onChange={e=>change(e.target.checked?Number(bits)|(1<<i):Number(bits)&~(1<<i))}/> {i+1} · {String(m.shape)}</label>):<small>No masks authored.</small>}</fieldset>;
}
function Spatial({row,disabled,change}:{row:RecordValue;disabled:boolean;change:Change}){
  const [plane,setPlane]=useState('XY');
  const axes:readonly [number,number]=plane==='XY'?[0,1]:plane==='XZ'?[0,2]:[2,1];
  const c=vector3(row.center),r=vector3(row.radius);
  const drag=useRef<{center:number[];x:number;y:number;scale:number;axes:readonly [number,number]}|null>(null);
  const [zoom,setZoom]=useState(1);
  if(!c||!r)return null;
  const span=Math.max(1,Math.abs(c[axes[0]])+r[axes[0]],Math.abs(c[axes[1]])+r[axes[1]]);
  const scale=drag.current?.scale??80/span*zoom;
  const x=160+c[axes[0]]*scale,y=100-c[axes[1]]*scale,rx=Math.max(1,r[axes[0]]*scale),ry=Math.max(1,r[axes[1]]*scale);
  const begin=(e:PointerEvent<SVGSVGElement>)=>{
    if(disabled||e.button!==0)return;
    const rect=e.currentTarget.getBoundingClientRect();if(!rect.width||!rect.height)return;
    const px=(e.clientX-rect.left)*320/rect.width,py=(e.clientY-rect.top)*200/rect.height;
    if(Math.abs(px-x)>rx+8||Math.abs(py-y)>ry+8)return;
    drag.current={center:c,x:e.clientX,y:e.clientY,scale,axes};e.currentTarget.setPointerCapture(e.pointerId);
  };
  return <div className="sf-spatial"><div className="sf-toolbar"><strong>Local support</strong><StudioSelect aria-label="Projection plane" value={plane} disabled={disabled} onChange={e=>setPlane(e.target.value)}>
    {['XY','XZ','ZY'].map(p=><option key={p}>{p}</option>)}</StudioSelect>
    <label>Zoom <input type="range" min=".5" max="4" step=".1" value={zoom} disabled={disabled} onChange={e=>setZoom(Number(e.target.value))}/></label></div>
    <svg viewBox="0 0 320 200" preserveAspectRatio="none" className="sf-spatial-view" aria-label="Local support projection, drag to move" onPointerDown={begin}
      onPointerMove={e=>{const d=drag.current;if(!d)return;const rect=e.currentTarget.getBoundingClientRect();
        const next=spatialMove(d.center,d.axes,(e.clientX-d.x)*320/rect.width/d.scale,-(e.clientY-d.y)*200/rect.height/d.scale);if(next)change('center',next);}}
      onPointerUp={()=>{drag.current=null;}} onPointerCancel={()=>{drag.current=null;}} onLostPointerCapture={()=>{drag.current=null;}}>
      <path d="M0 100H320 M160 0V200" stroke="var(--au-line-strong)" fill="none"/>
      {row.shape==='box'?<rect x={x-rx} y={y-ry} width={rx*2} height={ry*2} className="sf-support"/>:<ellipse cx={x} cy={y} rx={rx} ry={ry} className="sf-support"/>}
      <circle cx={x} cy={y} r="4" fill="var(--au-accent)"/><text x="302" y="94">{plane[0]}</text><text x="165" y="12">{plane[1]}</text>
    </svg><small>Drag center in local coordinates; radius is edited below. Schematic, not a rendered density field.</small>
  </div>;
}
export default function SpectraFunctionalInspector({properties,disabled,apply}:{properties:unknown;disabled:boolean;apply:(properties:RecordValue)=>Promise<void>}){
  const [draft,setDraft]=useState(()=>readFunctionalDraft(properties));
  const [tab,setTab]=useState<'definition'|'parts'|'masks'>('parts');
  const [index,setIndex]=useState(0),[seconds,setSeconds]=useState(2.1),[error,setError]=useState(''),[busy,setBusy]=useState(false);
  const [liveApply,setLiveApply]=useState(false),[gizmo3D,setGizmo3D]=useState(true);
  const attempted=useRef(''),inFlight=useRef(false);
  const sourceSignature=JSON.stringify(properties);
  const original=readFunctionalDraft(properties);
  const baseSignature=original?JSON.stringify(functionalProperties(original)):'';
  const draftSignature=draft?JSON.stringify(functionalProperties(draft)):'';
  const locked=disabled||busy,dirty=!!draft&&draftSignature!==baseSignature;
  const applyRef=useRef(apply);applyRef.current=apply;
  useEffect(()=>{
    // Undo/redo, preset replacement and a successful native apply replace
    // the local draft. Keep the inspector section and valid row selection.
    const next=readFunctionalDraft(properties);setDraft(next);attempted.current='';
    setIndex(i=>Math.max(0,Math.min(i,((tab==='masks'?next?.masks.length:next?.parts.length)??0)-1)));
  },[sourceSignature]);
  async function commit(value:FunctionalDraft){
    if(inFlight.current||disabled)return;
    inFlight.current=true;attempted.current=JSON.stringify(functionalProperties(value));setBusy(true);setError('');
    try{await applyRef.current(functionalProperties(value));}catch(e){setError(e instanceof Error?e.message:String(e));}
    finally{inFlight.current=false;setBusy(false);}
  }
  useEffect(()=>{
    if(!liveApply||!draft||!dirty||locked||attempted.current===draftSignature)return;
    const value=draft;
    const timer=window.setTimeout(()=>void commit(value),450);
    return()=>window.clearTimeout(timer);
  },[liveApply,draftSignature,baseSignature,locked]);
  if(!draft)return <StudioAlert tone="danger">Malformed functional asset. Repair it using Full graph JSON.</StudioAlert>;
  const d=draft,rows=tab==='definition'?[]:d[tab],row=rows[index];
  const edit=(kind:'asset'|'definition'|'parts'|'masks',key:string,value:unknown)=>setDraft(old=>old?replaceRecord(old,kind,index,key,value):old);
  const mutate=(action:(old:FunctionalDraft)=>FunctionalDraft)=>setDraft(old=>old?action(old):old);
  return <section className="sf-editor">
    <div className="sf-toolbar"><strong>Functional volume</strong><span>{d.parts.length}/64 functions · {d.masks.length}/16 masks</span>
      <StudioButton size="sm" disabled={locked||!dirty} onClick={()=>void commit(d)}>Apply validated changes</StudioButton>
      <StudioButton size="sm" disabled={locked||!dirty} onClick={()=>{setDraft(readFunctionalDraft(properties));attempted.current='';setError('');}}>Reset draft</StudioButton></div>
    <label className="sf-field"><span><input type="checkbox" checked={liveApply} disabled={disabled} onChange={e=>setLiveApply(e.target.checked)}/> Live apply (validated, 450 ms debounce)</span></label>
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    <div className="sf-tabs" role="group" aria-label="Functional editor section">{(['definition','parts','masks'] as const).map(t=><StudioButton key={t} size="sm" variant={t===tab?'primary':'ghost'} disabled={locked} onClick={()=>{setTab(t);setIndex(0);}}>{t==='definition'?'Global':t==='parts'?'Functions':'Masks'}</StudioButton>)}</div>
    {tab==='definition'?<><Fields record={d.asset} omit={['definition']} disabled={locked} change={(k,v)=>edit('asset',k,v)}/>
      <Fields record={d.definition} omit={['parts','masks','globalMaskBits']} disabled={locked} change={(k,v)=>edit('definition',k,v)}/>
      <MaskLinks masks={d.masks} bits={d.definition.globalMaskBits} disabled={locked} change={v=>edit('definition','globalMaskBits',v)}/></>:
      <div className="sf-workspace"><aside className="sf-list">
        <div className="sf-toolbar"><StudioButton size="sm" disabled={locked||rows.length>=(tab==='parts'?64:16)} onClick={()=>{mutate(old=>addRecord(old,tab));setIndex(rows.length);}}>Add</StudioButton>
          <StudioButton size="sm" disabled={locked||!row||rows.length>=(tab==='parts'?64:16)} onClick={()=>{mutate(old=>addRecord(old,tab,index));setIndex(rows.length);}}>Duplicate</StudioButton>
          <StudioButton size="sm" variant="danger" disabled={locked||!row} onClick={()=>{mutate(old=>removeRecord(old,tab,index));setIndex(Math.max(0,index-1));}}>Delete</StudioButton></div>
        <div className="sf-items">{rows.map((r,i)=><button type="button" key={i} aria-pressed={i===index} disabled={locked} onClick={()=>setIndex(i)}>{i+1} · {String(r.shape)}{tab==='parts'?' · LOD '+String(r.minDetail):''}</button>)}</div>
      </aside><div key={tab+index} className="sf-properties">{row?<><div className="sf-tabs"><StudioButton size="sm" variant={gizmo3D?'primary':'ghost'} onClick={()=>setGizmo3D(true)}>3D axes</StudioButton><StudioButton size="sm" variant={!gizmo3D?'primary':'ghost'} onClick={()=>setGizmo3D(false)}>Orthographic</StudioButton></div>
        {gizmo3D?<SpectraFunctionalGizmo row={row} disabled={locked} change={(k,v)=>edit(tab,k,v)}/>:<Spatial row={row} disabled={locked} change={(k,v)=>edit(tab,k,v)}/>}
        <Fields record={row} omit={['maskBits']} disabled={locked} change={(k,v)=>edit(tab,k,v)}/>
        {tab==='parts'&&<MaskLinks masks={d.masks} bits={row.maskBits} disabled={locked} change={v=>edit('parts','maskBits',v)}/>}</>:<small>Add a {tab==='parts'?'function':'mask'} to begin.</small>}</div></div>}
    <div className="sf-timeline"><strong>Authored activity estimate</strong>
      <label className="sf-field"><span>Time {seconds.toFixed(2)} s</span><input type="range" min="0" max="60" step=".05" value={seconds} onChange={e=>setSeconds(Number(e.target.value))}/></label>
      <small>{activePartCount(d,seconds,Number(d.asset.level))} potentially active functions at authored LOD {String(d.asset.level)} · not GPU timing</small>
    </div><small>Live apply validates edits; enable Auto-reload in the native preview to update the field while preserving time. Save the graph separately.</small>
  </section>;
}
