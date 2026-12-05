// 2D panel InputFlow transport for Studio Web panels and installed packages.
// The DOM only captures and normalises device samples (buttons, position in
// the element, wheel, key codes). The native host owner (studio.panelInput,
// apps/studio-native/StudioPanelInput.h) resolves Select, Drag, Pan, Zoom,
// Rotate, Delete, Cancel, Undo and Redo through InputFlow with the user's rebindings.
// Never decide actions from physical buttons or keys here.

export type PanelInputSample = {cancel:boolean;buttons?:number;x?:number;y?:number;wheel?:number;seconds?:number;keys?:string[]};
export type PanelInputEvent = {kind:'select'|'dragStart'|'drag'|'dragEnd'|'dragCancel'|'pan'|'zoom'|'hover'|'rotate'|'delete'|'cancel'|'undo'|'redo';
  x:number;y:number;dx?:number;dy?:number;amount?:number;shift?:true};
export type PanelInputInvoke = (method:'studio.panelInput',params:{panel:string;viewport:string;samples:PanelInputSample[]})=>
  Promise<{events:PanelInputEvent[];focused?:false}>;
export type PanelInputOptions = {
  panel:string;               // stable owner ID, e.g. the package ID
  viewport:string;            // one InputFlow context per drawing surface
  onEvents:(events:PanelInputEvent[])=>void;
  onError?:(error:unknown)=>void;
};
const MAX_BATCH=64;

export class PanelInput {
  private queue:PanelInputSample[]=[];
  private running=false;
  private held=new Set<string>();
  private buttons=0;
  private last=0;
  private element:HTMLElement|SVGElement|undefined;
  constructor(private invoke:PanelInputInvoke,private options:PanelInputOptions){}
  // Install capture listeners on one element; returns the detach function.
  attach(element:HTMLElement|SVGElement){
    this.element=element;
    if(element instanceof HTMLElement&&element.tabIndex<0)element.tabIndex=0;
    const point=(e:PointerEvent|WheelEvent)=>{
      const r=element.getBoundingClientRect();
      return {x:e.clientX-r.left,y:e.clientY-r.top};
    };
    const pointer=(e:PointerEvent)=>{
      if(e.pointerType==='touch'&&!e.isPrimary)return;
      this.buttons=e.buttons&7;
      this.push({cancel:false,buttons:this.buttons,...point(e),keys:[...this.held]});
    };
    const down=(e:PointerEvent)=>{
      (element as HTMLElement).focus?.({preventScroll:true});
      try{element.setPointerCapture(e.pointerId);}catch{/* detached element */}
      if(e.button!==0)e.preventDefault();
      pointer(e);
    };
    const wheel=(e:WheelEvent)=>{
      e.preventDefault();
      const scale=e.deltaMode===1?40:e.deltaMode===2?800:1;
      this.push({cancel:false,buttons:this.buttons,...point(e),wheel:Math.max(-8192,Math.min(8192,e.deltaY*scale)),keys:[...this.held]});
    };
    const key=(down:boolean)=>(e:KeyboardEvent)=>{
      // Text entry inside the panel keeps its keys.
      const target=e.target as HTMLElement|null;
      if(target&&target!==element&&(target.isContentEditable||/^(INPUT|TEXTAREA|SELECT)$/.test(target.tagName)))return;
      // The focused panel owns its keys; the host decides what they mean.
      if(down&&e.key!=='Tab')e.preventDefault();
      if(down&&e.repeat)return;
      if(down)this.held.add(e.code);else this.held.delete(e.code);
      if(this.held.size>32){this.cancel();return;}
      this.push({cancel:false,buttons:this.buttons,keys:[...this.held]});
    };
    const cancel=()=>this.cancel();
    const menu=(e:Event)=>e.preventDefault();
    const keyDown=key(true),keyUp=key(false);
    const add=(type:string,fn:EventListener,opts?:AddEventListenerOptions)=>element.addEventListener(type,fn,opts);
    add('pointerdown',down as EventListener);add('pointermove',pointer as EventListener);add('pointerup',pointer as EventListener);
    add('pointercancel',cancel);add('lostpointercapture',(e=>{if(this.buttons)cancel();}) as EventListener);
    add('wheel',wheel as EventListener,{passive:false});add('keydown',keyDown as EventListener);add('keyup',keyUp as EventListener);
    add('blur',cancel);add('contextmenu',menu);
    window.addEventListener('blur',cancel);
    return ()=>{
      element.removeEventListener('pointerdown',down as EventListener);element.removeEventListener('pointermove',pointer as EventListener);
      element.removeEventListener('pointerup',pointer as EventListener);element.removeEventListener('pointercancel',cancel);
      element.removeEventListener('wheel',wheel as EventListener);element.removeEventListener('keydown',keyDown as EventListener);
      element.removeEventListener('keyup',keyUp as EventListener);element.removeEventListener('blur',cancel);
      element.removeEventListener('contextmenu',menu);window.removeEventListener('blur',cancel);
      this.cancel();this.element=undefined;
    };
  }
  // Focus or capture lost: the host cancels a held gesture.
  cancel(){
    this.held.clear();this.buttons=0;
    this.queue=[{cancel:true}];
    this.drain();
  }
  private push(sample:PanelInputSample){
    const now=performance.now();
    sample.seconds=this.last?Math.min(1,Math.max(0,(now-this.last)/1000)):0;
    this.last=now;
    if(this.queue.length>=MAX_BATCH)this.queue=[{cancel:true}];
    else this.queue.push(sample);
    this.drain();
  }
  private async drain(){
    if(this.running)return;
    this.running=true;
    try{
      while(this.queue.length){
        const samples=this.queue.splice(0,MAX_BATCH);
        try{
          const reply=await this.invoke('studio.panelInput',{panel:this.options.panel,viewport:this.options.viewport,samples});
          if(reply.events.length)this.options.onEvents(reply.events);
        }catch(error){this.options.onError?.(error);this.queue=[];this.held.clear();this.buttons=0;}
      }
    }finally{this.running=false;}
  }
}
export function createPanelInput(invoke:PanelInputInvoke,options:PanelInputOptions){return new PanelInput(invoke,options);}
