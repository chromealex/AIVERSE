import {verifyClinical} from './clinicalWorkspace';

export async function exerciseAtlas(root:HTMLElement){
  const sleep=(n:number)=>new Promise(r=>setTimeout(r,n));
  const button=(name:string)=>Array.from(root.querySelectorAll('button')).find(b=>b.textContent?.trim()===name);
  const select=(label:string)=>root.querySelector<HTMLSelectElement>('select[aria-label="'+label+'"]')!;
  const text=(label:string)=>root.querySelector<HTMLTextAreaElement>('textarea[aria-label="'+label+'"]')!;
  async function wait(){
    await sleep(120);
    for(let i=0;i<400;i++){
      if(!root.querySelector('fieldset:disabled'))return;
      await sleep(100);
    }
    throw Error('Atlas timeout '+root.innerText.slice(0,300));
  }
  async function change(label:string,value:string){
    const el=select(label);el.value=value;
    if(el.value!==value)throw Error('Missing '+label+' '+value);
    el.dispatchEvent(new Event('change',{bubbles:true}));await wait();
  }
  async function click(name:string){
    const el=button(name);
    if(!el||el.matches(':disabled'))throw Error(name+' '+root.innerText.slice(0,320));
    el.click();await wait();
  }
  await click('Открыть атлас');
  await change('Language','en');
  if(select('Structure').options.length!==126)throw Error('Incomplete reference catalog');
  for(const mode of ['body','organs','all','window'])await change('View',mode);
  await click('LOD 0');await click('LOD 1');
  await click('Hide');
  if(!button('Show'))throw Error('Hide');
  await click('Undo');await click('Redo');await click('Show');
  await click('Isolate');await click('Section');
  if(!root.querySelector('canvas')?.getContext('webgl2'))throw Error('WebGL unavailable');
  await click('Overview');
  await change('Atlas tools','pose');await click('Reference pose');
  await change('Atlas tools','vital');await change('Cue','800');
  if(!root.innerText.includes('800 ms'))throw Error('Cue');
  await change('Atlas tools','lesson');
  for(let i=0;i<3;i++){await click('Show example');await click('Next');}
  for(const key of ['heart','aorta','lung.L']){await change('Structure',key);await click('Submit answer');}
  if(!root.querySelector('[data-score="3"]'))throw Error('Exam '+root.innerText.slice(-220));
  await change('Atlas tools','save');
  const saved=text('Atlas document').value;
  await change('Atlas tools','lesson');await click('Restart');
  await change('Atlas tools','save');
  const field=text('Saved atlas');
  Object.getOwnPropertyDescriptor(HTMLTextAreaElement.prototype,'value')!.set!.call(field,saved);
  field.dispatchEvent(new Event('input',{bubbles:true}));await sleep(100);
  await click('Reopen');await change('Atlas tools','lesson');
  if(!root.querySelector('[data-score="3"]'))throw Error('Lost progress');
  const widths=[];
  for(const width of [240,300,356,360,361,475,670,671,920,1400]){
    root.style.width=width+'px';await sleep(80);widths.push(verifyClinical(root));
  }
  for(const tab of ['save','vital','pose','layers']){
    await change('Atlas tools',tab);
    for(const w of [240,671,1400]){root.style.width=w+'px';await sleep(60);verifyClinical(root);}
  }
  root.style.width='';
  return {widths,score:3,otherTabs:4};
}
