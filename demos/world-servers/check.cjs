const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const more=(k,n)=>page.waitForFunction(([k,n])=>+document.body.dataset[k]>=n,[k,n]),read=k=>page.evaluate(k=>document.body.dataset[k],k);
  await more("tick",30);await shot("square");
  await press("#servers button:nth-child(2)");await page.waitForFunction(()=>document.body.dataset.up==="13");
  const waits=+await read("tick");await page.waitForTimeout(400);
  assert.equal(+await read("tick")<=waits+1,true);await shot("stopped");
  await page.waitForFunction(()=>document.body.dataset.up==="15");await more("tick",waits+20);
  assert.equal(await read("starts"),"1,2,1,1");assert.equal(await read("same"),"1");assert.equal(await read("coins"),"1100");
  if(visit!=="cold")return;
  await page.focus("#call");await page.keyboard.press("Enter");await more("tick",waits+260);await more("moves",20);await shot("corner");
  assert.equal(await read("same"),"1");assert.equal(await read("coins"),"1100");
},"four servers, a stop, a restart, a crowd in a corner, keyboard, touch, no page errors");
