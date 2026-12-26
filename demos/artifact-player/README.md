# Games in one page

Three sample games of `apps/artifact/games`, each one page of rules around the whole engine in one script. The page of the demo only chooses a game.
The same pages play in a chat as artifacts; the guide is [the skill](../../skills/workflow/aiverse-artifact/SKILL.md).

```sh
npm pack aiverse-play@5.1.0 && tar xzf aiverse-play-5.1.0.tgz
bash demos/artifact-player/build.sh package "$DEMO_ROOT/artifact-player"
python3 -m http.server 8520 --bind 127.0.0.1 --directory "$DEMO_ROOT" &
node demos/artifact-player/check.cjs http://127.0.0.1:8520/artifact-player/ "$FRAMES"
```

The rules of the games themselves are checked by `apps/artifact/check.cjs`. Publish: `demos/shared/README.md`.
