import {createRoot} from 'react-dom/client';
import ModelGraphPanel from '../src/graphs/ModelGraphPanel';
const sleep=(n:number)=>new Promise(resolve=>setTimeout(resolve,n));
export async function exerciseMotion(node:HTMLElement,path:string){
  createRoot(node).render(<ModelGraphPanel projectPath={path}/>);
  const click=async (label:string)=>{
    for(let i=0;i<500;i++){
      const b=Array.from(node.querySelectorAll('button')).find(x=>x.textContent===label&&!x.disabled);
      if(b){b.click();if(label!=='Play')await sleep(100);return}
      if(node.querySelector('.motion-lab [role=alert]'))throw Error(node.innerText.slice(0,600));
      await sleep(100);
    }
    throw Error('Missing '+label+' '+node.innerText.slice(0,500));
  };
  await click('Motion Lab');await click('Pin reference');
  const panel=node.querySelector<HTMLElement>('.motion-lab')!;
  const range=panel.querySelector<HTMLInputElement>('[aria-label="Motion time"]')!;
  const frame=async (i:number)=>{
    Object.getOwnPropertyDescriptor(HTMLInputElement.prototype,'value')!.set!.call(range,String(i));
    range.dispatchEvent(new Event('input',{bubbles:true}));await sleep(130);
  };
  await frame(40);
  await click('Mirror');
  if(!panel.querySelector('.ml-viewport div')?.getAttribute('style')?.includes('-1'))throw Error('Mirror failed');
  await frame(55);
  if(!panel.innerText.includes('Signal lost'))throw Error('Missing dropout');
  await frame(60);
  if(panel.innerText.includes('Signal lost'))throw Error('No recovery');
  await click('Sensors');
  if(!panel.innerText.includes('-25.00 ms'))throw Error('Sensor alignment');
  await click('Kinetics');
  if(!panel.innerText.includes('Plate Y'))throw Error('Missing kinetics');
  await click('Tracking');await click('Apply calibration');await click('Undo');await click('Redo');
  await click('Session');await click('Export recording');
  const json=panel.querySelector('textarea')!.value;
  if(JSON.parse(json).streams.length!==8)throw Error('Recording export');
  await click('Open recording');
  for(let i=0;i<300&&range.value!=='0';i++)await sleep(20);
  if(range.value!=='0')throw Error('Session did not rewind');
  const start=performance.now();await click('Play');
  while(range.value==='0'&&performance.now()-start<3000)await sleep(10);
  const delay=performance.now()-start;
  if(range.value==='0')throw Error('Playback stalled');
  await click('Pause');
  const controls=Array.from(panel.querySelectorAll('button,input,textarea,select')).map(x=>{
    const {left,right,top,bottom,width,height}=x.getBoundingClientRect();
    return {left,right,top,bottom,width,height,name:x.getAttribute('aria-label')||x.textContent?.slice(0,22)||x.tagName};
  }).filter(r=>r.width&&r.height);
  const gap=Math.min(...controls.flatMap((r,i)=>controls.slice(i+1).map(s=>Math.max(s.top-r.bottom,r.top-s.bottom,s.left-r.right,r.left-s.right))));
  if(gap<7.9)throw Error('Control gap '+gap+' '+JSON.stringify(controls.filter(r=>controls.some(s=>r!==s&&Math.max(s.top-r.bottom,r.top-s.bottom,s.left-r.right,r.left-s.right)<8))));
  return {gap,playbackObservedMs:delay,recordingBytes:json.length,analysis:panel.innerText.match(/Analysis round trip[^\n]*/)?.[0]};
}
