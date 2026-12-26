const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const more=(k,n)=>page.waitForFunction(([k,n])=>+document.body.dataset[k]>=n,[k,n]),read=k=>page.evaluate(k=>+document.body.dataset[k],k);
  await press("#many");await more("objects",6);await more("blows",4);await shot("six");
  if(visit!=="cold")return;
  await press("#materials button:nth-child(2)");await more("bars",1);assert.equal(await read("material"),1);
  await press("#clear");await page.waitForFunction(()=>document.body.dataset.objects==="0");
  const blows=await read("blows");
  await press("#play");await more("blows",blows+8);await shot("scale");
  await page.focus("#drop");await page.keyboard.press("Enter");await more("objects",9);
  assert.match(await page.textContent("#last"),/loudness \d+ %/);
},"six materials fall, the glass bars play the scale, keyboard, touch, no page errors");
