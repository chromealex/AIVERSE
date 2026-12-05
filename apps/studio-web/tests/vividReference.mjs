// Run from an isolated Studio web checkout. Never target a user's active project.
import {createServer} from 'vite';
import {spawn,execFileSync} from 'node:child_process';
import {readFileSync,writeFileSync,existsSync,mkdirSync,renameSync,statSync,statfsSync,unlinkSync} from 'node:fs';
import {join,dirname} from 'node:path';
import {setTimeout as sleep} from 'node:timers/promises';

const [app,project,ref='',look='']=process.argv.slice(2);
const header=ref==='--header';
const profiles=ref==='--profiles';
const match=profiles||ref==='--match',closeBlink=ref==='--blink-close';
if(match&&!/^[a-zA-Z0-9_-]+$/.test(look))throw Error('Expected local reference look name after --match or --profiles');
const eyes=match||ref==='--eyes',hairOnly=ref==='--hair',blink=closeBlink||ref==='--blink',sequence=ref==='--sequence'||blink;
if(!app||!project?.endsWith('/fixture/Fixture.aiverse')||!existsSync(project))throw Error('Expected Studio binary and isolated fixture/Fixture.aiverse');
const folder=join(dirname(project),'.aiverse');
const run='v'+Date.now().toString(36);
const out=join(folder,'agent-snapshots');
const request=join(folder,'agent-requests','character-snapshot.json');
mkdirSync(dirname(request),{recursive:true});
const records=[];
let done,child,peak=0;
const server=await createServer({server:{host:'127.0.0.1',port:4173,strictPort:true},plugins:[{
  name:'vivid-reference',configureServer(s){
    s.middlewares.use(async(req,res,next)=>{
      const url=req.url;
      if(url==='/'){
        const page=await s.transformIndexHtml('/',`<!doctype html><html><body><div id="root"></div>
        <script type="module">
        import '/src/theme/tokens.css';import '/src/ui/studio-ui.css';import '/src/styles.css';
        import '/src/ui/editor-shell.css';import '/src/ui/first-concept.css';import '/src/ui/compact-shell.css';import '/src/ui/studio-page.css';
        import {invoke} from '/src/bridge';import {comparePortraits,checkCreatorHeader} from '/tests/vividReference.tsx';
        async function run(){
          for(let i=0;i<100;i++){
            await new Promise(r=>setTimeout(r,250));
            let snapshot;try{snapshot=await invoke('studio.snapshot',{})}catch{continue}
            if(snapshot.project?.path!==${JSON.stringify(dirname(project))})continue;
            if(${JSON.stringify(header)})return checkCreatorHeader(document.querySelector('#root'));
            return comparePortraits(document.querySelector('#root'),${JSON.stringify(match?look:eyes||hairOnly||sequence?'':ref)},async id=>{
              const response=await fetch('/capture/'+id,{method:'POST',headers:{'X-Vivid-Run':'${run}'}});
              if(!response.ok)throw Error(await response.text());
            },${JSON.stringify(hairOnly)},${JSON.stringify(sequence)},${JSON.stringify(blink)},${JSON.stringify(eyes)},${JSON.stringify(match)},${JSON.stringify(closeBlink)},${JSON.stringify(profiles)});
          }
          throw Error('Fixture not open');
        }
        run().then(load=>({load})).catch(e=>({error:String(e)})).then(r=>fetch('/finish',{method:'POST',headers:{'X-Vivid-Run':'${run}'},body:JSON.stringify(r)}));
        </script></body></html>`);
        res.setHeader('Content-Type','text/html');res.end(page);return;
      }
      if(req.method!=='POST'||req.headers['x-vivid-run']!==run)return next();
      try{
        if(url==='/finish'){
          let body='';for await(const part of req)body+=part;
          done=JSON.parse(body);res.end();return;
        }
        if(/^\/capture\/(ada|iris|ama|luca)-timing-(start|end)$/.test(url)){
          console.log(url.slice(9));res.end('ok');return;
        }
        const burst=sequence && /^\/capture\/(iris|ama|luca)-live-(talk|idle|smile|blink)$/.test(url);
        if(!burst && !/^\/capture\/(ada|iris|ama|luca|bob|long)-(0|45|90|eyes-(neutral|dramatic)-(0|-16|30|45|90)|smile|smile-45|transition-\d{1,2}|idle-\d{1,2}|talk-\d{1,2})$/.test(url))return next();
        const id=run+'-'+url.slice(9);
        if(burst){
          const {bavail,bsize}=statfsSync(folder);
          if(bavail*bsize<512*1024*1024)throw Error('Need 512 MiB free before each sequence');
        }
        if(existsSync(request))throw Error('Snapshot queue busy');
        writeFileSync(request+'.'+run,JSON.stringify({id,sequence:burst}),{flag:'wx'});
        renameSync(request+'.'+run,request);
        const file=join(out,id+(burst?'.frames':'.png')),start=performance.now();
        for(;;){
          if(existsSync(join(out,id+'.error')))throw Error('Native capture rejected '+id);
          if(burst && existsSync(file))break;
          if(!burst && existsSync(file)&&statSync(file).size>12&&readFileSync(file).subarray(-8,-4).toString()==='IEND')break;
          if(performance.now()-start>(burst?90000:10000))throw Error('Capture timeout '+id);
          await sleep(15);
        }
        if(burst){
          execFileSync('python3.12',['-B','../../tests/vivid/portrait_sequence.py',file,'--encode'],{stdio:'inherit'});
          unlinkSync(join(out,id+'.rgba'));
        }
        records.push({id,ms:performance.now()});
        if(!id.includes('-talk-')&&!id.includes('-idle-'))console.log(id);
        res.end('ok');
      }catch(e){res.statusCode=500;res.end(String(e))}
    });
  }
}]});
try{
  await server.listen();console.log(run);
  child=spawn(app,['--dev','--project',project],{stdio:'inherit',env:{...process.env,...(sequence?{AIVERSE_VIVID_SEQUENCE_FIXTURE:dirname(project)}:{}),AIVERSE_VIVID_TIMINGS:'1'}});
  for(let i=0;i<2000&&!done;i++){
    await sleep(250);
    if(child.exitCode!==null||child.signalCode)throw Error('Studio exited');
    peak=Math.max(peak,Number(execFileSync('ps',['-o','rss=','-p',String(child.pid)],{encoding:'utf8'})));
  }
  if(!done||done.error||records.length!==(header?0:match?24:eyes?18:blink?3:sequence?9:hairOnly?15:ref?272:204))throw Error(done?.error||'Incomplete run');
  writeFileSync(join(out,run+'.json'),JSON.stringify({...done,peakRssKiB:peak,records},null,2));
  console.log('PASS',run,done.load,peak);
}finally{child?.kill();await server.close()}
