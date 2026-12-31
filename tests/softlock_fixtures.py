"""Vault maps shared by MCP and both headless hosts."""
import json

RULES = {
    "victory": {"mode": "survive", "seconds": 90000}, "fogOfWar": {"mode": "none"},
    "types": {"hero": {"name": "Hero", "hero": True, "health": {"max": 100}, "move": {"speed": 6}, "sight": 8},
              "door": {"name": "Door", "structure": {"footprint": [1, 1]}, "health": {"max": 100, "invulnerable": True}}}}
MAP = {
    "name": "Vault", "size": [20, 9], "players": [{"name": "Explorer", "team": 1}],
    "terrain": {"rows": ["####################", "#....#######...#####", "#....#######...#...#", "#..............#...#", "#....#######.......#",
                         "#....#######...#...#", "##.#########...#...#", "##...###############", "####################"]},
    "areas": {"key": [3, 7, 2, 1], "trap": [9, 3, 1, 1], "vaultDoor": [14, 4, 1, 1], "treasure": [17, 4, 2, 1], "doorway": [15, 4, 1, 1]},
    "entities": [{"type": "hero", "owner": 1, "pos": [2.5, 3.5]}, {"type": "door", "owner": 0, "pos": [15.5, 4.5]}],
    "triggers": [
        {"id": "take key", "once": True, "event": {"type": "enterArea", "area": "key"}, "actions": [{"type": "setVariable", "name": "key", "value": 1}]},
        {"id": "grille falls", "once": True, "event": {"type": "enterArea", "area": "trap"}, "actions": [{"type": "spawn", "unit": "door", "player": "neutral", "at": [7.5, 3.5]}]},
        {"id": "unlock vault", "once": True, "event": {"type": "enterArea", "area": "vaultDoor"}, "conditions": [{"type": "variable", "name": "key", ">=": 1}],
         "actions": [{"type": "remove", "kind": "structure", "player": "neutral", "area": "doorway"}]},
        {"id": "treasure", "event": {"type": "enterArea", "area": "treasure"}, "actions": [{"type": "victory"}]}]}


def vault(**changes):
    return {**json.loads(json.dumps(MAP)), **changes}


def altar(puzzle):   # the same vault with its logic in a script, described by the block "softlock"
    return vault(triggers=[], entities=MAP["entities"][:1], softlock={
        "goals": ["treasure"], "gates": [{"id": "vault", "area": "doorway"}],
        "actions": [{"id": "crystal", "area": "key", "gives": {"crystal": 1}, "puzzle": puzzle},
                    {"id": "altar", "area": "vaultDoor", "takes": {"crystal": 1}, "opens": "vault"}]})


SOKOBAN = {"type": "sokoban", "rows": ["######", "#@$.##", "######"]}
CORNERED = {"type": "sokoban", "rows": ["#####", "#$ .#", "# @ #", "#####"]}
MAPS = {"stuck": vault(), "fixed": vault(areas={**MAP["areas"], "key": [13, 1, 1, 1]}), "solvable": altar(SOKOBAN), "unsolvable": altar(CORNERED),
        "wrong": vault(softlock={"goals": ["nowhere"]})}
