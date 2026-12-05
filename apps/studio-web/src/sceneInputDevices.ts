// Physical state only; native InputFlow still resolves all actions.
export class ScenePressedEdges {
  private pressed=new Set<string>();
  down(key:string,repeat:boolean):boolean{
    if(repeat&&!this.pressed.has(key))return false;
    this.pressed.add(key);return true;
  }
  up(key:string):boolean{return this.pressed.delete(key);}
  clear(){this.pressed.clear();}
}
export type ScenePadSnapshot={connected:boolean;axes?:number[];buttons?:number[]};
type PadLike={index:number;axes:readonly number[];buttons:readonly {value:number}[]};
export class ScenePadGate {
  private current:number|null=null;
  private needsNeutral=true;
  get connected(){return this.current!==null;}
  reset(){this.current=null;this.needsNeutral=true;}
  poll(pad?:PadLike):ScenePadSnapshot|undefined{
    if(this.current!==null&&this.current!==pad?.index){
      this.reset();return {connected:false};
    }
    if(!pad)return;
    const axes=pad.axes.slice(0,4),buttons=pad.buttons.slice(0,17).map(b=>b.value);
    if(axes.length!==4||buttons.length!==17||axes.some(v=>!Number.isFinite(v)||Math.abs(v)>1)||
       buttons.some(v=>!Number.isFinite(v)||v<0||v>1)){
      const wasConnected=this.connected;this.reset();
      return wasConnected?{connected:false}:undefined;
    }
    if(this.needsNeutral){
      if(axes.some(v=>Math.abs(v)>.15)||buttons.some(v=>v>.15))return;
      this.needsNeutral=false;
    }
    this.current=pad.index;
    return {connected:true,axes,buttons};
  }
}
