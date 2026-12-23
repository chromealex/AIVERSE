const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const more=(k,n)=>page.waitForFunction(([k,n])=>+document.body.dataset[k]>=n,[k,n]),read=k=>page.evaluate(k=>+document.body.dataset[k],k);
  await more("melted",40);await shot("ice");
  if(visit!=="cold")return;
  await press("#figures button:nth-child(4)");await more("which",3);assert.equal(await read("melted")<40,true);await more("melted",40);await shot("gold");
  await press("#tools button:nth-child(3)");await more("tool",2);
  await press("#lava");await page.waitForFunction(()=>document.body.dataset.which==="-1");await more("melted",60);await shot("lava");
  await page.focus("#figures button:nth-child(2)");await page.keyboard.press("Enter");await more("which",1);await more("melted",20);await shot("wax");
},"ice, gold, lava and wax melt, keyboard, touch, no page errors");
