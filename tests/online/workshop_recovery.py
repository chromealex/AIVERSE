"""Workshop actions for the two-client graphical_recovery.py fixture."""
import json
from pathlib import Path
import shutil
import subprocess


def prepare(root, game):
    shutil.copytree(root / 'examples/native/mechanics520', game)
    path = game / 'maps/workshop.json'
    level = json.loads(path.read_text())
    assert level['players'][1]['controller'] == 'computer'
    level['players'][1]['controller'] = 'human'
    view = Path('scripts/view/recovery.lua')
    (game / view.parent).mkdir(exist_ok=True, parents=True)
    (game / view).write_text("""
view.on_frame(function()
    local a = game.units({owner=1, type="runner"})[1]
    local b = game.units({owner=1, type="witness"})[1]
    if not a or not b then return end
    local ok, action = view.ui_call("recoveryProbe", game.tick(), view.player(), game.hp(a):int(), game.hp(b):int())
    if ok and action and action ~= "" and view.player() == 1 then
        view.send(action, {units={a}})
    end
end)
""")
    level['viewScripts'] = [view.as_posix()]
    path.write_text(json.dumps(level))
    return 'maps/workshop.json'


# The UI survives the relay transition. Only phase one can issue OATH.
# Wait for the restored state before sending NEXUS, even on a slow client.
PROBE = """
local requested, observations = {}, {}
function recoveryProbe(tick, seat, runner, witness)
    local phase = #joins
    if phase == 0 then return "" end
    local start = joins[phase].tick
    if tick < start then return "" end
    local prev = observations[#observations]
    local action = ""
    if seat == 1 then
        if phase == 1 and #requested == 0 and tick >= 6 then
            action = "oath_equip"
        elseif phase == 2 and #requested == 1 and tick >= start + 15 and runner == 90 and witness == 100 then
            action = "nexus_pulse"
        end
    end
    if action ~= "" then table.insert(requested, action) end
    if action ~= "" or not prev or prev.phase ~= phase or prev.a ~= runner or prev.b ~= witness
        or (phase == 2 and prev.tick < start + 45 and tick >= start + 45) then
        table.insert(observations, {phase=phase, tick=tick, a=runner, b=witness})
        storage.save("measure", {requests=requested, observations=observations})
    end
    return action
end
"""


def observed(out, name, phase, hp, earliest=0):
    path = out / name / 'measure.json'
    if not path.exists():
        return False
    data = json.loads(path.read_text())
    last = data['observations'][-1]
    return last['phase'] == phase and last['tick'] >= earliest and (last['a'], last['b']) == hp


def verify(build, out, before, after):
    for name in ('a', 'b'):
        joins = json.loads((out / name / 'joins.json').read_text())
        data = json.loads((out / name / 'measure.json').read_text())
        assert (data['requests'] or []) == (['oath_equip', 'nexus_pulse'] if joins[0]['slot'] == 1 else [])
        restored = [s for s in data['observations'] if s['phase'] == 2]
        assert (restored[0]['a'], restored[0]['b']) == (90, 100), 'lost OATH on resume'
        assert observed(out, name, 2, (75, 95), joins[1]['tick'] + 45), 'NEXUS did not converge'
    # Transient predicted frames may differ under simulated loss. Check the
    # actual confirmed inputs and both hashes with the native protocol decoder.
    for name, cp in [('before', before), ('after', after)]:
        (out / name).write_text(json.dumps(cp))
    subprocess.run([build / 'aiverse_mechanics520_network_tests', out / 'game',
                    out / 'before', out / 'after'], check=True)
    print('PASS both Workshop views retained OATH 90/100 and converged after NEXUS 75/95')
