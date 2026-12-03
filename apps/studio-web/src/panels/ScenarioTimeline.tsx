import {useEffect, useState} from 'react';
import {invoke, nativeConnected} from '../bridge';
import {StudioAlert, StudioButton as Button, StudioInput, StudioSelect, StudioTextarea} from '../ui';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import './ScenarioTimeline.css';

type Note = {tick:number; text:string; bookmark:boolean};
type Spec = {name:string; fork?:number; commands?:{tick:number;command:string;player?:number}[]; notes?:Note[]};
type Plan = {ticks:number; branches:Spec[]};
type Row = {name:string; checksums:string[]; difference?:number; journal:(Note & {kind:string})[];
  frames:{tick:number;delta:boolean;bytes:number}[]; bytes:number; dropped:number};
type Result = {branches:Row[]; digest:string; rate:number; branch:number; tick:number; restored:string};
function journalFor(plan:Plan,index:number,row:Row){
  const spec=plan.branches[index];
  const commands=[...plan.branches[0].commands?.filter(c=>c.tick<(spec.fork??0))??[],...spec.commands??[]];
  let input=0;
  return row.journal.map(e=>{
    if(e.kind!=='input')return e;
    const cmd=commands[input++];
    return cmd?.tick===e.tick?{...e,text:cmd.command+' · player '+(cmd.player??1)}:e;
  });
}

const example:Plan = {ticks:60,branches:[{name:'Original',notes:[
  {tick:0,text:'Baseline',bookmark:true},{tick:20,text:'Review point',bookmark:true}]},
  {name:'Earlier exit',fork:20,commands:[{tick:20,command:'surrender',player:1}]},
  {name:'Later exit',fork:20,commands:[{tick:40,command:'surrender',player:1}]}]};

