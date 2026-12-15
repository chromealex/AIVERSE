# Website appearance, 2026-12-15

Build / website, branch `feature/aiv20261215_site_dark_theme` from 545f42b40731f2a9ccc3a00dd937facccb9950b7.
Use the shared header and palette for static and generated pages across nine languages.
Verify system changes, saved overrides, unavailable storage, readable controls and mobile layout.
No changes to native APIs, games or saves. Tests pending implementation.

## Planning

58a474392b7687e94f488de107870718282f1bbc added the build roadmap item, live feed,
policy mapping, ownership row and pending feature manifest. Ran
`python3 tools/site/build.py feed` then `python3 tools/site/build.py check`
on the staged content, 287 entries, zero errors. CI and browser checks NOT RUN
at planning time. Next implement the shared header and theme.
