import {useEffect,useRef,useState} from 'react';
import CharacterViewport from '../panels/CharacterViewport';
import type {HumanPreviewAnimationSettings} from '../types';
import type {HumanLook,HumanFaceShape,HumanLookInfo,StudioAsset} from '../types';
import {ageLook,blendFace,FACE_REGIONS,guessFaceMeshes,randomHandle,randomLook,lookAge} from '../panels/humanCreatorSchema';
import {StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioAlert} from '../ui';
import {invoke} from './host';
import {patientAppearance} from './patientAppearance';
import portrait from '../../../../docs/devlog/media/systems/vivid-portrait.jpg';

export type PatientActor={name:string;guid?:string;look?:HumanLook;face?:HumanFaceShape};
type Props={actor?:PatientActor;assign:(actor?:PatientActor)=>Promise<boolean>};
// A newly loaded mesh resets the camera on its first frame. Frame the face only afterwards.
function Viewport({revision}:{revision:number}){
  const [error,fail]=useState('');
  const surface=useRef<HTMLDivElement>(null);
  useEffect(()=>{
    let live=true;
    surface.current?.scrollIntoView({block:'nearest'});
    async function focus(){
      for(let i=0;live&&i<120;i++){
        const {preview}=await invoke('studio.humanAppearanceInfo',{});
        if(!live)return;
        if(preview.revision!==revision)throw Error('VIVID selection changed. Reapply the patient model.');
        if(preview.runtimeReady){
          await invoke('studio.humanCamera',{view:'face'});
          return;
        }
        await new Promise(r=>setTimeout(r,200));
      }
      if(live)throw Error('VIVID has not rendered the model. Check its materials and viewport visibility.');
    }
    void focus().catch(e=>{if(live)fail(String(e))});
    return ()=>{live=false};
  },[revision]);
  if(error)return <StudioAlert tone="danger">{error}</StudioAlert>;
  return <div ref={surface} className="vp-human"><CharacterViewport id="appearance" label="VIVID patient model"/></div>;
}
export function PatientPortrait({actor,jaw,emotion,talking=false}:{actor?:PatientActor;jaw:number;emotion?:string;talking?:boolean}){
  const [binding,bind]=useState(0);
  const [previous,animate]=useState<HumanPreviewAnimationSettings>(),[error,fail]=useState('');
  const [busy,lock]=useState(false);
  async function show(){
    if(!actor?.guid||!actor.look)return;
    lock(true);fail('');
    try{
      const current=await invoke('studio.humanAppearanceInfo',{});
      const result=await invoke('studio.humanAppearanceApply',{guid:actor.guid,revision:current.preview.revision,look:actor.look,face:actor.face??null});
      bind(result.preview.revision);
      animate(await invoke('studio.humanPreviewAnimation',{}));
    }catch(e){fail(String(e))}finally{lock(false)}
  }
  useEffect(()=>{
    if(!emotion){animate(undefined);return}
    if(!previous)return;
    const expression=talking?'talk':emotion==='angry'?'anger':emotion==='neutral'||emotion==='fear'?'idle':emotion;
    void invoke('studio.humanPreviewAnimation',{settings:{...previous,pose:'portrait',clip:'',playing:true,faceIdle:true,expression}}).catch(e=>fail(String(e)));
  },[previous,emotion,talking]);
  useEffect(()=>()=>{if(previous)void invoke('studio.humanPreviewAnimation',{settings:previous}).catch(()=>{})},[previous]);
  const [picture,set]=useState('');
  useEffect(()=>{
    let live=true;
    if(actor)void invoke('studio.humanAppearanceThumbnails',{}).then(images=>{
      if(live&&Object.hasOwn(images,actor.name))set(images[actor.name]);
    }).catch(()=>{});
    return ()=>{live=false};
  },[actor?.name]);
  return <figure className="vp-portrait">
    {previous?<Viewport revision={binding}/>:(!actor||picture)?<img alt="VIVID portrait" src={actor?picture:portrait}/>:
      <div className="vp-card medical-fields"><strong>{actor.name}</strong>
        <small>Portrait unavailable in this project. Use Character to capture a VIVID preview.</small></div>}
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    {emotion&&actor?.guid&&actor.look&&<Button disabled={busy} onClick={()=>previous?animate(undefined):void show()}>{previous?'Show portrait':'Show 3D patient'}</Button>}
    <figcaption className="vp-row"><span>VIVID · {actor?.name??'Sample portrait'}</span>
      <meter aria-label="Speech articulation" min={0} max={1} value={jaw}/></figcaption>
  </figure>;
}

