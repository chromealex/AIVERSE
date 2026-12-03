import {createRoot} from 'react-dom/client';
import ModelGraphPanel from '../src/graphs/ModelGraphPanel';
const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exercisePatient(node:HTMLElement,path:string){
  createRoot(node).render(<ModelGraphPanel projectPath={path}/>);
  const wait=async (ok:()=>unknown,label:string)=>{
    for(let i=0;i<300;i++){if(ok())return;await sleep(80)}
    throw Error(label+' '+(node.querySelector('.patient-lab')??node).textContent?.slice(0,480));
  };
  const panel=()=>node.querySelector<HTMLElement>('.patient-lab')!;
  const click=async(label:string)=>{
    const find=()=>Array.from((panel()??node).querySelectorAll<HTMLButtonElement>('button')).find(b=>b.textContent===label&&!b.matches(':disabled'));
    await wait(find,label);find()!.click();await sleep(100);
    await wait(()=>!panel()?.querySelector('[role=status]'),'Analysis');
  };
  await click('Virtual Patient');await wait(()=>panel()?.textContent?.includes('Alex Morgan'),'Simulation');
  const fill=(el:HTMLInputElement|HTMLTextAreaElement,value:string)=>{
    Object.getOwnPropertyDescriptor(Object.getPrototypeOf(el),'value')!.set!.call(el,value);
    el.dispatchEvent(new Event('input',{bubbles:true}));
  };
  const gaps:number[]=[];
  for(const tab of ['Interview','PULSE','NEURON','Author','Review','Files']){
    await click(tab);const lab=panel();
    if(tab==='PULSE'){
      fill(lab.querySelector('[aria-label="Signal tick"]')!,'34');await sleep(120);
      await click('Save checkpoint');await click('Restore checkpoint');
      await wait(()=>lab.innerText.includes('Matched 47 samples'),'Restore trajectory');
    }
    if(tab==='NEURON'){
      await click('heart · 31');await wait(()=>lab.innerText.includes('Tick 31'),'Schedule');
      if(!lab.querySelector('[aria-label="NEURON arrival map"]'))throw Error('No overlay');
    }
    if(tab==='Author'){
      if(!lab.querySelector('.au-graph-canvas'))throw Error('No graph');
      await click('New case');
      fill(lab.querySelector('aside input')!,'Student example');await sleep(100);
      await click('Apply as new run');await click('Interview');
      await wait(()=>lab.innerText.includes('Student example'),'Author');
      await click('Undo');await click('Author');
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
  await click('Interview');await click('Start exam');
  if(panel().innerText.includes('Author'))throw Error('Exam leaked controls');
  await click('What would help you feel at ease?');await click('How would you like me to explain things?');
  await click('Thank you. We will do that.');await wait(()=>panel().innerText.includes('Passed'),'Pass');
  await click('Fork before question 1');await click('Let us move on.');await click('End the visit.');
  await click('View debrief');await wait(()=>panel().innerText.includes('Review needed'),'Alternative');
  await click('Files');await click('Export case');
  const raw=panel().querySelector('textarea')!.value;
  if(JSON.parse(raw).branches.length!==3)throw Error('Branches');
  await click('Open case');await click('Review');await click('Branch 2 · 5/5 · Pass');
  await wait(()=>panel().innerText.includes('Passed'),'Restore score');
  return {documentBytes:raw.length,gap:Math.min(...gaps),widths:[1180,300,240]};
}
