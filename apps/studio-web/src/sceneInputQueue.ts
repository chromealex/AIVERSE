// Transport-only state machine. Native InputFlow remains the action owner.
export type CaptureSample = {kind:string;cancel?:true;captureOverflow?:boolean};
type CaptureMetadata = {captureGeneration:string;captureSequence:string};
type Acquire = {kind:'sceneCaptureAcquire';captureGeneration?:string;captureRecover?:boolean};
type Cancel = {kind:'scenePointer';cancel:true;captureOverflow?:boolean};
type Heartbeat = {kind:'sceneCaptureHeartbeat';cancel?:never;captureOverflow?:never};
export type CaptureRequest<S extends CaptureSample> = Acquire | ((S|Cancel|Heartbeat)&CaptureMetadata);
export const SCENE_CAPTURE_HEARTBEAT_MS=500;
export type CaptureReply = {ok?:boolean;captureGeneration?:string;captureRejected?:boolean;
  captureCanRecover?:boolean;captureRecoveryGeneration?:string;speedChanged?:boolean;flySpeed?:number};
type Entry<S> = {sample:S|Cancel|Heartbeat;start:boolean;renew:boolean;epoch:number};
type Options<S extends CaptureSample> = {
  send:(request:CaptureRequest<S>)=>Promise<CaptureReply>;
  reset:()=>void;
  canRecover:()=>boolean;
  onResult?:(reply:CaptureReply)=>void;
  onError?:(error:unknown)=>void;
};
export class SceneInputQueue<S extends CaptureSample> {
  private entries:Entry<S>[]=[];
  private generation:string|undefined;
  private sequence=0;
  private epochValue=0;
  private running=false;
  private task:Promise<void>=Promise.resolve();
  private options:Options<S>;
  constructor(options:Options<S>){this.options=options;}
  get busy(){return this.running;}
  get length(){return this.entries.length;}
  get epoch(){return this.epochValue;}
  whenIdle(){return this.task;}
  // Lease-only keepalive: never acquires or competes with authored edges.
  heartbeat(){
    if(!this.generation||this.running||this.entries.length||!this.options.canRecover())return;
    this.entries.push({sample:{kind:'sceneCaptureHeartbeat'},start:false,renew:false,epoch:this.epochValue});
    this.task=this.drain();
  }
  // Escape discards unsent updates but never drops an already queued cancel.
  supersedePending(){
    ++this.epochValue;
    const pending=this.entries.find(entry=>entry.sample.cancel===true);
    this.entries=pending?[{...pending,epoch:this.epochValue}]:[];
  }
  enqueue(sample:S,start=false,renew=false){
    if(sample.cancel===true||this.entries.length>=128){
      const overflow=sample.captureOverflow===true||this.entries.length>=128||
        this.entries.some(entry=>entry.sample.captureOverflow===true);
      ++this.epochValue;
      this.entries=[{sample:{kind:'scenePointer',cancel:true,...(overflow?{captureOverflow:true}:{})},
        start:false,renew:false,epoch:this.epochValue}];
      this.options.reset();
    }else this.entries.push({sample,start,renew,epoch:this.epochValue});
    if(!this.running)this.task=this.drain();
  }
  private setLease(reply:CaptureReply){
    this.generation=reply.ok?reply.captureGeneration:undefined;this.sequence=0;
  }
  private async recoverIdle(reply:CaptureReply,epoch:number){
    if(!reply.captureCanRecover||epoch!==this.epochValue||!this.options.canRecover())return;
    const previous=reply.captureRecoveryGeneration;
    const recovered=await this.options.send({kind:'sceneCaptureAcquire',captureRecover:true,
      ...(previous?{captureGeneration:previous}:{})});
    // A concurrent cancellation can retire this lease. Never replay a sample.
    this.setLease(recovered);
  }
  private async rejected(reply:CaptureReply,epoch:number,allowRecovery=true){
    this.generation=undefined;this.sequence=0;
    if(epoch!==this.epochValue)return;
    this.entries=[];++this.epochValue;this.options.reset();
    if(allowRecovery)await this.recoverIdle(reply,this.epochValue);
  }
  private async drain(){
    this.running=true;
    try{
      while(this.entries.length){
        const {sample,start,renew,epoch}=this.entries.shift()!;
        if(epoch!==this.epochValue)continue;
        const cancel=sample.cancel===true;
        try{
          if(!cancel&&(renew||!this.generation)){
            if(!start)continue;
            const previous=this.generation;
            const acquired=await this.options.send({kind:'sceneCaptureAcquire',...(previous?{captureGeneration:previous}:{})});
            this.setLease(acquired);
            if(!this.generation){await this.rejected(acquired,epoch);continue;}
          }
          if(epoch!==this.epochValue||!this.generation)continue;
          const generation=this.generation;
          const result=await this.options.send({...sample,captureGeneration:generation,
            captureSequence:String(++this.sequence)});
          if(cancel){
            this.generation=undefined;this.sequence=0; // keep the next gesture
          }else if(result.captureRejected||result.ok===false){
            await this.rejected(result,epoch,sample.kind!=='sceneCaptureHeartbeat');
          }else if(epoch===this.epochValue)this.options.onResult?.(result);
        }catch(error){
          this.options.onError?.(error);
          const generation=this.generation;
          this.generation=undefined;
          if(generation){
            try{await this.options.send({kind:'scenePointer',cancel:true,captureGeneration:generation,
              captureSequence:String(++this.sequence)});}catch(cancelError){this.options.onError?.(cancelError);}
          }
          this.sequence=0;
          if(!cancel&&epoch===this.epochValue){this.entries=[];++this.epochValue;this.options.reset();}
        }
      }
    }finally{this.running=false;}
  }
}