export function ScenarioTimeline({projectPath}:{projectPath:string}) {
  const [session,setSession]=useState<{plan:Plan;data:Result}>();
  const [index,setIndex]=useState(0), [tick,setTick]=useState(0), [speed,setSpeed]=useState(1);
  const [playing,setPlaying]=useState(false), [busy,setBusy]=useState(false), [error,setError]=useState('');
  const [note,setNote]=useState(''), [query,setQuery]=useState(''), [page,setPage]=useState(0);
  const [source,setSource]=useState(''), [name,setName]=useState(''), [commands,setCommands]=useState('[]');
  const plan=session?.plan, data=session?.data, row=data?.branches[index];
  const disabled=busy||!projectPath||!nativeConnected();
  const end=plan?.ticks??0;
  const journal=row&&plan?journalFor(plan,index,row):[];
  const events=journal.filter(e=>(e.kind+' '+e.text+(e.bookmark?' bookmark':'')).toLowerCase()
    .includes(query.trim().toLowerCase())).sort((a,b)=>a.tick-b.tick);
  function seek(t:number){setPlaying(false);setTick(t);}
  useEffect(()=>{
    if(!playing||!data)return;
    const start=performance.now(), origin=tick;
    const timer=window.setInterval(()=>{
      const next=Math.min(end,origin+Math.floor((performance.now()-start)*data.rate*speed/1000));
      setTick(next);
      if(next===end)setPlaying(false);
    },25);
    return ()=>window.clearInterval(timer);
  },[playing,data,speed,end]);

  async function run(next:Plan,branch=0,at=0,expected?:string,checksum?:string) {
    if(disabled)return;
    setBusy(true);setPlaying(false);setError('');
    try {
      const {result}=await invoke('studio.op',{op:'scenario_timeline_preview',expectedProject:projectPath,
        params:{plan:next,branch,tick:at,...(expected===undefined?{}:{expected})}});
      const value=result as Result;
      if((checksum!==undefined&&checksum!==value?.restored)||!value?.digest||value.branch!==branch||value.tick!==at||value.branches.length!==next.branches.length||
          !value.restored||value.restored!==value.branches[branch]?.checksums[at]||
          value.branches.some(b=>b.checksums.length!==next.ticks+1))throw Error('Incomplete timeline response');
      setSession({plan:next,data:value});setIndex(branch);seek(at);setPage(0);setQuery('');
      if(next!==plan){setNote('');setName('');setCommands('[]');}
    } catch(e){setError(String(e));}finally{setBusy(false);}
  }
  function openReport(){
    try{
      const report=JSON.parse(source);
      if(typeof report.checksum!=='string'||report.version!==1||typeof report.digest!=='string'||!report.digest||!Number.isInteger(report.branch)||
        !Number.isInteger(report.tick))throw Error('Expected a version 1 report with a branch and tick');
      void run(report.plan,report.branch,report.tick,report.digest,report.checksum);
    }catch(e){setError(String(e));}
  }
  function fork(){
    if(!plan)return;
    try{
      const spec={name:name.trim(),fork:tick,commands:JSON.parse(commands)};
      void run({...plan,branches:[...plan.branches,spec]},plan.branches.length,tick);
    }catch(e){setError(String(e));}
  }
  function addNote(bookmark:boolean){
    if(!plan)return;
    const branches=plan.branches.map((b,i)=>i!==index?b:{...b,notes:[...b.notes??[],{tick,text:note.trim(),bookmark}]});
    void run({...plan,branches},index,tick);
  }
  return <ClinicalWorkspace title="Scenario timeline" source={data?data.rate+' Hz · isolated replay':'Open map · isolated replay'}
    inspectorLabel="review" className="scenario-timeline" notice={error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    inspector={<>
      <Button variant="primary" disabled={disabled} onClick={()=>void run(example,1,20)}>Run example</Button>
      <Button disabled={disabled} onClick={()=>void run({ticks:60,branches:[{name:'Original'}]})}>Record 60 ticks</Button>
      {row&&<>
        <strong>Review · tick {tick}</strong>
        <StudioTextarea aria-label="Comment" rows={2} placeholder="Add a comment" value={note} onChange={e=>setNote(e.target.value)}/>
        <div className="review-actions">
          <Button disabled={disabled||!note.trim()} onClick={()=>addNote(false)}>Comment</Button>
          <Button disabled={disabled||!note.trim()} onClick={()=>addNote(true)}>Bookmark</Button>
        </div>
        <details><summary>Fork original at {tick}</summary>
          <div className="medical-fields">
            <StudioInput aria-label="Branch name" placeholder="Branch name" value={name} onChange={e=>setName(e.target.value)}/>
            <small>{tick===end?'Select an earlier tick to add commands.': 'Ordered commands from tick '+tick+' to '+(end-1)+'. Use [] for no new inputs.'}</small>
            <StudioTextarea rows={4} aria-label="Branch commands" value={commands} onChange={e=>setCommands(e.target.value)}/>
            <Button disabled={disabled||!name.trim()||data!.branches.length>=4||tick===end} onClick={fork}>Create branch</Button>
          </div>
        </details>
        <details><summary>Export report</summary>
          <StudioTextarea rows={5} aria-label="Timeline report" readOnly onFocus={e=>e.target.select()}
            value={JSON.stringify({version:1,plan,branch:index,tick,digest:data!.digest,checksum:row.checksums[tick],
              comparison:data!.branches.map(b=>({name:b.name,difference:b.difference})),journal})}/>
        </details>
      </>}
      <details><summary>Open report</summary><div className="medical-fields">
        <StudioTextarea rows={4} aria-label="Saved report" value={source} onChange={e=>setSource(e.target.value)}/>
        <Button disabled={disabled||!source.trim()} onClick={openReport}>Restore report</Button>
      </div></details>
    </>}
    timeline={row&&<>
      <Button disabled={busy||!tick} onClick={()=>seek(0)}>Rewind</Button>
      <Button disabled={busy||tick===end} onClick={()=>setPlaying(!playing)}>{playing?'Pause':'Play'}</Button>
      <Button disabled={busy||tick===end} onClick={()=>seek(tick+1)}>Step</Button>
      <StudioInput aria-label="Replay tick" type="range" min={0} max={end} value={tick} disabled={busy} onChange={e=>seek(+e.target.value)}/>
      <strong>{tick} / {end}</strong>
      <StudioSelect aria-label="Playback speed" value={speed} onChange={e=>setSpeed(+e.target.value)}>
        {[.25,.5,1,2,4].map(s=><option key={s} value={s}>{s}×</option>)}
      </StudioSelect>
    </>}>
    {!row||!data||!plan?<small>Record the open map or run a three-branch example. The live world stays unchanged.</small>:<>
      <strong>Branch comparison</strong>
      {data.branches.map((b,i)=><Button key={b.name} aria-pressed={index===i} disabled={busy}
        onClick={()=>{setPlaying(false);setIndex(i);setPage(0);}}>
        <span>{b.name} · {i===0?'Reference':b.difference===undefined?'Identical':'Differs at '+b.difference}</span>
        <svg viewBox="0 0 600 16" preserveAspectRatio="none" aria-hidden>
          <path d="M0 8H600" stroke="var(--au-line)" strokeWidth={3}/>
          {b.difference!==undefined&&<path d={'M'+600*b.difference/end+' 8H600'} stroke="var(--au-accent)" strokeWidth={3}/>}
          {b.frames.map(f=><rect key={f.tick} x={Math.min(596,596*f.tick/end)} y={f.delta?5:2} width={4} height={f.delta?6:12} fill="currentColor"/>)}
          <path d={'M'+(2+596*tick/end)+' 0v16'} stroke="var(--au-text)" strokeWidth={3}/>
        </svg>
      </Button>)}
      <small>{row.frames.length} checkpoints · {row.frames.filter(f=>f.delta).length} deltas · {row.bytes.toLocaleString()} bytes</small>
      <small>Tick {tick} · {row.checksums[tick]} {index===data.branch&&tick===data.tick?'· Restored':''}</small>
      <Button disabled={disabled} onClick={()=>void run(plan,index,tick,data.digest)}>Restore tick {tick}</Button>
      <strong>Event journal · {events.length}</strong>
      <StudioInput aria-label="Find event" placeholder="Search events, comments or bookmarks" value={query}
        onChange={e=>{setQuery(e.target.value);setPage(0);}}/>
      {row.dropped>0&&<small>{row.dropped} additional events omitted</small>}
      {events.slice(page,page+6).map((e,i)=><Button key={page+i} disabled={disabled} aria-pressed={tick===e.tick}
        onClick={()=>void run(plan,index,e.tick,data.digest)}>{e.tick} · {e.bookmark?'Bookmark':e.kind} · {e.text}</Button>)}
      {events.length>6&&<div className="review-actions">
        <Button disabled={!page} onClick={()=>setPage(page-6)}>Previous</Button>
        <Button disabled={page+6>=events.length} onClick={()=>setPage(page+6)}>Next</Button>
      </div>}
    </>}
  </ClinicalWorkspace>;
}
