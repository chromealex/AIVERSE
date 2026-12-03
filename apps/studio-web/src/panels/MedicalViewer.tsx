import {useRef,useState} from 'react';
import {AlertTriangle, Crosshair, Layers, RotateCcw, RotateCw} from 'lucide-react';
import {invoke} from '../bridge';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import {StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioTextarea as Text,StudioAlert} from '../ui';
import {MedicalDensity,type Density} from './MedicalDensity';
import './MedicalViewer.css';

type Point=[number,number,number];
type Source={files:string[];reviewed:true;series?:number;level?:number;frame?:number};
type Edit={kind:'range';low:number;high:number;frame:number;channel:number;layer:number}|
  {kind:'brush';centre:Point;radius:number;plane:number;erase:boolean;layer:number}|
  {kind:'accept';candidate:Source;digest:string;layer:number};
type Settings={
  edits:Edit[];layer:number;cursor?:Point;mode:string;display:string;black:number;white:number;iso:number;
  frame:number;channel:number;nextFrame:number;low:number;high:number;opacity:number;surface:boolean;showMasks:boolean;
  date:string;nextDate:string;source?:Source;followup?:Source;candidate?:Source;compare:boolean;
  shift:Point;angles:Point;fit:string;pairs:Point[][];direction:Point;transfer?:number[][];
};
type Projection={png:string;origin:Point;right:Point;down:Point;x:number;y:number};
type Result={texture?:Density;views:Projection[];cursor:Point;dimensions:Point;value?:number;nextValue?:number;counts:number[];
  rms:number;maximum:number;errors:number[];matrix:number[];frames:number;channels:number;fingerprint:string;
  review?:{digest:string;added:number;removed:number};peak?:Point;peakAbsolute?:number;changed?:number;compared?:number;
  before?:number;after?:number;csv?:string;nii?:string;triangles?:number};
const defaults:Settings={edits:[],layer:0,mode:'maximum',display:'baseline',black:0,white:255,iso:160,frame:0,channel:0,
  nextFrame:0,low:160,high:180,opacity:.6,surface:false,showMasks:true,date:'2026-01-01',nextDate:'2026-02-01',
  compare:false,shift:[0,0,0],angles:[0,0,0],fit:'manual',pairs:[],direction:[.5,.7,.4]};
const names=['Axial','Coronal','Sagittal','3D'];
const fmt=(value?:number)=>value===undefined?'—':Number(value.toFixed(3)).toString();
const describe=(p:Point)=>p.map(fmt).join(' · ');
function source(text:string):Source {
  const files=text.split('\n').map(x=>x.trim()).filter(Boolean);
  if(!files.length)throw Error('Enter at least one reviewed local filename.');
  return {files,reviewed:true};
}
function Vector({label,value,onChange}:{label:string;value:Point;onChange:(next:Point)=>void}){
  return <div className="medical-fields"><small>{label}</small><div className="medical-vector">
    {value.map((v,i)=><Input type="number" step="any" key={i} aria-label={label+' '+'XYZ'[i]} value={v}
      onChange={e=>{const next:Point=[...value];next[i]=+e.target.value;onChange(next);}}/>)}
  </div></div>;
}

