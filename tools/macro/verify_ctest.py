#!/usr/bin/env python3
"""Fail closed on incomplete MACRO CTest evidence."""
import argparse
import json
import re
import sys
import xml.etree.ElementTree as ET

NATIVE = {"macro_gpu_screen_metal", "macro_gpu_screen_vulkan"}
SCENE = {"macro_renderer_metal", "macro_renderer_vulkan"}
GALLERY = {"macro_renderer_gallery_metal", "macro_renderer_gallery_vulkan"}
ICB = {"macro_renderer_icb_metal"}
ICB_MARKERS = {
    "device": (r"^\[macro-materials\] device: \S.*$", 1),
    "native": (r"^\[macro-materials\] PASS Metal GPU ICB native receiver exact token and independent current-only owners$", 1),
    **{f"fused_mode_{mode}": (rf"^\[macro-materials\] PASS Metal GPU ICB fused physical mode {mode}$", 1) for mode in range(1,5)},
    "fused_complete": (r"^\[macro-materials\] PASS Metal GPU ICB fused colour grain height composite and opt-out$", 1),
    "auto": (r"^\[macro-materials\] PASS automatic GPU ICB native MRT base colour height composite$",1),
    "complete": (r"^\[macro-materials\] native GPU ICB receiver fixture PASS$", 1),
}
MATERIALS = {"macro_renderer_materials_metal", "macro_renderer_materials_pooled_metal",
             "macro_renderer_materials_vulkan"}
MARKERS = {
    "device": (r"^\[macro-gpu\] device: \S.*$", 1),
    "point_4k": (r"^\[macro-gpu\] PASS 4K macro3 tail:", 1),
    "point_odd": (r"^\[macro-gpu\] PASS odd viewport clipped footprints:", 1),
    "point_limit": (r"^\[macro-gpu\] PASS uint32 maximum sample ID:", 1),
    "resolve": (r"^\[macro-gpu\] PASS resolve ", 7),
    "capture": (r"^\[macro-gpu\] PASS capture ", 16),
    "hdr": (r"^\[macro-gpu\] PASS guarded HDR composition:", 16),
    "feather": (r"^\[macro-gpu\] PASS spatial feather$", 4),
    "complete": (r"^\[macro-gpu\] full native fixture PASS$", 1),
}


