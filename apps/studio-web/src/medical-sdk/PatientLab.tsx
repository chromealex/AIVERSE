import {useEffect,useRef,useState} from 'react';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import {StudioButton as Button,StudioInput as Input,StudioTextarea as Text,StudioAlert} from '../ui';
import {decodeSurfaces,type Surfaces} from '../panels/AnatomySurfaces';
import {PatientView,playClip,type Visit,type Atlas} from './PatientView';
import {CaseEditor,CaseGraph,type Case} from './CaseEditor';
import {invoke} from './host';
import {PatientCharacter,PatientPortrait} from './PatientCharacter';
import './PatientLab.css';

type Doc={version:1;case:Case;branches:number[][];active:number};
type Summary={ended:boolean;passed:boolean;score:number;trust:number};
type Report=Summary&{document:Doc;choices:number[];history:{node:number;line:string;question?:string;trust:number}[];
  known:string[];criteria:{title:string;earned:boolean;points:number}[];summaries:Summary[];jaw:number[];
  atlas:Atlas;visits:Visit[];pulse:{rows:number[][];start:number;checkpoint:unknown}};
const tabs=['Interview','Character','PULSE','NEURON','Author','Review','Files'];
function Plot({r,tick}:{r:Report;tick:number}){
  const rows=r.pulse.rows,vars=r.document.case.pulse.variables;
  return <>{vars.map((v,i)=>{
    const y=(n:number)=>96-86*(n-v.min)/Math.max(1,v.max-v.min);
    return <div className="vp-card medical-fields" key={v.name}>
      <div className="vp-row"><strong>{v.name} · {rows[tick][i]}</strong><small>{v.min} – {v.max}</small></div>
      <svg viewBox="0 0 600 110" aria-label={v.name}>
        {[10,53,96].map(j=><path key={j} stroke="var(--au-line)" d={'M5 '+j+'H595'}/>)}
        <polyline fill="none" stroke="var(--au-accent)" strokeWidth="2.5" points={rows.map((a,j)=>[5+590*j/(rows.length-1),y(a[i])].join(',')).join(' ')}/>
        <path stroke="var(--au-text)" d={'M'+(5+590*tick/(rows.length-1))+' 4V102'}/>
        <circle cx={5+590*tick/(rows.length-1)} cy={y(rows[tick][i])} r="4" fill="var(--au-warning)"/>
      </svg>
    </div>;
  })}</>;
}
export function PatientLab({projectPath,active}:{projectPath:string;active:boolean}){
  const [r,report]=useState<Report>(),[draft,edit]=useState<Case>(),[index,select]=useState(0);
  const [tab,open]=useState('Interview'),[exam,examine]=useState(false),[raw,write]=useState('');
  const [past,back]=useState<Doc[]>([]),[future,forward]=useState<Doc[]>([]);
  const [busy,lock]=useState(false),[error,fail]=useState(''),[tick,seek]=useState(0),[playing,play]=useState(false);
  const [checkpoint,save]=useState<{at:number;data:unknown}>(),[resume,restored]=useState('');
  const [pending,modify]=useState(''),[jaw,mouth]=useState(0);
  const meshes=useRef<Surfaces>(new Map()),guard=useRef(false),sound=useRef<AudioContext|null>(null);
  const source=useRef<AudioBufferSourceNode|null>(null),raf=useRef(0),speaking=useRef<SpeechSynthesisUtterance|null>(null);
  const [talking,say]=useState(false);
  const doc=r?.document;
  function stop(){
    cancelAnimationFrame(raf.current);mouth(0);say(false);
    source.current?.stop();source.current=null;
    if(speaking.current){speechSynthesis.cancel();speaking.current=null}
  }
  async function request(params:Record<string,unknown>){
    const response=await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,params});
    return response.result;
  }
  async function run(document?:Doc,options:Record<string,unknown>={},action='edit'){
    if(guard.current)return false;
    guard.current=true;lock(true);play(false);stop();fail('');
    try{
      if(!meshes.current.size)meshes.current=decodeSurfaces((await request({surfaces:true}) as {binary:string}).binary);
      const next=await request({patient:{document,render:true,...options}}) as Report;
      if(!next?.atlas?.frame?.parts?.length)throw Error('Medical SDK 1.4 required');
      if(action==='exam'){back([]);forward([]);write('');examine(true)}
      else if(doc&&!exam){
        back(action==='undo'?past.slice(0,-1):[...past.slice(-7),doc]);
        forward(action==='undo'?[...future,doc]:action==='redo'?future.slice(0,-1):[]);
      }
      report(next);edit(next.document.case);select(0);modify(tab==='PULSE'||tab==='NEURON'?JSON.stringify(next.document.case[tab==='PULSE'?'pulse':'neuron'],null,2):'');save(undefined);restored('');seek(0);
      if(next.ended&&exam){examine(false);open('Review')}
      return true;
    }catch(e){fail(String(e));return false}finally{guard.current=false;lock(false)}
  }
  useEffect(()=>{void run();return ()=>{stop();void sound.current?.close()}},[]);
  useEffect(()=>{if(!active){play(false);stop()}},[active]);
  useEffect(()=>{
    if(!playing||!active||!r)return;
    const at=performance.now(),end=r.pulse.rows.length-1,first=tick>=end?0:tick;
    let id=0;
    function advance(now:number){
      const t=Math.min(end,first+Math.floor((now-at)/100));seek(t);
      if(t===end)play(false);else id=requestAnimationFrame(advance);
    }
    id=requestAnimationFrame(advance);return ()=>cancelAnimationFrame(id);
  },[playing,active,r]);
  if(!r||!doc||!draft)return <div className="patient-lab">{error||'Preparing interview…'}</div>;
  const c=doc.case,row=r.history.at(-1)!,node=c.nodes[row.node],total=c.criteria.reduce((a,v)=>a+v.points,0);
  const signals=tab==='PULSE'||tab==='NEURON',key=tab==='PULSE'?'pulse':'neuron';
  const props={draft,change:edit,index,select,busy,fail,apply:()=>void run({version:1,case:draft,active:0,branches:[[]]})};
  async function speak(data:Report){
    stop();fail('');
    const current=data.history.at(-1)!,voice=data.document.case.nodes[current.node].voice;
    try{
      let now=()=>performance.now()/1000;
      if(voice){
        const ctx=sound.current??(sound.current=new AudioContext());await ctx.resume();
        source.current=playClip(ctx,voice);now=()=>ctx.currentTime;
      }else{
        const local=window.speechSynthesis?.getVoices().find(v=>v.localService&&v.lang.startsWith(/[а-яё]/i.test(current.line)?'ru':'en'));
        if(!local)throw Error('No matching offline voice. Attach a recorded clip in Author.');
        const u=new SpeechSynthesisUtterance(current.line);u.voice=local;u.lang=local.lang;speaking.current=u;
        u.onerror=()=>{if(speaking.current===u)fail('Local voice unavailable')};speechSynthesis.speak(u);
      }
      const start=now();say(true);
      const animate=()=>{const i=Math.floor((now()-start)*50);mouth(data.jaw[i]??0);if(i<data.jaw.length)raf.current=requestAnimationFrame(animate);else say(false)};
      animate();
    }catch(e){fail(String(e))}
  }
  async function snapshot(restore:boolean){
    lock(true);fail('');
    try{
      const result=await request({patient:{document:doc,...(restore?{checkpoint:checkpoint?.data}:{ticks:tick})}}) as Report;
      if(restore){
        if(JSON.stringify(result.pulse.rows)!==JSON.stringify(r!.pulse.rows.slice(result.pulse.start)))throw Error('Trajectory changed');
        seek(result.pulse.start);restored('Matched '+result.pulse.rows.length+' samples');
      }else{save({data:result.pulse.checkpoint,at:tick});restored('')}
    }catch(e){fail(String(e))}finally{lock(false)}
  }
  const inspector=<fieldset className="medical-fields" disabled={busy}>
    {!exam&&<div className="vp-row">{tabs.map(t=><Button key={t} aria-pressed={tab===t} onClick={()=>{
      open(t);stop();play(false);fail('');modify(t==='PULSE'||t==='NEURON'?JSON.stringify(c[t==='PULSE'?'pulse':'neuron'],null,2):'');
    }}>{t}</Button>)}</div>}
    {tab==='Interview'&&<>
      <strong>{c.name}</strong><span>{c.bio}</span>
      {!exam&&<><span>Trust · {r.trust} / 100</span><progress max="100" value={r.trust}/></>}
      <strong>Disclosed facts</strong>
      {!r.known.length&&<small>None yet</small>}{r.known.map((s,i)=><span key={i}>{s}</span>)}
      {!exam&&<Button disabled={doc.branches.length>=16} onClick={()=>run(doc,{fork:0})}>Restart on new branch</Button>}
      {!exam&&<Button disabled={doc.branches.length>=16} onClick={()=>run(doc,{fork:0},'exam')}>Start exam</Button>}
      {exam&&<small>Exam · finish the conversation to see your results.</small>}
    </>}
    {tab==='Character'&&<><strong>{c.name}</strong><span>{c.bio}</span>
      <small>Interview portrait</small><PatientPortrait key={c.character?.name} actor={c.character} jaw={0}/></>}
    {tab==='Author'&&<CaseEditor {...props}/>}
    {signals&&<>
      {tab==='PULSE'?<>
        <Button onClick={()=>snapshot(false)}>Save checkpoint</Button>
        <Button disabled={!checkpoint} onClick={()=>snapshot(true)}>Restore checkpoint</Button>
        <small>{checkpoint?'Saved tick '+checkpoint.at:'No checkpoint'} · {resume}</small>
        <small>Gain in thousandths. External samples use [tick, variable index, delta].</small>
      </>:<>
        <strong>Arrival schedule</strong>
        {r.visits.map(v=><Button key={v.node} aria-pressed={v.tick<=tick} onClick={()=>seek(v.tick)}>{v.node} · {v.tick}</Button>)}
        <small>Directed links use atlas node indices and whole tick delays.</small>
      </>}
      <label>Network JSON<Text rows={10} value={pending} onChange={e=>modify(e.target.value)}/></label>
      <Button onClick={()=>{try{void run({...doc,case:{...c,[key]:JSON.parse(pending)}})}catch(e){fail(String(e))}}}>Apply network</Button>
    </>}
    {tab==='Review'&&<>
      <strong>Compare branches</strong>
      {r.summaries.map((s,i)=><Button key={i} aria-pressed={i===doc.active} onClick={()=>run({...doc,active:i})}>
        Branch {i+1} · {s.score}/{total} · {s.ended?s.passed?'Pass':'Retry':'Open'}</Button>)}
      <strong>Pass mark · {c.pass}/{total}</strong>
      {r.criteria.map((v,i)=><span key={i}>{v.earned?'✓':'○'} {v.title} · {v.points}</span>)}
    </>}
    {tab==='Files'&&<>
      <small>Use fictional cases or authorized, de-identified data. Export includes all facts, branches and voice clips.</small>
      <Button onClick={()=>write(JSON.stringify(doc))}>Export case</Button>
      <label>Case JSON<Text rows={8} value={raw} onChange={e=>write(e.target.value)}/></label>
      <label>Read local case<Input type="file" accept=".json" onChange={async e=>{
        const file=e.target.files?.[0];if(file&&file.size<=4000000)write(await file.text());else fail('Maximum 4 MB');
      }}/></label>
      <Button onClick={()=>{try{void run(JSON.parse(raw))}catch(e){fail(String(e))}}}>Open case</Button>
      <Button onClick={()=>run()}>Load example</Button>
    </>}
    {!exam&&<div className="vp-row"><Button disabled={!past.length} onClick={()=>run(past.at(-1),{},'undo')}>Undo</Button>
      <Button disabled={!future.length} onClick={()=>run(future.at(-1),{},'redo')}>Redo</Button></div>}
  </fieldset>;
  return <ClinicalWorkspace className="patient-lab" title="Virtual Patient" source={exam?'Exam':'Teaching case · Branch '+(doc.active+1)}
    inspectorLabel="controls" inspector={inspector}
    notice={busy?<small role="status">Replaying case…</small>:error?<StudioAlert tone="danger">{error}</StudioAlert>:undefined}
    timeline={signals?<><Button onClick={()=>play(!playing)}>{playing?'Pause':'Play'}</Button>
      <Input type="range" aria-label="Signal tick" min="0" max={r.pulse.rows.length-1} value={tick} onChange={e=>{play(false);seek(+e.target.value)}}/>
      <span>Tick {tick} · {(tick/10).toFixed(1)} s</span></>:undefined}>
    {tab==='Character'?<PatientCharacter actor={c.character} assign={async character=>{
      const ok=await run({...doc,case:{...c,character}});if(ok)open('Interview');return ok;
    }}/>:tab==='Author'?<>
      <div className="vp-row"><strong>Interview graph</strong><span>{draft.nodes.length} replies</span>
        <small>{draft===c?'Saved in session':'Unapplied changes'}</small></div>
      <CaseGraph {...props}/><small>Drag cards to arrange. Connect questions to replies or select a destination in the inspector.</small>
    </>:tab==='PULSE'?<>
      <strong>PULSE · recorded model inputs</strong><Plot r={r} tick={tick}/>
      {c.pulse.links.map((e,i)=><span key={i}>{c.pulse.variables[e.from].name} → {c.pulse.variables[e.to].name} · {e.delay} ticks · ×{e.gain/1000}</span>)}
    </>:tab==='Review'||tab==='Files'?<>
      <div className="vp-row"><strong>{c.name} · {r.score}/{total}</strong><span>{r.ended?r.passed?'Passed':'Review needed':'In progress'}</span></div>
      {r.history.map((h,i)=><div className="vp-card medical-fields" key={i}>
        <small>Reply {i+1} · trust {h.trust}</small><span>{h.line}</span><strong>{h.question}</strong>
        {tab==='Review'&&<Button disabled={busy||doc.branches.length>=16} onClick={async()=>{if(await run(doc,{fork:i}))open('Interview')}}>Fork before question {i+1}</Button>}
      </div>)}
    </>:<>
      <div className="vp-row"><strong>{signals?'NEURON · directed signal':c.name}</strong>
        <small>{signals?'Illustrative paths · drag to rotate':exam?'Interview':node.emotion+' · '+node.gesture}</small></div>
      <div className={signals?'vp-map':'vp-interview'}>
        {signals?<PatientView atlas={r.atlas} meshes={meshes.current} network={c.neuron} visits={r.visits} tick={tick}/>:
          <PatientPortrait key={c.character?.name} actor={c.character} jaw={jaw} emotion={active?node.emotion:undefined} talking={talking}/>}
        {!signals&&<div className="vp-dialog medical-fields">
          <div className="vp-card medical-fields"><strong>{row.line}</strong>
            <div className="vp-row"><Button disabled={busy} onClick={()=>speak(r)}>{node.voice?'Play recording':'Read aloud'}</Button>
              <Button onClick={stop}>Stop</Button></div></div>
          <small>{r.ended?'Interview complete':'Choose your next question'}</small>
          {r.choices.map(i=><Button key={i} disabled={busy} onClick={()=>run(doc,{choose:i})}>{node.choices[i].text}</Button>)}
          {r.ended&&<Button onClick={()=>open('Review')}>View debrief</Button>}
        </div>}
      </div>
      {signals&&c.neuron.links.map((e,i)=><small key={i}>{c.neuron.nodes[e.from]} → {c.neuron.nodes[e.to]} · {e.delay} ticks</small>)}
      {signals&&<small>{r.atlas.attribution}</small>}
    </>}
  </ClinicalWorkspace>;
}
