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
    const page = await browser.newPage({ viewport: { width: 760, height: 900 }, locale: "en-US" });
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
      const status = text => page.locator("#status").filter({ hasText: text }).waitFor({timeout: 45000});
      await status("Open · 1");
      const low = await snap();
      await button("Floor 2");
      await status("Moving");
      await button("Pause");
      await status("Paused");
      const middle = await snap();
      assert(middle.equals(await snap()), "cabin moved while paused");
      assert(!middle.equals(low), "no visible departure");
      await button("Resume");
      await status("Open · 2");
      assert(!middle.equals(await snap()), "no visible arrival");
      await page.screenshot({path: join(output, visit + ".jpg"), quality: 93});
      await button("Floor 1");
      await status("Open · 1");
      assert(low.equals(await snap()), "round trip did not restore the cabin and doors");
      assert.deepEqual(errors, []);
      console.log(visit, "both floors, pause, visible departure and return passed");
      if (visit === "cold") await page.setViewportSize({width: 375, height: 740});
    }
  } finally {
    await browser.close();
  }
})().catch(error => { console.error(error); process.exitCode = 1; });
