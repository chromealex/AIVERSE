// Native Studio and optional VividHeads content, no proprietary model required.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {headFamilies} from '../src/panels/headLibrary';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseHeads(node:HTMLElement){
  const snapshot=await invoke('studio.snapshot',{});
  node.classList.add('studio-page');
  const root=createRoot(node);
  root.render(<HumanCreatorPanel snapshot={snapshot}/>);
  const stamp=Date.now(),captures:string[]=[];
  const choose=async(label:string,value:string)=>{
    const el=node.querySelector<HTMLSelectElement>('select[aria-label="'+label+'"]');
    if(!el)throw Error(label+' missing '+node.innerText.slice(0,300));
    el.value=value;el.dispatchEvent(new Event('change',{bubbles:true}));await sleep(120);
  };
  for(let i=0;i<150&&!node.querySelector('select[aria-label="Группа голов"]');i++)await sleep(200);
  for(const [family,heads] of Object.entries(headFamilies)){
    await choose('Группа голов',family);
    const cases=Object.keys(heads).map(id=>[id,'clay']);
    if(family==='Female')cases.push(['ama','curls'],['iris','bob'],['yuna','long'],['leila','waves'],['ama','mix']);
    else cases.push(['luca','short'],['kofi','bare']);
    for(const [id,style] of cases){
      await choose('Первая голова',id);const blend=style==='mix';
      await choose('Вид головы',blend?'clay':style);
      if(blend){
        await choose('Вторая голова','iris');
        const slider=node.querySelector<HTMLInputElement>('#hc-head-mix')!;
        Object.getOwnPropertyDescriptor(HTMLInputElement.prototype,'value')!.set!.call(slider,'0.5');
        slider.dispatchEvent(new Event('input',{bubbles:true}));await sleep(150);
      }
      const matches=(w?:Record<string,number>)=>blend?w?.ama===.5&&w.iris===.5:w?.[id]===1;
      const button=Array.from(node.querySelectorAll('button')).find(el=>el.textContent==='Показать голову');
      if(!button||button.disabled)throw Error('No button '+node.innerText.slice(0,360));
      const old=(await invoke('studio.humanAppearanceInfo',{})).preview.revision;
      button.click();
      const name='HeadQA_'+stamp+'_'+id+'_'+style;
      for(let i=0;i<90;i++){
        await sleep(250);
        const r=await invoke('studio.humanAppearanceInfo',{});
        if(r.preview.runtimeReady&&r.preview.revision!==old&&matches(r.face?.identities)){
          await invoke('studio.humanAppearanceSave',{name,modelGuid:r.preview.guid,look:r.look,face:r.face});
          const saved=await invoke('studio.humanAppearanceLoad',{name});
          if(!matches(saved.face?.identities))throw Error('Lost identity');
          break;
        }
        if(i===89)throw Error(id+' '+r.preview.reason+' '+node.innerText.slice(-200));
      }
      await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',playing:false,faceIdle:false,speed:1,automaticLod:false,expression:'idle'}});
      await invoke('studio.humanStudioLighting',{settings:{preset:'neutral',rotation:0,gain:1,backdrop:true}});
      await invoke('studio.humanCamera',{view:'full'});await sleep(550);
      await invoke('studio.humanLookCapture',{name});
      for(let i=0;i<60;i++){
        await sleep(150);
        if((await invoke('studio.humanAppearanceThumbnails',{}))[name])break;
        if(i===59)throw Error('Missing capture '+name);
      }
      captures.push(name);
      if(style==='waves'){
        const info=await invoke('studio.humanAppearanceInfo',{});
        const face={...info.face!,values:{noseTip:.01,lidOpening:.003,upperLip:.002}};
        const result=await invoke('studio.humanAppearanceApply',{guid:info.preview.guid,
          revision:info.preview.revision,look:info.look,face});
        for(let i=0;i<90;i++){
          await sleep(250);
          const state=await invoke('studio.humanAppearanceInfo',{});
          if(state.preview.runtimeReady&&state.preview.revision===result.preview.revision&&
            Math.abs((state.face?.values.noseTip??0)-.01)<1e-6)break;
          if(i===89)throw Error('Head sculpt failed '+state.preview.reason);
        }
      }
    }
  }
  root.unmount();
  return captures;
}
