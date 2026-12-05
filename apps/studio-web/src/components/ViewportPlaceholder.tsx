import { useCallback, useEffect, useRef, useState } from 'react';
import { shortcutKey } from '../keyboard';
import { Box } from 'lucide-react';
import type { StudioPreviewTouch, StudioPreviewPad } from '../types';
import { invoke, nativeConnected, onNativeEvent } from '../bridge';
import SceneAxisGizmo from './SceneAxisGizmo';
import { dockDragActive, forgetViewportRect, viewportRectChanged, visibleViewport, watchDockDrag, watchOverlays } from '../nativeOverlay';
import {
  DEFAULT_SCENE_CAMERA, isSceneCameraState,
  type SceneCameraState
} from '../panels/sceneCamera';

type ScenePointerRequest=Extract<Parameters<typeof invoke<'studio.viewportInput'>>[1],
  {kind:'scenePointer'|'sceneKey'|'cameraDevice'|'cameraPhysical'}>;
type SceneQueuedInput={sample:ScenePointerRequest;start:boolean;renew:boolean;epoch:number};
type PhysicalModifiers={buttons:number;alt:boolean;command:boolean;ctrl:boolean;shift:boolean};
const DEFAULT_NAV_KEYS=['W','S','A','D','E','Q','F'];
// Unity also moves the Scene camera with arrow keys without flythrough mode.
const ARROW_KEYS=new Set(['arrowup','arrowdown','arrowleft','arrowright']);

