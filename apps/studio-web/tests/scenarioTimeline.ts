import {verifyClinical} from './clinicalWorkspace';

// Mounted ScenarioTimeline with a real Studio bridge or a local Workspace projection.
export async function exerciseTimeline(root:HTMLElement) {
  const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));
  const button=(text:string)=>Array.from(root.querySelectorAll('button')).find(b=>b.textContent===text);
  const field=(label:string)=>root.querySelector<HTMLTextAreaElement>('textarea[aria-label="'+label+'"]')!;
  async function until(check:()=>unknown,label:string){
    for(let i=0;i<240;i++){if(check())return;await sleep(100);}
    throw Error(label+' '+root.innerText.slice(0,500));
  }
  function fill(el:HTMLTextAreaElement,text:string) {
    Object.getOwnPropertyDescriptor(HTMLTextAreaElement.prototype,'value')!.set!.call(el,text);
    el.dispatchEvent(new Event('input',{bubbles:true}));
  }
  function details(label:string){
    const summary=Array.from(root.querySelectorAll('summary')).find(s=>s.textContent===label)!;
    (summary.parentElement as HTMLDetailsElement).open=true;
  }
  button('Run example')!.click();
  await until(()=>button('Step')&&!button('Step')!.disabled,'example');
  if(!root.innerText.includes('Differs at 21')||!root.innerText.includes('Differs at 41'))throw Error(root.innerText);
  button('Step')!.click();await until(()=>button('Restore tick 21'),'step');
  fill(field('Comment'),'Inspect change');await sleep(100);
  button('Bookmark')!.click();
  await until(()=>button('21 · Bookmark · Inspect change'),'bookmark');
  details('Export report');
  const saved=field('Timeline report').value;
  const report=JSON.parse(saved);
  if(report.tick!==21||report.branch!==1)throw Error('Wrong export');
  button('Rewind')!.click();await until(()=>button('Restore tick 0'),'rewind');
  details('Open report');fill(field('Saved report'),saved);await sleep(100);
  button('Restore report')!.click();
  await until(()=>button('Restore tick 21')&&root.innerText.includes(report.checksum+' · Restored'),'report');
  button('20 · Bookmark · Review point')!.click();
  await until(()=>button('Restore tick 20')&&root.innerText.includes('· Restored'),'event');
  if(!root.innerText.includes('surrender · player 1'))throw Error('Input label');
  button('Play')!.click();await until(()=>button('Pause'),'play');await sleep(150);
  button('Pause')!.click();await until(()=>button('Play')&&!button('Restore tick 20'),'pause');
  button('20 · Bookmark · Review point')!.click();
  await until(()=>button('Restore tick 20')&&root.innerText.includes('· Restored')&&!button('Step')!.disabled,'return');
  const widths=[];
  for(const width of [240,300,360,670,671,920,1400]){
    root.style.width=width+'px';await sleep(70);widths.push(verifyClinical(root));
  }
  root.style.width='';
  root.querySelectorAll('details').forEach(d=>d.open=false);
  return widths;
}
