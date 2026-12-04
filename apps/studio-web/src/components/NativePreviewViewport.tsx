import { useEffect, useRef, useState, type PointerEvent } from 'react';
import { invoke, nativeConnected } from '../bridge';
import type { StudioPreviewCamera } from '../types';
import { previewCamera, previewExtent, orbitPreview, zoomPreview } from './nativePreviewLogic';
import './NativePreviewViewport.css';

export interface NativePreviewViewportProps {
  project:string;
  map?:string;
  title?:string;
  initialCamera?:Partial<StudioPreviewCamera>;
}
const errorText=(e:unknown)=>e instanceof Error?e.message:String(e);
/** Shared image-backed native viewport. No browser renderer or global Scene overlay. */
export default function NativePreviewViewport({project,map='',title='3D preview',initialCamera}:NativePreviewViewportProps){
  const area=useRef<HTMLDivElement>(null);
  const camera=useRef(previewCamera(initialCamera));
  const cameraVersion=useRef(0);
  const extent=useRef({width:384,height:256});
  const drag=useRef<{id:number;x:number;y:number}|null>(null);
  const [visible,setVisible]=useState(false);
  const [image,setImage]=useState('');
  const [status,setStatus]=useState('Waiting for native preview');
  const [revision,setRevision]=useState(0);
  const [ortho,setOrtho]=useState(camera.current.ortho);

  useEffect(()=>{
    const node=area.current;if(!node)return;
    let intersecting=true;
    const visibility=()=>setVisible(intersecting&&!document.hidden);
    const resize=()=>{const r=node.getBoundingClientRect();extent.current=previewExtent(r.width,r.height);};
    const ro=new ResizeObserver(resize);ro.observe(node);resize();
    const io=new IntersectionObserver(entries=>{intersecting=entries.some(e=>e.isIntersecting);visibility();});
    io.observe(node);document.addEventListener('visibilitychange',visibility);visibility();
    return()=>{ro.disconnect();io.disconnect();document.removeEventListener('visibilitychange',visibility);};
  },[]);
  useEffect(()=>{
    setImage('');
    if(!project||!visible)return;
    if(!nativeConnected()){setStatus('Native Studio required');return;}
    let stopped=false,session='',ticket:string|undefined,submittedVersion=-1,appliedVersion=-1;
    let timer:ReturnType<typeof setTimeout>|undefined;
    const close=(id:string)=>{void invoke('studio.previewSession.close',{session:id}).catch(()=>{});};
    const stop=()=>{stopped=true;if(timer!==undefined)clearTimeout(timer);if(session){close(session);session='';}};
    const schedule=()=>{if(!stopped)timer=setTimeout(()=>void step(),180);};
    const step=async()=>{
      if(stopped||!session)return;
      const id=session;
      try{
        const version=cameraVersion.current;
        if(appliedVersion!==version){
          const c={...camera.current};
          await invoke('studio.previewSession.update',{session:id,camera:c});
          if(stopped)return;
          appliedVersion=version;ticket=undefined;
        }
        const frame=await invoke('studio.previewSession.poll',{session:id});
        if(stopped)return;
        if(frame.ready&&frame.ticket===ticket){
          ticket=undefined;
          if(submittedVersion===cameraVersion.current){
            if(frame.error){setImage('');setStatus(frame.error);}
            else if(frame.url?.startsWith('data:image/png;base64,')){setImage(frame.url);setStatus('');}
            else {setImage('');setStatus('Invalid native preview frame');}
          }
        }
        // A dropped generation has no completion. Retrying submit is safe:
        // native backpressure rejects while an older ticket is outstanding.
        if(appliedVersion===cameraVersion.current){
          const result=await invoke('studio.previewSession.submit',{session:id,...extent.current});
          if(stopped)return;
          if(result.accepted&&result.ticket){ticket=result.ticket;submittedVersion=appliedVersion;}
        }
        schedule();
      }catch(e){if(!stopped){setImage('');setStatus(errorText(e));stop();}}
    };
    setStatus('Loading native preview…');
    void (async()=>{
      try{
        const version=cameraVersion.current;
        const result=await invoke('studio.previewSession.open',{map:map||undefined,camera:{...camera.current}});
        if(stopped){close(result.session);return;}
        session=result.session;appliedVersion=version;
        await step();
      }catch(e){if(!stopped){setStatus(errorText(e));stop();}}
    })();
    window.addEventListener('pagehide',stop);
    return()=>{window.removeEventListener('pagehide',stop);stop();};
  },[project,map,visible,revision]);

  const change=(c:StudioPreviewCamera)=>{camera.current=c;cameraVersion.current++;setOrtho(c.ortho);};
  const down=(e:PointerEvent<HTMLDivElement>)=>{
    if(e.button!==0)return;e.currentTarget.setPointerCapture(e.pointerId);
    drag.current={id:e.pointerId,x:e.clientX,y:e.clientY};
  };
  const move=(e:PointerEvent<HTMLDivElement>)=>{
    const d=drag.current;if(!d||d.id!==e.pointerId)return;
    change(orbitPreview(camera.current,e.clientX-d.x,e.clientY-d.y));
    drag.current={id:d.id,x:e.clientX,y:e.clientY};
  };
  const end=(e:PointerEvent<HTMLDivElement>)=>{if(drag.current?.id===e.pointerId)drag.current=null;};
  useEffect(()=>{
    const node=area.current;if(!node)return;
    const wheel=(e:WheelEvent)=>{e.preventDefault();change(zoomPreview(camera.current,e.deltaY));};
    node.addEventListener('wheel',wheel,{passive:false});
    return()=>node.removeEventListener('wheel',wheel);
  },[]);
  return <section className="native-preview">
    <div className="native-preview__bar"><strong>{title}</strong>
      <button type="button" className="au-button au-button--sm" onClick={()=>change({...camera.current,ortho:!camera.current.ortho})}>{ortho?'Ortho':'Perspective'}</button>
      <button type="button" className="au-button au-button--sm" onClick={()=>change(previewCamera(initialCamera))}>Reset</button>
      <button type="button" className="au-button au-button--sm" onClick={()=>setRevision(v=>v+1)}>Reload</button>
    </div>
    <div ref={area} className="native-preview__area" onPointerDown={down} onPointerMove={move}
      onPointerUp={end} onPointerCancel={end} onLostPointerCapture={end}>
      {image&&<img src={image} alt={title} draggable={false}/>}
      {status&&<span className="native-preview__status" role="status">{status}</span>}
    </div>
    <small className="native-preview__hint">Drag to orbit · Scroll to zoom</small>
  </section>;
}
