"""Light corridor content: 1000 moving LumaWeave point lights (museum_arch.corridor builds the shell).

Hall frame "corridor" (theta 0, ground floor): u from the drum outer face like every hall; the
corridor interior runs u 10.85..58.85 (world x 22.25..70.25), v -2.4..2.4, y 0..4, entered through
hall 1's back wall. See museum_rooms/__init__.py for the ctx API.

What this module adds:
  * six pairs of stone pillars (collidable: walk collision and Luma shadow casters);
  * thin glowing guide strips at the wall feet (draw-only: the corridor's streaming cell content);
  * the camera "Corridor-Lights";
  * recipe "movingLights" (engine/render/LumaLightChoreography.h) and "luma" (engine LumaHost,
    quality "exact", compose "staticGrid": the museum's 32 baked grid lights stay in the static
    grid, Luma shades only these moving sources, region-limited to the corridor).

Light budget (exactly 1000 sources, keys (namespace 7 << 32) | index):
  4 lanes x 150  floor / wall-height lanes, two each way, with a slow wobble        600
  2 lanes x 80   fast ceiling runners                                               160
  1 pulse x 80   floor centre line: brightness waves running towards the far end     80
  12 x 12 orbits rings around every pillar, bobbing                                  144
  16 heroes      slow, wide, shadow-casting lights down the centre (pillar shadows)   16
Every light moves smoothly (C-infinity in time, fade-in/out at lane ends): nothing pops or strobes.
"""
import math

import museum_arch as A

LIGHT_NAMESPACE = 7

# Linear RGB palettes (sRGB-ish saturated colours, already linear).
WARM = [[1.0, 0.35, 0.08], [1.0, 0.62, 0.18], [0.95, 0.12, 0.06]]
COOL = [[0.08, 0.45, 1.0], [0.1, 0.9, 0.75], [0.45, 0.15, 1.0]]
GUIDE = {"name": "CorridorGuide", "color": (0.02, 0.02, 0.025), "rough": 0.5, "emissive": [0.25, 0.55, 1.0], "strength": 1.2}
MIX = [[1.0, 0.1, 0.45], [0.1, 0.8, 1.0], [0.6, 1.0, 0.15], [1.0, 0.55, 0.05], [0.55, 0.2, 1.0]]


def build(hall, ctx):
    u0 = A.CORRIDOR_U0 - A.R_W            # hall-local u of the corridor start (10.85)
    u1 = A.CORRIDOR_U1 - A.R_W            # far end wall (58.85)
    hv, h = A.CORRIDOR_HALF, A.CORRIDOR_H
    W = lambda u, y, v: ctx.local(u, y, v)
    r3 = lambda p: [round(x, 4) for x in p]

    # Pillars: pairs at v = +-1.55 (2.6 m walkway between them).
    pillars = []
    for pu in A.CORRIDOR_PILLARS:
        u = pu - A.R_W
        for v in (-1.55, 1.55):
            ctx.add(f"Pillar{u:g}_{v:g}", ctx.box(0.42, h, 0.42), "stone", u, h / 2, v)
            pillars.append((u, v))
    # Guide strips at the wall feet (draw-only; the corridor's streaming cell).
    for v in (-hv + 0.012, hv - 0.012):
        ctx.add(f"GuideStrip{v:g}", ctx.box(u1 - u0 - 0.6, 0.012, 0.008), GUIDE, (u0 + u1) / 2, 0.05, v, collide=False, emissive=True)

    groups = []
    lane_len = (u0 + 0.3, u1 - 0.3)
    for k, (v, y, speed, cols) in enumerate(((-2.05, 0.35, 2.2, WARM), (2.05, 0.35, -2.2, COOL),
                                             (-2.1, 2.3, -1.4, COOL), (2.1, 2.3, 1.4, WARM))):
        groups.append({"type": "lane", "from": r3(W(lane_len[0], y, v)), "to": r3(W(lane_len[1], y, v)),
                       "side": [0, 0, 1], "count": 150, "speed": speed, "fade": 2.0,
                       "wobble": [0.12, 0.25], "wobbleHz": 0.21 + 0.03 * k,
                       "radius": 1.35, "intensity": 1.6, "sourceRadius": 0.05, "colors": cols, "halo": 0.07})
    for v, speed in ((-0.9, 7.5), (0.9, -6.0)):
        groups.append({"type": "lane", "from": r3(W(lane_len[0], h - 0.25, v)), "to": r3(W(lane_len[1], h - 0.25, v)),
                       "side": [0, 0, 1], "count": 80, "speed": speed, "fade": 2.5,
                       "radius": 1.6, "intensity": 1.1, "sourceRadius": 0.04, "colors": MIX, "halo": 0.06})
    groups.append({"type": "pulse", "from": r3(W(lane_len[0], 0.08, 0.0)), "to": r3(W(lane_len[1], 0.08, 0.0)),
                   "count": 80, "wavelength": 9.0, "waveSpeed": 5.0, "sharpness": 6, "floor": 0.03,
                   "radius": 1.1, "intensity": 2.2, "colors": [[0.2, 0.85, 1.0]], "halo": 0.05})
    for k, (u, v) in enumerate(pillars):
        groups.append({"type": "orbit", "center": r3(W(u, 1.2 + 0.35 * (k % 3), v)), "orbitRadius": 0.75,
                       "count": 12, "angularSpeed": 0.9 if k % 2 else -0.75, "bob": 0.35, "bobHz": 0.17 + 0.02 * (k % 4),
                       "radius": 1.25, "intensity": 0.6, "sourceRadius": 0.04, "colors": MIX, "halo": 0.06})
    groups.append({"type": "lane", "from": r3(W(lane_len[0], 2.0, 0.0)), "to": r3(W(lane_len[1], 2.0, 0.0)),
                   "count": 16, "speed": 0.9, "fade": 3.0, "wobble": [0.6, 0.4], "wobbleHz": 0.05,
                   "radius": 6.0, "intensity": 1.1, "sourceRadius": 0.08, "shadows": True,
                   "colors": [[1.0, 0.9, 0.75], [0.75, 0.85, 1.0]], "halo": 0.032})
    count = sum(g["count"] for g in groups)
    assert count == 1000, count

    # A lamp behind the doorway can still illuminate a visible surface in the next room.
    lo, hi = A.corridor_bounds(max(g["radius"] for g in groups))
    region = {"min": lo, "max": hi}
    shadow_lo, shadow_hi = A.corridor_bounds(0.3)
    ctx.camera("Corridor-Lights", (u0 + 1.4, 1.65, 0.55), (u0 + 26.0, 1.5, -0.35), 62)
    return {
        "lights": count,
        "note": "moving lights: recipe movingLights (engine LumaLightChoreography), shaded by Luma exact",
        "recipe": {
            "movingLights": {"namespace": LIGHT_NAMESPACE, "switch": "corridor", "cell": "hall-corridor",
                             "region": region, "groups": groups},
            "luma": {"backend": "auto", "quality": "exact", "compose": "staticGrid",
                     "region": {"min": shadow_lo, "max": shadow_hi}, "cellSize": 1.0},
        },
    }
