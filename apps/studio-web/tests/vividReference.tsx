// Native Studio only. Reference assets and all captured frames stay in the local QA fixture.
import {createRoot} from 'react-dom/client';
import {invoke} from '../src/bridge';
import HumanCreatorPanel from '../src/panels/generated/HumanCreatorPanel';
import {headRecipe} from '../src/panels/headLibrary';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function comparePortraits(node:HTMLElement, reference:string, capture:(id:string)=>Promise<void>, hairOnly=false,sequence=false,blink=false,eyes=false,match=false,closeBlink=false){
  const snapshot=await invoke('studio.snapshot',{});
  const files=(await invoke('studio.assets',{})).files;
  const actors=[
    {id:'iris',...headRecipe('Female','iris','ama',0,'waves',true)},
    {id:'ama',...headRecipe('Female','ama','iris',0,'curls',true)},
    {id:'luca',...headRecipe('Male','luca','ren',0,'short',true)},
  ];
  if(hairOnly)actors.push(
    {id:'bob',...headRecipe('Female','iris','ama',0,'bob',true)},
    {id:'long',...headRecipe('Female','yuna','ama',0,'long',true)},
  );
  const models=reference?[{id:'ada',path:'MedicalAda/model.glb',face:null,
    look:(await invoke('studio.humanAppearanceLoad',{name:reference})).look},...actors]:actors;
  node.classList.add('studio-page');
  const root=createRoot(node);
  const result:Record<string,number>={};
  for(const [index,{id,path,look,face}] of models.entries()){
    const guid=files.find(f=>f.path===path)?.guid;
    if(!guid)throw Error('Missing fixture '+path);
    const {preview}=await invoke('studio.humanAppearanceInfo',{});
    const start=performance.now();
    const applied=await invoke('studio.humanAppearanceApply',{guid,revision:preview.revision,look,face});
    if(!index)root.render(<HumanCreatorPanel snapshot={snapshot}/>);
    for(;;){
      await sleep(80);
      const state=(await invoke('studio.humanAppearanceInfo',{})).preview;
      if(state.guid!==guid||state.revision!==applied.preview.revision)throw Error('Preview changed');
      if(state.runtimeReady)break;
      if(performance.now()-start>60000)throw Error(id+' '+state.reason);
    }
    result[id]=Math.round(performance.now()-start);
    const pose=async(expression:string,playing=false,speed=1)=>invoke('studio.humanPreviewAnimation',
      {settings:{pose:'relaxed',faceIdle:false,playing,speed,automaticLod:false,clip:'',expression}});
    await pose('idle');
    await invoke('studio.humanStudioLighting',{settings:{preset:'neutral',rotation:0,gain:1,backdrop:true}});
    await invoke('studio.humanCamera',{view:'face'});
    // Let pending model work settle before a contiguous blink capture.
    await sleep(blink ? 3500 : 700);
    // Match the two face camera distances using StudioScene's exponential dolly.
    if(id==='ada')await invoke('studio.viewportInput',{surface:'character',kind:'zoom',amount:Math.log(.85/.58)/.035});
    if(eyes){
      await invoke('studio.viewportInput',{surface:'character',kind:'zoom',amount:Math.log(.58/(match ? .24 : .32))/.035});
      let previous=0;
      for(const angle of match?[0,-16,30]:[0,45,90]){
        if(angle!==previous)await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:-(angle-previous)*Math.PI/180/.007,dy:0});
        previous=angle;
        for(const preset of ['neutral','dramatic']){
          await invoke('studio.humanStudioLighting',{settings:{preset,rotation:0,gain:1,backdrop:true}});
          await sleep(420);
          await capture(id+'-eyes-'+preset+'-'+angle);
        }
      }
      continue;
    }
    if(blink){
      if(closeBlink){
        await invoke('studio.viewportInput',{surface:'character',kind:'zoom',amount:Math.log(.58/.24)/.035});
        await sleep(420);
      }
      // Start from the paused pose before speech advances the six-second loop.
      await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',faceIdle:true,
        playing:true,speed:1,automaticLod:false,clip:'',expression:'idle'}});
      // Give the animation binding time to resync after enabling idle.
      // Start well before the first blink and retain every frame in the burst.
      await sleep(200);
      await capture(id+'-live-blink');
      await pose('idle');
      continue;
    }
    if(sequence){
      await pose('talk',true);
      await capture(id+'-timing-start');await sleep(2500);await capture(id+'-timing-end');
      await capture(id+'-live-talk');
      await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',faceIdle:true,
        playing:true,speed:1,automaticLod:false,clip:'',expression:'idle'}});
      await capture(id+'-live-idle');
      await pose('idle');
      const clip=capture(id+'-live-smile');
      await sleep(650);await pose('smile',true);
      await sleep(740);await pose('idle',true);
      await clip;
      continue;
    }
    for(const angle of [0,45,90]){
      if(angle)await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:-Math.PI/4/.007,dy:0});
      await sleep(420);
      await capture(id+'-'+angle);
    }
    await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:Math.PI/2/.007,dy:0});
    if(hairOnly)continue;
    await pose('smile');await sleep(450);await capture(id+'-smile');
    await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:-Math.PI/4/.007,dy:0});
    await sleep(420);await capture(id+'-smile-45');
    await invoke('studio.viewportInput',{surface:'character',kind:'orbit',dx:Math.PI/4/.007,dy:0});
    // Readback is much slower than live playback. Slow the preview clock,
    // retain actual timestamps and keep these frames outside the timing run.
    await pose('idle');await sleep(200);await capture(id+'-transition-0');
    for(let i=1;i<=20;i++){
      if(i===1)await pose('smile',true,.25);
      if(i===11)await pose('idle',true,.25);
      await capture(id+'-transition-'+i);
    }
    // Give the host an interval without readbacks for timing the active view.
    await pose('talk',true);
    await capture(id+'-timing-start');await sleep(2500);await capture(id+'-timing-end');
    for(let i=0;i<18;i++){await sleep(45);await capture(id+'-talk-'+i)}
    await invoke('studio.humanPreviewAnimation',{settings:{pose:'relaxed',faceIdle:true,
      playing:true,speed:1,automaticLod:false,clip:'',expression:'idle'}});
    for(let i=0;i<24;i++){await sleep(70);await capture(id+'-idle-'+i)}
    await pose('idle');
  }
  return result;
}
