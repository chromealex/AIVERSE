// Native Studio fixture only. Own project with licensed Ada and old v1 look required.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {portraits} from '../src/panels/humanPortraitPresets';
import {ageLook} from '../src/panels/humanCreatorSchema';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseLibrary(node:HTMLElement,base:string,only?:number[]){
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
  const info=await invoke('studio.humanAppearanceInfo',{});
  const look={...original,values:{...original.values,...ageLook(34),'hair.gray':0}};
  await invoke('studio.humanAppearanceApply',{guid,look,revision:info.preview.revision,face:null});
  root.render(<HumanCreatorPanel snapshot={snapshot}/>);
  await sleep(1700);
  for(const [index,p] of portraits.entries()){
    if(only&&!only.includes(index))continue;
    const name='LibraryQA_'+stamp+'_'+index;
    const region=node.querySelector<HTMLSelectElement>('select[aria-label="Регион персонажа"]');
    if(!region)throw Error('No region selector '+node.innerText.slice(0,120));
    region.value=p.region;
    region.dispatchEvent(new Event('change',{bubbles:true}));await sleep(200);
    const button=Array.from(node.querySelectorAll('button')).find(b=>b.textContent?.startsWith(p.name+' ·'));
    if(!button||button.disabled)throw Error('Missing portrait '+p.name);
    button.click();
    for(let i=0;i<180;i++){
      await sleep(250);
      const current=await invoke('studio.humanAppearanceInfo',{});
      if(current.preview.runtimeReady&&current.look.values['skinGen.seed']===p.skin['skinGen.seed']){
        if(!current.face||Math.abs(current.look.values['eyes.irisG']-p.iris['eyes.irisG'])>.0001||
          Math.abs(current.look.values['hair.melanin']-p.hair['hair.melanin'])>.0001||
          Object.entries(p.face).some(([k,v])=>Math.abs(current.face!.values[k]-v)>.0001))throw Error('Portrait drift '+p.name);
        await invoke('studio.humanAppearanceSave',{name,look:current.look,modelGuid:guid,face:current.face});
        break;
      }
      if(i===179)throw Error('Portrait timeout '+p.name+' '+node.innerText.slice(-250));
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
  root.unmount();
  return captures;
}
