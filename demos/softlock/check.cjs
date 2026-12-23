const assert=require("node:assert/strict"),{main}=require("../shared/check.cjs");
main(["cold","repeat","mobile"],async({page,visit,press,shot})=>{
  const is=(k,v)=>page.waitForFunction(([k,v])=>document.body.dataset[k]===v,[k,v]);
  await is("status","stuck");assert.equal(await page.evaluate(()=>document.body.dataset.steps),"grille");
  await shot("stuck");
  await press("#lever");await is("status","safe");
  if(visit!=="cold"){await shot("safe");return}
  await press("#lever");await is("status","stuck");
  await press("#walk");await is("walking","1");await is("walking","0");assert.equal(await page.evaluate(()=>document.body.dataset.won),"0");await shot("locked-in");
  await page.focus("#patient");await page.keyboard.press("Enter");await is("status","safe");
  await page.keyboard.press("Tab");await press("#walk");await is("won","1");await shot("treasure");
  await page.focus("#reset");await page.keyboard.press("Space");await is("status","stuck");
},"verdicts, repairs, the dead end and the treasure played in the game, keyboard, touch, no page errors");