SCENE_MARKERS = {
    "device": (r"^\[macro-scene\] device: \S.*$", 1),
    "local_2x": (r"^\[macro-scene\] PASS local 2x2 changed=", 1),
    "local_4x": (r"^\[macro-scene\] PASS local 4x4 changed=", 1),
    "zoom_4x": (r"^\[macro-scene\] PASS 10x closer local 4x4 changed=", 1),
    "fallback": (r"^\[macro-scene\] PASS repeat and blocked fallback$", 1),
}
MATERIAL_MARKERS = {
    "device": (r"^\[macro-materials\] device: \S.*$", 1),
    "combined": (r"^\[macro-materials\] PASS combined derived-relief STRATA parent/leaf and source provenance$", 1),
    "automatic": (r"^\[macro-materials\] PASS automatic screen tiers, authored cap, retreat and STRATA replay$", 1),
    "zoom_sweep": (r"^\[macro-materials\] PASS automatic zoom sweep 31 matched poses and exact retreat$", 1),
    "varied_layout": (r"^\[macro-materials\] PASS varied grain layout native, repeat, local and STRATA parity$",1),
    "faceted_layout": (r"^\[macro-materials\] PASS faceted grain layout native, repeat, local and STRATA parity$",1),
    "packed_layout": (r"^\[macro-materials\] PASS packed grain layout native, repeat, local and STRATA parity$",1),
    "grain_motion": (r"^\[macro-materials\] PASS grain subpixel trajectory 9 poses and exact return$",1),
    "canonical_macro_temporal": (r"^\[macro-materials\] PASS canonical temporal history static pan, rigid depth motion, mixed rejection, material tier cut and view isolation$",1),
    "macro_receiver_identity": (r"^\[macro-materials\] PASS native receiver identity, depth agreement, stable source lookup and opt-out$",1),
    "macro_receiver_history": (r"^\[macro-materials\] PASS receiver-aware temporal motion, local material rejection and history lifetime$",1),
    "macro_receiver_compact": (r"^\[macro-materials\] PASS compact receiver D32 bits, rigid replay bypass and quota preflight$",1),
    "macro_receiver_mrt": (r"^\[macro-materials\] PASS native receiver MRT colour depth parity, mixed motion and replay fallback$",1),
    "macro_receiver_mrt_auto": (r"^\[macro-materials\] PASS automatic native MRT base colour height composite approach and retreat$",1),
    "macro_focus": (r"^\[macro-materials\] PASS PRISMA macro focus tier blur sharp foreground and clean temporal history$",1),
    "macro_autofocus": (r"^\[macro-materials\] PASS PRISMA macro autofocus GPU adaptation, cut and view isolation$",1),
    "macro_autofocus_spot": (r"^\[macro-materials\] PASS PRISMA macro autofocus nine-probe edge support and policy reset$",1),
    "macro_bokeh": (r"^\[macro-materials\] PASS PRISMA macro bokeh adaptive disk checker highlight and sharp foreground$",1),
    "macro_bokeh_budget": (r"^\[macro-materials\] PASS PRISMA macro bokeh economy and maximum native budget$",1),
    "macro_bokeh_governor": (r"^\[macro-materials\] PASS PRISMA macro bokeh scoped timing injection hysteresis and view isolation$",1),
    "microstructure_patterns": (r"^\[macro-materials\] PASS directional material microstructure U V brushed and native depth parity$",1),
    "fibre_geometry": (r"^\[macro-materials\] PASS analytical fibre U V standalone anchored local and STRATA parity$",1),
    "pore_geometry": (r"^\[macro-materials\] PASS analytical pore rim floor standalone anchored local and STRATA parity$",1),
    "snow_aggregate": (r"^\[macro-materials\] PASS snow granular aggregate native depth and deterministic repeat$",1),
    "crystal_geometry": (r"^\[macro-materials\] PASS hex crystal snowflake gaps standalone anchored repeat local and STRATA parity$",1),
    "optical_microfacet": (r"^\[macro-materials\] PASS optical microfacet anisotropic U V roughness direct sun depth and STRATA parity$",1),
    "dielectric_microoptics": (r"^\[macro-materials\] PASS dielectric microoptics IOR coupling metal isolation depth and STRATA parity$",1),
    "slab_transmission": (r"^\[macro-materials\] PASS dielectric slab HDR refraction absorption depth repeat and fallback$",1),
    "layered_coating": (r"^\[macro-materials\] PASS layered coating coverage thickness unresolved mean depth and STRATA parity$",1),
    "macro_receiver_mrt_instanced": (r"^\[macro-materials\] PASS native instanced receiver MRT batch parity and independent owner motion$",1),
    "microshadow": (r"^\[macro-materials\] PASS micro-shadow direct sun, depth, repeat, local and STRATA parity$",1),
    **{f"auto_{tier}": (rf"^\[macro-materials\] PASS automatic tier {tier} native extent=\d+$",1) for tier in range(4)},
    "combined_macro2": (r"^\[macro-materials\] PASS combined Macro2 local changed=", 2),
    "combined_macro3": (r"^\[macro-materials\] PASS combined Macro3 local changed=", 2),
    "caps": (r"^\[macro-materials\] PASS resident bake, caps 1/2/3, downgrade/promotion, stale fallback, resize and view recreation$", 1),
    "strata": (r"^\[macro-materials\] PASS actual portable STRATA parent/leaf granular replay$", 1),
    "complete": (r"^\[macro-materials\] native material and portable STRATA scene PASS$", 1),
}


