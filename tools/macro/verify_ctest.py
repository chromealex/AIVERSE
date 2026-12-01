#!/usr/bin/env python3
"""Fail closed on incomplete MACRO CTest evidence."""
import argparse
import json
import re
import sys
import xml.etree.ElementTree as ET

NATIVE = {"macro_gpu_screen_metal", "macro_gpu_screen_vulkan"}
SCENE = {"macro_renderer_metal", "macro_renderer_vulkan"}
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
    **{f"auto_{tier}": (rf"^\[macro-materials\] PASS automatic tier {tier} native extent=\d+$",1) for tier in range(4)},
    "combined_macro2": (r"^\[macro-materials\] PASS combined Macro2 local changed=", 2),
    "combined_macro3": (r"^\[macro-materials\] PASS combined Macro3 local changed=", 2),
    "caps": (r"^\[macro-materials\] PASS resident bake, caps 1/2/3, downgrade/promotion, stale fallback, resize and view recreation$", 1),
    "strata": (r"^\[macro-materials\] PASS actual portable STRATA parent/leaf granular replay$", 1),
    "complete": (r"^\[macro-materials\] native material and portable STRATA scene PASS$", 1),
}


def marker_spec(name):
    if name in NATIVE:
        return "[macro-gpu]", MARKERS
    if name in MATERIALS:
        return "[macro-materials]", MATERIAL_MARKERS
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
        elif name in NATIVE | SCENE | MATERIALS:
            output = "\n".join(node.text or "" for node in case.findall("system-out"))
            prefix, markers = marker_spec(name)
            counts = {key: len(re.findall(pattern, output, re.MULTILINE))
                      for key, (pattern, _) in markers.items()}
            complete = all(counts[key] == count for key, (_, count) in markers.items())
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
