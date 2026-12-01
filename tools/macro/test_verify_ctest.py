#!/usr/bin/env python3
"""Evidence reader regression fixtures, not GPU tests."""
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path
from verify_ctest import evaluate

GPU = "macro_gpu_screen_metal"
FULL = "\n".join([
    "[macro-gpu] device: fixture",
    "[macro-gpu] PASS 4K macro3 tail: 16 records",
    "[macro-gpu] PASS odd viewport clipped footprints: 6 records",
    "[macro-gpu] PASS uint32 maximum sample ID: 16 records",
] + ["[macro-gpu] PASS resolve 4x4: 1 pixel groups"] * 7
  + ["[macro-gpu] PASS capture 4x4 tile 4 orientation 0: 16 records"] * 16
  + ["[macro-gpu] PASS guarded HDR composition: 1 changed"] * 16
  + ["[macro-gpu] PASS spatial feather"] * 4
  + ["[macro-gpu] full native fixture PASS"])


class EvidenceTests(unittest.TestCase):
    def report(self, rows, expected):
        root = ET.Element("testsuite")
        for name, status, child, output in rows:
            case = ET.SubElement(root, "testcase", name=name, status=status)
            if child:
                ET.SubElement(case, child)
            ET.SubElement(case, "system-out").text = output
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "results.xml"
            ET.ElementTree(root).write(path)
            return evaluate(path, expected)

    def test_complete(self):
        result = self.report([("macro_screen", "run", None, ""), (GPU, "run", None, FULL)],
                             ["macro_screen", GPU])
        self.assertTrue(result["passed"])
        self.assertEqual(result["tests"][GPU]["markers"]["hdr"], 16)

    def test_failure_skip_and_missing(self):
        for status, child in (("fail", "failure"), ("run", "failure"),
                              ("notrun", "skipped"), ("run", "skipped"),
                              ("run", "error"), ("unknown", None)):
            with self.subTest(status=status, child=child):
                self.assertFalse(self.report([(GPU, status, child, FULL)], [GPU])["passed"])
        self.assertEqual(self.report([], [GPU])["tests"][GPU]["status"], "MISSING")

    def test_partial(self):
        for output in (FULL.replace("[macro-gpu] PASS spatial feather", ""),
                       FULL.replace("[macro-gpu] PASS guarded HDR composition:", "[macro-gpu] SKIP HDR:"),
                       FULL + "\n[macro-gpu] SKIP HDR composition",
                       "[macro-gpu] full native fixture PASS",
                       FULL + "\n[macro-gpu] full native fixture PASS"):
            with self.subTest(output=output[:70]):
                self.assertEqual(self.report([(GPU, "run", None, output)], [GPU])
                                 ["tests"][GPU]["status"], "INCOMPLETE")

    def test_vulkan_scene_requires_native_depth_and_complete_capture(self):
        name = "macro_renderer_vulkan"
        full = "\n".join([
            "[macro-scene] device: Vulkan fixture",
            "[macro-scene] PASS Vulkan D32 readback",
            "[macro-scene] PASS local 2x2 changed=2",
            "[macro-scene] PASS local 4x4 changed=3",
            "[macro-scene] PASS 10x closer local 4x4 changed=4",
            "[macro-scene] PASS repeat and blocked fallback",
            "[macro-scene] production Renderer3D Vulkan scene PASS"])
        self.assertTrue(self.report([(name, "run", None, full)], [name])["passed"])
        for line in full.splitlines():
            self.assertFalse(self.report([(name, "run", None, full.replace(line, ""))], [name])["passed"])

    def test_materials_require_combined_replay(self):
        full = "\n".join([
            "[macro-materials] device: fixture",
            "[macro-materials] PASS automatic screen tiers, authored cap, retreat and STRATA replay",
            "[macro-materials] PASS automatic zoom sweep 31 matched poses and exact retreat",
            "[macro-materials] PASS varied grain layout native, repeat, local and STRATA parity",
            "[macro-materials] PASS faceted grain layout native, repeat, local and STRATA parity",
            "[macro-materials] PASS packed grain layout native, repeat, local and STRATA parity",
            "[macro-materials] PASS grain subpixel trajectory 9 poses and exact return",
            "[macro-materials] PASS canonical temporal history static pan, rigid depth motion, mixed rejection, material tier cut and view isolation",
            "[macro-materials] PASS native receiver identity, depth agreement, stable source lookup and opt-out",
            "[macro-materials] PASS receiver-aware temporal motion, local material rejection and history lifetime",
            "[macro-materials] PASS compact receiver D32 bits, rigid replay bypass and quota preflight",
            "[macro-materials] PASS native receiver MRT colour depth parity, mixed motion and replay fallback",
            "[macro-materials] PASS native instanced receiver MRT batch parity and independent owner motion",
            "[macro-materials] PASS automatic native MRT base colour height composite approach and retreat",
            "[macro-materials] PASS PRISMA macro focus tier blur sharp foreground and clean temporal history",
            "[macro-materials] PASS PRISMA macro autofocus GPU adaptation, cut and view isolation",
            "[macro-materials] PASS PRISMA macro autofocus nine-probe edge support and policy reset",
            "[macro-materials] PASS PRISMA macro bokeh adaptive disk checker highlight and sharp foreground",
            "[macro-materials] PASS PRISMA macro bokeh economy and maximum native budget",
            "[macro-materials] PASS PRISMA macro bokeh scoped timing injection hysteresis and view isolation",
            "[macro-materials] PASS directional material microstructure U V brushed and native depth parity",
            "[macro-materials] PASS analytical fibre U V standalone anchored local and STRATA parity",
            "[macro-materials] PASS analytical pore rim floor standalone anchored local and STRATA parity",
            "[macro-materials] PASS snow granular aggregate native depth and deterministic repeat",
            "[macro-materials] PASS hex crystal snowflake gaps standalone anchored repeat local and STRATA parity",
            "[macro-materials] PASS optical microfacet anisotropic U V roughness direct sun depth and STRATA parity",
            "[macro-materials] PASS dielectric microoptics IOR coupling metal isolation depth and STRATA parity",
            "[macro-materials] PASS dielectric slab HDR refraction absorption depth repeat and fallback",
            "[macro-materials] PASS layered coating coverage thickness unresolved mean depth and STRATA parity",
            "[macro-materials] PASS micro-shadow direct sun, depth, repeat, local and STRATA parity",
            *[f"[macro-materials] PASS automatic tier {tier} native extent=96" for tier in range(4)],
            "[macro-materials] PASS combined derived-relief STRATA parent/leaf and source provenance",
            *["[macro-materials] PASS combined Macro2 local changed=900"] * 2,
            *["[macro-materials] PASS combined Macro3 local changed=899"] * 2,
            "[macro-materials] PASS resident bake, caps 1/2/3, downgrade/promotion, stale fallback, resize and view recreation",
            "[macro-materials] PASS actual portable STRATA parent/leaf granular replay",
            "[macro-materials] native material and portable STRATA scene PASS"])
        base = full
        for name in ("macro_renderer_materials_metal", "macro_renderer_materials_pooled_metal", "macro_renderer_materials_vulkan"):
            mdi = ("[macro-materials] PASS native CPU MDI receiver MRT exact runs and firstInstance owner parity"
                   if name != "macro_renderer_materials_metal" else
                   "[macro-materials] native CPU MDI receiver capability unavailable")
            full = base + "\n" + mdi
            if name != "macro_renderer_materials_metal":
                full += "\n[macro-materials] PASS native mixed CPU routes and height composite MDI owner parity"
                self.assertFalse(self.report([(name, "run", None, base + "\n" + mdi)], [name])["passed"])
            if name == "macro_renderer_materials_vulkan":
                self.assertFalse(self.report([(name, "run", None, full)], [name])["passed"])
                full += "\n[macro-materials] PASS Vulkan GPU STRATA native receiver exact cut and current-only history"
                self.assertTrue(self.report([(name, "run", None, full.replace(
                    "[macro-materials] PASS Vulkan GPU STRATA native receiver exact cut and current-only history",
                    "[macro-materials] Vulkan GPU STRATA receiver capability unavailable"))], [name])["passed"])
            self.assertTrue(self.report([(name, "run", None, full)], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, base)], [name])["passed"])
            if name == "macro_renderer_materials_pooled_metal":
                self.assertFalse(self.report([(name, "run", None, base + "\n[macro-materials] native CPU MDI receiver capability unavailable")], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("combined Macro3", "missing Macro3"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("combined Macro3", "combined Macro2"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS automatic tier 2", "PASS automatic tier 1"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS automatic zoom sweep", "missing automatic zoom sweep"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS grain subpixel trajectory", "missing grain subpixel trajectory"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS canonical temporal history", "missing canonical temporal history"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS native receiver identity", "missing native receiver identity"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS receiver-aware temporal motion", "missing receiver-aware temporal motion"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS compact receiver D32 bits", "missing compact receiver D32 bits"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS native receiver MRT", "missing native receiver MRT"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS native instanced receiver MRT", "missing native instanced receiver MRT"))], [name])["passed"])

    def test_icb_requires_actual_native_token_evidence(self):
        name = "macro_renderer_icb_metal"
        full = "\n".join(["[macro-materials] device: fixture",
            "[macro-materials] PASS Metal GPU ICB native receiver exact token and independent current-only owners",
            *[f"[macro-materials] PASS Metal GPU ICB fused physical mode {mode}" for mode in range(1,5)],
            "[macro-materials] PASS Metal GPU ICB fused colour grain height composite and opt-out",
            "[macro-materials] PASS automatic GPU ICB native MRT base colour height composite",
            "[macro-materials] native GPU ICB receiver fixture PASS"])
        self.assertTrue(self.report([(name, "run", None, full)], [name])["passed"])
        self.assertFalse(self.report([(name, "run", None, full.replace("PASS Metal GPU ICB", "missing Metal GPU ICB"))], [name])["passed"])
        self.assertFalse(self.report([(name, "run", None, full.replace("fused physical mode 3", "fused physical mode 2"))], [name])["passed"])
        self.assertFalse(self.report([(name, "run", None, full.replace("fused colour grain height composite and opt-out", "missing fused acceptance"))], [name])["passed"])
        self.assertFalse(self.report([(name, "run", None, full+"\n[macro-materials] FAIL gpu fallback")], [name])["passed"])

    def test_gallery_requires_all_materials_and_poses(self):
        names = ("macro_renderer_gallery_metal", "macro_renderer_gallery_vulkan")
        full = "\n".join(["[macro-gallery] device: fixture",
            *[f"[macro-gallery] PASS {material} {pose} extent=1920x1080 tier={tier} covered=100 changed=50 nearer={0 if pose == 'horizon' else 40} backUlps=0"
              for material,tier in (("sand",3),("stone",2),("concrete",3),("rust",3),("wood",2))
              for pose in ("overview","oblique","extreme","grazing","horizon")],
            *[f"[macro-gallery] PASS layout{version} {material} {pose} extent=1920x1080 hdrChanged={0 if pose == 'horizon' else 50} depthChanged={0 if pose == 'horizon' else 40} nearer={0 if pose == 'horizon' else 40} backUlps=0"
              for version in (2,3,4) for material in ("sand","concrete","rust") for pose in ("overview","oblique","extreme","grazing","horizon")],
            "[macro-gallery] PASS layout2 15 matched full-HD views",
            "[macro-gallery] PASS layout3 15 matched full-HD views",
            "[macro-gallery] PASS layout4 15 matched full-HD views",
            *[f"[macro-gallery] PASS microshadow {material} {pose} extent=1920x1080 hdrChanged={0 if pose == 'horizon' else 50} darkened={0 if pose == 'horizon' else 40} depthEqual=1"
              for material in ("sand","concrete","rust") for pose in ("overview","oblique","extreme","grazing","horizon")],
            "[macro-gallery] PASS microshadow 15 matched full-HD views",
            "[macro-gallery] PASS five procedural materials, 25 matched full-HD views",
            "[macro-gallery] native gallery PASS"])
        for name in names:
            self.assertTrue(self.report([(name, "run", None, full)], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("wood grazing", "wood extreme"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("wood horizon", "wood grazing"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("wood grazing extent=1920x1080 tier=2 covered=100 changed=50 nearer=40", "wood grazing extent=1920x1080 tier=2 covered=100 changed=50 nearer=0"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("layout2 sand overview", "layout2 sand oblique"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("layout3 sand overview", "layout2 sand overview"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS layout3 15 matched full-HD views", "missing layout3"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("layout4 sand overview", "layout3 sand overview"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("PASS layout4 15 matched full-HD views", "missing layout4"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("microshadow sand oblique", "microshadow sand overview"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("depthEqual=1", "depthEqual=0"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("darkened=40", "darkened=0"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("1920x1080", "96x96"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("nearer=40", "nearer=0"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("nearer=0", "nearer=40"))], [name])["passed"])
            self.assertFalse(self.report([(name, "run", None, full.replace("backUlps=0", "backUlps=3"))], [name])["passed"])

    def test_duplicate_unexpected(self):
        row = ("macro_screen", "run", None, "")
        self.assertEqual(self.report([row, row], ["macro_screen"])
                         ["tests"]["macro_screen"]["status"], "DUPLICATE")
        self.assertFalse(self.report([row, (GPU, "run", None, FULL)], ["macro_screen"])["passed"])
        with self.assertRaises(ValueError):
            self.report([row], ["macro_screen", "macro_screen"])

    def test_invalid_xml(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "broken.xml"
            path.write_text("<truncated")
            with self.assertRaises(ET.ParseError):
                evaluate(path, ["macro_screen"])


if __name__ == "__main__":
    unittest.main()
