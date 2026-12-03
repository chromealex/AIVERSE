// Native Studio fixture only. Own project with licensed Ada and old v1 look required.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {ageLook,guessFaceMeshes} from '../src/panels/humanCreatorSchema';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseShape(node:HTMLElement,base:string){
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
  const meshes=guessFaceMeshes((await invoke('studio.humanWardrobeInfo',{guid})).meshes);
  if(!meshes.length)throw Error('No head surfaces');
  const edited={version:1 as const,meshes,values:{noseBridge:.022,noseTip:.012,browForward:.018,
    chinWidth:.085,jawWidth:.085,cheekWidth:.03,noseForward:.016},landmarks:[
      {from:[.5,.4,.93] as [number,number,number],to:[.5,.4,.94] as [number,number,number],radius:.11,weight:.55}]};
  for(const index of [0,1,2,3,4,5]){
    const changed=index%2===1;
    const view=index>=4?'torso':'face';
    const look={...original,values:{...original.values,...ageLook(34),'hair.gray':0,
      ...(changed?{'body.waistDepth':.88,'body.chestDepth':1.12,'body.hipDepth':1.06,'body.shoulders':1.08}:{})}};
    const name='ShapeQA_'+stamp+'_'+index;
    await invoke('studio.humanAppearanceSave',{name,look,modelGuid:guid,face:changed?edited:null});
    const saved=await invoke('studio.humanAppearanceLoad',{name});
    if(saved.modelGuid!==guid||(changed?(saved.face?.values.noseTip!==.012||saved.face.landmarks.length!==1||
      saved.look.values['body.chestDepth']!==1.12):saved.face!==null))throw Error('Preset drift');
    const current=await invoke('studio.humanAppearanceInfo',{});
    await invoke('studio.humanAppearanceApply',{guid,revision:current.preview.revision,look:saved.look,face:saved.face});
    if(index===0)root.render(<HumanCreatorPanel snapshot={snapshot}/>);
    for(let i=0;i<240;i++){
      if((await invoke('studio.humanAppearanceInfo',{})).preview.runtimeReady)break;
      if(i===239)throw Error('VIVID frame timeout '+node.innerText.slice(-200));
      await sleep(200);
    }
    if(index===0){
      const open=async(label:string)=>{
        const button=node.querySelector<HTMLButtonElement>('nav button[title="'+label+'"]');
        if(!button)throw Error('Missing category '+label);
        button.click();await sleep(300);
      };
      await open('Тело');
      if(!node.querySelector('#hl-body-waistDepth'))throw Error('No waist control');
      await open('Лицо');
      const tab=Array.from(node.querySelectorAll('button')).find(el=>el.textContent?.includes('Пропорции и импорт'));
      if(!tab)throw Error('Missing shape tab');
      tab.click();await sleep(350);
      const fields=Array.from(node.querySelectorAll('.hc-shape-fields')).at(0);
      if(!fields?.querySelector('#face-noseTip'))throw Error('Missing nose controls');
      for(const width of [248,380]){
        (fields as HTMLElement).style.width=width+'px';
        const boxes=Array.from(fields.querySelectorAll('input')).map(el=>el.getBoundingClientRect());
        if(!boxes.length||boxes.some((r,i)=>!r.width||r.width>width+1||(i>0&&r.top-boxes[i-1].bottom<8)))
          throw Error('Slider spacing '+width+' '+JSON.stringify(boxes));
      }
      (fields as HTMLElement).style.width='';
    }
    await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',playing:false,faceIdle:false,
      speed:1,automaticLod:false,expression:'idle'}});
    await invoke('studio.humanStudioLighting',{settings:{preset:'neutral',rotation:0,gain:1,backdrop:true}});
    await invoke('studio.humanCamera',{view});await sleep(850);
    if(index>=2){
      for(let step=0;step<10;step++){
        await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:index>=4?13:17,dy:0});
        await sleep(60);
      }
      await sleep(300);
    }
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
