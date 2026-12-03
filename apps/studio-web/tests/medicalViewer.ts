import {verifyClinical} from './clinicalWorkspace';

export async function exerciseViewer(root:HTMLElement){
  const sleep=(n:number)=>new Promise(r=>setTimeout(r,n));
  const button=(name:string)=>Array.from(root.querySelectorAll('button')).find(b=>b.textContent?.trim()===name);
  const select=(label:string)=>root.querySelector<HTMLSelectElement>('select[aria-label="'+label+'"]')!;
  const text=(label:string)=>root.querySelector<HTMLTextAreaElement>('textarea[aria-label="'+label+'"]')!;
  async function until(test:()=>unknown,label:string){
    for(let i=0;i<500;i++){if(test())return;await sleep(100);}
    throw Error(label+' '+root.innerText.slice(0,500));
  }
  async function change(label:string,value:string){
    const el=select(label);el.value=value;el.dispatchEvent(new Event('change',{bubbles:true}));await sleep(100);
  }
  async function click(name:string,check:()=>unknown){
    await until(()=>button(name)&&!button(name)!.disabled,name);
    button(name)!.click();await sleep(100);
    await until(()=>!root.querySelector('fieldset:disabled')&&check(),name);
  }
  await click('Load phantom',()=>root.querySelectorAll('img').length===4);
  await until(()=>Array.from(root.querySelectorAll('img')).every(i=>i.naturalWidth===144),'PNG');
  await change('Viewer tools','Segment');
  const count=()=>select('Mask layer').selectedOptions[0].textContent!;
  await click('Replace by range',()=>count().includes('257 voxels'));
  await click('Undo',()=>count().includes('0 voxels'));
  await click('Redo',()=>count().includes('257 voxels'));
  await change('Viewer tools','Export');
  const doc=text('Viewer document').value;
  await click('Export mask',()=>text('NIfTI export')?.value.length>352);
  const data=atob(text('NIfTI export').value);
  if(data.slice(344,347)!=='n+1')throw Error('Missing NIfTI header');
  await change('Viewer tools','Chronos');
  await click('Compare studies',()=>text('Size report CSV')?.value.includes('volume_mm3'));
  await change('Viewer tools','Export');
  const target=text('Saved viewer document');
  Object.getOwnPropertyDescriptor(HTMLTextAreaElement.prototype,'value')!.set!.call(target,doc);
  target.dispatchEvent(new Event('input',{bubbles:true}));await sleep(100);
  await click('Reopen study',()=>select('Viewer tools').value==='View');
  await change('Viewer tools','Segment');
  if(!count().includes('257 voxels'))throw Error('Lost mask after reopen');
  const widths=[];
  for(const width of [240,300,475,476,670,671,920,1400]){
    root.style.width=width+'px';await sleep(60);widths.push(verifyClinical(root));
  }
  root.style.width='';
  return widths;
}
