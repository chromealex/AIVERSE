"""Hall 6 content: the shooting range (owned by the range agent; the front area's characters belong
to the VIVID agent, branch museum/vivid).

Hall frame: front area u 0..12 x v -6..6 (animated characters), range lane u 12..42 x v -3..3 with
a firing-line counter at u 12.4..13.0 (1.05 m high) and a sloped backstop u 39.5..42 (3.2 m high);
walls, counter and backstop are already collidable. Floor at 1.125 m, ceiling 4.5 m.
hall["range"] has these numbers. See museum_rooms/__init__.py for the ctx API.

What this module adds (static geometry; everything that moves is drawn by renderbench walk mode,
apps/renderbench/WalkRange.h, from the returned data):
  * range: target posts, rubber mats on the counter where the weapons lie, a plaque with the keys,
    the scoreboard frame (digits are drawn live), a sign with the weapon credits (CC BY 4.0), one
    point light over the target line.

Returned data (scene.json museum.halls[range].data) uses the hall SPACE S: x = -v, y up from the
hall floor, z = u, origin at the hall origin. S is right-handed; the reactive targets' plates face
-Z, towards the shooters.
"""
import math
import os
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

REPO = Path(__file__).resolve().parents[3]
FONTS = REPO / "third_party/fonts/inter"

# Weapons: third-party CC BY 4.0 models from Sketchfab. Not in the engine repository: on the Mac
# they sit in demos/museum/assets-incoming/ (gitignored; package draft in demos/museum/packages/).
# AIVERSE_MUSEUM_WEAPONS: their folder relative to the scene folder (a packaged build keeps them in
# scene/weapons, .github/workflows/museum-windows.yml; demos/museum/run.command links them into
# scene/weapons too and sets "weapons"); default ../assets-incoming (demos/museum/scene). Renderbench reads
# them relative to the scene folder on its streaming worker (WalkRange::importWeapon).
ASSETS = os.environ.get("AIVERSE_MUSEUM_WEAPONS", "").strip().rstrip("/\\") or "../assets-incoming"
WEAPONS = [
    {
        "id": "xd-sub-compact",
        "title": "Springfield Armory XD Mod.2 Sub-Compact",
        "role": "held",                     # first-person arms + pistol rig: picked up at the stand
        "model": f"{ASSETS}/fps_pistol_animations.glb",
        "clips": {"idle": "Armature|FPS_Pistol_Idle", "walk": "Armature|FPS_Pistol_Walk",
                  "fire": "Armature|FPS_Pistol_Fire", "reload": "Armature|FPS_Pistol_Reload_full",
                  "reloadPartial": "Armature|FPS_Pistol_Reload_easy"},
        "magazine": 10, "reserve": 60, "fireIntervalSeconds": 0.16, "reloadSeconds": 1.65,
        # Measured with aiverse_museum_range_assets (engine importer): metres, the rig looks along
        # model +Z from Head_Cam_014 at (0, 0.216, 0); the pistol's muzzle is at (-0.045, 0.108, 0.52)
        # at t = 0 of the idle clip, on the slide bone Rif_059.
        "view": {"offset": [0.0, -0.216, 0.0], "rotationDegrees": [0.0, 180.0, 0.0], "scale": 1.0},
        "muzzle": {"node": "Rif_059", "point": [-0.045, 0.108, 0.52]},
        # Specular-glossiness materials import as factors (roughness 0): give them plausible values.
        "materials": {"arms": {"roughness": 0.62, "metallic": 0.0}, "Material": {"roughness": 0.4, "metallic": 0.55}},
        # On the counter: the pistol alone (arm bones collapsed), lying on its side, muzzle downrange.
        "standHideNodes": ["Arm_L", "Arm_R", "IK_Hand", "IK_PoleTrgt"],
        "standPose": {"rotationDegrees": [0.0, 0.0, 90.0], "offset": [0.0525, 0.102, -0.416]},
        "author": "Cransh (animations), bumstrum (FP Arms), raimeiyonke (pistol)",
        "licence": "CC BY 4.0",
        "sourceUrl": "https://sketchfab.com/3d-models/fps-pistol-animations-0d7a343dcb6f401197a73c91aee93f6d",
    },
    {
        "id": "t77",
        "title": "T77 Handgun",
        "role": "display",
        "model": f"{ASSETS}/t77_handgun.glb",
        # Upright, barrel +Z, bounds x -0.092..0.016, y -0.182..0.065, z -0.131..0.167: lay it on its side.
        "standPose": {"rotationDegrees": [0.0, 0.0, 90.0], "offset": [-0.0585, 0.092, -0.018]},
        "author": "4d_Bob", "licence": "CC BY 4.0",
        "sourceUrl": "https://sketchfab.com/3d-models/t77-handgun-7e6a5ffc9deb4994a4092ccdba85c965",
    },
    {
        "id": "akm",
        "title": "AKM",
        "role": "display",
        "model": f"{ASSETS}/akm.glb",
        # The file holds two copies; ".002" already lies flat (x -0.456..-0.189, y 0..0.072, z -0.592..0.424,
        # muzzle +Z). Show that one, across the counter.
        "hideNodes": [".001"],
        "standPose": {"rotationDegrees": [0.0, 0.0, 0.0], "offset": [0.3225, 0.0, 0.084]},
        "author": "suspensy", "licence": "CC BY 4.0",
        "sourceUrl": "https://sketchfab.com/3d-models/akm-8a83e9522dab46c09ba45986eeb34aeb",
    },
]