GALLERY_MARKERS = {
    "device": (r"^\[macro-gallery\] device: \S.*$", 1),
    "complete": (r"^\[macro-gallery\] native gallery PASS$", 1),
    "summary": (r"^\[macro-gallery\] PASS five procedural materials, 25 matched full-HD views$", 1),
    "microshadow_summary": (r"^\[macro-gallery\] PASS microshadow 15 matched full-HD views$",1),
    **{f"microshadow_{material}_{pose}": (rf"^\[macro-gallery\] PASS microshadow {material} {pose} extent=1920x1080 hdrChanged=\d+ darkened=\d+ depthEqual=1$",1)
       for material in ("sand","concrete","rust") for pose in ("overview","oblique","extreme","grazing","horizon")},
    **{f"layout{version}_summary": (rf"^\[macro-gallery\] PASS layout{version} 15 matched full-HD views$",1) for version in (2,3,4)},
    **{f"layout{version}_{material}_{pose}": (rf"^\[macro-gallery\] PASS layout{version} {material} {pose} extent=1920x1080 hdrChanged=\d+ depthChanged=\d+ nearer=\d+ backUlps=\d+$",1)
       for version in (2,3,4) for material in ("sand","concrete","rust") for pose in ("overview","oblique","extreme","grazing","horizon")},
    **{f"{material}_{pose}": (rf"^\[macro-gallery\] PASS {material} {pose} extent=1920x1080 tier={tier} covered=\d+ changed=\d+ nearer=\d+ backUlps=\d+$",1)
       for material,tier in (("sand",3),("stone",2),("concrete",3),("rust",3),("wood",2))
       for pose in ("overview","oblique","extreme","grazing","horizon")},
}


def gallery_metrics_valid(output):
    rows = re.findall(r"^\[macro-gallery\] PASS \w+ (\w+) extent=1920x1080 tier=\d+ covered=(\d+) changed=(\d+) nearer=(\d+) backUlps=(\d+)$", output, re.MULTILINE)
    if len(rows) != 25:
        return False
    pixels = 1920 * 1080
    for pose, covered, changed, nearer, backward in rows:
        covered, changed, nearer, backward = map(int, (covered, changed, nearer, backward))
        if not (0 < covered <= pixels and 0 <= changed <= pixels and 0 <= nearer <= covered and 0 <= backward <= 2):
            return False
        if (pose == "horizon" and nearer != 0) or (pose != "horizon" and (nearer <= 32 or changed <= 32)):
            return False
    variants = re.findall(r"^\[macro-gallery\] PASS layout[234] \w+ (\w+) extent=1920x1080 hdrChanged=(\d+) depthChanged=(\d+) nearer=(\d+) backUlps=(\d+)$",output,re.MULTILINE)
    if len(variants)!=45:
        return False
    for pose, hdr, depth, nearer, backward in variants:
        hdr, depth, nearer, backward = map(int,(hdr,depth,nearer,backward))
        if not (0 <= hdr <= pixels and 0 <= depth <= pixels and 0 <= nearer <= pixels and 0 <= backward <= 2):
            return False
        if pose == "horizon":
            if hdr or depth or nearer:
                return False
        elif nearer <= 32 or (pose == "overview" and (hdr <= 32 or depth <= 32)):
            return False
    shadows = re.findall(r"^\[macro-gallery\] PASS microshadow \w+ (\w+) extent=1920x1080 hdrChanged=(\d+) darkened=(\d+) depthEqual=1$",output,re.MULTILINE)
    if len(shadows)!=15:
        return False
    for pose, changed, darkened in shadows:
        changed, darkened = map(int,(changed,darkened))
        if not (0 <= darkened <= changed <= pixels):
            return False
        if (pose == "horizon" and changed != 0) or (pose == "oblique" and darkened <= 32):
            return False
    return True


