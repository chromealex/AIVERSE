import {createRoot} from 'react-dom/client';
import ModelGraphPanel from '../src/graphs/ModelGraphPanel';
const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseRehab(node:HTMLElement,path:string){
  createRoot(node).render(<ModelGraphPanel projectPath={path}/>);
  const wait=async (ok:()=>unknown,label:string)=>{
    for(let i=0;i<300;i++){if(ok())return;await sleep(80)}
    throw Error(label+' '+(node.querySelector('.rehab-lab')??node).textContent?.slice(0,480));
  };
  const panel=()=>node.querySelector<HTMLElement>('.rehab-lab')!;
  const click=async(label:string)=>{
    const find=()=>Array.from((panel()??node).querySelectorAll<HTMLButtonElement>('button')).find(b=>b.textContent===label&&!b.matches(':disabled'));
    await wait(find,label);find()!.click();await sleep(100);
    await wait(()=>!panel()?.querySelector('[role=status]'),'Analysis');
  };
  await click('Rehab Lab');await wait(()=>panel()?.textContent?.includes('2.00×'),'Tempo');
  const fill=(el:HTMLInputElement|HTMLTextAreaElement,value:string)=>{
    Object.getOwnPropertyDescriptor(Object.getPrototypeOf(el),'value')!.set!.call(el,value);
    el.dispatchEvent(new Event('input',{bubbles:true}));
  };
  const gaps:number[]=[];
  for(const tab of ['Compare','Balance','Exercise','History']){
    await click(tab);
    const lab=panel();
    if(tab==='Balance'&&!lab.innerText.includes('COM path'))throw Error('Missing stability');
    if(tab==='Exercise'){
      if(!lab.querySelector('.au-graph-canvas')||!lab.innerText.includes('Complete'))throw Error('Graph');
      const max=Array.from(lab.querySelectorAll('label')).find(l=>l.textContent==='Maximum')!.querySelector('input')!;
      fill(max,'80');await click('Apply exercise');await wait(()=>lab.innerText.includes('Stopped at limit'),'Hard stop');
      await click('Undo');await wait(()=>lab.innerText.includes('Complete'),'Restore bounds');
      await click('Insert Rest');await click('Apply exercise');await click('Undo');await click('Redo');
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
  fill(panel().querySelector('textarea')!,'Review the first frame');await click('Add note');
  await click('Export workbook');
  const raw=panel().querySelectorAll('textarea')[1].value;
  if(JSON.parse(raw).history[1].notes[0].tick!==0)throw Error('Export');
  await click('Delete note');await wait(()=>panel().innerText.includes('No notes'),'Delete note');
  await click('Open workbook');await wait(()=>panel().innerText.includes('Review the first frame'),'Restore note');
  await click('Compare');fill(panel().querySelector('[aria-label="Replay frame"]')!,'40');
  await wait(()=>panel().innerText.includes('Current 4.00 s · Ref 2.00 s'),'Paired cursor');
  return {workbookBytes:raw.length,gap:Math.min(...gaps),widths:[1180,300,240]};
}
