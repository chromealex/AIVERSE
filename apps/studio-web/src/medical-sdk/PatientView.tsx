import {useEffect,useMemo,useRef,useState} from 'react';
import {camera,renderer,type Frame,type Part} from '../graphs/inspectorView';
import {present,type Surfaces} from '../panels/AnatomySurfaces';
import {StudioAlert} from '../ui';

export type Edge={from:number;to:number;delay:number};
export type Network={nodes:string[];links:Edge[];source:number;start:number};
export type Atlas={structures:{id:string;layer:string}[];frame:Frame;response:{skin:number[];face:Record<string,number>};attribution:string};
export type Visit={node:string;tick:number};
type Props={atlas:Atlas;meshes:Surfaces;network?:Network;visits:Visit[];tick:number;jaw:number};

export function PatientView({atlas,meshes,network,visits,tick,jaw}:Props){
  const canvas=useRef<HTMLCanvasElement>(null),gpu=useRef<ReturnType<typeof renderer>|null>(null);
  const [error,fail]=useState(''),[yaw,rotate]=useState(0);
  const frame=useMemo(()=>{
    // Compact atlas frames omit the fallback arrays. Indexed surfaces are loaded separately.
    const parts=atlas.frame.parts.map(p=>({...p,triangles:p.triangles??[],caps:p.caps??[],contour:p.contour??[]}));
    const body=present({...atlas.frame,parts},atlas.structures,meshes,'all',false,atlas.response.skin,0);
    const skin=new Set(atlas.structures.filter(s=>s.layer==='skin').map(s=>s.id));
    for(const part of body.parts){
      if(network)part.alpha=network.nodes.includes(part.node)?1:skin.has(part.node)?.14:0;
      else{
        part.alpha=skin.has(part.node)||part.node.startsWith('eye.')?1:0;
        if(part.node==='neck'||part.node==='torso'||part.node.startsWith('arm.')){
          const skinTone=part.color.map(x=>x**(1/2.2));
          part.color=[.035,.14,.18];
          part.radialTint={center:[0,1.53,-.027],radius:.113,inner:.108,color:[.13,.32,.36],core:skinTone};
        }
        if(part.node.startsWith('eye.')&&part.surface&&part.world){
          const v=part.surface.vertices,m=part.world;
          const axis=m.slice(8,11),len=Math.hypot(...axis);
          const front=axis.map(x=>x/len),center=part.min.map((x,i)=>(x+part.max[i])/2);
          let depth=0;
          for(let k=0;k<v.length;k+=6){
            const z=front.reduce((s,a,j)=>s+a*(v[k+j]-center[j]),0);
            depth=Math.max(depth,z);
          }
          part.color=[.62,.58,.53];part.gloss=.24;
          part.radialTint={center:center.map((x,j)=>x+front[j]*depth),radius:.0058,inner:.0028,
            color:[.24,.33,.31],core:[.025,.03,.04]};
        }
      }
    }
    return body;
  },[atlas,meshes,network]);
  const head=frame.parts.find(p=>p.node==='scalp');
  const focus=network?frame.parts.filter(p=>network.nodes.includes(p.node)):frame.parts.filter(p=>p.node==='scalp'||p.node==='torso');
  const portrait=head&&{...head,min:[head.min[0],head.min[1]-.18,head.min[2]]};
  const cam=camera(!network&&portrait?[portrait]:focus.length?focus:frame.parts,yaw,0,network ? .91:1.12);
  const rest=useMemo(()=>head?.surface?.vertices.slice(),[head]);
  useEffect(()=>{
    try{gpu.current=renderer(canvas.current!)}catch(e){fail(String(e))}
    return ()=>gpu.current?.dispose();
  },[]);
  useEffect(()=>{
    if(network){
      gpu.current?.draw(frame,cam,{fill:true});return;
    }
    // Apply VITAL expression and speech to lower face vertices in mesh space.
    const mesh=meshes.get('scalp');
    if(head?.surface&&rest&&mesh&&head.world){
      const v=head.surface.vertices,m=head.world,b=mesh.bounds,face=atlas.response.face;
      const smile=(face.mouthSmileLeft||0)-(face.mouthFrownLeft||0);
      for(let k=0;k<v.length;k+=6){
        const x=mesh.xyz[k/2]*b[3],y=mesh.xyz[k/2+1],z=mesh.xyz[k/2+2];
        const w=Math.max(0,1-Math.abs(x)/.065)*Math.max(0,1-Math.abs(y+.53)/.42)*Math.max(0,z);
        const dy=w*(smile*Math.min(1,Math.abs(x)/.025)*.009-Math.max(jaw,face.jawOpen||0)*.015);
        for(let j=0;j<3;j++)v[k+j]=rest[k+j]+dy*m[4+j]/b[4];
      }
    }
    gpu.current?.draw(frame,cam,{fill:true});
  },[frame,yaw,jaw,network,rest]);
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
