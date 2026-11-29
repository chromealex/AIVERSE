"""Hall 6 front area: VIVID digital humans (owned by the VIVID agent; the range lane u 12..42 is range.py's).

A portrait gallery of four procedural VIVID humans on plinths at eye level, set in an arc around one
key light with a cool rim light behind them (2 point lights), a sign in Russian and a plaque per bust;
two full-body VIVID figures walk a loop in the right half of the front area, stop and turn.
The humans themselves are built by renderbench at load time (recipe "vivid", apps/renderbench/
VividHumans.h) from human_edit transactions — the same preset + DNA keys as the aiversemcp
human_edit tool and the Studio Human Creator (vivid::applyHumanCreatorEdit).

Front area: u 0..12, v -6..6, floor 1.125 m (hall-local y 0), door at u 0, v 0.
Streaming: the humans follow hall 6's cell "hall-range" (museum_showcase.streamed_halls; the draw-only
signs and plaques land in detail_range.gltf of the same cell).
"""
import math

import __main__ as show   # museum_showcase run as a script: its sign_texture() renders the panels

ARC_CENTRE = (6.2, -1.7)          # (u, v): the key light hangs above it; busts face it
ARC_RADIUS = 2.75
ARC_ANGLES = (-51.0, -17.0, 17.0, 51.0)
PLINTH_H = 1.22                   # plinth top: the busts' eyes end up at ~1.58 m
WALK_CENTRE, WALK_AXES = (6.6, 2.7), (3.5, 1.95)

# Four distinct humans: age (wrinkles, grey hair), skin tone (melanin), eye and hair colour.
PORTRAITS = [
    ("lena", "Лена, 27", "светлая кожа · голубые глаза · рыжие волосы",
     {"preset": "neutral", "set": {"seed": 1101, "skin.melanin": 0.16, "skin.melaninColor": [0.62, 0.42, 0.33],
                                   "skin.hemoglobin": 0.55, "skin.wrinkleStrength": 0.05, "skin.oiliness": 0.22,
                                   "eyes.irisColor": [0.22, 0.42, 0.62], "eyes.pupil": 0.32,
                                   "groom.color": [0.42, 0.15, 0.06], "groom.melanin": 0.45, "groom.lengthMeters": 0.34,
                                   "groom.curl": 0.25, "groom.density": 0.8,
                                   "anatomy.jawWidth": 0.9, "anatomy.cheekFullness": 0.55, "anatomy.lipFullness": 0.62,
                                   "anatomy.eyeScale": 1.05}}),
    ("kwame", "Кваме, 34", "тёмная кожа · карие глаза · короткие кудри",
     {"preset": "warm", "set": {"seed": 2203, "skin.melanin": 0.86, "skin.melaninColor": [0.30, 0.17, 0.10],
                                "skin.hemoglobin": 0.35, "skin.oiliness": 0.32, "skin.roughness": 0.38,
                                "eyes.irisColor": [0.16, 0.08, 0.04], "groom.color": [0.03, 0.025, 0.02],
                                "groom.melanin": 0.95, "groom.lengthMeters": 0.05, "groom.curl": 0.95,
                                "groom.density": 0.9, "anatomy.jawWidth": 1.12, "anatomy.noseWidth": 0.72,
                                "anatomy.lipFullness": 0.75, "anatomy.headWidth": 1.04}}),
    ("mei", "Мэй, 45", "смуглая кожа · тёмно-карие глаза · длинные чёрные",
     {"preset": "cool", "set": {"seed": 3307, "skin.melanin": 0.45, "skin.melaninColor": [0.55, 0.38, 0.24],
                                "skin.hemoglobin": 0.4, "skin.wrinkleStrength": 0.35,
                                "eyes.irisColor": [0.10, 0.06, 0.035], "eyes.irisRadius": 0.58,
                                "groom.color": [0.02, 0.018, 0.02], "groom.melanin": 0.98, "groom.lengthMeters": 0.5,
                                "groom.curl": 0.02, "groom.density": 0.85, "anatomy.eyeSpacing": 0.42,
                                "anatomy.noseLength": 0.38, "anatomy.cheekFullness": 0.6}}),
    ("ivan", "Иван, 71", "морщины · серо-зелёные глаза · седые волосы",
     {"preset": "neutral", "set": {"seed": 4409, "skin.melanin": 0.28, "skin.melaninColor": [0.58, 0.4, 0.3],
                                   "skin.hemoglobin": 0.5, "skin.wrinkleStrength": 0.95, "skin.roughness": 0.55,
                                   "skin.poreScale": 0.8, "eyes.irisColor": [0.30, 0.38, 0.30],
                                   "eyes.scleraRedness": 0.25, "groom.color": [0.72, 0.71, 0.68], "groom.melanin": 0.08,
                                   "groom.lengthMeters": 0.12, "groom.density": 0.45, "groom.curl": 0.15,
                                   "anatomy.jawLength": 1.08, "anatomy.noseLength": 0.7, "anatomy.earScale": 1.15,
                                   "anatomy.browHeight": 0.4}}),
]
WALKERS = [
    ("walker-a", {"preset": "warm", "set": {"seed": 5501, "anatomy.heightMeters": 1.82, "skin.melanin": 0.55,
                                            "groom.lengthMeters": 0.08, "groom.color": [0.08, 0.05, 0.03],
                                            "anatomy.shoulderWidth": 0.7, "anatomy.bodyBuild": 0.6}},
     {"top": [0.06, 0.16, 0.30], "bottom": [0.11, 0.10, 0.09], "shoes": [0.30, 0.18, 0.09]}, 0.0),
    ("walker-b", {"preset": "cool", "set": {"seed": 6607, "anatomy.heightMeters": 1.66, "skin.melanin": 0.22,
                                            "groom.lengthMeters": 0.4, "groom.color": [0.30, 0.20, 0.10],
                                            "anatomy.shoulderWidth": 0.35, "anatomy.bodyBuild": 0.35}},
     {"top": [0.55, 0.12, 0.08], "bottom": [0.04, 0.04, 0.05], "shoes": [0.05, 0.05, 0.05]}, 0.5),
]

