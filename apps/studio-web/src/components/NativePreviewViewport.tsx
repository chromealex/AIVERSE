import { useEffect, useRef, useState, useImperativeHandle, type PointerEvent, type Ref } from 'react';
import { invoke, nativeConnected } from '../bridge';
import type { StudioPreviewCamera, StudioPreviewPick, StudioPreviewInputSample, StudioPreviewTouch, StudioPreviewPad, StudioNavigationDevices } from '../types';
import { previewCamera, previewPickPoint, focusPreview, previewMotionMs, previewIdleMs, previewPollDelay } from './nativePreviewLogic';
import { qualityExtent, shouldSubmitPreview, type PreviewQuality } from '../nativePreviewQuality';
import { PreviewTelemetry, type PreviewTelemetrySnapshot } from '../nativePreviewTelemetry';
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
const padButtonNames=['A','B','X','Y','LB','RB','Back','Start','L3','R3','D-pad up','D-pad down','D-pad left','D-pad right','Guide'];
/** Shared image-backed native viewport. No browser renderer or global Scene overlay. */
export default function NativePreviewViewport({project,map='',title='3D preview',initialCamera,onPick,extensionWidget,cameraRevision,controllerRef}:NativePreviewViewportProps){
  const area=useRef<HTMLDivElement>(null);
  const camera=useRef(previewCamera(initialCamera));
  const cameraVersion=useRef(0);
  const extent=useRef({width:384,height:256});
  const lastMotion=useRef(-Infinity);
  const drag=useRef<{id:number;x:number;y:number}|null>(null);
  const keys=useRef(new Set<string>());
  const inputQueue=useRef<StudioPreviewInputSample[]>([]);
  const buttons=useRef(0);
  const touches=useRef(new Set<number>());
  const padIndex=useRef<number|null>(null);
  const initialRevision=useRef(cameraRevision);
  const displayed=useRef<{session:string;ticket:string;generation:string;width:number;height:number;version:number}|null>(null);
  const hovered=useRef(false);
  const onPickRef=useRef(onPick);onPickRef.current=onPick;
  const [picked,setPicked]=useState('');
  const [inspection,setInspection]=useState<StudioPreviewPick|null>(null);
  const [visible,setVisible]=useState(false);
  const [image,setImage]=useState('');
  const [status,setStatus]=useState('Waiting for native preview');
  const [revision,setRevision]=useState(0);
  const [ortho,setOrtho]=useState(camera.current.ortho);
  const [quality,setQuality]=useState<PreviewQuality>('balanced');
  const [autoRefresh,setAutoRefresh]=useState(true);
  const [frameSize,setFrameSize]=useState('');
  const [telemetry,setTelemetry]=useState<PreviewTelemetrySnapshot|null>(null);
  const qualityRef=useRef<PreviewQuality>('balanced');
  const autoRefreshRef=useRef(true);
  const [bindingKeys,setBindingKeys]=useState<string[]>([]);
  const [deviceBindings,setDeviceBindings]=useState<StudioNavigationDevices|undefined>();
  const inspectionRef=useRef<StudioPreviewPick|null>(null);
  inspectionRef.current=inspection;

  useEffect(()=>{
    const node=area.current;if(!node)return;
    let intersecting=true;
    const visibility=()=>setVisible(intersecting&&!document.hidden);
    const resize=()=>{const r=node.getBoundingClientRect();extent.current={width:r.width,height:r.height};};
    const ro=new ResizeObserver(resize);ro.observe(node);resize();
    const io=new IntersectionObserver(entries=>{intersecting=entries.some(e=>e.isIntersecting);visibility();});
    io.observe(node);document.addEventListener('visibilitychange',visibility);visibility();
    return()=>{ro.disconnect();io.disconnect();document.removeEventListener('visibilitychange',visibility);};
  },[]);
  useEffect(()=>{
    displayed.current=null;setPicked('');setInspection(null);setImage('');setFrameSize('');setTelemetry(null);setBindingKeys([]);setDeviceBindings(undefined);
    inputQueue.current=[];keys.current.clear();buttons.current=0;drag.current=null;touches.current.clear();padIndex.current=null;
    if(!project||!visible)return;
    if(!nativeConnected()){setStatus('Native Studio required');return;}
    let stopped=false,session='',ticket:string|undefined,submittedVersion=-1,appliedVersion=-1;
    let imageKey:string|undefined,lastFrameAt=-Infinity,retryAt=0;
    let timer:ReturnType<typeof setTimeout>|undefined;
    const metrics=new PreviewTelemetry();let lastPublished=-Infinity;
    const publish=(force=false)=>{const now=performance.now();if(!stopped&&(force||now-lastPublished>=1000)){lastPublished=now;setTelemetry(metrics.snapshot(now));}};
    const close=(id:string)=>{void invoke('studio.previewSession.close',{session:id}).catch(()=>{});};
    const stop=()=>{stopped=true;displayed.current=null;inputQueue.current=[];keys.current.clear();buttons.current=0;drag.current=null;touches.current.clear();padIndex.current=null;if(timer!==undefined)clearTimeout(timer);if(session){close(session);session='';}};
    const moving=()=>performance.now()-lastMotion.current<previewMotionMs;
    const schedule=(pending=false)=>{if(!stopped){publish();timer=setTimeout(()=>void step(),previewPollDelay(pending,moving()));}};
    const step=async()=>{
      if(stopped||!session)return;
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
            metrics.fail();
            displayed.current=null;imageKey=undefined;setImage('');setFrameSize('');setStatus(frame.error);
            retryAt=performance.now()+previewIdleMs;
          }else if(frame.ticket&&frame.generation&&frame.width&&frame.height&&
                   (frame.url?.startsWith('data:image/png;base64,')||
                    (frame.notModified&&frame.imageKey&&frame.imageKey===imageKey))){
            // Display completed intermediate motion frames instead of
            // starving presentation when the user keeps moving the camera.
            displayed.current={session:id,ticket:frame.ticket,generation:frame.generation,
              width:frame.width,height:frame.height,version:submittedVersion};
            metrics.deliver(performance.now(),frame.url);
            if(frame.url)setImage(frame.url);
            setFrameSize(frame.width+' × '+frame.height);
            imageKey=frame.imageKey;lastFrameAt=performance.now();retryAt=0;setStatus('');
            setInspection(previous=>previous?.objectId===frame.selection?previous:null);
          }else{
            metrics.fail();
            displayed.current=null;imageKey=undefined;setImage('');setFrameSize('');setStatus('Invalid native preview frame');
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
        if(ticket)metrics.retire();
        ticket=undefined;
        const version=cameraVersion.current;
        if(appliedVersion!==version){
          const c={...camera.current};
          await invoke('studio.previewSession.update',{session:id,camera:c});
          if(stopped)return;
          appliedVersion=version;
          if(version!==cameraVersion.current){schedule();return;}
        }
        // Drain physical input only after native retirement. One owner-scoped
        // InputFlow resolves bindings, chords and camera motion on the host.
        if(inputQueue.current.length){
          const beforeInput=cameraVersion.current;
          const samples=inputQueue.current.splice(0,64);
          const result=await invoke('studio.previewSession.input',{session:id,samples});
          if(stopped)return;
          if(cameraVersion.current!==beforeInput){schedule();return;}
          if(result.changed){
            camera.current=result.camera;cameraVersion.current++;
            setPicked('');setOrtho(result.camera.ortho);lastMotion.current=performance.now();
          }
          appliedVersion=cameraVersion.current;
          if(result.pickDenied)setPicked('Picking not granted');
          if(result.pick){
            const hit=result.pick;
            if(!hit.available){displayed.current=null;setPicked('Frame changed; click again after refresh');}
            else{
              setPicked(hit.extensionError||hit.extensionStatus||(hit.hit?(hit.entityId||hit.objectId||'Object'):'No object'));
              setInspection(hit.hit?hit:null);
              displayed.current=null;
              onPickRef.current?.(hit);
            }
          }
          if(result.focus)focus();
          if(appliedVersion!==cameraVersion.current){schedule();return;}
        }
        const now=performance.now(),motion=moving();
        const desired=qualityExtent(extent.current.width,extent.current.height,motion,qualityRef.current);
        const shown=displayed.current;
        const needsFrame=!shown||shown.version!==appliedVersion||
          shown.width!==desired.width||shown.height!==desired.height;
        // Hold unchanged images under the pointer for frame-scoped picking.
        // Idle refresh otherwise keeps animated content/asset changes visible.
        if(shouldSubmitPreview(now,retryAt,needsFrame,autoRefreshRef.current,hovered.current,lastFrameAt,previewIdleMs)){
          const startedAt=performance.now();
          const result=await invoke('studio.previewSession.submit',{session:id,...desired});
          if(stopped)return;
          if(result.accepted&&result.ticket){ticket=result.ticket;submittedVersion=appliedVersion;metrics.admit(startedAt);}
          else if(!result.accepted)metrics.reject();
          else throw new Error('Accepted preview submission missing ticket');
        }
        schedule(!!ticket);
      }catch(e){if(!stopped){metrics.rpcError();publish(true);setImage('');setFrameSize('');imageKey=undefined;setStatus(errorText(e));stop();}}
    };
    setStatus('Loading native preview…');
    void (async()=>{
      try{
        const version=cameraVersion.current;
        const result=await invoke('studio.previewSession.open',{map:map||undefined,camera:{...camera.current},extensionWidget});
        if(stopped){close(result.session);return;}
        session=result.session;appliedVersion=version;
        if(result.bindings?.length===7)setBindingKeys(result.bindings.map(b=>b.key));
        setDeviceBindings(result.devices);
        await step();
      }catch(e){if(!stopped){metrics.rpcError();publish(true);setStatus(errorText(e));stop();}}
    })();
    window.addEventListener('pagehide',stop);
    return()=>{window.removeEventListener('pagehide',stop);stop();};
  },[project,map,visible,revision,extensionWidget]);

  const change=(c:StudioPreviewCamera)=>{
    if((Object.keys(c) as (keyof StudioPreviewCamera)[]).every(k=>c[k]===camera.current[k]))return;
    // Preserve queued release/cancel samples during programmatic camera updates.
    camera.current=c;cameraVersion.current++;lastMotion.current=performance.now();
    setPicked('');setOrtho(c.ortho);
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
  // DOM adapter only: retain physical state, never map it to camera actions.
  const enqueue=(dx=0,dy=0,wheel=0,seconds=0,shift=false,pick?:StudioPreviewInputSample['pick'],touch?:StudioPreviewTouch,pad?:StudioPreviewPad,nativePad=false)=>{
    if(!visible)return;
    const physical=[...keys.current];
    if(shift&&!physical.includes('ShiftLeft')&&!physical.includes('ShiftRight'))physical.push('ShiftLeft');
    const clamp=(n:number,limit:number)=>Math.max(-limit,Math.min(limit,Number.isFinite(n)?n:0));
    const q=inputQueue.current;
    if(q.length>=64){cancelInput();return;} // do not lose press/release edges
    q.push({cancel:false,buttons:buttons.current,keys:physical,dx:clamp(dx,4096),dy:clamp(dy,4096),
      wheel:clamp(wheel,8192),height:Math.max(2,Math.min(16384,area.current?.clientHeight??2)),
      seconds:Math.max(0,Math.min(.1,seconds)),pick,touch,pad,nativePad:nativePad||undefined});
    if(dx||dy||wheel||touch?.phase==='move'||(seconds&&keys.current.size)||pad?.axes?.some(v=>Math.abs(v)>.15)||pad?.buttons?.some(v=>v>.15))lastMotion.current=performance.now();
  };
  const cancelInput=()=>{
    keys.current.clear();buttons.current=0;drag.current=null;touches.current.clear();padIndex.current=null;
    inputQueue.current=[{cancel:true}];
  };
  useEffect(()=>{
    const node=area.current;if(!node||!visible)return;
    const allowed=(code:string)=>/^Key[A-Z]$/.test(code)||code==='ShiftLeft'||code==='ShiftRight';
    const down=(e:KeyboardEvent)=>{
      if(e.target!==node||e.ctrlKey||e.metaKey||e.altKey||!allowed(e.code))return;
      e.preventDefault();e.stopPropagation();
      if(!keys.current.has(e.code)){keys.current.add(e.code);enqueue();}
    };
    const up=(e:KeyboardEvent)=>{if(keys.current.delete(e.code)){e.preventDefault();e.stopPropagation();enqueue();}};
    node.addEventListener('keydown',down);node.addEventListener('keyup',up);
    node.addEventListener('blur',cancelInput);window.addEventListener('blur',cancelInput);
    document.addEventListener('visibilitychange',cancelInput);
    let last=performance.now();
    const timer=setInterval(()=>{
      const now=performance.now(),dt=(now-last)/1000;last=now;
      if(document.activeElement!==node||document.hidden||!document.hasFocus())return;
      // Poll the browser's standard physical layout only for the focused
      // viewport; do not call the engine's native gamepad backend again.
      let pad:Gamepad|undefined;
      try{
        pad=Array.from(navigator.getGamepads?.()??[]).find((p):p is Gamepad=>!!p&&p.connected&&p.mapping==='standard'&&p.axes.length>=4&&p.buttons.length>=17);
      }catch{ /* WebViews can disable the API. */ }
      if(padIndex.current!==null&&padIndex.current!==pad?.index){
        padIndex.current=null;enqueue(0,0,0,0,false,undefined,undefined,{connected:false});
      }
      if(pad){
        padIndex.current=pad.index;
        enqueue(0,0,0,dt,false,undefined,undefined,{connected:true,axes:pad.axes.slice(0,4),buttons:pad.buttons.slice(0,17).map(b=>b.value)});
      }else if(!inputQueue.current.some(s=>s.nativePad))enqueue(0,0,0,dt,false,undefined,undefined,undefined,true);
    },50);
    return()=>{cancelInput();clearInterval(timer);node.removeEventListener('keydown',down);node.removeEventListener('keyup',up);
      node.removeEventListener('blur',cancelInput);window.removeEventListener('blur',cancelInput);document.removeEventListener('visibilitychange',cancelInput);};
  },[visible]);
  // Geometry-only conversion of the actual displayed frame. Native InputFlow
  // decides whether a release is Select; the DOM never resolves the action.
  const framePoint=(x:number,y:number):StudioPreviewInputSample['pick']=>{
    const shown=displayed.current,node=area.current;
    if(!shown||!node||shown.version!==cameraVersion.current)return;
    const rect=node.getBoundingClientRect();
    const point=previewPickPoint(x-rect.left,y-rect.top,rect.width,rect.height,shown.width,shown.height);
    return point?{ticket:shown.ticket,generation:shown.generation,...point}:undefined;
  };
  const touchSample=(e:PointerEvent<HTMLDivElement>,phase:StudioPreviewTouch['phase']):StudioPreviewTouch=>{
    const rect=e.currentTarget.getBoundingClientRect();
    const bound=(v:number)=>Math.max(-32768,Math.min(32768,v));
    return {phase,id:e.pointerId,x:bound(e.clientX-rect.left),y:bound(e.clientY-rect.top)};
  };
  const down=(e:PointerEvent<HTMLDivElement>)=>{
    if(e.pointerType==='touch'){
      if(touches.current.size>=2||touches.current.has(e.pointerId))return;
      e.preventDefault();e.currentTarget.focus({preventScroll:true});e.currentTarget.setPointerCapture(e.pointerId);
      touches.current.add(e.pointerId);
      enqueue(0,0,0,0,false,undefined,touchSample(e,'begin'));return;
    }
    if(e.button!==0&&e.button!==1&&e.button!==2)return;
    e.preventDefault();e.currentTarget.focus({preventScroll:true});e.currentTarget.setPointerCapture(e.pointerId);
    buttons.current=e.buttons&7;
    drag.current={id:e.pointerId,x:e.clientX,y:e.clientY};
    enqueue(0,0,0,0,e.shiftKey);
  };
  const move=(e:PointerEvent<HTMLDivElement>)=>{
    if(e.pointerType==='touch'){
      if(touches.current.has(e.pointerId))enqueue(0,0,0,0,false,undefined,touchSample(e,'move'));
      return;
    }
    const d=drag.current;if(!d||d.id!==e.pointerId)return;
    const dx=e.clientX-d.x,dy=e.clientY-d.y;
    buttons.current=e.buttons&7;
    drag.current={...d,x:e.clientX,y:e.clientY};
    enqueue(dx,dy,0,0,e.shiftKey);
  };
  const end=(e:PointerEvent<HTMLDivElement>)=>{
    if(e.pointerType==='touch'){
      if(!touches.current.delete(e.pointerId))return;
      if(e.type!=='pointerup'){cancelInput();return;}
      enqueue(0,0,0,0,false,framePoint(e.clientX,e.clientY),touchSample(e,'end'));return;
    }
    const d=drag.current;if(d?.id!==e.pointerId)return;drag.current=null;
    buttons.current=e.buttons&7;
    if(e.type!=='pointerup'){cancelInput();return;}
    enqueue(e.clientX-d.x,e.clientY-d.y,0,0,e.shiftKey,framePoint(e.clientX,e.clientY));
  };
  useEffect(()=>{
    const node=area.current;if(!node||!visible)return;
    const wheel=(e:WheelEvent)=>{e.preventDefault();enqueue(0,0,e.deltaY*(e.deltaMode===1?16:e.deltaMode===2?node.clientHeight:1),0,e.shiftKey);};
    node.addEventListener('wheel',wheel,{passive:false});
    return()=>node.removeEventListener('wheel',wheel);
  },[visible]);
  return <section className="native-preview">
    <div className="native-preview__bar"><strong>{title}</strong>
      <button type="button" className="au-button au-button--sm" onClick={()=>change({...camera.current,ortho:!camera.current.ortho})}>{ortho?'Ortho':'Perspective'}</button>
      <button type="button" className="au-button au-button--sm" onClick={focus} disabled={!inspection?.focus}>Focus{bindingKeys.length===7?' ('+bindingKeys[6]+')':''}</button>
      <button type="button" className="au-button au-button--sm" onClick={()=>change(previewCamera(initialCamera))}>Reset</button>
      <button type="button" className="au-button au-button--sm" onClick={()=>setRevision(v=>v+1)}>Reload</button>
    </div>
    <div className="native-preview__quality">
      <label>Quality <select aria-label={title+' preview quality'} value={quality} onChange={e=>{
        const next=e.currentTarget.value as PreviewQuality;qualityRef.current=next;setQuality(next);
      }}>
        <option value="performance">Performance</option>
        <option value="balanced">Balanced</option>
        <option value="detail">Detail</option>
      </select></label>
      <label title="Refresh unchanged views periodically"><input type="checkbox" checked={autoRefresh} onChange={e=>{
        autoRefreshRef.current=e.currentTarget.checked;setAutoRefresh(e.currentTarget.checked);
      }}/> Live refresh</label>
      {frameSize&&<small title="Last displayed native frame resolution">{frameSize} px</small>}
    </div>
    <div ref={area} className="native-preview__area" tabIndex={0} aria-label={title+' camera controls'}
      onContextMenu={e=>{e.preventDefault();e.stopPropagation();}} onPointerDown={down} onPointerMove={move}
      onPointerEnter={()=>{hovered.current=true;}} onPointerLeave={()=>{hovered.current=false;}}
      onPointerUp={end} onPointerCancel={end} onLostPointerCapture={end}>
      {image&&<img src={image} alt={title} draggable={false}/>}
      {status&&<span className="native-preview__status" role="status">{status}</span>}
    </div>
    <small className="native-preview__hint">Click: pick · Left: orbit/pan (ortho) · {deviceBindings?.swapMouse?'Right':'Middle'}/Shift: pan · {deviceBindings?.swapMouse?'Middle':'Right'}: look · {bindingKeys.length===7?bindingKeys.slice(0,4).join('/')+' / '+bindingKeys[4]+'/'+bindingKeys[5]+': fly':'Fly: configured keys'} · Wheel: zoom · Touch: drag / pinch · Pad: {deviceBindings?.swapSticks?'right move / left look':'left move / right look'}; {deviceBindings?.swapTriggers?'RT out / LT in':'LT out / RT in'}{deviceBindings?.padButtons.length===3?' · '+deviceBindings.padButtons.map((b,i)=>['Up','Down','Focus'][i]+' '+(padButtonNames[b]??'?')).join(' / '):''}{picked?' · '+picked:''}</small>
    {telemetry&&<details className="native-preview__telemetry">
      <summary>Preview delivery statistics</summary>
      <dl>
        <dt>Last delivery</dt><dd>{telemetry.lastLatencyMs===null?'—':Math.round(telemetry.lastLatencyMs)+' ms'}</dd>
        <dt>Mean delivery (5 s)</dt><dd>{telemetry.meanLatencyMs===null?'—':Math.round(telemetry.meanLatencyMs)+' ms'}</dd>
        <dt>Frames / new images (5 s)</dt><dd>{telemetry.deliveryHz.toFixed(1)} / {telemetry.imageHz.toFixed(1)} Hz</dd>
        <dt>PNG payload (5 s)</dt><dd>{(telemetry.pngBytesPerSecond/1024).toFixed(1)} KiB/s</dd>
        <dt>Total PNG payload</dt><dd>{(telemetry.totalPngBytes/1024).toFixed(1)} KiB</dd>
        <dt>Accepted / delivered</dt><dd>{telemetry.accepted} / {telemetry.delivered}</dd>
        <dt>Unchanged images</dt><dd>{telemetry.unchanged}</dd>
        <dt>Backpressure / retired</dt><dd>{telemetry.backpressured} / {telemetry.retired}</dd>
        <dt>Failed / RPC errors</dt><dd>{telemetry.failed} / {telemetry.rpcErrors}</dd>
        <dt>Local pending frame</dt><dd>{telemetry.pending?'1 / 1':'0 / 1'}</dd>
      </dl>
      <small>Client-observed submit-to-reply time; not GPU timing. PNG bytes exclude base64 and RPC overhead.</small>
    </details>}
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
