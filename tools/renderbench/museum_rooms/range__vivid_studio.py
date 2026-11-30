"""Hall 6 VIVID portraits: the Studio Look Lab "portrait" light rig around every standing portrait.

Owner report: faces and dark hair read as black silhouettes in the dim hall. The static light grid is
full (32 lights, museum_check.py budget), so renderbench lights the portraits with the engine's VIVID
studio rig (vivid::HumanStudioLighting, the same 8 presets as the Studio Human Creator / Look Lab),
turned with each person's facing and published as Luma sources (recipe vivid.studioLighting,
apps/renderbench/Bench.h publishVividStudioLights): soft warm key from front-side above, cool fill,
rim / back light that separates dark hair from the wall and lifts the wall behind. Walkers keep the
hall light. The rig dims with hall 6's light switch.

Runs after range__vivid.py (companion modules are sorted) and adds the keys to its "vivid" recipe block.
"""
import __main__ as show

# gain 0.6 (Metal 2026-11-30): at 1.0 the close-up (Ada, 1.2 m) washed dark skin out to pale.
PRESET = {"preset": "portrait", "rotation": 0.0, "gain": 0.6, "backdrop": False}


def build(hall, ctx):
    vivid = show.RECIPE_EXTRA.get("vivid")
    if not vivid:
        return None
    vivid["studioLighting"] = dict(PRESET)
    vivid["studioLightingSwitch"] = hall["id"]
    return {"studioLighting": PRESET["preset"], "note": "vivid.studioLighting: HumanStudioLighting rig per standing portrait (Luma)"}
