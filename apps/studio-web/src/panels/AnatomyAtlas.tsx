import {useEffect,useMemo,useRef,useState} from 'react';
import {invoke} from '../bridge';
import {ClinicalWorkspace} from '../ui/ClinicalWorkspace';
import {StudioButton as Button,StudioInput as Input,StudioSelect as Select,StudioTextarea as Text,StudioAlert} from '../ui';
import {camera,pick,renderer,type Frame,type Settings} from '../graphs/inspectorView';
import {decodeSurfaces,present,type Surfaces,type ViewMode} from './AnatomySurfaces';
import './AnatomyAtlas.css';

type Label={id:string;name:string};
type Item=Label&{layer:string;related:string[];joint:string};
type Cue={ms:number;emotion?:string};
type Doc=Settings&{version:1;language:'ru'|'en';selected:string;hiddenLayers:string[];lod:number;
  arm:number;elbow:number;knee:number;head:number;ms:number;events:Cue[];
  dna:{anatomy:{heightMeters:number;shoulderWidth:number;bodyBuild:number}};
  progress:{lesson:string;studied:string[];answers:string[]}};
type State=Omit<Doc,'isolate'>&{isolate:boolean};
type Result={document:State;structures:Item[];layers:Label[];frame:Frame;
  response:{face:Record<string,number>;emotion:string;fatigue:number;breath:number;skin:number[]};
  lesson:{stage:string;text:string;total:number;score?:number;target?:string;review?:{answer:string;expected:string;correct:boolean}[]}};
const fresh=(lesson='chest')=>({lesson,studied:[],answers:[]});
const initial:Omit<State,"events">={version:1,language:'ru',selected:'heart',hiddenLayers:[],hidden:[],lod:0,arm:0,elbow:0,knee:0,head:0,ms:0,
  dna:{anatomy:{heightMeters:1.74,shoulderWidth:.5,bodyBuild:.5}},progress:fresh(),isolate:false};
