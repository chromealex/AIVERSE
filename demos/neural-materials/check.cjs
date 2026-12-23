const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const is=(k,v)=>page.waitForFunction(([k,v])=>document.body.dataset[k]===v,[k,v]);
  await is("surface","0");await press("#turn");await is("still","true");await shot("wood");
  await press("#surfaces button:nth-child(2)");await is("surface","1");await shot("tiles");
  assert.ok(+await page.evaluate(()=>document.body.dataset.small)>30);assert.equal(await page.locator("#rows tr").count(),5);
  if(visit!=="cold")return;
  for(const [i,name] of [[2,"source"],[3,"detail"],[4,"small"]]){await press(`#views button:nth-child(${i})`);await is("near",String(i-2));await shot("tiles-"+name)}
  await press("#surfaces button:nth-child(1)");await is("surface","0");await shot("wood-small");
  await press("#views button:nth-child(2)");await is("near","0");await shot("wood-source");
  await page.focus("#views button:nth-child(1)");await page.keyboard.press("Enter");await is("near","-1");
  await page.fill("#light","0.9");await page.dispatchEvent("#light","input");await shot("light");
},"both surfaces, close views, light, keyboard, touch, no page errors");
