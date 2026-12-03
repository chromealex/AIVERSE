// Native Studio fixture only. Own project with licensed Ada and old v1 look required.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {ageLook,randomLook} from '../src/panels/humanCreatorSchema';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exercisePortrait(node:HTMLElement,base:string){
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
  for(const [index,age] of [34,34,70,34,34,34,34].entries()){
    const manual=index===3;
    const values:Record<string,number>={...original.values,...ageLook(age),...(manual||index===0?{'hair.grayLightness':original.values['hair.grayLightness']}:{}),'hair.shine':.16,'portrait.lockGray':manual?1:0};
    if(manual)values['hair.gray']=.7518;
    const gray=randomLook(values,[],()=>.5)['hair.gray'];
    const look={...original,values:{...values,'hair.gray':index===0 ? .7518 : gray}};
    const current=await invoke('studio.humanAppearanceInfo',{});
    await invoke('studio.humanAppearanceApply',{guid,revision:current.preview.revision,look,face:null});
    if(index===0)root.render(<HumanCreatorPanel snapshot={snapshot}/>);
    for(let i=0;i<240;i++){
      if((await invoke('studio.humanAppearanceInfo',{})).preview.runtimeReady)break;
      if(i===239)throw Error('VIVID frame timeout '+node.innerText.slice(-200));
      await sleep(200);
    }
    if(index===0){
      for(const label of ['Волосы','Кожа','Глаза']){
        const button=node.querySelector<HTMLButtonElement>('nav button[title="'+label+'"]');
        if(!button)throw Error('Missing Creator category '+label);
        button.click();await sleep(250);
        const key=label==='Волосы'?'brows-gray':label==='Кожа'?'skin-wrinkles':'eyes-scleraDetail';
        if(!node.querySelector('#hl-'+key))throw Error('Missing control '+key);
      }
    }
    await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',playing:false,faceIdle:false,
      speed:1,automaticLod:index!==5,expression:index===6?'smile':'idle'}});
    await invoke('studio.humanStudioLighting',{settings:{preset:'neutral',rotation:index===4?75:0,gain:1,backdrop:true}});
    await invoke('studio.humanCamera',{view:'face'});await sleep(850);
    if(index===4||index===5){
      for(let step=0;step<10;step++){
        await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:index===4?11:21,dy:0});
        await sleep(60);
      }
      await sleep(300);
    }
    const name='PortraitQA_'+stamp+'_'+index;
    await invoke('studio.humanAppearanceSave',{name,look});
    const saved=(await invoke('studio.humanAppearanceLoad',{name})).look;
    if(saved.values['portrait.age']!==age||Math.abs(saved.values['hair.gray']-look.values['hair.gray'])>.00001)throw Error('Preset drift');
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