/** Layout source of truth for a real native GPU surface. Never streams raster frames to JS. */
export default function ViewportPlaceholder({ title, active, onSceneMenu }: { title: string; active: boolean; onSceneMenu: (event: React.MouseEvent) => void }) {
  const element = useRef<HTMLElement>(null);
  const drag=useRef<{id:number;button:number;x:number;y:number}|null>(null);
  const pointerQueue=useRef<SceneQueuedInput[]>([]);
  const captureGeneration=useRef<string|undefined>(undefined);
  const captureSequence=useRef(0);
  const queueEpoch=useRef(0);
  const heldKeys=useRef(new Set<string>());
  const pressedEdges=useRef(new Set<string>());
  const padNeedsNeutral=useRef(true);
  const pointerBusy=useRef(false);
  const flying = useRef(false);
  const physicalButtons=useRef(0);
  const touchIds=useRef(new Set<number>());
  const padIndex=useRef<number|null>(null);
  const [navigationKeys,setNavigationKeys]=useState<string[]>(DEFAULT_NAV_KEYS);
  const effectiveKeys=useRef<string[]|null>(null);
  const [swapMouse,setSwapMouse]=useState(false);
  const lookButton=useRef(2); // DOM button index
  useEffect(()=>{
    if(!nativeConnected()||!active)return;
    let alive=true;
    void invoke('studio.sceneInput.get',{}).then(result=>{
      const keys=result.bindings.map(b=>b.key);
      if(alive&&keys.length===7){effectiveKeys.current=keys.map(k=>k.toLowerCase());setNavigationKeys(keys);
        const swap=!!result.devices?.swapMouse;setSwapMouse(swap);lookButton.current=swap?1:2;}
    }).catch(console.warn);
    return()=>{alive=false;effectiveKeys.current=null;};
  },[active]);
  const autoIso = useRef(false);
  const [flySpeed, setFlySpeed] = useState(1);
  const [speedVisible, setSpeedVisible] = useState(false);
  const speedTimer = useRef(0);
  const [camera, setCamera] = useState<SceneCameraState>(DEFAULT_SCENE_CAMERA);
  const cameraRef = useRef(camera);
  cameraRef.current = camera;
  const native = nativeConnected();
  const [gpuReady, setGpuReady] = useState(false);
  const [navigationActive, setNavigationActive] = useState(false);
  const [gpuError, setGpuError] = useState('');
  useEffect(() => {
    if (!active) { setGpuReady(false); setGpuError(''); }
  }, [active]);
  useEffect(() => {
    if (!native) return;
    return onNativeEvent((event, payload) => {
      if (event === 'viewport.ready') { setGpuReady(true); setGpuError(''); }
      if (event === 'viewport.camera' && isSceneCameraState(payload)) setCamera(payload);
      if (event === 'viewport.error') {
        setGpuReady(false);
        setGpuError(typeof payload === 'object' && payload !== null && 'message' in payload
          ? String(payload.message) : 'Native renderer could not initialize');
      }
    });
  }, [native]);

  useEffect(() => {
    if (!native) return;
    const host = element.current;
    if (!host) return;
    let frame = 0;
    let closed = false;
    const update = () => {
      if (frame) cancelAnimationFrame(frame);
      frame = requestAnimationFrame(() => {
        frame = 0;
        if (closed) return;
        const bounds = host.getBoundingClientRect();
        const fit = visibleViewport(bounds);
        const rect = {
          x: fit.x, y: fit.y, width: fit.width, height: fit.height,
          dpr: window.devicePixelRatio || 1,
          // A dialog over most of the view hides it. A menu only trims the corner it covers,
          // so the rest of the Scene stays on screen.
          visible: active && document.visibilityState === 'visible' && !dockDragActive() && fit.visible
        };
        if (!viewportRectChanged('scene', rect)) return;
        void invoke('studio.viewportRect', { id: 'scene', ...rect })
          .catch(error => { forgetViewportRect('scene'); console.warn('AIVERSE viewport layout:', error); });
      });
    };
    const stopOverlays = watchOverlays(update);
    const stopDockDrag = watchDockDrag(update);
    const observer = new ResizeObserver(update);
    observer.observe(host);
    window.addEventListener('resize', update);
    window.addEventListener('scroll', update, true);
    window.addEventListener('studio:viewport-reflow', update);
    document.addEventListener('visibilitychange', update);
    update();
    return () => {
      closed = true;
      if (frame) cancelAnimationFrame(frame);
      observer.disconnect();
      stopOverlays();
      stopDockDrag();
      window.removeEventListener('resize', update);
      window.removeEventListener('scroll', update, true);
      window.removeEventListener('studio:viewport-reflow', update);
      document.removeEventListener('visibilitychange', update);
      // On tab switch/unmount, remove native surface even if no further resize event occurs.
      forgetViewportRect('scene');
      void invoke('studio.viewportRect', {
        id: 'scene', x: 0, y: 0, width: 0, height: 0, dpr: 1, visible: false
      }).catch(() => {});
    };
  }, [active, native]);

  const send = useCallback((params: Parameters<typeof invoke<'studio.viewportInput'>>[1]) =>
    invoke('studio.viewportInput', params).catch(console.warn), []);
  const resetPhysical=()=>{
    heldKeys.current.clear();pressedEdges.current.clear();padIndex.current=null;padNeedsNeutral.current=true;
    const captured=[...touchIds.current,...(drag.current?[drag.current.id]:[])];
    touchIds.current.clear();drag.current=null;flying.current=false;physicalButtons.current=0;setNavigationActive(false);
    // Drop DOM capture after clearing IDs so lostpointercapture cannot cancel
    // a later gesture. Native recovery also resets its physical devices.
    for(const id of captured){
      try{if(element.current?.hasPointerCapture(id))element.current.releasePointerCapture(id);}catch{ /* detached surface */ }
    }
  };
  const recoverIdle=async(result:{captureCanRecover?:boolean;captureRecoveryGeneration?:string},epoch:number)=>{
    const node=element.current;
    if(!result.captureCanRecover||epoch!==queueEpoch.current||!node?.isConnected||
       !node.matches(':focus-within')||document.hidden||!document.hasFocus())return;
    const previous=result.captureRecoveryGeneration;
    const recovered=await invoke('studio.viewportInput',{kind:'sceneCaptureAcquire',captureRecover:true,
      ...(previous?{captureGeneration:previous}:{})});
    // The acquired lease is retained only to service a queued cancellation
    // if focus was lost meanwhile. No rejected physical sample is replayed.
    captureGeneration.current=recovered.ok?recovered.captureGeneration:undefined;
    captureSequence.current=0;
  };
  const drainPointers=async()=>{
    if(pointerBusy.current)return;
    pointerBusy.current=true;
    try{
      while(pointerQueue.current.length){
        const {sample,start,renew,epoch}=pointerQueue.current.shift()!;
        const cancel='cancel' in sample;
        try{
          if(!cancel&&(renew||!captureGeneration.current)){
            if(!start)continue; // a stale update/release never acquires ownership
            const previous=captureGeneration.current;
            const acquired=await invoke('studio.viewportInput',{kind:'sceneCaptureAcquire',...(previous?{captureGeneration:previous}:{})});
            captureGeneration.current=acquired.ok?acquired.captureGeneration:undefined;
            captureSequence.current=0;
            if(!captureGeneration.current){
              if(epoch===queueEpoch.current){pointerQueue.current=[];resetPhysical();await recoverIdle(acquired,epoch);}
              continue;
            }
          }
          // A blur may have queued cancellation while acquisition was in flight.
          // Keep the acquired token for that cancellation, never send its old sample.
          if(epoch!==queueEpoch.current||!captureGeneration.current)continue;
          const generation=captureGeneration.current;
          const result=await invoke('studio.viewportInput',{...sample,captureGeneration:generation,
            captureSequence:String(++captureSequence.current)});
          if(cancel){
            // Cancellation was queued before any following fresh gesture.
            // Retire its lease, but do not discard work enqueued after it.
            captureGeneration.current=undefined;captureSequence.current=0;
          }else if(result.captureRejected||result.ok===false){
            captureGeneration.current=undefined;captureSequence.current=0;
            if(epoch===queueEpoch.current){pointerQueue.current=[];resetPhysical();await recoverIdle(result,epoch);}
          }else if(epoch===queueEpoch.current&&result.speedChanged&&typeof result.flySpeed==='number')showSpeed(result.flySpeed);
        }catch(error){
          console.warn(error);
          const generation=captureGeneration.current;
          captureGeneration.current=undefined;
          if(generation)await invoke('studio.viewportInput',{kind:'scenePointer',cancel:true,
            captureGeneration:generation,captureSequence:String(++captureSequence.current)}).catch(console.warn);
          captureSequence.current=0;
          if(!cancel&&epoch===queueEpoch.current){pointerQueue.current=[];resetPhysical();}
        }
      }
    }finally{pointerBusy.current=false;}
  };
  const queuePointer=(sample:ScenePointerRequest,start=false,renew=false)=>{
    if('cancel' in sample||pointerQueue.current.length>=128){
      ++queueEpoch.current;
      const overflow=pointerQueue.current.length>=128||pointerQueue.current.some(entry=>entry.sample.captureOverflow===true);
      pointerQueue.current=[{sample:{kind:'scenePointer',cancel:true,...(overflow?{captureOverflow:true}:{})},start:false,renew:false,epoch:queueEpoch.current}];
      resetPhysical();
    }else pointerQueue.current.push({sample,start,renew,epoch:queueEpoch.current});
    void drainPointers();
  };
  const leaveAutoIso = useCallback(() => {
    // Unity: rotating away from a gizmo-snapped axis view returns to perspective.
    if (autoIso.current && cameraRef.current.ortho) void send({ kind: 'projection', ortho: false });
    autoIso.current = false;
  }, [send]);
  const showSpeed = (speed: number) => {
    setFlySpeed(speed); setSpeedVisible(true);
    window.clearTimeout(speedTimer.current);
    speedTimer.current = window.setTimeout(() => setSpeedVisible(false), 1200);
  };
  useEffect(() => () => window.clearTimeout(speedTimer.current), []);

  // Editor-only navigation (Unity scheme). WASD/QE move only while RMB flythrough is
  // held; arrow keys always move. Held keys move continuously, independently of OS
  // keyboard repeat; pending bridge calls are not allowed to pile up.
  useEffect(() => {
    if (!active || !native || !gpuReady || !document.documentElement.classList.contains('native-composite')) return;
    const sceneNode=element.current;if(!sceneNode)return;
    const keys=heldKeys.current;
    let boost=false,alt=false,command=false,ctrl=false;
    let frame=0;
    let lastTick=0;
    const focused=()=>!!element.current?.matches(':focus-within');
    const clear=()=>{keys.clear();pressedEdges.current.clear();boost=alt=command=ctrl=false;lastTick=0;};
    const updateModifiers=(event:KeyboardEvent)=>{boost=event.shiftKey;alt=event.altKey;command=event.metaKey;ctrl=event.ctrlKey;};
    const keyboard=(codes:string[],elapsedMs:number,shift:boolean)=>queuePointer({kind:'cameraPhysical',device:'keyboard',buttons:physicalButtons.current,alt,command,ctrl,shift,keys:codes,elapsedMs});
    const physicalKey=(event:KeyboardEvent)=>{
      const key=shortcutKey(event);
      if(event.code==='BracketLeft')return 'bracketleft';
      if(event.code==='BracketRight')return 'bracketright';
      return key;
    };
    const accepted=(key:string)=>/^[a-z]$/.test(key)||ARROW_KEYS.has(key)||
      ['home','escape','delete','backspace','bracketleft','bracketright'].includes(key);
    const edge=(event:KeyboardEvent,down:boolean,key:string)=>{
      queuePointer({kind:'sceneKey',key,down,repeat:event.repeat,buttons:physicalButtons.current,
        shift:event.shiftKey,ctrl:event.ctrlKey,alt:event.altKey,
        command:event.metaKey||(!/Mac|iPhone|iPad|iPod/i.test(navigator.platform)&&event.ctrlKey)},down&&!event.repeat);
    };
    const keydown=(event:KeyboardEvent)=>{
      if(!focused())return;
      updateModifiers(event);
      const target=event.target;
      if(target instanceof HTMLElement&&target.closest('input,textarea,select,[contenteditable="true"]'))return;
      const key=physicalKey(event);
      if(!accepted(key))return;
      // Preserve global menu shortcuts; only Scene-owned modifier combinations
      // reach the native resolver. Physical Cmd/Ctrl+D belongs to Scene.
      if((event.metaKey||event.ctrlKey)&&key!=='d'&&key!=='escape')return;
      if(event.altKey&&key!=='escape')return;
      event.preventDefault();event.stopPropagation();
      if(key==='home')autoIso.current=false;
      if(event.repeat&&!pressedEdges.current.has(key))return;
      if(key==='escape'&&event.repeat)return;
      if(key==='escape'&&touchIds.current.size){
        keys.clear();queuePointer({kind:'scenePointer',cancel:true});return;
      }
      if(key==='escape'){
        keys.clear();
        // Cancel not-yet-dispatched pointer updates before the key reaches
        // the host. The native action decides which captured tool to cancel.
        ++queueEpoch.current;
        pointerQueue.current=[];
        resetPhysical();
      }
      pressedEdges.current.add(key);
      const edgeEpoch=queueEpoch.current;
      edge(event,true,key);
      if(edgeEpoch===queueEpoch.current&&!touchIds.current.size&&!event.metaKey&&!event.ctrlKey&&!event.altKey&&(/^[a-z]$/.test(key)||ARROW_KEYS.has(key)))
        keys.add(key);
    };
    const keyup=(event:KeyboardEvent)=>{
      const key=physicalKey(event);
      const removed=keys.delete(key);
      const pressed=pressedEdges.current.delete(key);
      updateModifiers(event);
      if(pressed&&focused()&&accepted(key))edge(event,false,key);
      if(removed&&keys.size===0)void keyboard([],0,boost);
    };
    const blur=()=>{clear();queuePointer({kind:'scenePointer',cancel:true});};
    const focusout=(event:FocusEvent)=>{
      if(!(event.relatedTarget instanceof Node)||!sceneNode.contains(event.relatedTarget))blur();
    };
    const visibility=()=>{if(document.hidden)blur();};
    const tick=(now:number)=>{
      frame=requestAnimationFrame(tick);
      if (!focused() || document.hidden || !document.hasFocus()) {if(keys.size||drag.current||touchIds.current.size||padIndex.current!==null)blur();return;}
      if(touchIds.current.size){keys.clear();lastTick=0;return;}
      if(keys.size===0){lastTick=0;return;}
      // Fly keys stop as soon as the right button is released; arrows always move.
      const moving=[...keys].filter(key=>ARROW_KEYS.has(key)||(flying.current&&effectiveKeys.current?.slice(0,6).includes(key)));
      if(!moving.length){lastTick=0;return;}
      if (lastTick && now-lastTick<32) return;
      const elapsed=lastTick?Math.min(80,now-lastTick):33;
      lastTick=now;
      if(pointerBusy.current||pointerQueue.current.length)return;
      keyboard(moving,elapsed,boost);
    };
    window.addEventListener('keydown',keydown);
    window.addEventListener('keyup',keyup);
    window.addEventListener('blur',blur);
    sceneNode.addEventListener('focusout',focusout);
    document.addEventListener('visibilitychange',visibility);
    frame=requestAnimationFrame(tick);
    return ()=>{
      cancelAnimationFrame(frame);
      clear();
      queuePointer({kind:'scenePointer',cancel:true});
      window.removeEventListener('keydown',keydown);
      window.removeEventListener('keyup',keyup);
      window.removeEventListener('blur',blur);
      sceneNode.removeEventListener('focusout',focusout);
      document.removeEventListener('visibilitychange',visibility);
    };
  },[active,native,gpuReady,send]);
  // Browser pad ownership is restricted to the focused Scene.
  useEffect(()=>{
    if(!active||!native||!gpuReady||!document.documentElement.classList.contains('native-composite'))return;
    let last=performance.now(),frame=0;
    const poll=(now:number)=>{
      frame=requestAnimationFrame(poll);
      if(now-last<32)return;
      const seconds=Math.min(.1,(now-last)/1000);last=now;
      const node=element.current;
      const owns=!!node&&document.activeElement===node&&!document.hidden&&document.hasFocus()&&
        !drag.current&&!pointerBusy.current&&!pointerQueue.current.length&&!touchIds.current.size&&!dockDragActive();
      let pad:Gamepad|undefined;
      if(owns)try{
        pad=Array.from(navigator.getGamepads?.()??[]).find((p):p is Gamepad=>!!p&&p.connected&&p.mapping==='standard'&&p.axes.length>=4&&p.buttons.length>=17);
      }catch{ /* Native WebViews may disable the browser API. */ }
      if(pointerBusy.current||pointerQueue.current.length)return;
      const submit=(snapshot:StudioPreviewPad,dt:number)=>{
        queuePointer({kind:'cameraDevice',device:'pad',pad:snapshot,seconds:dt},snapshot.connected);
      };
      if(padIndex.current!==null&&padIndex.current!==pad?.index){
        padIndex.current=null;padNeedsNeutral.current=true;submit({connected:false},0);return;
      }
      if(pad){
        const axes=pad.axes.slice(0,4),buttons=pad.buttons.slice(0,17).map(b=>b.value);
        if(padNeedsNeutral.current){
          if(axes.some(v=>Math.abs(v)>.15)||buttons.some(v=>v>.15))return;
          padNeedsNeutral.current=false;
        }
        padIndex.current=pad.index;
        submit({connected:true,axes,buttons},seconds);
      }
    };
    frame=requestAnimationFrame(poll);
    return()=>{cancelAnimationFrame(frame);queuePointer({kind:'scenePointer',cancel:true});};
  },[active,native,gpuReady,send]);
  const composite = () => native && document.documentElement.classList.contains('native-composite');
  const touchSample=(event:React.PointerEvent<HTMLElement>,phase:StudioPreviewTouch['phase'])=>{
    const rect=event.currentTarget.getBoundingClientRect();
    const bound=(v:number)=>Math.max(-32768,Math.min(32768,v));
    queuePointer({kind:'cameraDevice',device:'touch',touch:{phase,id:event.pointerId,x:bound(event.clientX-rect.left),y:bound(event.clientY-rect.top)}},phase==='begin'&&touchIds.current.size===1,phase==='begin'&&touchIds.current.size===1);
  };
  const physical=(event:{buttons:number;altKey:boolean;metaKey:boolean;ctrlKey:boolean;shiftKey:boolean}):PhysicalModifiers=>({
    buttons:event.buttons&7,alt:event.altKey,command:event.metaKey,ctrl:event.ctrlKey,shift:event.shiftKey
  });
  const pointerSample=(event:React.PointerEvent<HTMLElement>,phase:'down'|'move'|'up',button:number,dx=0,dy=0)=>{
    const bounds=event.currentTarget.getBoundingClientRect();
    const clamp=(v:number,limit:number)=>Math.max(-limit,Math.min(limit,v));
    const {alt,command,ctrl,shift}=physical(event);
    queuePointer({kind:'scenePointer',phase,button,alt,command,ctrl,shift,
      x:clamp(event.clientX-bounds.left,40000),y:clamp(event.clientY-bounds.top,40000),
      dx:clamp(dx,999),dy:clamp(dy,999),width:bounds.width,height:bounds.height},phase==='down',phase==='down');
  };
  function cancelPointer(event:React.PointerEvent<HTMLElement>){
    if(event.pointerType==='touch'){
      if(touchIds.current.has(event.pointerId))queuePointer({kind:'scenePointer',cancel:true});
      return;
    }
    if(drag.current?.id===event.pointerId)queuePointer({kind:'scenePointer',cancel:true});
  }
  const navigationReady = native && active && gpuReady;
  return <section ref={element} className={'viewport' + (native && active && gpuReady ? ' viewport-native' : '')}
    aria-label={native && active ? 'Native Scene viewport' : 'Viewport placeholder'}
    tabIndex={0}
    data-scene-input="true"
    style={{touchAction:'none'}}
    onContextMenu={event=>{ event.preventDefault(); if (native && active && event.shiftKey) onSceneMenu(event); }}
    onPointerDown={event=>{
      if(!composite()||!active||!gpuReady)return;
      if(event.pointerType==='touch'){
        if(drag.current||touchIds.current.size>=2||touchIds.current.has(event.pointerId)||
          (!touchIds.current.size&&(pointerBusy.current||pointerQueue.current.length)))return;
        event.preventDefault();event.currentTarget.focus({preventScroll:true});event.currentTarget.setPointerCapture(event.pointerId);
        touchIds.current.add(event.pointerId);setNavigationActive(true);touchSample(event,'begin');return;
      }
      if(touchIds.current.size||drag.current||event.button<0||event.button>2||(event.button===2&&event.shiftKey))return;
      event.currentTarget.focus({preventScroll:true});
      const button=event.button===1?2:event.button===2?1:0;
      physicalButtons.current=event.buttons&7;
      flying.current=event.button===lookButton.current&&!event.altKey;
      if(event.button!==0||event.altKey)leaveAutoIso();
      drag.current={id:event.pointerId,button,x:event.clientX,y:event.clientY};
      setNavigationActive(true);event.currentTarget.setPointerCapture(event.pointerId);
      pointerSample(event,'down',button);
    }}
    onPointerMove={event=>{
      if(event.pointerType==='touch'){if(touchIds.current.has(event.pointerId))touchSample(event,'move');return;}
      if(!composite()||!active||!gpuReady)return;
      const state=drag.current;
      if(!state){
        if(!touchIds.current.size&&!pointerBusy.current&&!pointerQueue.current.length)pointerSample(event,'move',0);
        return;
      }
      if(state.id!==event.pointerId)return;
      const dx=event.clientX-state.x,dy=event.clientY-state.y;
      state.x=event.clientX;state.y=event.clientY;physicalButtons.current=event.buttons&7;
      pointerSample(event,'move',state.button,dx,dy);
    }}
    onPointerUp={event=>{
      if(event.pointerType==='touch'){
        if(!touchIds.current.delete(event.pointerId))return;
        touchSample(event,'end');if(!touchIds.current.size)setNavigationActive(false);
        if(event.currentTarget.hasPointerCapture(event.pointerId))event.currentTarget.releasePointerCapture(event.pointerId);
        return;
      }
      const state=drag.current;if(!state||state.id!==event.pointerId)return;
      const button=event.button===1?2:event.button===2?1:0;
      if(button!==state.button)return;
      drag.current=null;flying.current=false;physicalButtons.current=0;setNavigationActive(false);
      if(composite()&&gpuReady)pointerSample(event,'up',button,event.clientX-state.x,event.clientY-state.y);
      else queuePointer({kind:'scenePointer',cancel:true});
      if(event.currentTarget.hasPointerCapture(event.pointerId))event.currentTarget.releasePointerCapture(event.pointerId);
    }}
    onPointerCancel={cancelPointer}
    onLostPointerCapture={cancelPointer}
    onWheel={event => {
      if (!composite() || !active || !gpuReady||touchIds.current.size) return;
      // Normalize physical wheel units; InputFlow decides zoom vs fly speed.
      const wheel=event.deltaY*(event.deltaMode===1?16:event.deltaMode===2?event.currentTarget.clientHeight:1);
      queuePointer({kind:'cameraPhysical',device:'wheel',...physical(event),buttons:physicalButtons.current,
        wheel:Math.max(-8192,Math.min(8192,wheel))},true);
    }}>
    {navigationReady && <div className="studio-scene-nav-help" aria-hidden="true">
      {navigationActive?(flying.current?'Flythrough · '+navigationKeys.slice(0,6).join('/')+' · Shift faster · Wheel speed':'Navigating Scene')
        :(swapMouse?'MMB':'RMB')+' fly ('+navigationKeys.slice(0,6).join('/')+') · Alt+LMB orbit · '+(swapMouse?'RMB':'MMB')+' / Alt+Cmd+LMB pan · Wheel / Alt+'+(swapMouse?'MMB':'RMB')+' zoom · '+navigationKeys[6]+' focus · Touch: drag / pinch · Pad: camera'}
    </div>}
    {navigationReady && speedVisible && <div className="studio-scene-fly-speed" role="status">
      Camera speed ×{flySpeed.toFixed(flySpeed < 1 ? 2 : 1)}</div>}
    {navigationReady && <SceneAxisGizmo camera={camera}
      onView={view => {
        // Unity: snapping to an axis view switches to Iso; orbiting away restores Persp.
        autoIso.current = !cameraRef.current.ortho || autoIso.current;
        void send({kind:'view',...view});
        void send({kind:'projection',ortho:true});
      }}
      onToggleProjection={() => { autoIso.current = false; void send({kind:'projection',ortho:!cameraRef.current.ortho}); }}/>}
    <div className="viewport-grid"/>
    <div className="viewport-placeholder">
      <div className="viewport-cube"><Box size={44} strokeWidth={1.1}/></div>
      <h2>{title}</h2>
      <p>{native ? gpuError ? 'Native renderer error: ' + gpuError : 'Starting AIVERSE native GPU renderer…' :
        'The native AIVERSE renderer is not connected to the browser preview.'}</p>
      <span className="viewport-tag">Metal · Vulkan · GLES</span>
    </div>
  </section>;
}
