"use strict";
// node demos/artifact-player/check.cjs URL FRAMES_DIR   (URL of the folder, ending in a slash). A software GPU works, slowly.
// Opens the page, starts every game, in both languages and in a phone layout.
const assert = require("node:assert/strict"), { chromium } = require("playwright"), [, , url, frames] = process.argv;
(async () => {
  const browser = await chromium.launch({ args: ["--use-angle=swiftshader", "--enable-unsafe-swiftshader", "--ignore-gpu-blocklist"] });
  const visit = async (name, lang, title, options) => {
    const page = await browser.newPage(options), errors = []; page.setDefaultTimeout(150000); page.on("pageerror", e => errors.push(e.message));
    await page.goto(url + "?lang=" + lang); if (name !== "grove") await page.click("#" + name);
    const game = page.frameLocator("#game"), frame = async () => { for (;;) { const f = page.frames().find(f => f.url().includes("/" + name + ".html")); if (f) return f; await page.waitForTimeout(50); } };
    const f = await frame(); await f.waitForFunction(() => document.body?.dataset.ready || globalThis.AIVERSE?.errors.length);
    assert.equal(await game.locator(".panel h1").textContent(), title); assert.equal(await page.getAttribute("#" + name, "aria-pressed"), "true");
    assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth), "the page is wider than the window");
    await page.screenshot({ path: `${frames}/${name}-${lang}.png` });
    await game.locator(".panel button").click(); await f.waitForFunction(() => AIVERSE.game.running && AIVERSE.game.ticks > 60);
    await page.screenshot({ path: `${frames}/${name}-${lang}-play.png` });
    assert.deepEqual([errors, await f.evaluate(() => AIVERSE.errors.map(String))], [[], []]); await page.close(); console.log("ok", name, lang);
  };
  const wide = { viewport: { width: 960, height: 640 } };
  await Promise.all([visit("grove", "en", "Crystal grove", wide), visit("tower", "ru", "Сбей башни", wide)]);
  await Promise.all([visit("night", "en", "Night watch", wide), visit("grove", "ru", "Роща кристаллов", { viewport: { width: 390, height: 780 }, isMobile: true, hasTouch: true })]);
  await browser.close(); console.log("PASS three games start from the page, two languages, phone layout");
})().catch(e => { console.error(e); process.exit(1); });
