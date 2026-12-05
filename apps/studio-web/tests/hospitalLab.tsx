import {createRoot} from 'react-dom/client';
import ModelGraphPanel from '../src/graphs/ModelGraphPanel';
const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseHospital(node:HTMLElement,path:string){
  createRoot(node).render(<ModelGraphPanel projectPath={path}/>);
  const wait=async (ok:()=>unknown,label:string)=>{
    for(let i=0;i<300;i++){if(ok())return;await sleep(80)}
    throw Error(label+' '+(node.querySelector('.hospital-lab')??node).textContent?.slice(0,480));
  };
  const panel=()=>node.querySelector<HTMLElement>('.hospital-lab')!;
  const click=async(label:string)=>{
    const find=()=>Array.from((panel()??node).querySelectorAll<HTMLButtonElement>('button')).find(b=>b.textContent===label&&!b.matches(':disabled'));
    await wait(find,label);find()!.click();await sleep(100);
    await wait(()=>!panel()?.querySelector('[role=status]'),'Analysis');
  };
  await click('Hospital Lab');await wait(()=>panel()?.innerText.includes('20 s · 3 segments'),'Initial route');
  const gaps:number[]=[];
  for(const tab of ['Routes','Flow','Simulation Lab','Synthetic','Files']){
    await click(tab);const lab=panel();
    if(tab==='Routes'){
      await click('Close connection');await wait(()=>lab.innerText.includes('lower-front · Closed'),'Closed door');
      await click('Undo');await wait(()=>!lab.innerText.includes('lower-front · Closed'),'Undo');
      await click('Redo');await click('Reopen connection');await click('Level 2');await click('Level 1');
    }
    if(tab==='Flow'){
      await click('Run flow');await wait(()=>lab.querySelector('[aria-label="Occupancy series"]'),'Flow');
      if(!lab.innerText.includes('admitted'))throw Error('No flow balance');
    }
    if(tab==='Simulation Lab'){
      await click('Compare layouts');await wait(()=>lab.innerText.includes('10 layouts · 2 shared arrival streams'),'Experiment');
      if(!lab.innerText.includes('P95'))throw Error('Missing queue statistics');
    }
    if(tab==='Synthetic'){
      await click('Capture frame');
      await wait(()=>lab.querySelector('a[download="depth.exr"]'),'EXR');
      if(!lab.querySelector('svg image')||!lab.querySelector('svg circle'))throw Error('No projected joints');
      await click('normals.png');await click('Landmarks');await click('Add screen');await click('Capture frame');
      await wait(()=>lab.querySelector('a[download="ids.png"]'),'Occluder');
    }
    if(tab==='Files'){
      const plan=JSON.parse(lab.querySelector('textarea')!.value);
      if(plan.layout.rooms.length!==12)throw Error('Missing rooms');
      await click('Apply JSON');
    }
    for(const w of [1180,300,240]){
      lab.style.width=w+'px';await sleep(80);
      for(const area of lab.querySelectorAll('.clinical-header,.clinical-content,aside,.clinical-timeline')){
        const r=Array.from(area.querySelectorAll('input,select,textarea,button')).map(e=>e.getBoundingClientRect()).filter(b=>b.width&&b.height);
        const gap=Math.min(...r.flatMap((a,i)=>r.slice(i+1).map(b=>Math.max(a.left-b.right,b.left-a.right,a.top-b.bottom,b.top-a.bottom))));
        if(gap<7.9)throw Error(tab+' '+w+' gap '+gap);
        gaps.push(gap);
      }
      if(lab.scrollWidth>lab.clientWidth+1)throw Error(tab+' overflow at '+w);
    }
    lab.style.width='';
  }
  return {gap:Math.min(...gaps),widths:[1180,300,240],tabs:5};
}