def S(x, y, z):
    """Hall space S -> hall-local (u, y, v)."""
    return z, y, -x


def font(size, bold=False):
    return ImageFont.truetype(str(FONTS / ("Inter-SemiBold.ttf" if bold else "Inter-Regular.ttf")), size)


def sign_png(ctx, name, title, lines, accent, size=(1600, 900), small=50, footer=True):
    W, H = size
    img = Image.new("RGB", (W, H), (14, 15, 18))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 22, H], fill=accent)
    d.text((80, 60), title, font=font(84, True), fill=(245, 244, 240))
    y = 200
    for line in lines:
        d.text((80, y), line, font=font(small), fill=(200, 204, 210)); y += int(small * 1.45)
    if footer:
        d.text((80, H - 80), "AIVERSE · native renderbench", font=font(32), fill=(120, 126, 134))
    ctx.textures.mkdir(parents=True, exist_ok=True)
    img.save(ctx.textures / f"sign_{name}.png", optimize=True)
    return f"textures/sign_{name}.png"


def panel(ctx, name, uri, center, normal_v_sign, width, height, along="u", strength=1.4):
    """Flat sign in hall-local coordinates. along='u': panel spans u (on a side wall, facing +-v);
    along='v': spans v (facing +-u)."""
    m = ctx.Tris()
    u, y, v = center
    w, h = width / 2, height / 2
    if along == "u":
        s = normal_v_sign            # facing +v (s=1) or -v (s=-1); text reads left->right
        a, b = [u - s * w, y - h, v], [u + s * w, y - h, v]
        c, d = [u + s * w, y + h, v], [u - s * w, y + h, v]
        n = [0, 0, s]
    else:
        s = normal_v_sign            # facing +u (s=1) or -u (s=-1)
        a, b = [u, y - h, v + s * w], [u, y - h, v - s * w]
        c, d = [u, y + h, v - s * w], [u, y + h, v + s * w]
        n = [s, 0, 0]
    m.quad(a, b, c, d, n, ((0, 1), (1, 1), (1, 0), (0, 0)))
    mat = {"name": f"RangeSign_{name}", "color": (0.02, 0.02, 0.02), "metal": 0.0, "rough": 0.6,
           "albedo": uri, "emissive": [1, 1, 1], "strength": strength, "emissive_tex": uri}
    ctx.add(f"Sign_{name}", m, mat, 0, 0, 0, 0, collide=False, emissive=True)
    # Dark frame just behind the panel.
    fr = ctx.box(0.05, height + 0.1, width + 0.1) if along == "v" else ctx.box(width + 0.1, height + 0.1, 0.05)
    off = (-0.03 * normal_v_sign, 0) if along == "v" else (0, -0.03 * normal_v_sign)
    ctx.add(f"SignFrame_{name}", fr, "dark", u + off[0], y, v + off[1], 0, collide=False)