def marker_spec(name):
    if name in ICB:
        return "[macro-materials]", ICB_MARKERS
    if name in GALLERY:
        return "[macro-gallery]", GALLERY_MARKERS
    if name in NATIVE:
        return "[macro-gpu]", MARKERS
    if name in MATERIALS:
        markers = dict(MATERIAL_MARKERS)
        if name == "macro_renderer_materials_pooled_metal":
            markers["macro_receiver_mdi_native"] = (r"^\[macro-materials\] PASS native CPU MDI receiver MRT exact runs and firstInstance owner parity$", 1)
            markers["macro_receiver_mixed_mdi"] = (r"^\[macro-materials\] PASS native mixed CPU routes and height composite MDI owner parity$", 1)
        elif name == "macro_renderer_materials_vulkan":
            markers["macro_receiver_mdi_capability"] = (r"^\[macro-materials\] (?:PASS native CPU MDI receiver MRT exact runs and firstInstance owner parity|native CPU MDI receiver capability unavailable)$", 1)
            markers["macro_receiver_gpu_strata"] = (r"^\[macro-materials\] (?:PASS Vulkan GPU STRATA native receiver exact cut and current-only history|Vulkan GPU STRATA receiver capability unavailable)$", 1)
        else:
            markers["macro_receiver_mdi_unavailable"] = (r"^\[macro-materials\] native CPU MDI receiver capability unavailable$", 1)
        return "[macro-materials]", markers
    backend = "Vulkan" if name.endswith("_vulkan") else "Metal"
    markers = dict(SCENE_MARKERS, complete=(rf"^\[macro-scene\] production Renderer3D {backend} scene PASS$", 1))
    if backend == "Vulkan":
        markers["depth"] = (r"^\[macro-scene\] PASS Vulkan D32 readback$", 1)
    return "[macro-scene]", markers


def evaluate(path, expected):
    expected = tuple(expected)
    if not expected or len(set(expected)) != len(expected):
        raise ValueError("expected names must be nonempty and unique")
    root = ET.parse(path).getroot()
    if root.tag not in ("testsuite", "testsuites"):
        raise ValueError("not a JUnit report")
    rows = {}
    for case in root.iter("testcase"):
        rows.setdefault(case.get("name", ""), []).append(case)
    results = {}
    unexpected = sorted(set(rows) - set(expected))
    for name in expected:
        cases = rows.get(name, [])
        if len(cases) != 1:
            results[name] = {"status": "DUPLICATE" if cases else "MISSING"}
            continue
        case = cases[0]
        if case.find("skipped") is not None or case.get("status") == "notrun":
            results[name] = {"status": "SKIP"}
        elif (case.get("status") != "run" or case.find("failure") is not None
              or case.find("error") is not None):
            results[name] = {"status": "FAIL"}
        elif name in NATIVE | SCENE | MATERIALS | GALLERY | ICB:
            output = "\n".join(node.text or "" for node in case.findall("system-out"))
            prefix, markers = marker_spec(name)
            counts = {key: len(re.findall(pattern, output, re.MULTILINE))
                      for key, (pattern, _) in markers.items()}
            complete = all(counts[key] == count for key, (_, count) in markers.items())
            if name == "macro_renderer_materials_vulkan":
                # A capable Vulkan run must prove both MDI cases, not just
                # the older homogeneous route; an unavailable device must
                # not publish a contradictory mixed-route success marker.
                native = len(re.findall(r"^\[macro-materials\] PASS native CPU MDI receiver MRT exact runs and firstInstance owner parity$", output, re.MULTILINE))
                mixed = len(re.findall(r"^\[macro-materials\] PASS native mixed CPU routes and height composite MDI owner parity$", output, re.MULTILINE))
                counts["macro_receiver_mixed_mdi"] = mixed
                complete = complete and native == mixed
            if name in GALLERY:
                complete = complete and gallery_metrics_valid(output)
            if re.search(r"^" + re.escape(prefix) + r".*\b(?:SKIP|FAIL)\b", output, re.MULTILINE):
                complete = False
            device = re.findall(r"^" + re.escape(prefix) + r" device: (.+)$", output, re.MULTILINE)
            results[name] = {"status": "PASS" if complete else "INCOMPLETE",
                             "device": device[0] if len(device) == 1 else None,
                             "markers": counts}
        else:
            results[name] = {"status": "PASS"}
    return {"passed": not unexpected and all(v["status"] == "PASS" for v in results.values()),
            "unexpected": unexpected, "tests": results}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("junit")
    parser.add_argument("expected", nargs="+")
    args = parser.parse_args()
    try:
        report = evaluate(args.junit, args.expected)
    except (OSError, ValueError, ET.ParseError) as exc:
        print(f"invalid CTest evidence: {exc}", file=sys.stderr)
        return 1
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
