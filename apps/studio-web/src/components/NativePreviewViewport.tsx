import { useEffect, useRef, useState, useImperativeHandle, type PointerEvent, type Ref } from 'react';
import { invoke, nativeConnected } from '../bridge';
import type { StudioPreviewCamera, StudioPreviewPick } from '../types';
import { previewCamera, previewExtent, orbitPreview, zoomPreview, previewPickPoint, panPreview, movePreview, lookPreview, focusPreview, previewMotionMs, previewIdleMs, previewPollDelay } from './nativePreviewLogic';
import './NativePreviewViewport.css';

export interface NativePreviewController {
  getCamera():StudioPreviewCamera;
  setCamera(camera:Partial<StudioPreviewCamera>):void;
  focusSelection():void;
  reload():void;
}
export interface NativePreviewViewportProps {
  project:string;
  map?:string;
  title?:string;
  initialCamera?:Partial<StudioPreviewCamera>;
  onPick?:(result:StudioPreviewPick)=>void;
  extensionWidget?:string;
  cameraRevision?:string|number;
  controllerRef?:Ref<NativePreviewController>;
}
const errorText=(e:unknown)=>e instanceof Error?e.message:String(e);
/** Shared image-backed native viewport. No browser renderer or global Scene overlay. */
export default function NativePreviewViewport({project,map='',title='3D preview',initialCamera,onPick,extensionWidget,cameraRevision,controllerRef}:NativePreviewViewportProps){
  const area=useRef<HTMLDivElement>(null);
  const camera=useRef(previewCamera(initialCamera));
  const cameraVersion=useRef(0);
  const extent=useRef({width:384,height:256});
  const lastMotion=useRef(-Infinity);
  const picking=useRef(false);
  const drag=useRef<{id:number;x:number;y:number;travel:number;mode:'orbit'|'pan'|'look'}|null>(null);
  const keys=useRef(new Set<string>());
  const initialRevision=useRef(cameraRevision);
  const displayed=useRef<{session:string;ticket:string;generation:string;width:number;height:number;version:number}|null>(null);
  const hovered=useRef(false);
  const pickSerial=useRef(0);
  const [picked,setPicked]=useState('');
  const [inspection,setInspection]=useState<StudioPreviewPick|null>(null);
  const [visible,setVisible]=useState(false);
  const [image,setImage]=useState('');
  const [status,setStatus]=useState('Waiting for native preview');
  const [revision,setRevision]=useState(0);
  const [ortho,setOrtho]=useState(camera.current.ortho);
  const inspectionRef=useRef<StudioPreviewPick|null>(null);
  inspectionRef.current=inspection;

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
    displayed.current=null;pickSerial.current++;setPicked('');setInspection(null);setImage('');
    if(!project||!visible)return;
    if(!nativeConnected()){setStatus('Native Studio required');return;}
    let stopped=false,session='',ticket:string|undefined,submittedVersion=-1,appliedVersion=-1;
    let imageKey:string|undefined,lastFrameAt=-Infinity,retryAt=0;
    let timer:ReturnType<typeof setTimeout>|undefined;
    const close=(id:string)=>{void invoke('studio.previewSession.close',{session:id}).catch(()=>{});};
    const stop=()=>{stopped=true;displayed.current=null;pickSerial.current++;if(timer!==undefined)clearTimeout(timer);if(session){close(session);session='';}};
    const moving=()=>performance.now()-lastMotion.current<previewMotionMs;
    const schedule=(pending=false)=>{if(!stopped)timer=setTimeout(()=>void step(),previewPollDelay(pending,moving()));};
    const step=async()=>{
      if(stopped||!session)return;
      if(picking.current){schedule(true);return;}
      const id=session;
      try{
        const before=displayed.current;
        const frame=await invoke('studio.previewSession.poll',{
          session:id,displayedTicket:before?.ticket,knownImage:imageKey,
        });
        if(stopped)return;
        if(frame.ready&&frame.ticket===ticket){
          ticket=undefined;
          if(frame.error){
            displayed.current=null;imageKey=undefined;setImage('');setStatus(frame.error);
            retryAt=performance.now()+previewIdleMs;
          }else if(frame.ticket&&frame.generation&&frame.width&&frame.height&&
                   (frame.url?.startsWith('data:image/png;base64,')||
                    (frame.notModified&&frame.imageKey&&frame.imageKey===imageKey))){
            // Display completed intermediate motion frames instead of
            // starving presentation when the user keeps moving the camera.
            displayed.current={session:id,ticket:frame.ticket,generation:frame.generation,
              width:frame.width,height:frame.height,version:submittedVersion};
            if(frame.url)setImage(frame.url);
            imageKey=frame.imageKey;lastFrameAt=performance.now();retryAt=0;setStatus('');
            setInspection(previous=>previous?.objectId===frame.selection?previous:null);
          }else{
            displayed.current=null;imageKey=undefined;setImage('');setStatus('Invalid native preview frame');
            retryAt=performance.now()+previewIdleMs;
          }
        }else if(before&&displayed.current===before&&frame.current===false&&!frame.pending){
          // The source changed or another session evicted the private context.
          // Keep the last image as a visual placeholder, but disable picking.
          displayed.current=null;
        }
        // A dropped generation can retire without an output. Use native
        // pending status, not a local timeout that guesses GPU retirement.
        if(frame.pending){schedule(true);return;}
        ticket=undefined;
        if(picking.current){schedule(true);return;}
        const version=cameraVersion.current;
        if(appliedVersion!==version){
          const c={...camera.current};
          await invoke('studio.previewSession.update',{session:id,camera:c});
          if(stopped)return;
          appliedVersion=version;
        }
        const now=performance.now(),motion=moving();
        const desired=previewExtent(extent.current.width,extent.current.height,motion);
        const shown=displayed.current;
        const needsFrame=!shown||shown.version!==appliedVersion||
          shown.width!==desired.width||shown.height!==desired.height;
        // Hold unchanged images under the pointer for frame-scoped picking.
        // Idle refresh otherwise keeps animated content/asset changes visible.
        if(now>=retryAt&&(needsFrame||(!hovered.current&&now-lastFrameAt>=previewIdleMs))){
          const result=await invoke('studio.previewSession.submit',{session:id,...desired});
          if(stopped)return;
          if(result.accepted&&result.ticket){ticket=result.ticket;submittedVersion=appliedVersion;}
        }
        schedule(!!ticket);
      }catch(e){if(!stopped){setImage('');imageKey=undefined;setStatus(errorText(e));stop();}}
    };
    setStatus('Loading native preview…');
    void (async()=>{
      try{
        const version=cameraVersion.current;
        const result=await invoke('studio.previewSession.open',{map:map||undefined,camera:{...camera.current},extensionWidget});
        if(stopped){close(result.session);return;}
        session=result.session;appliedVersion=version;
        await step();
      }catch(e){if(!stopped){setStatus(errorText(e));stop();}}
    })();
    window.addEventListener('pagehide',stop);
    return()=>{window.removeEventListener('pagehide',stop);stop();};
  },[project,map,visible,revision,extensionWidget]);

  const change=(c:StudioPreviewCamera)=>{
    if((Object.keys(c) as (keyof StudioPreviewCamera)[]).every(k=>c[k]===camera.current[k]))return;
    camera.current=c;cameraVersion.current++;lastMotion.current=performance.now();
    pickSerial.current++;setPicked('');setOrtho(c.ortho);
  };
  const focus=()=>{
    const bounds=inspectionRef.current?.focus;
    if(bounds)change(focusPreview(camera.current,bounds,extent.current.width,extent.current.height));
  };
  useImperativeHandle(controllerRef,()=>({
    getCamera:()=>({...camera.current}),
    setCamera:c=>change(previewCamera({...camera.current,...c})),
    focusSelection:focus,
    reload:()=>setRevision(v=>v+1),
  }));
  // A Lua widget may issue an explicit camera command by changing the revision.
  // Normal window(ctx) re-evaluation does not reset a user's camera.
  useEffect(()=>{
    if(initialRevision.current===cameraRevision)return;
    initialRevision.current=cameraRevision;
    if(cameraRevision!==undefined)change(previewCamera(initialCamera));
  },[cameraRevision,initialCamera]);
  useEffect(()=>{
    const node=area.current;if(!node||!visible)return;
    const allowed=new Set(['KeyW','KeyA','KeyS','KeyD','KeyQ','KeyE','ShiftLeft','ShiftRight']);
    const clear=()=>keys.current.clear();
    const down=(e:KeyboardEvent)=>{
      if(e.target!==node||e.ctrlKey||e.metaKey||e.altKey)return;
      if(e.code==='KeyF'){e.preventDefault();if(!e.repeat)focus();return;}
      if(allowed.has(e.code)){e.preventDefault();e.stopPropagation();keys.current.add(e.code);}
    };
    const up=(e:KeyboardEvent)=>{if(keys.current.delete(e.code)){e.preventDefault();e.stopPropagation();}};
    node.addEventListener('keydown',down);node.addEventListener('keyup',up);
    node.addEventListener('blur',clear);window.addEventListener('blur',clear);
    document.addEventListener('visibilitychange',clear);
    let handle=0,last=performance.now();
    const tick=(now:number)=>{
      const dt=(now-last)/1000;last=now;
      const k=keys.current,axis=(a:string,b:string)=>Number(k.has(a))-Number(k.has(b));
      const r=axis('KeyD','KeyA'),u=axis('KeyE','KeyQ'),f=axis('KeyW','KeyS');
      if(document.activeElement===node&&!document.hidden&&(r||u||f))
        change(movePreview(camera.current,r,u,f,dt,k.has('ShiftLeft')||k.has('ShiftRight')));
      handle=requestAnimationFrame(tick);
    };
    handle=requestAnimationFrame(tick);
    return()=>{clear();cancelAnimationFrame(handle);node.removeEventListener('keydown',down);node.removeEventListener('keyup',up);
      node.removeEventListener('blur',clear);window.removeEventListener('blur',clear);document.removeEventListener('visibilitychange',clear);};
  },[visible]);
  const pick=async(x:number,y:number)=>{
    const shown=displayed.current,node=area.current;
    if(picking.current||!shown||!node||shown.version!==cameraVersion.current)return;
    const rect=node.getBoundingClientRect();
    const point=previewPickPoint(x-rect.left,y-rect.top,rect.width,rect.height,shown.width,shown.height);
    if(!point)return;
    const serial=++pickSerial.current;
    picking.current=true;
    try{
      const result=await invoke('studio.previewSession.pick',{session:shown.session,ticket:shown.ticket,generation:shown.generation,...point});
      if(serial!==pickSerial.current||displayed.current!==shown)return;
      if(!result.available){displayed.current=null;setPicked('Frame changed; click again after refresh');return;}
      setPicked(result.extensionError||result.extensionStatus||(result.hit?(result.entityId||result.objectId||'Object'):'No object'));
      setInspection(result.hit?result:null);
      displayed.current=null; // request a new frame containing the native outline
      onPick?.(result);
    }catch(e){if(serial===pickSerial.current)setPicked(errorText(e));}
    finally{picking.current=false;}
  };
  const down=(e:PointerEvent<HTMLDivElement>)=>{
    if(e.button!==0&&e.button!==1&&e.button!==2)return;
    e.preventDefault();e.currentTarget.focus({preventScroll:true});e.currentTarget.setPointerCapture(e.pointerId);
    const mode=e.button===1||e.shiftKey?'pan':e.button===2?'look':'orbit';
    drag.current={id:e.pointerId,x:e.clientX,y:e.clientY,travel:0,mode};
  };
  const move=(e:PointerEvent<HTMLDivElement>)=>{
    const d=drag.current;if(!d||d.id!==e.pointerId)return;
    const dx=e.clientX-d.x,dy=e.clientY-d.y;
    const travel=d.travel+Math.hypot(dx,dy);
    if(travel>4){
      if(d.mode==='pan')change(panPreview(camera.current,dx,dy,e.currentTarget.clientHeight));
      else if(d.mode==='look')change(lookPreview(camera.current,dx,dy));
      else change(orbitPreview(camera.current,dx,dy));
    }
    drag.current={...d,x:e.clientX,y:e.clientY,travel};
  };
  const end=(e:PointerEvent<HTMLDivElement>)=>{
    const d=drag.current;if(d?.id!==e.pointerId)return;drag.current=null;
    if(e.type==='pointerup'&&d.mode==='orbit'&&d.travel+Math.hypot(e.clientX-d.x,e.clientY-d.y)<=4)void pick(e.clientX,e.clientY);
  };
  useEffect(()=>{
    const node=area.current;if(!node)return;
    const wheel=(e:WheelEvent)=>{e.preventDefault();change(zoomPreview(camera.current,e.deltaY));};
    node.addEventListener('wheel',wheel,{passive:false});
    return()=>node.removeEventListener('wheel',wheel);
  },[]);
  return <section className="native-preview">
    <div className="native-preview__bar"><strong>{title}</strong>
      <button type="button" className="au-button au-button--sm" onClick={()=>change({...camera.current,ortho:!camera.current.ortho})}>{ortho?'Ortho':'Perspective'}</button>
      <button type="button" className="au-button au-button--sm" onClick={focus} disabled={!inspection?.focus}>Focus (F)</button>
      <button type="button" className="au-button au-button--sm" onClick={()=>change(previewCamera(initialCamera))}>Reset</button>
      <button type="button" className="au-button au-button--sm" onClick={()=>setRevision(v=>v+1)}>Reload</button>
    </div>
    <div ref={area} className="native-preview__area" tabIndex={0} aria-label={title+' camera controls'}
      onContextMenu={e=>{e.preventDefault();e.stopPropagation();}} onPointerDown={down} onPointerMove={move}
      onPointerEnter={()=>{hovered.current=true;}} onPointerLeave={()=>{hovered.current=false;}}
      onPointerUp={end} onPointerCancel={end} onLostPointerCapture={end}>
      {image&&<img src={image} alt={title} draggable={false}/>}
      {status&&<span className="native-preview__status" role="status">{status}</span>}
    </div>
    <small className="native-preview__hint">Click: pick · Left: orbit · Middle/Shift: pan · Right: look · WASD/QE: fly · Wheel: zoom{picked?' · '+picked:''}</small>
    {inspection&&<details className="native-preview__inspector" open>
      <summary>Preview selection · {inspection.entityId||inspection.objectId}</summary>
      {inspection.inspector&&<dl>
        <dt>Type</dt><dd>{inspection.inspector.type}</dd>
        <dt>Asset</dt><dd>{inspection.inspector.asset||'—'}</dd>
        <dt>Owner</dt><dd>{inspection.inspector.owner}</dd>
        <dt>Position</dt><dd>{inspection.inspector.x}, {inspection.inspector.z}</dd>
        {inspection.inspector.body&&<><dt>Body / face</dt><dd>{inspection.inspector.body} / {inspection.inspector.face}</dd></>}
        <dt>Components</dt><dd>{inspection.inspector.components.join(', ')||'—'}</dd>
      </dl>}
      <small>Read-only · revision {inspection.revision}</small>
    </details>}
  </section>;
}