def build(hall, ctx):
    rng = hall["range"]
    front_end, lane_end = rng["front"][1], rng["lane"][1]
    half = rng["laneHalfWidth"]
    counter_u0, counter_u1, counter_h = rng["firingLine"], rng["firingLine"] + 0.6, 1.05

    # ---------------------------------------------------------------- range
    targets = []
    for z, xs, w, h, base_y in ((20.0, (-1.8, 0.0, 1.8), 0.5, 0.7, 0.75),
                                (28.0, (-1.0, 1.0), 0.55, 0.75, 0.95),
                                (36.0, (0.0,), 0.7, 0.9, 1.05)):
        for x in xs:
            targets.append({"base": [x, base_y, z], "width": w, "height": h, "thickness": 0.025, "resetSeconds": 3.0})
            pu, _, pv = S(x, 0, z + 0.06)
            ctx.add(f"TargetPost_{z:g}_{x:g}", ctx.box(0.06, base_y, 0.06), "steel", pu, base_y / 2, pv, 0, collide=False)
            ctx.add(f"TargetFoot_{z:g}_{x:g}", ctx.box(0.4, 0.04, 0.4), "steel", pu, 0.02, pv, 0, collide=False)
            ctx.add(f"TargetHinge_{z:g}_{x:g}", ctx.box(0.08, 0.05, w * 0.9), "dark", pu - 0.04, base_y, pv, 0, collide=False)
    ctx.light(30.0, 3.6, 0.0, color=(1.0, 0.94, 0.86), radius=12, intensity=3.2, light_id="targets")

    # Counter: rubber mats where the weapons lie; key plaque on the shooter side.
    top = counter_h + 0.002
    # (v centre, length along v, depth along u): pistols point downrange, the AKM lies across.
    mats = [(0.05, 0.3, 0.44), (-0.75, 0.3, 0.44), (1.25, 1.12, 0.34)]
    cu = (counter_u0 + counter_u1) / 2
    for k, (v, lv, du) in enumerate(mats):
        ctx.add(f"WeaponMat{k}", ctx.box(du, 0.006, lv), {"name": "RangeMatRubber", "color": (0.03, 0.03, 0.032), "rough": 0.85},
                cu, top + 0.003, v, 0, collide=False)
    uri = sign_png(ctx, "range_keys", "Firing Line",
                   ["E to pick up or return the pistol", "Left click to fire · R to reload",
                    "Stay at the firing line to shoot"], (230, 120, 60), size=(1200, 520), small=52, footer=False)
    plaque = ctx.Tris()
    pw, ph, py = 1.0, 0.43, counter_h - 0.3
    # Facing -u (towards the shooter, who looks along +u: his right is +v).
    plaque.quad([counter_u0 - 0.005, py - ph / 2, 1.9 - pw / 2], [counter_u0 - 0.005, py - ph / 2, 1.9 + pw / 2],
                [counter_u0 - 0.005, py + ph / 2, 1.9 + pw / 2], [counter_u0 - 0.005, py + ph / 2, 1.9 - pw / 2], [-1, 0, 0],
                ((0, 1), (1, 1), (1, 0), (0, 0)))
    ctx.add("KeysPlaque", plaque, {"name": "RangeSign_keys", "color": (0.02, 0.02, 0.02), "rough": 0.6, "albedo": uri,
                                   "emissive": [1, 1, 1], "strength": 1.6, "emissive_tex": uri}, 0, 0, 0, 0, collide=False,
            emissive=True)

    # Scoreboard over the lane, facing the shooters: labels baked, digits drawn live (7 segments).
    rows = [("SCORE", "score"), ("HITS", "hits"), ("SHOTS", "shots"), ("AMMO", "ammo")]
    W, H = 1400, 700
    img = Image.new("RGB", (W, H), (10, 11, 13)); d = ImageDraw.Draw(img)
    d.text((60, 40), "Shooting Range · 20 / 28 / 36 m", font=font(64, True), fill=(240, 240, 236))
    for k, (label, _) in enumerate(rows):
        d.text((60, 175 + k * 125), label, font=font(58), fill=(190, 196, 204))
    img.save(ctx.textures / "sign_range_score.png", optimize=True)
    board_u, board_y, board_w, board_h = counter_u1 + 1.2, 3.25, 2.4, 1.2
    sb = ctx.Tris()
    sb.quad([board_u, board_y - board_h / 2, -board_w / 2], [board_u, board_y - board_h / 2, board_w / 2],
            [board_u, board_y + board_h / 2, board_w / 2], [board_u, board_y + board_h / 2, -board_w / 2], [-1, 0, 0],
            ((0, 1), (1, 1), (1, 0), (0, 0)))
    uri = "textures/sign_range_score.png"
    ctx.add("Scoreboard", sb, {"name": "RangeSign_score", "color": (0.02, 0.02, 0.02), "rough": 0.6, "albedo": uri,
                              "emissive": [1, 1, 1], "strength": 1.2, "emissive_tex": uri}, 0, 0, 0, 0, collide=False, emissive=True)
    ctx.add("ScoreboardFrame", ctx.box(0.06, board_h + 0.1, board_w + 0.1), "dark", board_u + 0.04, board_y, 0, 0, collide=False)
    # Digit area: right part of the board, one row per label (S coordinates of the first row's centre-left).
    # Digits run to the shooter's right (+v = -x in S) and face -z.
    digits = {"rightAxis": [-1, 0, 0], "normal": [0, 0, -1], "origin": [board_w / 2 - 1.45, board_y + board_h / 2 - (175 + 30) / H * board_h, board_u - 0.012],
              "rowStep": 125 / H * board_h, "digitHeight": 0.11, "digitWidth": 0.065, "digitStep": 0.085,
              "digits": 4, "rows": [key for _, key in rows]}

    # Credits sign on the right wall near the counter.
    lines = []
    for wpn in WEAPONS:
        # Long multi-author credits go on their own line under the title, so nothing is cut at the edge.
        if len(wpn["title"]) + len(wpn["author"]) > 60:
            lines += [f"«{wpn['title']}»", f"    {wpn['author']}"]
        else:
            lines.append(f"«{wpn['title']}» — {wpn['author']}")
    lines += ["Models from Sketchfab, licensed under CC BY 4.0.", "The plates move differently depending on where they are hit.",
              "Top: falls · edge: spins · bottom: swings."]
    uri = sign_png(ctx, "range_credits", "Hall 6 · Shooting Range", lines, (230, 120, 60), size=(1800, 900), small=40)
    panel(ctx, "range_credits", uri, (10.2, 1.8, 5.95), -1, 2.6, 1.3, along="u")

    # Weapon placement on the counter (S coordinates of the mat centres, on the mat top).
    def mat_pos(k):
        v = mats[k][0]
        return [-v, top + 0.008, cu]
    missing = [w["model"] for w in WEAPONS if not (Path(ctx.out) / w["model"]).is_file()]
    if missing:
        import sys
        print(f"museum: {len(missing)} of {len(WEAPONS)} range weapon models not present ({', '.join(missing)}, "
              "third-party, not in the repository): the range runs without them", file=sys.stderr)
    weapons = []
    for k, wpn in enumerate(WEAPONS):
        w = dict(wpn)
        pose = w.pop("standPose", {})
        w["stand"] = {"position": mat_pos(k), "yawDegrees": 90.0 if wpn["id"] == "akm" else 0.0,
                      "rotationDegrees": pose.get("rotationDegrees", [0, 0, 0]), "offset": pose.get("offset", [0, 0, 0])}
        weapons.append(w)

    stand = mat_pos(0)
    return {
        "space": "S: x = -v, y up from the hall floor, z = u; origin = hall origin",
        "range": {
            "zone": {"min": [-half - 1.0, 8.5], "max": [half + 1.0, counter_u0 + 0.05]},
            "stand": stand, "pickupRadius": 1.6,
            "targets": targets,
            "laneEnd": lane_end, "frontEnd": front_end,
            "scoreboard": digits,
            "weapons": weapons,
            "spreadMilliradians": 2.0, "recoilDegrees": 1.6, "maxDistance": 60.0,
        },
    }