const toggle=(ids:string[],key:string)=>ids.includes(key)?ids.filter(x=>x!==key):[...ids,key];
const fmt=(x:number)=>Number(x.toFixed(2));
export function AnatomyAtlas({projectPath,active=true}:{projectPath:string;active?:boolean}){
  const surfaces=useRef<Surfaces>(new Map());
  const [view,setView]=useState<ViewMode>('window');
  const [gpuError,setGpuError]=useState('');
  const [data,setData]=useState<Result>(),[error,fail]=useState(''),[busy,setBusy]=useState(false);
  const [history,setHistory]=useState<State[]>([]),[future,setFuture]=useState<State[]>([]);
  const [tab,setTab]=useState('layers'),[query,search]=useState(''),[paste,setPaste]=useState(''),[events,editEvents]=useState('');
  const [cursor,scrub]=useState<number>();
  const [yaw,rotate]=useState(0),[zoom,magnify]=useState(1),[play,setPlay]=useState(false);
  const canvas=useRef<HTMLCanvasElement>(null),gpu=useRef<ReturnType<typeof renderer>|null>(null),lock=useRef(false);
  const doc=data?.document??{...initial,events:[]},ru=doc.language==='ru',t=(r:string,e:string)=>ru?r:e;
  const label=(id:string)=>data?.structures.find(i=>i.id===id)?.name??id;
  const item=data?.structures.find(i=>i.id===doc.selected),part=data?.frame.parts.find(p=>p.node===doc.selected);
  const list=data?.structures.filter(i=>[i.name,i.id].join(' ').toLowerCase().includes(query.toLowerCase()))??[];
  const frame=useMemo(()=>data&&present(data.frame,data.structures,surfaces.current,view,data.document.isolate,data.response.skin,data.document.lod),[data,view]);
  const focus=frame?.parts.filter(p=>p.alpha&&!p.node.startsWith('eye.')&&!p.node.startsWith('brachial.'));
  const cam=data&&camera(doc.isolate&&part?[part]:view==='organs'&&focus?.length?focus:data.frame.parts,yaw,0,zoom);
  const end=doc.events?.at(-1)?.ms??0;
  const emotion=(key:string)=>ru?({neutral:'Покой',smile:'Улыбка',surprise:'Удивление',sad:'Грусть',
    angry:'Гнев',disgust:'Отвращение',fear:'Страх'} as Record<string,string>)[key]??key:key;
  async function run(next:State|typeof initial,action:'edit'|'undo'|'redo'|'play'|'open'='edit',submit?:string){
    if(lock.current)return;
    lock.current=true;setBusy(true);fail('');scrub(undefined);
    if(action!=='play')setPlay(false);
    try{
      if(!surfaces.current.size){
        const pack=await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,params:{surfaces:true}});
        surfaces.current=decodeSurfaces((pack.result as {binary:string}).binary);
      }
      const {result}=await invoke('studio.op',{op:'anatomy_atlas_preview',expectedProject:projectPath,params:{document:next,submit}});
      const r=result as Result;
      if(!r?.frame?.parts?.length||!r.document?.events?.length||!r.lesson)throw Error('Invalid atlas response');
      if(action==='open'){setView('window');setDraft({});setHistory([]);setFuture([]);search('');editEvents('');rotate(0);magnify(1);}
      else if(action==='undo'){setHistory(history.slice(0,-1));setFuture([...future,doc]);}
      else if(action!=='play'){setHistory([...history.slice(-31),doc]);setFuture(action==='redo'?future.slice(0,-1):[]);}
      setData(r);
    }catch(e){fail(String(e));setPlay(false);}
    finally{lock.current=false;setBusy(false);}
  }
  const patch=(p:Partial<State>)=>void run({...doc,...p});
  useEffect(()=>{
    try{gpu.current=renderer(canvas.current!);}catch(e){setGpuError(String(e));}
    return ()=>gpu.current?.dispose();
  },[]);
  useEffect(()=>{if(frame&&cam&&active)gpu.current?.draw(frame,cam,{fill:true});},[frame,active,yaw,zoom]);
  useEffect(()=>{
    if(!active||!play||busy||!data)return;
    const id=setTimeout(()=>{
      const next=doc.events.find(e=>e.ms>doc.ms);
      if(next)void run({...doc,ms:next.ms},'play');else setPlay(false);
    },250);
    return ()=>clearTimeout(id);
  },[play,busy,data,active]);
  const range=(name:string,value:number,max:number,apply:(x:number)=>void,min=0,step=1)=>
    <label key={name}>{name} · {fmt(value)}<input aria-label={name} type="range" min={min} max={max} step={step} value={value}
      onChange={e=>apply(e.target.valueAsNumber)}/></label>;
  const [draft,setDraft]=useState<Partial<State>>({});
  const draftDoc={...doc,...draft};
  const anatomy=draftDoc.dna.anatomy;
  const progress=doc.progress,lesson=data?.lesson;
  function restore(){
    try{
      const saved=JSON.parse(paste);
      if(saved?.version!==1||!saved.dna?.anatomy||!Array.isArray(saved.hiddenLayers)||!Array.isArray(saved.events)||
        ![saved.arm,saved.elbow,saved.knee,saved.head,saved.ms,saved.dna.anatomy.heightMeters,
          saved.dna.anatomy.shoulderWidth,saved.dna.anatomy.bodyBuild].every(Number.isFinite))
        throw Error(t('Нужен документ атласа версии 1','Expected a version 1 atlas document'));
      void run(saved,'open');
    }catch(e){fail(String(e));}
  }
  const group=(id:string)=>data?.layers.find(x=>x.id===id)?.name??id;
  const inspect=<fieldset disabled={busy} className="medical-fields">
    <Select aria-label="Language" value={doc.language} onChange={e=>void run({...data?.document??initial,language:e.target.value as State['language']},data?'edit':'open')}>
      <option value="ru">Русский</option><option value="en">English</option>
    </Select>
    {data&&<>
      <Select aria-label="Atlas tools" value={tab} onChange={e=>{setTab(e.target.value);setDraft({});setPlay(false);scrub(undefined);}}>
        <option value="layers">{t('Структуры','Structures')}</option><option value="pose">{t('Поза и пропорции','Pose and proportions')}</option>
        <option value="vital">VITAL</option><option value="lesson">{t('Урок и экзамен','Lesson and exam')}</option>
        <option value="save">{t('Сохранение','Save and reopen')}</option>
      </Select>
      {(tab==='layers'||tab==='lesson')&&<>
        <Input aria-label="Search" placeholder={t('Поиск по названию или ID','Find by name or ID')} value={query} onChange={e=>search(e.target.value)}/>
        <Select aria-label="Structure" value={list.some(x=>x.id===doc.selected)?doc.selected:''}
          onChange={e=>patch({selected:e.target.value})}>
          <option value="" disabled>{t('Выберите структуру','Choose a structure')} · {list.length}</option>
          {list.map(i=><option key={i.id} value={i.id}>{i.name}</option>)}
        </Select>
        <div className="atlas-row">
          <Button aria-pressed={doc.isolate} onClick={()=>patch({isolate:!doc.isolate})}>{t('Изолировать','Isolate')}</Button>
          <Button disabled={doc.isolate} onClick={()=>patch({hidden:toggle(doc.hidden??[],doc.selected)})}>{doc.hidden?.includes(doc.selected)?t('Показать','Show'):t('Скрыть','Hide')}</Button>
        </div>
      </>}
      {tab==='layers'&&item&&<>
        <strong>{group(item.layer)} · {ru?({chest:'Грудная клетка',head:'Голова',root:'Таз'} as Record<string,string>)[item.joint]??item.joint:item.joint}</strong>
        <small>{t('Связанные структуры','Related structures')}</small>
        <div className="atlas-row">{item.related.map(id=><Button key={id} onClick={()=>{search('');patch({selected:id})}}>{label(id)}</Button>)}</div>
        <strong>{t('Слои · режим «Все слои»','Layers · All layers view')}</strong>
        {data.layers.map(l=><Button key={l.id} disabled={doc.isolate} aria-pressed={!doc.hiddenLayers.includes(l.id)}
          onClick={()=>{setView('all');patch({hiddenLayers:toggle(doc.hiddenLayers,l.id)});}}>{l.name}</Button>)}
      </>}
      {tab==='pose'&&<>
        {(['arm','elbow','knee','head'] as const).map((k,i)=>range(
          [t('Плечи','Shoulders'),t('Локти','Elbows'),t('Колени','Knees'),t('Голова','Head')][i]+' °',
          draftDoc[k],[160,145,120,65][i],v=>setDraft({...draft,[k]:v}),i===3?-65:0))}
        {(['heightMeters','shoulderWidth','bodyBuild'] as const).map((k,i)=>range(
          [t('Рост · м','Height · m'),t('Ширина плеч','Shoulder width'),t('Телосложение','Body build')][i],
          anatomy[k],i?1:2.4,v=>setDraft({...draft,dna:{...doc.dna,anatomy:{...anatomy,[k]:v}}}),i?0:1,.01))}
        <Button onClick={()=>{patch(draft);setDraft({});}}>{t('Применить позу','Apply pose')}</Button>
        <Button onClick={()=>{patch({arm:90,elbow:90,knee:60});setDraft({});}}>{t('Контрольная поза','Reference pose')}</Button>
      </>}
      {tab==='vital'&&<>
        {['eyeBlinkLeft','browInnerUp','jawOpen','mouthSmileLeft'].map((channel,i)=>
          <label key={channel}>{[t('Моргание','Blink'),t('Подъём бровей','Brow raise'),t('Челюсть','Jaw'),t('Улыбка','Smile')][i]}
            <meter value={data.response.face[channel]??0} min={0} max={1}/></label>)}
        <strong>{emotion(data.response.emotion)} · {doc.ms} {t('мс','ms')}</strong>
        <small>{t('Вдох','Breath')} {fmt(data.response.breath)} · {t('Усталость','Fatigue')} {fmt(data.response.fatigue)}</small>
        <Button onClick={()=>{if(doc.ms===end&&!play)void run({...doc,ms:0},'play');setPlay(!play);}}>
          {play?t('Пауза','Pause'):t('По событиям','Play cues')}</Button>
        <Select aria-label="Cue" value={doc.ms} onChange={e=>patch({ms:+e.target.value})}>
          {doc.events.map(e=><option key={e.ms} value={e.ms}>{e.ms} {t('мс','ms')} · {emotion(e.emotion??'neutral')}</option>)}
        </Select>
        <details><summary>{t('Изменить запись','Edit recording')}</summary><div className="medical-fields">
          <Text aria-label="Events" rows={7} value={events||JSON.stringify(doc.events)} onChange={e=>editEvents(e.target.value)}/>
          <Button onClick={()=>{try{patch({ms:0,events:JSON.parse(events||JSON.stringify(doc.events))});}catch(e){fail(String(e))}}}>{t('Применить запись','Apply recording')}</Button>
        </div></details>
      </>}
      {tab==='lesson'&&lesson&&<>
        <Select aria-label="Lesson" value={progress.lesson} onChange={e=>patch({progress:fresh(e.target.value),isolate:false})}>
          <option value="chest">{t('Грудная клетка','Chest')}</option><option value="arm">{t('Правая рука','Right arm')}</option>
        </Select>
        {lesson.stage==='result'?<>
          <strong data-score={lesson.score}>{t('Результат','Result')} · {lesson.score} / {lesson.total}</strong>
          {lesson.review?.map(r=><small key={r.expected}>{r.correct?'✓':'×'} {label(r.answer)}{!r.correct&&' → '+label(r.expected)}</small>)}
          <Button onClick={()=>patch({progress:fresh(progress.lesson)})}>{t('Повторить','Restart')}</Button>
        </>:<>
          <strong>{lesson.target?t('Урок','Study'):t('Экзамен','Exam')} · {(lesson.target?progress.studied:progress.answers).length+1} / {lesson.total}</strong>
          <span>{lesson.text}</span>
          {lesson.target&&<Button onClick={()=>{search('');patch({selected:lesson.target,isolate:true})}}>{t('Показать пример','Show example')}</Button>}
          <Button disabled={!!lesson.target&&doc.selected!==lesson.target}
            onClick={()=>{search('');void run({...doc,isolate:false},'edit',doc.selected)}}>
            {lesson.target?t('Дальше','Next'):t('Ответить','Submit answer')}</Button>
        </>}
      </>}
      {tab==='save'&&<>
        <label>{t('Документ с результатом','Document with progress')}<Text aria-label="Atlas document" readOnly rows={6} value={JSON.stringify(doc)}/></label>
        <label>{t('Вставьте сохранённый JSON','Paste saved JSON')}<Text aria-label="Saved atlas" rows={6} value={paste} onChange={e=>setPaste(e.target.value)}/></label>
        <Button disabled={!paste} onClick={restore}>{t('Восстановить','Reopen')}</Button>
      </>}
    </>}
  </fieldset>;
  return <ClinicalWorkspace className="anatomy-atlas" title="Anatomy Atlas" source={t('Учебная модель','Teaching model')}
    inspectorToggle={ru?['Показать','Скрыть']:undefined} inspectorLabel={t('панель','tools')} inspector={inspect} notice={(error||gpuError)&&<StudioAlert tone="danger">{error||gpuError}</StudioAlert>}
    timeline={part&&<>{tab==='vital'&&<label className="atlas-scrub">
      {t('Время','Time')} · {cursor??doc.ms} / {end} {t('мс','ms')}
      <input aria-label="VITAL time" type="range" min={0} max={end} step={1} disabled={busy}
        value={cursor??doc.ms} onChange={e=>{setPlay(false);scrub(e.target.valueAsNumber);}}
        onPointerUp={e=>patch({ms:e.currentTarget.valueAsNumber})}
        onKeyUp={e=>{if(cursor!==undefined)patch({ms:e.currentTarget.valueAsNumber})}}/>
    </label>}<strong>{label(doc.selected)}</strong><span>{part.size.map(x=>fmt(1000*x)).join(' × ')} {t('мм','mm')}</span>
      <span>{fmt(part.area*10000)} {t('см²','cm²')}</span><small>{part.node} · LOD {doc.lod}</small></>}>
    {!data?<Button disabled={busy} onClick={()=>void run(initial,'open')}>{t('Открыть атлас','Open atlas')}</Button>:<>
      <div className="atlas-row">
        <Select aria-label="View" disabled={busy||doc.isolate} value={view} onChange={e=>{setView(e.target.value as ViewMode);magnify(1);}}>
          <option value="window">{t('Анатомическое окно','Cutaway')}</option>
          <option value="body">{t('Тело','Body')}</option>
          <option value="organs">{t('Внутренние органы','Internal organs')}</option>
          <option value="all">{t('Все слои','All layers')}</option>
        </Select>
        <Button disabled={busy||!history.length} onClick={()=>void run(history.at(-1)!,'undo')}>{t('Отменить','Undo')}</Button>
        <Button disabled={busy||!future.length} onClick={()=>void run(future.at(-1)!,'redo')}>{t('Повторить','Redo')}</Button>
        <Button disabled={busy} onClick={()=>patch({lod:1-doc.lod})}>LOD {doc.lod}</Button>
        <Button disabled={busy} aria-pressed={!!doc.planes?.length} onClick={()=>patch({planes:doc.planes?.length?[]:[{normal:[0,0,1],offset:part?(part.min[2]+part.max[2])/2:0,speed:0}]})}>
          {t('Срез','Section')}</Button>
        <Button disabled={busy} onClick={()=>{setView('window');rotate(0);magnify(1);search('');patch({isolate:false,hidden:[],hiddenLayers:[],planes:[]});}}>{t('Общий вид','Overview')}</Button>
      </div>
    </>}
    <div className="atlas-stage" hidden={!data}>
      <canvas width="1500" height="1500" ref={canvas} aria-label="3D anatomy" onClick={e=>{
        if(!frame||!cam||busy)return;
        const r=e.currentTarget.getBoundingClientRect(),hit=pick(frame,cam,2*(e.clientX-r.left)/r.width-1,1-2*(e.clientY-r.top)/r.height);
        if(hit){search('');patch({selected:hit.anchor.node});}
      }}/>
      <small>{frame?.parts.find(p=>p.node===doc.selected)?.alpha===0?t('Скрыто','Hidden'):label(doc.selected)} · {busy?'…':'3D'}</small>
    </div>
    {data&&<div className="atlas-camera">
      {range(t('Поворот','Rotate'),yaw,3.14,rotate,-3.14,.01)}
      {range(t('Масштаб','Zoom'),zoom,3,magnify,.5,.05)}
      {doc.planes?.length?range(t('Срез · м','Section · m'),draft.planes?.[0].offset??doc.planes[0].offset,1,
        v=>setDraft({...draft,planes:[{normal:[0,0,1],offset:v,speed:0}]}),-1,.001):null}
      {draft.planes&&<Button disabled={busy} onClick={()=>{patch({planes:draft.planes});setDraft({});}}>{t('Применить срез','Apply section')}</Button>}
    </div>}
    {data&&<small>BodyParts3D, © The Database Center for Life Science · CC BY 4.0</small>}
  </ClinicalWorkspace>;
}
