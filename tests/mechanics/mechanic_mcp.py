"""Mechanics from a description over MCP (docs/mechanic-composer.md): blocks, a plan with its trial, saving, undo, refusals."""
import json
from pathlib import Path
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "audio"))
from sound_gen_mcp import bad, call_all, ok

RULES = {"types": {
    "archer": {"name": "Лучник", "health": {"max": 100}, "move": {"speed": 3}, "weapons": [{"id": "bow", "range": 5, "damage": 5, "cooldown": 1}]},
    "wolf": {"name": "Волк", "health": {"max": 40}, "move": {"speed": 4}}}}
SAY = "Лучник замедляет врагов на 30% на 4 секунды при попадании, раз в 20 секунд призывает двух волков"


def main(binary, engine):
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp)
        (project / "maps").mkdir()
        (project / "game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}', encoding="utf-8")
        (project / "rules.json").write_text(json.dumps(RULES, ensure_ascii=False), encoding="utf-8")
        (project / "maps/map.json").write_text('{"size":[24,16],"entities":[]}', encoding="utf-8")
        saved = lambda: json.loads((project / "rules.json").read_text(encoding="utf-8"))
        r = call_all(binary, engine, project, [
            ("mechanic_blocks", {}),
            ("mechanic_compose", {"text": SAY}),
            ("mechanic_compose", {"text": "варит суп", "type": "archer"}),
            ("mechanic_compose", {"parts": [{"effect": "stun", "type": "dragon"}]}),
            ("mechanic_compose", {}),
            ("mechanic_apply", {"text": SAY + ". Лучник варит суп"}),
        ])
        blocks, plan = ok(r[0]), ok(r[1])
        assert len(blocks["effects"]) > 15 and len(blocks["triggers"]) == 5
        assert plan["passed"] and [p["part"]["effect"] for p in plan["parts"]] == ["slow", "summon"], plan
        slow = plan["parts"][0]
        assert slow["with"] < slow["without"] and "movement" in slow["systems"] and "Statuses" in slow["components"], slow
        assert {c["at"] for c in plan["changes"]} == {"types.archer.weapons", "types.archer.statuses", "statuses"}, plan["changes"]
        bad(r[2], "building block")
        bad(r[3], "unknown type 'dragon'")
        bad(r[4], "either 'text' or 'parts'")
        refused = ok(r[5])
        assert refused["saved"] is False and refused["notUnderstood"] == ["Лучник варит суп"], refused
        assert saved() == RULES

        done = ok(call_all(binary, engine, project, [("mechanic_apply", {"text": SAY})])[0])
        rules = saved()
        assert done["saved"] and rules["statuses"]["archer_slow"]["mods"][0]["mul"] == 0.7 and rules["types"]["archer"]["statuses"] == ["archer_summon_pulse_around"], rules
        again, undone = call_all(binary, engine, project, [("mechanic_apply", {"text": SAY}), ("mechanic_apply", {"undo": done["changes"]})])
        bad(again, "already has")
        assert ok(undone)["saved"] and saved() == RULES, saved()
        bad(call_all(binary, engine, project, [("mechanic_apply", {"undo": done["changes"]})])[0], "has changed since")
    print("mechanics from a description over MCP: OK")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
