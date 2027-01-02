"""Cross-check project veto hooks with two fixed-point headless executables."""
import fledge_project_hooks as hooks

MESSAGES = """on("message", function(e)
  game.log("dispatch=message", e.player, e.text, e.value)
end)
"""
SCRIPTS = {
    "scripts/nested.lua": """function before_damage(info, extra)
  if extra~=nil then error("extra") end
  game.log("dispatch=before",state.count,info.amount)
  state.count=(state.count or 0)+1
  game.data(info.unit).seen=state.count
  return 1
end
on("start",function()
  local who=game.spawn("footman",1,12,12)
  state.count=20
  local d=game.data(who)
  d.seen=1
  game.damage(who,5)
  game.log("dispatch=after",state.count,d.seen)
end)
""",
    "scripts/orders.lua": """function before_command(player, c)
  if c.type == "rally" then
    game.log("dispatch=command", player, c.type, c.param, c.units[1], c.x, c.z)
    if player == 2 then return false, "refuse rally" end
    return false
  end
end
function can_build(player, kind, x, z, builder)
  game.log("dispatch=build", player, kind, x, z, builder)
  if player == 1 then return false, "refuse building" end
  return true
end
function can_train(player, kind, producer)
  game.log("dispatch=train", player, kind, producer)
  if player == 1 then return false, "refuse training" end
end
""" + MESSAGES,
    "scripts/cast.lua": """function can_cast(caster, ability, target, x, z)
  game.log("dispatch=cast", caster, ability, target, x, z)
  if x == fx(12) then return false, "refuse warp" end
  return true
end
on("start", function()
  state.unit = game.spawn("footman", 1, 15, 24)
  game.cast(state.unit, "warp", 12, 24)
end)
on("tick", function(tick)
  if tick == 25 then game.cast(state.unit, "warp", 14, 24) end
end)
on("ability", function(e)
  game.log("dispatch=ability", e.caster, e.ability)
end)
""" + MESSAGES,
    "scripts/damage.lua": """function before_damage(e)
  game.log("dispatch=before", e.unit, e.source, e.player, e.amount, e.damage_type)
  if e.amount == fx(8) then return fx(5,2) end
  return -1
end
on("start", function()
  state.unit = game.spawn("footman", 1, 15, 24)
  game.damage(state.unit, 10)
end)
on("tick", function(tick)
  if tick == 25 then game.damage(state.unit, 20) end
end)
on("damage", function(e)
  game.log("dispatch=damage", e.unit, e.amount)
end)
""",
}


def project(folder, name, source):
    game = hooks.project(folder, name, source)
    if name == "scripts/cast.lua":
        rules = game / "rules.json"
        text = rules.read_text()
        marker = '"footman": {'
        assert text.count(marker) == 1
        rules.write_text(text.replace(marker, marker + """
      "abilities":[{"id":"warp","name":"Warp","target":"point","range":999,
                    "cooldown":0,"effects":[{"type":"teleport","mode":"caster"}]}],
"""))
    return game


# Full native script log, including the shared message table indices.
# The same reason must reuse its index after loading at tick 20.
EXPECTED = {
    "scripts/nested.lua": [(0, "before 20 3"), (0, "after 21 21")],
    "scripts/orders.lua": [
        (0, "message 0 start 0"),
        (2, "train 1 peasant 2"),
        (2, "command 1 rally 0 2 7.8932 20.6796"),
        (2, "train 2 peasant 10"),
        (2, "command 2 rally 0 10 56.4801 20.8284"),
        (2, "message 1 refuse training 1"),
        (2, "message 2 refuse rally 2"),
        (13, "train 1 peasant 2"),
        (13, "message 1 refuse training 1"),
        (17, "train 2 peasant 10"),
    ] + [(t, entry) for t in (23, 33, 43, 58, 70, 81, 94)
         for entry in ("train 1 peasant 2", "message 1 refuse training 1")] + [
        (103, "build 2 barracks 60.5 23.5 12"),
        (107, "train 1 peasant 2"),
        (107, "build 1 barracks 4.5 23.5 4"),
        (107, "message 1 refuse training 1"),
        (107, "message 1 refuse building 3"),
    ],
    "scripts/cast.lua": [
        (0, "message 0 start 0"),
        (1, "cast 538 warp nil 12 24"),
        (1, "message 1 refuse warp 1"),
        (26, "cast 538 warp nil 14 24"),
        (26, "ability 538 warp"),
    ],
    "scripts/damage.lua": [
        (0, "before 538 nil 0 8 normal"),
        (0, "damage 538 2.5"),
        (25, "before 538 nil 0 18 normal"),
        (25, "damage 538 0"),
    ],
}


def dispatch(text, name, start):
    expected = [f"[script t={t}] dispatch={entry}" for t, entry in EXPECTED[name] if t >= start]
    actual = [line for line in text.splitlines() if line.startswith("[script ") or "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    # Bots issue the first build orders after tick 100 in triggerlab.
    hooks.main(SCRIPTS, dispatch, __doc__, project, check_seconds=6)
