const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const parts=v=>page.waitForFunction(v=>document.body.dataset.parts===v,v),differ=n=>page.waitForFunction(n=>Math.abs(+document.body.dataset.with-+document.body.dataset.without)>n,n);
  await parts("slow:hit:true");await differ(2);await shot("slow");
  await press("#examples button:nth-child(2)");await parts("summon:pulse:true");await differ(1);await shot("wolves");
  if(visit!=="cold")return;
  await press("#examples button:nth-child(1)");await parts("slow:hit:true poison:hit:true");await press("#parts button:nth-child(2)");await page.waitForFunction(()=>document.body.dataset.part==="1");await differ(20);await shot("fire");
  await press("#examples button:nth-child(3)");await parts("damage:death:true");await differ(300);await shot("explosion");
  await press("#examples button:nth-child(4)");await parts("shield:cast:true");await differ(20);await shot("shield");
  await press("#examples button:nth-child(5)");await parts("push:pulse:true");await differ(1);await shot("tower");
  await page.fill("#say","The knight is a vampire and cooks soup");await page.focus("#make");await page.keyboard.press("Enter");
  await parts("lifesteal:always:true");assert.equal(await page.evaluate(()=>document.body.dataset.unknown),"1");
  await page.fill("#say","slows enemies");await press("#make");await page.waitForFunction(()=>document.body.dataset.ok==="false");assert.match(await page.textContent("#problem"),/Name a unit/);
  await press("summary");assert.match(await page.textContent("#changes"),/lifesteal/);await shot("rules");
},"sentences become rules and play side by side, unknown words are named, keyboard, touch, no page errors");
