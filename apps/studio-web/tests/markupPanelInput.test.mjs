import test from 'node:test';
import assert from 'node:assert/strict';
import {createPanelInput} from '../src/ui/panelInput.ts';
const tick=()=>new Promise(resolve=>setImmediate(resolve));

test('cancel drops a late gesture reply and waits for the new native neutral handshake',async()=>{
  const requests=[],events=[],pending=[];let cancels=0;
  const input=createPanelInput((_method,args)=>new Promise(resolve=>requests.push({args,resolve})),{
    panel:'markup',viewport:'game',gestureOnly:true,
    onEvents:e=>events.push(...e),onPending:p=>pending.push(p),onCancel:()=>++cancels
  });
  input.cancel();input.cancel();
  assert.equal(requests.length,1);
  requests[0].resolve({events:[{kind:'dragStart',x:1,y:2}]});
  await tick();
  assert.equal(requests.length,2);
  assert.deepEqual(requests[1].args.samples,[{cancel:true}]);
  assert.deepEqual(events,[]);
  requests[1].resolve({events:[{kind:'dragCancel',x:0,y:0}]});
  await tick();
  assert.deepEqual(events.map(e=>e.kind),['dragCancel']);
  assert.equal(cancels,2);assert.equal(pending.at(-1),false);
});
test('unfocused and rejected input cannot publish semantic gestures',async()=>{
  const events=[],errors=[];let cancels=0,calls=0;
  const input=createPanelInput(async()=>{
    if(++calls===1)return {events:[{kind:'dragStart',x:0,y:0}],focused:false};
    throw Error('stale lease');
  },{panel:'markup',viewport:'scene',onEvents:e=>events.push(...e),onCancel:()=>++cancels,onError:e=>errors.push(String(e))});
  input.cancel();await tick();
  assert.deepEqual(events,[]);assert.equal(cancels,2);
  input.cancel();await tick();
  assert.deepEqual(events,[]);assert.equal(errors.length,1);assert.match(errors[0],/stale lease/);
});

// A minimal DOM event transport fixture: no physical-button interpretation or native simulation.
class TestPanel extends EventTarget {
  tabIndex=0;
  focus(){}
  setPointerCapture(){}
  getBoundingClientRect(){return {left:10,top:20};}
  pointer(type,pointerId,buttons=1,isPrimary=true){
    const event=Object.assign(new Event(type,{cancelable:true}),{
      pointerId,buttons,button:0,pointerType:'touch',isPrimary,clientX:12,clientY:23
    });
    this.dispatchEvent(event);
  }
}
test('only the admitted pointer may cancel a MARKUP gesture; blur remains global',async()=>{
  const savedHTMLElement=globalThis.HTMLElement,savedWindow=globalThis.window;
  globalThis.HTMLElement=TestPanel;globalThis.window=new EventTarget();
  const panel=new TestPanel(),requests=[];let cancels=0;
  const input=createPanelInput(async(_method,args)=>{requests.push(args.samples);return {events:[]};},{
    panel:'markup',viewport:'game',gestureOnly:true,onEvents:()=>{},onCancel:()=>++cancels
  });
  const detach=input.attach(panel);
  try{
    await tick();assert.equal(cancels,1);
    panel.pointer('pointerdown',11);await tick();
    assert.equal(requests.at(-1)[0].buttons,1);
    const count=requests.length;
    panel.pointer('pointercancel',22,0,false);
    panel.pointer('lostpointercapture',22,0,false);
    await tick();assert.equal(requests.length,count);assert.equal(cancels,1);
    panel.pointer('pointermove',11);await tick();
    assert.equal(requests.at(-1)[0].buttons,1);
    panel.pointer('pointerup',11,0);await tick();
    assert.equal(requests.at(-1)[0].buttons,0);
    panel.pointer('pointerdown',33);await tick();
    panel.pointer('lostpointercapture',11,0);await tick();
    assert.equal(cancels,1);
    panel.pointer('pointercancel',33,0);await tick();
    assert.equal(cancels,2);assert.deepEqual(requests.at(-1),[{cancel:true}]);
    panel.pointer('pointerdown',44);await tick();
    panel.pointer('lostpointercapture',44,0);await tick();
    assert.equal(cancels,3);assert.deepEqual(requests.at(-1),[{cancel:true}]);
    panel.pointer('pointerdown',55);await tick();
    globalThis.window.dispatchEvent(new Event('blur'));await tick();
    assert.equal(cancels,4);assert.deepEqual(requests.at(-1),[{cancel:true}]);
  }finally{
    detach();await tick();
    if(savedHTMLElement===undefined)delete globalThis.HTMLElement;else globalThis.HTMLElement=savedHTMLElement;
    if(savedWindow===undefined)delete globalThis.window;else globalThis.window=savedWindow;
  }
});
