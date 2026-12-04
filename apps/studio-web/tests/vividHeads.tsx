// Native Studio and optional VividHeads content, no proprietary model required.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {headFamilies} from '../src/panels/headLibrary';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseHeads(node:HTMLElement,actors=false){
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
  await choose('Формат персонажа',actors?'actor':'head');
  for(const [family,heads] of Object.entries(headFamilies)){
    await choose('Группа голов',family);
    const cases=Object.keys(heads).map(id=>[id,'clay']);
    if(family==='Female')cases.push(['ama','curls'],['iris','bob'],['yuna','long'],['leila','waves'],['ama','mix']);
    else cases.push(['luca','short'],['kofi','bare']);
    const actorCases=family==='Female'?[['iris','waves','full'],['iris','waves','face'],['iris','waves','walk'],['iris','waves','torso'],['ama','curls','face'],['ama','mix','face'],['iris','bob','face'],['yuna','long','face'],['yuna','long','walk']]:
      [['luca','short','full'],['luca','short','t_pose'],['luca','short','walk'],['luca','short','face'],['ren','bare','portrait'],['luca','short','torso']];
    for(const [id,style,view] of actors?actorCases:cases){
      await choose('Первая голова',id);const blend=style==='mix';
      await choose('Вид головы',blend?'clay':style);
      if(blend){
        await choose('Вторая голова','iris');
        const slider=node.querySelector<HTMLInputElement>('#hc-head-mix')!;
        Object.getOwnPropertyDescriptor(HTMLInputElement.prototype,'value')!.set!.call(slider,'0.5');
        slider.dispatchEvent(new Event('input',{bubbles:true}));await sleep(150);
      }
      const matches=(w?:Record<string,number>)=>blend?w?.ama===.5&&w.iris===.5:w?.[id]===1;
      const button=Array.from(node.querySelectorAll('button')).find(el=>el.textContent===(actors?'Показать персонажа':'Показать голову'));
      if(!button||button.disabled)throw Error('No button '+node.innerText.slice(0,360));
      const old=(await invoke('studio.humanAppearanceInfo',{})).preview.revision;
      const started=performance.now();
      button.click();
      const name=(actors?'ActorQA_':'HeadQA_')+stamp+'_'+id+'_'+style+(view?'_'+view:'');
      for(let i=0;i<90;i++){
        await sleep(i<50?50:500);
        const r=await invoke('studio.humanAppearanceInfo',{});
        if(r.preview.runtimeReady&&(actors||r.preview.revision!==old)&&matches(r.face?.identities)){
          if(actors && id==='iris' && style==='waves' && view==='face' && r.preview.revision!==old)
            throw Error('Repeated selection rebound the actor');
          if(actors)captures.push(id+'_'+view+'_ready_ms='+Math.round(performance.now()-started));
          if(actors&&r.look.materials.Outfit!=='cloth')throw Error('Missing actor outfit');
          await invoke('studio.humanAppearanceSave',{name,modelGuid:r.preview.guid,look:r.look,face:r.face});
          const saved=await invoke('studio.humanAppearanceLoad',{name});
          if(!matches(saved.face?.identities))throw Error('Lost identity');
          if(!blend && style!=='clay') {
            for(const key of ['skin.complexion','skin.vividLips','skin.normal','skin.scatterMm','eyes.lidShadow','brows.fibreDetail','eyes.irisTexture','eyes.pupilSize','eyes.tearFilm','eyes.corneaIor']){
              const value=saved.look.values[key];
              if(!(value>0) || Math.abs(value-r.look.values[key])>.00001)throw Error('Lost '+key);
            }
          }
          break;
        }
        if(i===89)throw Error(id+' '+r.preview.reason+' '+node.innerText.slice(-200));
      }
      if(view==='walk'&&!(await invoke('studio.humanAppearanceInfo',{})).preview.clips?.includes('vivid_generated_walk'))
        throw Error('No generated walk for actor rig');
      await invoke('studio.humanPreviewAnimation',{settings:{clip:view==='walk'?'vivid_generated_walk':'',pose:view==='t_pose'?'t_pose':view==='portrait'?'portrait':'relaxed',playing:view==='portrait'||view==='walk',faceIdle:view==='portrait',speed:1,automaticLod:false,expression:view==='portrait'?'smile':'idle'}});
      await invoke('studio.humanStudioLighting',{settings:{preset:'neutral',rotation:0,gain:1,backdrop:true}});
      await invoke('studio.humanCamera',{view:view==='face'||view==='portrait'?'face':view==='torso'?'torso':'full'});await sleep(750);
      await invoke('studio.humanLookCapture',{name});
      for(let i=0;i<60;i++){
        await sleep(150);
        if((await invoke('studio.humanAppearanceThumbnails',{}))[name])break;
        if(i===59)throw Error('Missing capture '+name);
      }
      captures.push(name);
      if(actors)captures.push(id+'_'+view+'_png_ms='+Math.round(performance.now()-started));
      // Allow the native character-snapshot request to read the same face
      // before switching actors. Exclude this interval from thumbnail timing.
      if(actors&&view==='face'&&!blend)await sleep(1800);
      if(style==='waves'&&(!actors||view==='face')){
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