export function MedicalViewer({projectPath}:{projectPath:string}){
  const [settings,setSettings]=useState(defaults),[session,setSession]=useState<{data:Result;applied:Settings}>();
  const [busy,setBusy]=useState(false),[error,setError]=useState(''),lock=useRef(false);
  const [redo,setRedo]=useState<Edit[]>([]),[tool,setTool]=useState('cursor'),[radius,setRadius]=useState(2);
  const [tab,setTab]=useState('View'),[files,setFiles]=useState(''),[second,setSecond]=useState(''),[candidate,setCandidate]=useState('');
  const [reviewed,setReviewed]=useState(false),[saved,setSaved]=useState(''),[pairs,setPairs]=useState('[]'),[transfer,setTransfer]=useState('');
  const [output,setOutput]=useState(''),[series,setSeries]=useState(0),[lod,setLod]=useState(0);
  const data=session?.data,applied=session?.applied;
  const changed=!!session&&settings!==applied;
  const patch=(p:Partial<Settings>)=>setSettings(s=>({...s,...p}));
  async function run(next:Settings,options:{expected?:string;artifact?:string;future?:Edit[];reset?:boolean}={}){
    if(lock.current)return;
    lock.current=true;setBusy(true);setError('');
    try{
      const {result}=await invoke('studio.op',{op:'medical_viewer_preview',expectedProject:projectPath,
        params:{...next,texture:!options.artifact,side:144,steps:80,expected:options.expected,export:options.artifact}});
      const d=result as Result;
      if(!d?.fingerprint||d.views?.length!==4||d.views.some(v=>!v.png)||!d.cursor)throw Error('Incomplete viewer response');
      if(options.artifact){setOutput(d.nii??'');return;}
      const active={...next,cursor:d.cursor};
      setSettings(active);setSession({data:d,applied:active});setOutput('');
      if(options.future)setRedo(options.future);
      if(options.reset){
        setRedo([]);setTool('cursor');setPairs(JSON.stringify(next.pairs));setTransfer(next.transfer?JSON.stringify(next.transfer):'');
        setTab('View');setReviewed(false);setCandidate('');setFiles('');setSecond('');
      }
    }catch(e){setError(String(e));}finally{lock.current=false;setBusy(false);}
  }
  function parse(action:()=>void){try{action();}catch(e){setError(String(e));}}
  function edit(action:Edit){
    const next={...settings,edits:[...settings.edits,action]};
    delete next.candidate;
    void run(next,{future:[]});
  }
  function pick(i:number,v:Projection,x:number,y:number){
    if(!applied||busy||changed)return;
    const centre=v.origin.map((n,k)=>Number((n+x*v.right[k]+y*v.down[k]).toFixed(5))) as Point;
    if(tab!=='Segment'||tool==='cursor'||i===3)void run({...applied,cursor:centre});
    else edit({kind:'brush',centre,layer:settings.layer,radius,plane:tool.endsWith('3D')?0:i+1,erase:tool.startsWith('Erase')});
  }
  function field(k:'black'|'white'|'iso'|'frame'|'channel'|'low'|'high'|'opacity'|'nextFrame',label:string){
    return <label className="medical-fields">{label}<Input aria-label={label} type="number" step="any" value={settings[k]}
      onChange={e=>patch({[k]:+e.target.value})}/></label>;
  }
  const canEdit=!!data&&!busy&&!changed;
  const save=data&&applied?JSON.stringify({version:1,settings:applied,fingerprint:data.fingerprint}):'';
  function reopen(){
    parse(()=>{
      const doc=JSON.parse(saved),s=doc.settings;
      if(doc.version!==1||!s||typeof s.mode!=="string"||typeof s.display!=="string"||!Array.isArray(s.edits)||!Array.isArray(s.pairs)||typeof doc.fingerprint!=='string'||
        !doc.fingerprint||!Array.isArray(s.angles)||!Array.isArray(s.shift)||!Array.isArray(s.direction))throw Error('Invalid viewer document');
      if((s.source||s.followup||s.candidate||s.edits.some((e:Edit)=>e.kind==='accept'))&&!reviewed)
        throw Error('Confirm local pixel review in Import before reopening.');
      for(const key of ['angles','shift','direction','cursor']){
        if(s[key].length!==3||!s[key].every(Number.isFinite))throw Error('Invalid document coordinates');
      }
      if(!['baseline','followup','fusion','difference'].includes(s.display)||!['maximum','iso','composite'].includes(s.mode))
        throw Error('Unknown saved display');
      void run(s,{expected:doc.fingerprint,reset:true});
    });
  }
  const interval=<div className="medical-fields">{field('low','Lower bound')}{field('high','Upper bound')}</div>;
  const apply=<Button variant="primary" disabled={!data||busy} onClick={()=>void run(settings)}>Apply settings</Button>;
  return <ClinicalWorkspace className="medical-viewer" title="Medical Viewer" inspectorLabel="tools"
    source={applied?.source?'Local · reviewed':'Synthetic · training'}
    notice={error&&<StudioAlert tone="danger"><AlertTriangle size={15}/> {error} {data?'Last successful view retained. ':''}Check inputs and retry.</StudioAlert>}
    inspector={<fieldset className="medical-fields viewer-tools" disabled={busy}>
      <Select aria-label="Viewer tools" value={tab} onChange={e=>setTab(e.target.value)}>
        {['View','Import','Segment','Fusion','Chronos','Export'].map(t=><option key={t}>{t}</option>)}
      </Select>
      {tab==='View'&&<>
        <Button variant="primary" onClick={()=>void run(defaults,{reset:true})}>Load phantom</Button>
        {data&&<>
          <strong>Window &amp; projection</strong>
          <Select aria-label="3D projection" value={settings.mode} onChange={e=>patch({mode:e.target.value})}>
            <option value="maximum">Maximum intensity</option><option value="composite">Volume rendering</option><option value="iso">Isosurface</option>
          </Select>
          {field('black','Window minimum')}{field('white','Window maximum')}
          {settings.mode==='iso'&&field('iso','Isovalue')}
          <Vector label="Cursor · mm" value={settings.cursor??data.cursor} onChange={cursor=>patch({cursor})}/>
          <details><summary>Camera &amp; transfer</summary><div className="medical-fields">
            <Vector label="Ray direction" value={settings.direction} onChange={direction=>patch({direction})}/>
            <small>Stops as [value, red, green, blue, opacity]. Leave blank for the preset.</small>
            <Text aria-label="Transfer stops" rows={3} value={transfer} onChange={e=>setTransfer(e.target.value)}/>
            <Button onClick={()=>parse(()=>void run({...settings,transfer:transfer.trim()?JSON.parse(transfer):undefined}))}>Apply transfer</Button>
          </div></details>
          {data.frames>1&&field('frame','Frame index')}{data.channels>1&&field('channel','Channel')}
          {apply}
        </>}
      </>}
      {tab==='Import'&&<>
        <strong>Local studies</strong>
        <small>Place reviewed files in the project’s .medical folder. One .nii, .rpak or a list of .dcm files, one per line. Source headers are discarded. Pixel text and anatomy remain.</small>
        <Text rows={3} aria-label="Baseline files" placeholder="Baseline files" value={files} onChange={e=>setFiles(e.target.value)}/>
        <Text rows={3} aria-label="Follow-up files" placeholder="Optional follow-up" value={second} onChange={e=>setSecond(e.target.value)}/>
        <label className="medical-fields">DICOM series index<Input type="number" min={0} value={series} onChange={e=>setSeries(+e.target.value)}/></label>
        <label className="medical-fields">RPAK level<Input type="number" min={0} value={lod} onChange={e=>setLod(+e.target.value)}/></label>
        <Button aria-pressed={reviewed} onClick={()=>setReviewed(!reviewed)}>{reviewed?'Pixel review confirmed':'Confirm prior pixel review'}</Button>
        <Button disabled={!reviewed||!files.trim()} onClick={()=>parse(()=>void run({...defaults,source:{...source(files),series,level:lod},
          followup:second.trim()?{...source(second),level:lod}:undefined},{reset:true}))}>Import local study</Button>
      </>}
      {tab==='Segment'&&data&&<>
        <strong>Mask layers</strong>
        <Select aria-label="Mask layer" value={settings.layer} onChange={e=>void run({...settings,layer:+e.target.value,candidate:undefined})}>
          {data.counts.map((count,i)=><option key={i} value={i}>Layer {i+1} · {count} voxels</option>)}
        </Select>
        <Select aria-label="Brush tool" value={tool} onChange={e=>setTool(e.target.value)}>
          <option value="cursor">Move cursor</option>{['Paint 2D','Erase 2D','Paint 3D','Erase 3D'].map(t=><option key={t}>{t}</option>)}
        </Select>
        <label className="medical-fields">Brush radius · mm<Input type="number" min={.01} step="any" value={radius} onChange={e=>setRadius(+e.target.value)}/></label>
        <small>Click a slice to paint. A 3D brush edits a sphere across slices.</small>
        {interval}
        <Button onClick={()=>edit({kind:'range',low:settings.low,high:settings.high,frame:settings.frame,channel:settings.channel,layer:settings.layer})}>Replace by range</Button>
        <div className="viewer-row">
          <Button disabled={!settings.edits.length} onClick={()=>void run({...settings,edits:settings.edits.slice(0,-1),candidate:undefined},{future:[settings.edits.at(-1)!,...redo]})}><RotateCcw size={14}/> Undo</Button>
          <Button disabled={!redo.length} onClick={()=>void run({...settings,edits:[...settings.edits,redo[0]],candidate:undefined},{future:redo.slice(1)})}><RotateCw size={14}/> Redo</Button>
        </div>
        <Button aria-pressed={settings.surface} onClick={()=>void run({...settings,surface:!settings.surface})}>Surface mesh {data.triangles!==undefined?'· '+data.triangles+' triangles':''}</Button>
        <Button aria-pressed={settings.showMasks} onClick={()=>void run({...settings,showMasks:!settings.showMasks})}>Show masks</Button>
        <details><summary>External suggestion</summary><div className="medical-fields">
          <small>Reviewed binary NIfTI mask in .medical. Preview in amber before accepting.</small>
          <Input aria-label="Suggested mask" value={candidate} onChange={e=>setCandidate(e.target.value)}/>
          <Button disabled={!candidate.trim()} onClick={()=>parse(()=>void run({...settings,candidate:source(candidate)}))}>Review suggestion</Button>
          {data.review&&applied?.candidate&&<>
            <small>+{data.review.added} / −{data.review.removed} voxels · {data.review.digest.slice(0,12)}</small>
            <Button disabled={!canEdit} onClick={()=>edit({kind:'accept',candidate:applied.candidate!,digest:data.review!.digest,layer:settings.layer})}>Accept reviewed mask</Button>
            <Button onClick={()=>void run({...settings,candidate:undefined})}>Discard suggestion</Button>
          </>}
        </div></details>
      </>}
      {tab==='Fusion'&&data&&<>
        <strong>Register follow-up</strong>
        <Select aria-label="Registration" value={settings.fit} onChange={e=>patch({fit:e.target.value})}>
          <option value="manual">Manual</option><option value="translation">Landmark translation</option><option value="rigid">Rigid landmarks</option>
        </Select>
        {settings.fit==='manual'&&<>
          <Vector label="Translation · mm" value={settings.shift} onChange={shift=>patch({shift})}/>
          <Vector label="Rotation · degrees" value={settings.angles} onChange={angles=>patch({angles})}/>
        </>}
        <small>Landmark pairs in mm · [[moving XYZ, reference XYZ], …]</small>
        <Text rows={4} value={pairs} aria-label="Landmark pairs" onChange={e=>setPairs(e.target.value)}/>
        {field('opacity','Overlay opacity · 0 to 1')}
        <Button variant="primary" onClick={()=>parse(()=>void run({...settings,pairs:JSON.parse(pairs),display:'fusion'}))}>Align &amp; overlay</Button>
        {data.errors.length>0?<><strong>RMS {fmt(data.rms)} mm · max {fmt(data.maximum)} mm</strong>
          <small>Residuals · {data.errors.map(fmt).join(' / ')} mm</small></>:<small>No paired landmarks to score.</small>}
        <small>Applied translation · {data.matrix.slice(12,15).map(fmt).join(' / ')} mm</small>
      </>}
      {tab==='Chronos'&&data&&<>
        <strong>Common field of view</strong>
        <label className="medical-fields">Baseline date<Input type="date" value={settings.date} onChange={e=>patch({date:e.target.value})}/></label>
        <label className="medical-fields">Follow-up date<Input type="date" value={settings.nextDate} onChange={e=>patch({nextDate:e.target.value})}/></label>
        {field('nextFrame','Follow-up frame')}{interval}
        <Button variant="primary" onClick={()=>void run({...settings,display:'difference',compare:true})}>Compare studies</Button>
        {data.csv&&<>
          <strong>{fmt(data.before)} → {fmt(data.after)} mm³</strong>
          <small>{data.changed} changed of {data.compared} common voxels. Orange indicates gain, blue indicates loss, amber indicates missing coverage.</small>
          {data.peak&&<Button onClick={()=>void run({...settings,cursor:data.peak})}>Go to peak · {fmt(data.peakAbsolute)}</Button>}
          <Text readOnly aria-label="Size report CSV" rows={5} value={data.csv} onFocus={e=>e.target.select()}/>
        </>}
      </>}
      {tab==='Export'&&<>
        {data&&<>
          <small>Copy the applied settings and mask history. Reopening requires unchanged local sources. File references and dates are included.</small>
          <Text rows={4} aria-label="Viewer document" readOnly value={save} onFocus={e=>e.target.select()}/>
          <div className="viewer-row">{['mask','delta','coverage','source'].map(kind=>
            <Button key={kind} disabled={!canEdit} onClick={()=>void run(settings,{artifact:kind})}>Export {kind}</Button>)}</div>
          {output&&<><small>NIfTI-1 · Base64</small><Text aria-label="NIfTI export" readOnly rows={3} value={output} onFocus={e=>e.target.select()}/></>}
        </>}
        <Text rows={4} aria-label="Saved viewer document" placeholder="Paste viewer JSON" value={saved} onChange={e=>setSaved(e.target.value)}/>
        <Button disabled={!saved.trim()} onClick={reopen}>Reopen study</Button>
      </>}
      {!data&&!['View','Import','Export'].includes(tab)&&<small>Load a phantom or import a study first.</small>}
    </fieldset>}
    timeline={data&&<>
      <Crosshair size={16}/><strong>LPS · {describe(data.cursor)} mm</strong>
      <span>Value {fmt(data.value)}{data.nextValue!==undefined?' → '+fmt(data.nextValue):''}</span>
      <span>{data.dimensions.join(' × ')}</span>
      {busy?<span role="status">Rendering…</span>:changed?<Button onClick={()=>void run(settings)}>Apply changes</Button>:<span>{settings.edits.length} mask edits</span>}
    </>}>
    {!data?<><strong>Linked slices and 3D</strong><small>Load the synthetic phantom to explore two dated volumes, or select Import for a reviewed local study.</small></>:<>
      <div className="viewer-row">
        <Layers size={16}/>
        {['baseline','followup','fusion','difference'].map(k=><Button key={k} disabled={busy} aria-pressed={applied?.display===k}
          onClick={()=>void run({...settings,display:k})}>{k==='followup'?'Follow-up':k[0].toUpperCase()+k.slice(1)}</Button>)}
      </div>
      <div className="viewer-grid">
        {data.views.map((v,i)=><div className="viewer-cell" key={i}>
          <div className="viewer-caption"><strong>{names[i]}</strong><small>{i===3?applied?.mode+(data.texture?'':' · CPU'):fmt(data.cursor[2-i])+' mm'}</small></div>
          <div role="button" tabIndex={0} aria-label={names[i]+' view'} aria-disabled={!canEdit} className="viewer-image"
            onKeyDown={e=>{if(e.key==='Enter'||e.key===' '){e.preventDefault();pick(i,v,71.5,71.5);}}}
            onClick={e=>{const r=e.currentTarget.getBoundingClientRect();pick(i,v,144*(e.clientX-r.left)/r.width-.5,144*(e.clientY-r.top)/r.height-.5);}}>
            <img draggable={false} alt={names[i]+' projection'} src={'data:image/png;base64,'+v.png}/>
            {i===3&&data.texture&&<MedicalDensity data={data.texture} plane={v} maximum={applied?.mode==='maximum'}/>}
            <span className="viewer-cross" style={{left:100*(v.x+.5)/144+'%',top:100*(v.y+.5)/144+'%'}}/>
          </div>
        </div>)}
      </div>
      <small>{tab==='Segment'&&tool!=='cursor'?tool+' · '+radius+' mm':'Select a slice position to move all four crosshairs.'} {applied?.source?'Local study':'Synthetic phantom'} · Frame {applied?.frame}</small>
    </>}
  </ClinicalWorkspace>;
}
