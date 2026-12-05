import {useRef,useState,type PointerEvent} from 'react';
import {StudioSelect} from '../ui';
import {gizmoAxisEdit,gizmoBasis,gizmoPoint,vector3,type Axis2,type RecordValue} from './spectraFunctionalModel';
const colors=['#d76c65','#6da877','#6a9cdb'];
const axes=['X','Y','Z'];
export default function SpectraFunctionalGizmo({row,disabled,change}:{row:RecordValue;disabled:boolean;change:(key:string,value:unknown)=>void}){
  const [yaw,setYaw]=useState(.75),[pitch,setPitch]=useState(.5),[mode,setMode]=useState<'center'|'radius'>('center');
  const drag=useRef<{axis:number;value:number[];direction:Axis2;scale:number;x:number;y:number;mode:'center'|'radius';pointer:number}|null>(null);
  const center=vector3(row.center),radius=vector3(row.radius);
  if(!center||!radius)return null;
  const basis=gizmoBasis(yaw,pitch);
  const scale=drag.current?.scale??72/Math.max(1,...center.map((v,i)=>Math.abs(v)+Math.abs(radius[i])));
  const origin=gizmoPoint(center,basis,scale);
  const point=(v:number[])=>gizmoPoint(v,basis,scale);
  const corners=Array.from({length:8},(_,i)=>point(center.map((v,k)=>v+((i>>k)&1?1:-1)*radius[k])));
  const edges:Array<[number,number]>=[];for(let i=0;i<8;i++)for(let k=0;k<3;k++)if(!(i&(1<<k)))edges.push([i,i|(1<<k)]);
  const rings=([0,1,2] as const).map(fixed=>Array.from({length:49},(_,i)=>{
    const a=2*Math.PI*i/48,other=[0,1,2].filter(k=>k!==fixed),v=[...center];
    v[other[0]]+=radius[other[0]]*Math.cos(a);v[other[1]]+=radius[other[1]]*Math.sin(a);return point(v).join(',');
  }).join(' '));
  function start(e:PointerEvent<SVGCircleElement>,axis:number){
    if(disabled||e.button!==0)return;
    const value=mode==='center'?center:radius;
    if(!value)return;
    e.stopPropagation();
    drag.current={axis,value:[...value],direction:basis[axis],scale,x:e.clientX,y:e.clientY,mode,pointer:e.pointerId};
    e.currentTarget.setPointerCapture(e.pointerId);
  }
  function move(e:PointerEvent<SVGSVGElement>){
    const d=drag.current;if(!d||d.pointer!==e.pointerId||disabled)return;
    const rect=e.currentTarget.getBoundingClientRect();if(!rect.width||!rect.height)return;
    const value=gizmoAxisEdit(d.value,d.axis,d.direction,d.scale,(e.clientX-d.x)*320/rect.width,(e.clientY-d.y)*200/rect.height,d.mode==='radius');
    if(value)change(d.mode,value);
  }
  return <div className="sf-spatial">
    <div className="sf-toolbar"><strong>3D support gizmo</strong>
      <StudioSelect aria-label="Gizmo operation" value={mode} disabled={disabled} onChange={e=>setMode(e.target.value==='radius'?'radius':'center')}><option value="center">Move</option><option value="radius">Resize</option></StudioSelect>
    </div>
    <div className="sf-fields"><label className="sf-field">Orbit yaw<input type="range" min="-3.14" max="3.14" step=".01" value={yaw} onChange={e=>setYaw(Number(e.target.value))}/></label>
      <label className="sf-field">Orbit pitch<input type="range" min="-.9" max=".9" step=".01" value={pitch} onChange={e=>setPitch(Number(e.target.value))}/></label></div>
    <svg viewBox="0 0 320 200" preserveAspectRatio="none" className="sf-spatial-view" aria-label="Three-axis local transform gizmo"
      onPointerMove={move} onPointerUp={()=>{drag.current=null;}} onPointerCancel={()=>{drag.current=null;}} onLostPointerCapture={()=>{drag.current=null;}}>
      {row.shape==='box'?edges.map(([a,b])=><line key={a+':'+b} x1={corners[a][0]} y1={corners[a][1]} x2={corners[b][0]} y2={corners[b][1]} stroke="var(--au-line-strong)"/>):
        rings.map((points,i)=><polyline key={i} points={points} fill="none" stroke="var(--au-line-strong)"/>)}
      {basis.map((v,i)=>{
        const extent=mode==='center'?38:Math.max(18,radius[i]*scale);
        const x=origin[0]+v[0]*extent,y=origin[1]+v[1]*extent;
        return <g key={i}><line x1={origin[0]} y1={origin[1]} x2={x} y2={y} stroke={colors[i]} strokeWidth="2"/>
          <circle cx={x} cy={y} r="7" fill={colors[i]} style={{cursor:disabled?'default':'grab'}} onPointerDown={e=>start(e,i)}/>
          <text x={x+9} y={y-6}>{axes[i]}</text></g>;
      })}
    </svg>
    <small>Orbit the local support guide; drag an axis to move or resize. The separate native HDR viewport renders actual density.</small>
  </div>;
}
