import { useCallback, useEffect, useRef, useState } from 'react';
import { shortcutKey } from '../keyboard';
import { Box } from 'lucide-react';
import type { StudioPreviewTouch, StudioPreviewPad } from '../types';
import { invoke, nativeConnected, onNativeEvent } from '../bridge';
import { SCENE_TOOL_KEYS } from './SceneToolbar';
import SceneAxisGizmo from './SceneAxisGizmo';
import { dockDragActive, forgetViewportRect, viewportRectChanged, visibleViewport, watchDockDrag, watchOverlays } from '../nativeOverlay';
import {
  DEFAULT_SCENE_CAMERA, isSceneCameraState,
  type SceneCameraState
} from '../panels/sceneCamera';

type DragMode = 'navigation' | 'select' | 'handle';
type PhysicalModifiers={buttons:number;alt:boolean;command:boolean;ctrl:boolean;shift:boolean};
const DEFAULT_NAV_KEYS=['W','S','A','D','E','Q','F'];
// Unity also moves the Scene camera with arrow keys without flythrough mode.
const ARROW_KEYS=new Set(['arrowup','arrowdown','arrowleft','arrowright']);

/** Layout source of truth for a real native GPU surface. Never streams raster frames to JS. */
export default function ViewportPlaceholder({ title, active, onSceneMenu }: { title: string; active: boolean; onSceneMenu: (event: React.MouseEvent) => void }) {
  const element = useRef<HTMLElement>(null);
  const drag = useRef<{ x: number; y: number; startX: number; startY: number; moved: boolean; mode: DragMode; button: number } | null>(null);
  const pendingDelta=useRef<{x:number;y:number;raf:number;physical:PhysicalModifiers|null}>({x:0,y:0,raf:0,physical:null});
  const roadToken=useRef('');
  const roadPointer=useRef<{id:number;token:string;x:number;y:number;moved:boolean}|null>(null);
  const areaToken=useRef('');
  const areaPointer=useRef<{id:number;token:string}|null>(null);
  const flying = useRef(false);
  const handleInFlight = useRef(false);
  const physicalButtons=useRef(0);
  const touchIds=useRef(new Set<number>());
  const padIndex=useRef<number|null>(null);
  const padInFlight=useRef(false);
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
      if(event==='roadPick.armed')roadToken.current=(payload as {token:string}).token;
      if(event==='roadPick.finished' && roadToken.current===(payload as {token:string}).token)roadToken.current='';
      if(event==='area.armed' || event==='area.picked'){
        const token=(payload as {token?:string})?.token;
        if(token && event==='area.armed')areaToken.current=token;
        else if(token===areaToken.current)areaToken.current='';
      }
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
    const keys=new Set<string>();
    let boost=false,alt=false,command=false,ctrl=false;
    let frame=0;
    let lastTick=0;
    let inFlight=false;
    const focused=()=>!!element.current?.matches(':focus-within');
    const clear=()=>{keys.clear();boost=alt=command=ctrl=false;lastTick=0;padIndex.current=null;touchIds.current.clear();void send({kind:'cameraPhysical',cancel:true});};
    const updateModifiers=(event:KeyboardEvent)=>{boost=event.shiftKey;alt=event.altKey;command=event.metaKey;ctrl=event.ctrlKey;};
    const keyboard=(codes:string[],elapsedMs:number,shift:boolean)=>send({kind:'cameraPhysical',device:'keyboard',buttons:physicalButtons.current,alt,command,ctrl,shift,keys:codes,elapsedMs});
    const keydown=(event:KeyboardEvent)=>{
      if(!focused())return;
      updateModifiers(event);
      if(event.metaKey||event.ctrlKey)return;
      const target=event.target;
      if (target instanceof HTMLElement &&
          target.closest('input, textarea, select, [contenteditable="true"]')) return;
      const key=shortcutKey(event);
      if(key==='escape' && areaToken.current){
        event.preventDefault();
        void invoke('studio.areaPick',{token:areaToken.current,armed:false}).catch(console.warn);
        return;
      }
      if (event.altKey) return;
      const mapped=effectiveKeys.current;
      if(key===mapped?.[6]&&!event.repeat&&(!flying.current||event.shiftKey)){
        event.preventDefault();void keyboard([key],0,event.shiftKey);
      } else if (!flying.current && !event.repeat && !event.shiftKey && SCENE_TOOL_KEYS[key]) {
        event.preventDefault();
        window.dispatchEvent(new CustomEvent('studio:scene-tool', { detail: SCENE_TOOL_KEYS[key] }));
      } else if (key==='home' && !event.repeat) {
        event.preventDefault();if(key==='home')autoIso.current=false;void keyboard([key],0,event.shiftKey);
      } else if ((flying.current && mapped?.slice(0,6).includes(key)) || ARROW_KEYS.has(key)) {
        event.preventDefault();keys.add(key);
      }
    };
    const keyup=(event:KeyboardEvent)=>{
      const key=shortcutKey(event);
      const removed=keys.delete(key);
      updateModifiers(event);
      if(removed&&keys.size===0)void keyboard([],0,boost);
    };
    const blur=()=>{clear();endDrag(true);};
    const visibility=()=>{if(document.hidden)blur();};
    const tick=(now:number)=>{
      frame=requestAnimationFrame(tick);
      if (!focused() || document.hidden || !document.hasFocus()) {if(keys.size||drag.current||touchIds.current.size||padIndex.current!==null)blur();return;}
      if(keys.size===0){lastTick=0;return;}
      // Fly keys stop as soon as the right button is released; arrows always move.
      if (!flying.current) for (const key of [...keys]) if (!ARROW_KEYS.has(key)) keys.delete(key);
      if (keys.size===0) {void keyboard([],0,boost);return;}
      if (lastTick && now-lastTick<32) return;
      const elapsed=lastTick?Math.min(80,now-lastTick):33;
      lastTick=now;
      if(inFlight)return;
      inFlight=true;
      void keyboard([...keys],elapsed,boost).finally(()=>{inFlight=false;});
    };
    window.addEventListener('keydown',keydown);
    window.addEventListener('keyup',keyup);
    window.addEventListener('blur',blur);
    document.addEventListener('visibilitychange',visibility);
    frame=requestAnimationFrame(tick);
    return ()=>{
      cancelAnimationFrame(frame);
      clear();
      const p=pendingDelta.current;if(p.raf)cancelAnimationFrame(p.raf);p.raf=0;p.x=p.y=0;p.physical=null;
      drag.current=null;flying.current=false;physicalButtons.current=0;
      window.removeEventListener('keydown',keydown);
      window.removeEventListener('keyup',keyup);
      window.removeEventListener('blur',blur);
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
        !drag.current&&!roadPointer.current&&!areaPointer.current&&!touchIds.current.size&&!dockDragActive();
      let pad:Gamepad|undefined;
      if(owns)try{
        pad=Array.from(navigator.getGamepads?.()??[]).find((p):p is Gamepad=>!!p&&p.connected&&p.mapping==='standard'&&p.axes.length>=4&&p.buttons.length>=17);
      }catch{ /* Native WebViews may disable the browser API. */ }
      if(padInFlight.current)return;
      const submit=(snapshot:StudioPreviewPad,dt:number)=>{
        padInFlight.current=true;
        void send({kind:'cameraDevice',device:'pad',pad:snapshot,seconds:dt}).finally(()=>{padInFlight.current=false;});
      };
      if(padIndex.current!==null&&padIndex.current!==pad?.index){
        padIndex.current=null;submit({connected:false},0);return;
      }
      if(pad){
        padIndex.current=pad.index;
        submit({connected:true,axes:pad.axes.slice(0,4),buttons:pad.buttons.slice(0,17).map(b=>b.value)},seconds);
      }
    };
    frame=requestAnimationFrame(poll);
    return()=>{cancelAnimationFrame(frame);padIndex.current=null;touchIds.current.clear();void send({kind:'cameraDevice',cancel:true});};
  },[active,native,gpuReady,send]);
  const composite = () => native && document.documentElement.classList.contains('native-composite');
  const touchSample=(event:React.PointerEvent<HTMLElement>,phase:StudioPreviewTouch['phase'])=>{
    const rect=event.currentTarget.getBoundingClientRect();
    const bound=(v:number)=>Math.max(-32768,Math.min(32768,v));
    void send({kind:'cameraDevice',device:'touch',touch:{phase,id:event.pointerId,x:bound(event.clientX-rect.left),y:bound(event.clientY-rect.top)}});
  };
  const physical=(event:{buttons:number;altKey:boolean;metaKey:boolean;ctrlKey:boolean;shiftKey:boolean}):PhysicalModifiers=>({
    buttons:event.buttons&7,alt:event.altKey,command:event.metaKey,ctrl:event.ctrlKey,shift:event.shiftKey
  });
  const flushDelta=()=>{
    const state=pendingDelta.current;
    if(state.raf)cancelAnimationFrame(state.raf);
    state.raf=0;const {x,y,physical:sample}=state;state.x=state.y=0;state.physical=null;
    if(sample&&(x||y))void send({kind:'cameraPhysical',device:'pointer',...sample,
      dx:Math.max(-999,Math.min(999,x)),dy:Math.max(-999,Math.min(999,y))});
  };
  const sendDelta=(dx:number,dy:number,sample:PhysicalModifiers)=>{
    const state=pendingDelta.current;
    if(state.physical&&JSON.stringify(state.physical)!==JSON.stringify(sample))flushDelta();
    state.physical=sample;state.x+=dx;state.y+=dy;
    if(!state.raf)state.raf=requestAnimationFrame(flushDelta);
  };
  const endDrag=(cancel=false)=>{
    if(cancel){const p=pendingDelta.current;if(p.raf)cancelAnimationFrame(p.raf);p.raf=0;p.x=p.y=0;p.physical=null;}
    else flushDelta();
    drag.current=null;flying.current=false;physicalButtons.current=0;
    setNavigationActive(false);
    void send({kind:'cameraPhysical',cancel:true});
  };
  function sendAreaPointer(event:React.PointerEvent<HTMLElement>,token:string,phase:'down'|'drag'|'up'){
    const bounds=event.currentTarget.getBoundingClientRect();
    return send({kind:'areaGesture',token,phase,x:event.clientX-bounds.left,y:event.clientY-bounds.top,
      width:bounds.width,height:bounds.height});
  }
  function cancelPointer(event:React.PointerEvent<HTMLElement>){
    if(event.pointerType==='touch'){
      if(touchIds.current.has(event.pointerId)){touchIds.current.clear();void send({kind:'cameraDevice',cancel:true});setNavigationActive(false);}
      return;
    }
    if(roadPointer.current?.id===event.pointerId)roadPointer.current=null;
    const area=areaPointer.current;
    if(area){
      if(area.id!==event.pointerId)return;
      areaPointer.current=null;
      void invoke('studio.areaPick',{token:area.token,armed:false}).catch(console.warn);
    }
    if(drag.current)endDrag(true);
  }
  const navigationReady = native && active && gpuReady;
  return <section ref={element} className={'viewport' + (native && active && gpuReady ? ' viewport-native' : '')}
    aria-label={native && active ? 'Native Scene viewport' : 'Viewport placeholder'}
    tabIndex={0}
    style={{touchAction:'none'}}
    onContextMenu={event=>{ event.preventDefault(); if (native && active && event.shiftKey) onSceneMenu(event); }}
    onPointerDown={event => {
      if (!composite() || !active || !gpuReady) return;
      if(event.pointerType==='touch'){
        if(drag.current||roadPointer.current||areaPointer.current||touchIds.current.size>=2||touchIds.current.has(event.pointerId))return;
        event.preventDefault();event.currentTarget.focus({preventScroll:true});event.currentTarget.setPointerCapture(event.pointerId);
        touchIds.current.add(event.pointerId);setNavigationActive(true);touchSample(event,'begin');return;
      }
      if(touchIds.current.size)return;
      if (event.button === 2 && event.shiftKey) return;
      event.currentTarget.focus();
      if(areaPointer.current || roadPointer.current || drag.current)return;
      if(roadToken.current && event.button===0 && !event.altKey && !event.ctrlKey && !event.metaKey){
        roadPointer.current={id:event.pointerId,token:roadToken.current,x:event.clientX,y:event.clientY,moved:false};
        event.currentTarget.setPointerCapture(event.pointerId);
        return;
      }
      if(areaToken.current && event.button===0 && !event.altKey && !event.ctrlKey && !event.metaKey && !event.shiftKey){
        areaPointer.current={id:event.pointerId,token:areaToken.current};
        event.currentTarget.setPointerCapture(event.pointerId);
        void sendAreaPointer(event,areaToken.current,'down');
        return;
      }
      if(event.button<0||event.button>2)return;
      // DOM only separates camera capture from authored tools; InputFlow
      // resolves the actual camera action from button/modifier samples.
      const mode:DragMode=event.button===0&&!event.altKey?'select':'navigation';
      physicalButtons.current=event.buttons&7;
      if (mode!=='select') leaveAutoIso();
      if (event.button===lookButton.current&&!event.altKey) flying.current=true;
      drag.current = { x: event.clientX, y: event.clientY, startX: event.clientX, startY: event.clientY,
        moved: false, mode, button:event.button };
      if (mode==='select') {
        // Move tool: a press on a translate handle turns this drag into an axis move.
        const bounds=event.currentTarget.getBoundingClientRect();
        const state=drag.current;
        void invoke('studio.viewportInput',{kind:'handle',phase:'down',x:event.clientX-bounds.left,
          y:event.clientY-bounds.top,width:bounds.width,height:bounds.height}).then(result=>{
          if (result.hit && drag.current===state) { state.mode='handle'; setNavigationActive(true); }
        }).catch(console.warn);
      }
      if (mode!=='select') setNavigationActive(true);
      event.currentTarget.setPointerCapture(event.pointerId);
    }}
    onPointerMove={event => {
      if(event.pointerType==='touch'){if(touchIds.current.has(event.pointerId))touchSample(event,'move');return;}
      const road=roadPointer.current;
      if(road && event.pointerId===road.id){
        if(Math.hypot(event.clientX-road.x,event.clientY-road.y)>=5)road.moved=true;
        return;
      }
      const area=areaPointer.current;
      if(area){
        if(area.id===event.pointerId && area.token===areaToken.current && !handleInFlight.current){
          handleInFlight.current=true;
          void sendAreaPointer(event,area.token,'drag').finally(()=>{handleInFlight.current=false;});
        }
        return;
      }
      const state=drag.current;
      if (!state || !composite() || !gpuReady) return;
      const dx=event.clientX-state.x,dy=event.clientY-state.y;
      state.x=event.clientX; state.y=event.clientY;
      if (Math.hypot(event.clientX-state.startX,event.clientY-state.startY)>4) state.moved=true;
      if (state.mode==='handle') {
        if (handleInFlight.current) return;
        const bounds=event.currentTarget.getBoundingClientRect();
        handleInFlight.current=true;
        void invoke('studio.viewportInput',{kind:'handle',phase:'drag',x:event.clientX-bounds.left,
          y:event.clientY-bounds.top,width:bounds.width,height:bounds.height,invertSnap:event.ctrlKey||event.metaKey})
          .catch(console.warn).finally(()=>{handleInFlight.current=false;});
      } else if (state.moved && state.mode==='navigation') sendDelta(dx,dy,physical(event));
    }}
    onPointerUp={event => {
      if(event.pointerType==='touch'){
        if(!touchIds.current.delete(event.pointerId))return;
        touchSample(event,'end');if(!touchIds.current.size)setNavigationActive(false);
        if(event.currentTarget.hasPointerCapture(event.pointerId))event.currentTarget.releasePointerCapture(event.pointerId);
        return;
      }
      const road=roadPointer.current;
      if(road && event.pointerId===road.id && event.button===0){
        roadPointer.current=null;
        if(event.currentTarget.hasPointerCapture(event.pointerId))event.currentTarget.releasePointerCapture(event.pointerId);
        if(!road.moved && road.token===roadToken.current && !event.altKey && !event.ctrlKey && !event.metaKey &&
            Math.hypot(event.clientX-road.x,event.clientY-road.y)<5){
          const bounds=event.currentTarget.getBoundingClientRect();
          void send({kind:'pick',roadToken:road.token,chain:event.shiftKey,x:event.clientX-bounds.left,
            y:event.clientY-bounds.top,width:bounds.width,height:bounds.height});
        }
        return;
      }
      const area=areaPointer.current;
      if(area){
        if(event.pointerId!==area.id || event.button!==0)return;
        areaPointer.current=null;
        if(event.altKey||event.ctrlKey||event.metaKey||event.shiftKey)
          void invoke('studio.areaPick',{token:area.token,armed:false}).catch(console.warn);
        else void sendAreaPointer(event,area.token,'up');
        if(event.currentTarget.hasPointerCapture(event.pointerId))event.currentTarget.releasePointerCapture(event.pointerId);
        return;
      }
      const state=drag.current;
      if (!state || event.button!==state.button) return;
      endDrag();
      if (!composite() || !gpuReady) return;
      if (event.currentTarget.hasPointerCapture(event.pointerId)) event.currentTarget.releasePointerCapture(event.pointerId);
      if (state.mode==='handle') {
        const bounds=event.currentTarget.getBoundingClientRect();
        void invoke('studio.viewportInput',{kind:'handle',phase:'up',x:event.clientX-bounds.left,
          y:event.clientY-bounds.top,width:bounds.width,height:bounds.height}).catch(console.warn);
        return;
      }
      if (!state.moved && state.mode==='select') {
        const bounds=event.currentTarget.getBoundingClientRect();
        void send({kind:'pick', x:event.clientX-bounds.left,y:event.clientY-bounds.top,width:bounds.width,height:bounds.height});
      }
    }}
    onPointerCancel={cancelPointer}
    onLostPointerCapture={cancelPointer}
    onWheel={event => {
      if (!composite() || !active || !gpuReady||touchIds.current.size) return;
      // Normalize physical wheel units; InputFlow decides zoom vs fly speed.
      const wheel=event.deltaY*(event.deltaMode===1?16:event.deltaMode===2?event.currentTarget.clientHeight:1);
      void invoke('studio.viewportInput',{kind:'cameraPhysical',device:'wheel',...physical(event),buttons:physicalButtons.current,
        wheel:Math.max(-8192,Math.min(8192,wheel))}).then(result=>{
          if(result.speedChanged&&typeof result.flySpeed==='number')showSpeed(result.flySpeed);
        }).catch(console.warn);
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