SIGN = ("VIVID · цифровые люди",
        ["Кожа: подповерхностное рассеяние, меланин и гемоглобин.",
         "Глаза: склера, радужка и роговица; взгляд и моргание.",
         "Волосы: карточки причёски; 52 мимических канала ARKit.",
         "Справа: походка MotionWeave, IK стоп, смешивание клипов."],
        (230, 170, 120))


def _panel(ctx, name, title, lines, accent, w, h, u, y, v, yaw):
    uri = show.sign_texture(name, title, lines, accent)
    panel = ctx.Tris()
    panel.quad([-w / 2, -h / 2, 0], [w / 2, -h / 2, 0], [w / 2, h / 2, 0], [-w / 2, h / 2, 0], [0, 0, 1],
               ((0, 1), (1, 1), (1, 0), (0, 0)))
    mat = {"name": f"Sign_{name}", "color": (0.02, 0.02, 0.02), "metal": 0, "rough": 0.6, "albedo": uri,
           "emissive": [1, 1, 1], "strength": 1.4, "emissive_tex": uri}
    ctx.add(f"Sign_{name}", panel, mat, u, y, v, yaw, collide=False, emissive=True)
    # dark frame 3 cm behind the panel (local -Z of the panel)
    a = math.radians(yaw)
    ctx.add(f"SignFrame_{name}", ctx.box(w + 0.06, h + 0.06, 0.03), "dark", u - 0.02 * math.sin(a), y, v - 0.02 * math.cos(a),
            yaw, collide=False)


