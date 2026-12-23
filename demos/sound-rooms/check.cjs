const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const read=k=>page.evaluate(k=>+document.body.dataset[k],k),until=(k,op,v)=>page.waitForFunction(([k,op,v])=>{const x=+document.body.dataset[k];return op==="<"?x<v:x>v},[k,op,v]);
  await page.waitForFunction(()=>document.body.dataset.db0);
  const before=await read("db0");
  await shot("start");
  await press("#doors button:nth-child(1)");await until("db0","<",before-6);await shot("shut");
  if(visit!=="cold")return;
  await press("#walls button:nth-child(4)");await until("db0",">",before-20);assert.equal(await read("material"),3);
  await press("#straight");await until("db0",">",-.1);await press("#straight");await until("db0","<",-1);
  await press("#walls button:nth-child(1)");await press("#doors button:nth-child(1)");
  await press("#places button:nth-child(6)");await until("x",">",3);await shot("corridor");
  await page.focus("#doors button:nth-child(4)");await page.keyboard.press("Enter");await until("db2","<",-25);
},"doors, walls, comparison and the walk change what is heard, keyboard, touch, no page errors");