const controls=['skin.wrinkles','skin.pores','skin.scatter','brows.melanin','brows.gray','beard.melanin','beard.gray','lashes.coverage','eyes.scleraDetail','mouth.enamel','mouth.wetness','skin.freckles','skin.roughness','hair.melanin','hair.gray','eyes.irisR','eyes.irisG','eyes.irisB','body.height','body.shoulders'];
export function PatientCharacter({actor,assign}:Props){
  const [info,update]=useState<HumanLookInfo>(),[models,list]=useState<StudioAsset[]>([]);
  const [names,presets]=useState<string[]>([]),[images,pictures]=useState<Record<string,string>>({});
  const [look,edit]=useState<HumanLook>(actor?.look??{version:1,values:{},materials:{}});
  const [face,shape]=useState(actor?.face),[guid,model]=useState(actor?.guid??'');
  const [name,title]=useState(''),[error,fail]=useState(''),[busy,lock]=useState(false);
  const [status,note]=useState(''),[revision,applied]=useState<number>();
  const [handle,move]=useState<[number,number]>();
  const [legacyAge, setLegacyAge]=useState(34);
  const modern=info?.schema.some(f=>f.key==='portrait.age');
  const age=modern?lookAge(look.values):legacyAge;
  const supported=(values:Record<string,number>)=>Object.fromEntries(Object.entries(values).filter(([key])=>info?.schema.some(f=>f.key===key)));
  async function run(fn:()=>Promise<void>){
    lock(true);fail('');note('');
    try{await fn()}catch(e){fail(String(e))}finally{lock(false)}
  }
  async function library(){
    const [available,thumbs]=await Promise.all([invoke('studio.humanAppearanceList',{}),invoke('studio.humanAppearanceThumbnails',{})]);
    presets(available.looks);pictures(thumbs);
  }
  useEffect(()=>{void run(async()=>{
    await library();
    const [current,assets]=await Promise.all([invoke('studio.humanAppearanceInfo',{}),invoke('studio.assets',{})]);
    update(current);list(assets.files.filter(f=>f.guid&&/\.(gltf|glb)$/i.test(f.path)));
    if(!actor?.guid&&current.preview.bound&&current.preview.guid!=='vivid-creator'){
      model(current.preview.guid);if(!actor?.look){edit(current.look);shape(current.face??undefined)}
    }
  })},[]);
  function change(values:Record<string,number>){
    edit({...look,values:{...look.values,...supported(values)}});applied(undefined);
  }
  async function useCurrent(){
    const current=await invoke('studio.humanAppearanceInfo',{});
    if(!current.preview.bound || !models.some(m=>m.guid===current.preview.guid))
      throw Error('Open a project model in VIVID first.');
    update(current);model(current.preview.guid);edit(current.look);shape(current.face??undefined);
    move(undefined);applied(undefined);
    note('Loaded the current VIVID character. Apply to preview before capture.');
  }
  async function preview(){
    if(!info||!guid)return;
    let next=face;
    if(handle){
      const meshes=face?.meshes.length?face.meshes:guessFaceMeshes((await invoke('studio.humanWardrobeInfo',{guid})).meshes);
      if(!meshes.length)throw Error('No compatible head meshes. Select a VIVID character.');
      next={...face,version:1,meshes,landmarks:face?.landmarks??[],values:{...face?.values,...blendFace(handle,
        Object.fromEntries(Object.keys(FACE_REGIONS).map(k=>[k,1])),info.faceSchema)}};
    }
    const result=await invoke('studio.humanAppearanceApply',{guid,revision:info.preview.revision,look,face:next??null});
    update(result);shape(result.face??undefined);applied(result.preview.revision);
    note('Applied to the VIVID viewport. Check the face before capture.');
  }
  async function capture(){
    const id=name.trim();
    if(!/^[a-zA-Z0-9_-]{1,64}$/.test(id))throw Error('Use 1–64 letters A–Z, digits, hyphens or underscores.');
    const current=await invoke('studio.humanAppearanceInfo',{});
    if(current.preview.guid!==guid||revision!==current.preview.revision)throw Error('Preview changed. Reopen Character and apply again.');
    if(!current.preview.runtimeReady)throw Error('Show the VIVID viewport and wait for a rendered frame first.');
    if((await invoke('studio.humanAppearanceList',{})).looks.includes(id))throw Error('Choose a new preset name.');
    await invoke('studio.humanAppearanceSave',{name:id,modelGuid:guid,look,face:face??null});
    await library();
    await invoke('studio.humanCamera',{view:'face'});
    await invoke('studio.humanLookCapture',{name:id});
    for(let i=0;i<20;i++){
      await new Promise(r=>setTimeout(r,200));
      const frames=await invoke('studio.humanAppearanceThumbnails',{});
      if(Object.hasOwn(frames,id)){
        pictures(frames);await assign({name:id,guid,look,face});return;
      }
    }
    throw Error('Preset saved. No portrait returned yet. Refresh the project portraits.');
  }
  return <fieldset disabled={busy} className="medical-fields">
    <div className="vp-row"><strong>VIVID Character Creator</strong><Button onClick={()=>run(library)}>Refresh portraits</Button></div>
    {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
    {status&&<small>{status}</small>}
    <Button disabled={!info} onClick={()=>run(useCurrent)}>Use current VIVID character</Button>
    <div className="vp-gallery">
      <Button onClick={()=>assign()} aria-pressed={!actor}><img src={portrait} alt=""/>Sample portrait</Button>
      {names.map(n=><Button key={n} aria-pressed={actor?.name===n} onClick={()=>run(async()=>{
        const saved=await invoke('studio.humanAppearanceLoad',{name:n});
        const selected=patientAppearance(saved,models);
        edit(selected.look);shape(selected.face);move(undefined);applied(undefined);
        if(selected.guid)model(selected.guid);
        else if(saved.modelGuid)model('');
        if(Object.hasOwn(images,n))await assign(selected);
        else note('Loaded settings. Apply to a model to create a portrait.');
      })}>{Object.hasOwn(images,n)&&<img src={images[n]} alt=""/>}{n}</Button>)}
    </div>
    <label>Project model<Select value={guid} onChange={e=>{
      const id=e.target.value;model(id);shape(undefined);move(undefined);applied(undefined);
      edit({version:1,values:{},materials:{}});
      if(id)void run(async()=>{edit((await invoke('studio.humanAppearanceFromAsset',{guid:id})).look)});
    }}><option value="">Select GLB or glTF</option>{models.map(m=><option key={m.guid} value={m.guid}>{m.path}</option>)}</Select></label>
    {!models.length&&<small>Import a rigged human with materials in Studio → Character (⌘7). Reopen this tab to load the project models.</small>}
    <div className="vp-row"><Button disabled={!info} onClick={()=>{const values=randomLook({...look.values,'portrait.age':age},[]);change(values);move(randomHandle())}}>Generate variation</Button>
      <Button disabled={!guid||!info} onClick={()=>run(preview)}>Apply to VIVID</Button></div>
    {revision!==undefined&&<>
      <Viewport revision={revision}/>
      <div className="vp-row">{(['face','torso','full'] as const).map(view=><Button key={view} onClick={()=>run(async()=>{await invoke('studio.humanCamera',{view})})}>{view}</Button>)}</div>
    </>}
    <div className="vp-sliders">
      <label>Age · {age}<Input type="range" min="18" max="85" value={age} onChange={e=>{setLegacyAge(+e.target.value);change(ageLook(+e.target.value,look.values))}}/></label>
      <Button disabled={!modern} aria-pressed={(look.values['portrait.lockGray']??0)>=.5} onClick={()=>change({'portrait.lockGray':(look.values['portrait.lockGray']??0)>=.5?0:1})}>Lock gray hair</Button>
      {(['Face blend X','Face blend Y'] as const).map((label,i)=><label key={i}>{label} · {(handle?.[i]??0).toFixed(2)}
        <Input type="range" min="-1" max="1" step=".01" value={handle?.[i]??0} onChange={e=>{
          const point:[number,number]=[...(handle??[0,0] as [number,number])];point[i]=+e.target.value;move(point);applied(undefined);
        }}/></label>)}
      {info?.schema.filter(f=>controls.includes(f.key)).map(f=>{
        const v=look.values[f.key]??f.initial;
        return <label key={f.key}>{f.label} · {v.toFixed(2)}<Input type="range" min={f.min} max={f.max} step=".01" value={v}
          onChange={e=>change({[f.key]:+e.target.value})}/></label>;
      })}
    </div>
    <label>New project preset<Input value={name} placeholder="Alex_01" onChange={e=>title(e.target.value)}/></label>
    <Button disabled={!name.trim()||revision===undefined} onClick={()=>run(capture)}>Capture and use portrait</Button>
    <small>Use Show 3D patient for cases saved with a model. Existing preset cards use still portraits. Project models and images stay local.</small>
  </fieldset>;
}
