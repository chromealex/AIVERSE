// Run with Playwright and Chrome against a locally served demo.
const { chromium } = require("playwright");
const assert = require("node:assert/strict");
const { join } = require("node:path");
const [url, output] = process.argv.slice(2);
if (!url || !output) throw Error("Expected demo URL and existing capture directory");

(async () => {
  const browser = await chromium.launch({
    channel: "chrome", headless: true, args: ["--enable-webgl", "--use-gl=angle", "--use-angle=swiftshader"]
  });
  try {
    const page = await browser.newPage({ viewport: { width: 760, height: 780 }, locale: "en-US" });
    const errors = [];
    page.on("pageerror", error => errors.push(error.message));
    for (const visit of ["cold", "repeat"]) {
      if (visit === "cold") await page.goto(url);
      else await page.reload();
      const button = name => page.getByRole("button", { name, exact: true }).click({ timeout: 45000 });
      const canvas = page.locator("canvas");
      const snap = async () => {
        // Allow the application to submit and display the next animation frame.
        await page.evaluate(() => new Promise(done => requestAnimationFrame(() => requestAnimationFrame(() => requestAnimationFrame(() => done())))));
        return canvas.screenshot();
      };
      await button("Pause");
      await button("Reset");
      const start = await snap();
      assert(start.equals(await snap()), "paused image drifted");
      await button("+1 frame");
      assert(!start.equals(await snap()), "single frame did not advance");
      await button("Reset");
      assert(start.equals(await snap()), "reset did not restore initial pose");
      await button("Play");
      assert(!start.equals(await snap()), "playback did not resume");
      await page.screenshot({ path: join(output, visit + ".jpg"), quality: 92 });
      assert.deepEqual(errors, []);
      console.log(visit, "pause, step, reset, resume passed");
      if (visit === "cold") await page.setViewportSize({ width: 375, height: 690 });
    }
  } finally {
    await browser.close();
  }
})().catch(error => { console.error(error); process.exitCode = 1; });