def build(hall, ctx):
    humans, portraits = [], []
    cu, cv = ARC_CENTRE
    for k, (hid, title, caption, edit) in enumerate(PORTRAITS):
        a = math.radians(ARC_ANGLES[k])
        u, v = cu + ARC_RADIUS * math.sin(a), cv - ARC_RADIUS * math.cos(a)
        # Facing the arc centre: local +Z of the plinth / plaque points to (cu, cv).
        face = math.degrees(math.atan2(cu - u, cv - v))           # angle from +v towards +u
        ctx.add(f"VividPlinth{k}", ctx.box(0.46, PLINTH_H, 0.46), "stone", u, PLINTH_H / 2, v, face)
        ctx.add(f"VividSocle{k}", ctx.box(0.30, 0.035, 0.30), "dark", u, PLINTH_H + 0.0175, v, face, collide=False)
        fu, fv = u + 0.232 * math.sin(math.radians(face)), v + 0.232 * math.cos(math.radians(face))
        _panel(ctx, f"vivid_{hid}", title, [caption], (230, 170, 120), 0.40, 0.225, fu, 1.0, fv, face)
        base = ctx.local(u, PLINTH_H + 0.035, v)
        world_face = [ctx.local(cu, 0, cv)[i] - ctx.local(u, 0, v)[i] for i in (0, 2)]
        yaw = math.degrees(math.atan2(world_face[0], world_face[1]))   # renderbench: model +Z = face
        humans.append({"id": hid, "kind": "bust", "edit": edit, "seed": edit["set"]["seed"], "expressions": True,
                       "expressionPeriod": 22 + 3 * k, "base": [round(x, 4) for x in base], "yawDegrees": round(yaw, 3),
                       "headHeight": 0.235})
        portraits.append({"id": hid, "u": round(u, 3), "v": round(v, 3)})

    # Sign on the wall behind the arc, above the heads.
    half = hall["size"]["width"] / 2
    _panel(ctx, "vivid", SIGN[0], SIGN[1], SIGN[2], 2.4, 1.35, cu, 2.78, -half + 0.05, 0.0)

    # Key light above the arc centre (busts face it) and a cool rim light behind the busts.
    # Small baked cube shadows (the plinths only; the humans are dynamic): the 4 M texel point-shadow
    # atlas is nearly full (64 px = 25 k texels per light, 128 px default = 98 k).
    ctx.light(cu, 2.35, cv + 0.2, color=(1.0, 0.9, 0.8), radius=4.8, intensity=2.6, light_id="vivid-key")["shadowResolution"] = 64
    ctx.light(cu, 2.55, cv - 3.55, color=(0.72, 0.84, 1.0), radius=4.2, intensity=2.0, light_id="vivid-rim")["shadowResolution"] = 48

    # Walkers: closed oval in the right half of the front area, two stops per lap.
    wu, wv = WALK_CENTRE
    au, av = WALK_AXES
    points = []
    for i in range(12):
        t = 2 * math.pi * i / 12
        p = ctx.local(wu + au * math.cos(t), 0, wv + av * math.sin(t))
        points.append([round(p[0], 4), round(p[2], 4)])
    for hid, edit, outfit, phase in WALKERS:
        humans.append({"id": hid, "kind": "figure", "edit": edit, "seed": edit["set"]["seed"], "outfit": outfit,
                       "floorY": hall["floorY"], "expressions": False,
                       "path": {"points": points, "speed": 1.15, "cycleSeconds": 1.1, "offset": round(phase * 22.0, 3),
                                "stops": [{"at": 0.0, "seconds": 3.5, "lookYawDegrees": 70},
                                          {"at": 0.5, "seconds": 3.5, "lookYawDegrees": -70}]}})

    ctx.camera("Hall6-VIVID-Portraits", (cu, 1.65, cv + 2.2), (cu, 1.45, cv - 2.6), fov=50)
    ctx.camera("Hall6-VIVID-Lena", (cu + ARC_RADIUS * math.sin(math.radians(ARC_ANGLES[0])) * 0.55 + cu * 0.45,
                                    1.6, cv - ARC_RADIUS * math.cos(math.radians(ARC_ANGLES[0])) * 0.55 + cv * 0.45),
               (cu + ARC_RADIUS * math.sin(math.radians(ARC_ANGLES[0])), 1.55,
                cv - ARC_RADIUS * math.cos(math.radians(ARC_ANGLES[0]))), fov=35)
    ctx.camera("Hall6-VIVID-Walkers", (1.0, 1.65, -0.5), (wu, 1.0, wv), fov=55)
    # "recipe": top-level renderbench recipe keys (museum_showcase merges them into scene.json).
    return {"portraits": portraits, "walkLoop": {"centre": list(WALK_CENTRE), "axes": list(WALK_AXES)},
            "lights": ["range-vivid-key", "range-vivid-rim"],
            "recipe": {"vivid": {"groomQuality": "high", "cardHalfWidthMeters": 0.009, "cell": "hall-range",
                                 "humans": humans}}}
