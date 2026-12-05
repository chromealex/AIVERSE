import {useEffect,useMemo,useRef,useState} from 'react';
import {camera,renderer,type Frame,type Part} from '../graphs/inspectorView';
import {present,type Surfaces} from '../panels/AnatomySurfaces';
import {StudioAlert} from '../ui';

export type Edge={from:number;to:number;delay:number};
export type Network={nodes:string[];links:Edge[];source:number;start:number};
export type Atlas={structures:{id:string;layer:string}[];frame:Frame;response:{skin:number[];face:Record<string,number>};attribution:string};
export type Visit={node:string;tick:number};
type Props={atlas:Atlas;meshes:Surfaces;network:Network;visits:Visit[];tick:number};

export function PatientView({atlas,meshes,network,visits,tick}:Props){
  const canvas=useRef<HTMLCanvasElement>(null),gpu=useRef<ReturnType<typeof renderer>|null>(null);
  const [error,fail]=useState(''),[yaw,rotate]=useState(0);
  const frame=useMemo(()=>{
    // Compact atlas frames omit the fallback arrays. Indexed surfaces are loaded separately.
    const parts=atlas.frame.parts.map(p=>({...p,triangles:p.triangles??[],caps:p.caps??[],contour:p.contour??[]}));
    const body=present({...atlas.frame,parts},atlas.structures,meshes,'all',false,atlas.response.skin,0);
    const skin=new Set(atlas.structures.filter(s=>s.layer==='skin').map(s=>s.id));
    for(const part of body.parts){
      part.alpha=network.nodes.includes(part.node)?1:skin.has(part.node)?.14:0;
    }
    return body;
  },[atlas,meshes,network]);
  const focus=frame.parts.filter(p=>network.nodes.includes(p.node));
  const cam=camera(focus.length?focus:frame.parts,yaw,0,.91);
  useEffect(()=>{
    try{gpu.current=renderer(canvas.current!)}catch(e){fail(String(e))}
    return ()=>gpu.current?.dispose();
  },[]);
  useEffect(()=>{
    gpu.current?.draw(frame,cam,{fill:true});
  },[frame,yaw]);
  const anchor=(id:string)=>{
    const p=atlas.frame.parts.find((p:Part)=>p.node===id)!;
    const [x,y]=cam.project(p.min.map((v,j)=>(v+p.max[j])/2));return [250+250*x,250-250*y];
  };
  // Put callouts into two independent rails, sorted by projected height.
  const labels=new Map<string,number>();
  for(const left of [true,false]){
    const ids=(network?.nodes??[]).filter(name=>(anchor(name)[0]<250)===left)
      .sort((a,b)=>anchor(a)[1]-anchor(b)[1]);
    let previous=0;
    ids.forEach((name,i)=>{
      const y=Math.min(478-24*(ids.length-1-i),Math.max(previous+24,anchor(name)[1]));
      labels.set(name,y);previous=y;
    });
  }
  const times=new Map(visits.map(v=>[v.node,v.tick]));
  return <div className="vp-view">
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    <canvas width="800" height="800" ref={canvas} aria-label="Patient atlas" onPointerDown={e=>e.currentTarget.setPointerCapture(e.pointerId)}
      onPointerMove={e=>{if(e.buttons)rotate(v=>v+e.movementX*.011)}}/>
    {network&&<svg viewBox="0 0 500 500" aria-label="NEURON arrival map">
      {network.links.map((edge,i)=>{
        const name=network.nodes[edge.from],a=anchor(name),b=anchor(network.nodes[edge.to]);
        const t=(tick-(times.get(name)??Infinity))/edge.delay;
        return <g key={i}><path d={'M'+a.join(' ')+' L'+b.join(' ')} stroke="var(--au-info)" strokeWidth="2" strokeDasharray="5 4"/>
          {t>=0&&t<1&&<circle cx={a[0]+(b[0]-a[0])*t} cy={a[1]+(b[1]-a[1])*t} r="6" fill="var(--au-warning)"/>}</g>;
      })}
      {network.nodes.map(name=>{
        const [x,y]=anchor(name),at=times.get(name);
        return <g key={name}><circle cx={x} cy={y} r="6" stroke="var(--au-text)" fill={at!=null&&at<=tick?'var(--au-accent)':'var(--au-panel)'}/>
          {network.nodes.length<=18&&<>
            <path d={'M'+x+' '+y+' L'+(x<250?120:380)+' '+labels.get(name)} stroke="var(--au-text-muted)" fill="none"/>
            <text x={x<250?112:388} textAnchor={x<250?'end':'start'} y={labels.get(name)!+5} fontSize="14" fill="var(--au-text)"
              stroke="var(--au-canvas)" strokeWidth="4" paintOrder="stroke">{name.slice(0,13)}</text>
          </>}</g>;
      })}
    </svg>}
  </div>;
}

// Stored mono signed PCM occupies exactly four hex digits per sample.
export async function importVoice(file:File){
  if(file.size>4000000)throw Error('Use a short audio file under 4 MB');
  const context=new OfflineAudioContext(1,1,8000);
  const audio=await context.decodeAudioData(await file.arrayBuffer());
  if(audio.duration>10||!audio.length)throw Error('Voice clip must be 10 seconds or less');
  const data=audio.getChannelData(0);
  return Array.from(data,v=>(Math.round(Math.max(-1,Math.min(1,v))*32767)&65535).toString(16).padStart(4,'0')).join('');
}
export function playClip(ctx:AudioContext,hex:string){
  const buffer=ctx.createBuffer(1,hex.length/4,8000),v=buffer.getChannelData(0);
  for(let i=0;i<v.length;i++)v[i]=((parseInt(hex.slice(i*4,i*4+4),16)<<16)>>16)/32768;
  const source=ctx.createBufferSource();source.buffer=buffer;source.connect(ctx.destination);source.start();
  return source;
}
