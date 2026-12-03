// Native Studio fixture only. Own project with licensed Ada and old v1 look required.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {ageLook,skinFinish} from '../src/panels/humanCreatorSchema';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseSkin(node:HTMLElement,base:string){
  const snapshot=await invoke('studio.snapshot',{});
  const asset=(await invoke('studio.assets',{})).files.find(f=>f.path.includes('MedicalAda/model.glb'));
  if(!asset?.guid)throw Error('Missing local Ada fixture');
  const guid=asset.guid;
  const original=(await invoke('studio.humanAppearanceLoad',{name:base})).look;
  if(!Object.values(original.materials).includes('brows'))throw Error('Legacy eyebrow conversion');
  node.classList.add('studio-page');
  const root=createRoot(node);
  const captures:string[]=[];
  const stamp=Date.now();
  for(const [index,style] of (['Естественная','Естественная','Матовая','С веснушками','Сияющая','С веснушками'] as const).entries()){
    const seed=index===4?487:173;
    const name='SkinQA_'+stamp+'_'+index;
    const values={...original.values,...ageLook(34),'hair.gray':0,...skinFinish(style,.72),
      'skinGen.seed':seed,'skinGen.tone':index===2?.84:.59,'skinGen.warmth':index===2?-.26:.16,
      'skinGen.amount':index===0?0:.72};
    await invoke('studio.humanAppearanceSave',{name,look:{...original,values},modelGuid:guid,face:null});
    const saved=await invoke('studio.humanAppearanceLoad',{name});
    if(saved.look.values['skinGen.seed']!==seed||saved.look.values['skinGen.amount']!==values['skinGen.amount'])
      throw Error('Skin recipe drift');
    const current=await invoke('studio.humanAppearanceInfo',{});
    await invoke('studio.humanAppearanceApply',{guid,revision:current.preview.revision,look:saved.look,face:saved.face});
    if(index===0)root.render(<HumanCreatorPanel snapshot={snapshot}/>);
    for(let i=0;i<240;i++){
      if((await invoke('studio.humanAppearanceInfo',{})).preview.runtimeReady)break;
      if(i===239)throw Error('VIVID frame timeout '+node.innerText.slice(-200));
      await sleep(200);
    }
    if(index===0){
      const tab=node.querySelector<HTMLButtonElement>('nav button[title="Кожа"]');
      if(!tab)throw Error('Missing skin tab');
      tab.click();await sleep(400);
      const button=Array.from(node.querySelectorAll('button')).find(b=>b.textContent==='Новый рисунок');
      if(!button||button.disabled)throw Error('Skin generator not ready');
      const tones=Array.from(node.querySelectorAll<HTMLButtonElement>('.hc-skin-tones button'));
      if(tones.length!==10)throw Error('Missing tone swatches');
      const swatches=tones.map(el=>el.getBoundingClientRect());
      if(swatches.some((r,i)=>!r.width||swatches.slice(0,i).some(q=>r.top<q.bottom+7&&r.left<q.right+7)))
        throw Error('Tone swatch spacing');
      const boxes=Array.from(node.querySelectorAll('input[id^="hc-skin-"]')).map(el=>el.getBoundingClientRect());
      if(boxes.length!==9||boxes.some((r,i)=>!r.width||(i>0&&r.top-boxes[i-1].bottom<8)))throw Error('Skin spacing '+JSON.stringify(boxes));
    }
    await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',playing:false,faceIdle:false,
      speed:1,automaticLod:false,expression:'idle'}});
    await invoke('studio.humanStudioLighting',{settings:{preset:'neutral',rotation:0,gain:1,backdrop:true}});
    await invoke('studio.humanCamera',{view:'face'});await sleep(950);
    await invoke('studio.humanLookCapture',{name});
    for(let i=0;i<80;i++){
      await sleep(200);
      if((await invoke('studio.humanAppearanceThumbnails',{}))[name])break;
      if(i===79)throw Error('Missing capture '+name);
    }
    captures.push(name);
  }
  const button=Array.from(node.querySelectorAll('button')).find(b=>b.textContent==='Новый рисунок');
  button?.click();await sleep(1000);
  const applied=await invoke('studio.humanAppearanceInfo',{});
  if(applied.look.values['skinGen.seed']===173||!applied.look.values['skinGen.amount'])throw Error('No live pattern update');
  root.unmount();
  return captures;
}
