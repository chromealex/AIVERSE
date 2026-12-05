import {createRoot} from 'react-dom/client';
import ModelGraphPanel from '../src/graphs/ModelGraphPanel';
const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
export async function exerciseSoftBody(node:HTMLElement,path:string){
  createRoot(node).render(<ModelGraphPanel projectPath={path}/>);
  const wait=async (ok:()=>unknown,label:string)=>{
    for(let i=0;i<300;i++){if(ok())return;await sleep(80)}
    throw Error(label+' '+(node.querySelector('.soft-body-lab')??node).textContent?.slice(0,480));
  };
  const panel=()=>node.querySelector<HTMLElement>('.soft-body-lab')!;
  const click=async(label:string)=>{
    const find=()=>Array.from((panel()??node).querySelectorAll<HTMLButtonElement>('button')).find(b=>b.textContent===label&&!b.matches(':disabled'));
    await wait(find,label);find()!.click();await sleep(100);
    await wait(()=>!panel()?.querySelector('[role=status]'),'Analysis');
  };
  await click('Soft Body Lab');await wait(()=>panel()?.textContent?.includes('384 tetrahedra'),'Simulation');
  const fill=(el:HTMLInputElement|HTMLTextAreaElement,value:string)=>{
    Object.getOwnPropertyDescriptor(Object.getPrototypeOf(el),'value')!.set!.call(el,value);
    el.dispatchEvent(new Event('input',{bubbles:true}));
  };
  const gaps:number[]=[];
  for(const tab of ['Mesh','Material','Haptic','Rokoko','Record']){
    await click(tab);
    const lab=panel();
    if(tab==='Haptic'){
      const drop=Array.from(lab.querySelectorAll('label')).find(l=>l.textContent?.includes('Disconnect tick'))!.querySelector('input')!;
      fill(drop,'20');await sleep(80);await click('Run CPU');
      await wait(()=>lab.innerText.includes('Output disabled'),'Disconnect');await click('Undo');
      await wait(()=>lab.innerText.includes('Simulator armed'),'Restore');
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
  await click('Export document');
  const raw=panel().querySelector('textarea')!.value;
  if(JSON.parse(raw).cells!==4)throw Error('Document');
  await click('Import JSON');await click('Export AITS1');
  if(!panel().querySelector('textarea')!.value.startsWith('AITS1'))throw Error('Channels');
  await click('Compare Metal');await wait(()=>panel().innerText.includes('Metal · Δ'),'Metal');
  await click('Show layers');await click('Hold curve');
  return {documentBytes:raw.length,gap:Math.min(...gaps),widths:[1180,300,240]};
}
