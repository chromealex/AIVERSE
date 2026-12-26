const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const more=(k,n)=>page.waitForFunction(([k,n])=>+document.body.dataset[k]>=n,[k,n]),read=k=>page.evaluate(k=>+document.body.dataset[k],k);
  await more("prints",9);await shot("steps");
  if(visit!=="cold")return;
  await press("#roll");await page.waitForFunction(()=>document.body.dataset.crossing==="2");await more("prints",150);await shot("wheel");
  assert.equal(await read("deepest")>.05,true);
  for(let i=1;i<=5;++i)await press(`#drops button:nth-child(${i})`);
  await more("blocks",4);await more("stones",1);await page.waitForFunction(()=>document.body.dataset.crossing==="0");await shot("blocks");
  await page.focus("#smooth");await page.keyboard.press("Enter");await page.waitForFunction(()=>document.body.dataset.blocks==="0"&&document.body.dataset.prints==="0");
},"steps, ruts, dropped things, keyboard, touch, no page errors");
