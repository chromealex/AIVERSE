"""Cross-check live Income invocation limits, status and recovery at the CLI."""
import argparse
import json
from pathlib import Path
import statistics
import subprocess
import tempfile
import time

LIMIT = "tick: instruction budget exceeded (1000000 per tick): endless loop?"
SOURCE = """function tick(s)
    if game.tick() %% 20 == 0 then
        local resource = twin.resource_name(s.v.resource)
        local amount = fx.raw(s.v.amount)
        for _, p in ipairs(game.players()) do
            if game.player_alive(p) then game.give(p, resource, amount) end
        end
    end
    %s
end
"""


def check(programs, folder, name, body, ticks, repeat, count=0):
    (folder / "native/income.twin.lua").write_text(SOURCE % body)
    times = [[], []]
    for pair in range(repeat + 1):
        for i in (pair % 2, 1 - pair % 2):
            start = time.perf_counter()
            result = subprocess.run([programs[i], "--project", ".", "--lua-twin-parity",
                                     "--require-twins", "--quiet", "--seed", "37",
                                     "--twin-ticks", str(ticks)], cwd=folder, timeout=60,
                                    capture_output=True, text=True)
            elapsed = (time.perf_counter() - start) * 1000
            report = json.loads(result.stdout.removeprefix("LUA TWIN PARITY "))
            actual = result.returncode, report, result.stderr
            if pair == i == 0:
                reference = actual
            assert actual == reference, (name, i, actual, reference)
            assert result.returncode == int(count > 0) and report["ticks"] == ticks, actual
            assert report["firstDivergence"] == -1 and report["twinned"] == ["income"], actual
            if count:
                assert report["errors"] == {"income": {"count": count, "last": LIMIT}}, actual
                assert result.stderr == f"[lua:income] {LIMIT}\n[lua:income] resumed\n", actual
            else:
                assert report["ok"] and not report["errors"] and not result.stderr, actual
            if pair:
                times[i].append(elapsed)
    print(name, "OK", *(round(statistics.median(t), 2) for t in times if t), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--repeat", type=int, default=0)
    args = parser.parse_args()
    programs = args.native.resolve(), args.fledge.resolve()
    with tempfile.TemporaryDirectory() as work:
        folder = Path(work)
        (folder / "native").mkdir()
        (folder / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
        (folder / "a.json").write_text(json.dumps({
            "size": [12, 12], "players": [{"name": "Ann"}, {"name": "Bob"}],
            "entities": [{"type": "pawn", "pos": [3, 3], "owner": 1}]}))
        (folder / "rules.json").write_text(json.dumps({
            "types": {"pawn": {"health": {"max": 40}}},
            "victory": {"mode": "survive", "seconds": 600},
            "resources": {"gold": {"kind": "stock", "start": 0}},
            "nativeModules": [{"id": "income"}]}))
        check(programs, folder, "normal", "", 1200, args.repeat)
        check(programs, folder, "long", "local n=0 for i=1,25000 do n=n+i end assert(n==312512500)",
              2, args.repeat)
        check(programs, folder, "recovery",
              "if game.tick()<2 then while true do end else print('resumed') end", 3, args.repeat, 2)


if __name__ == "__main__":
    main()
