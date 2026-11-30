import json
import tempfile
import unittest
from pathlib import Path

from museum_metahumans import merge_outfit


class OutfitOverlayTests(unittest.TestCase):
    def test_no_overlay_keeps_inputs(self):
        with tempfile.TemporaryDirectory() as t:
            root = Path(t)
            spec = root / "mh_materials.json"
            spec.write_text('{"materials": []}')
            self.assertEqual(merge_outfit(root, spec, root, root / "work"), (spec, root))

    def test_overlay_replaces_same_material_and_merges_maps(self):
        with tempfile.TemporaryDirectory() as t:
            root = Path(t)
            folder, maps = root / "bruce", root / "maps"
            (folder / "outfit" / "textures").mkdir(parents=True)
            (maps / "textures").mkdir(parents=True)
            (maps / "textures" / "hair.png").write_bytes(b"h")
            (folder / "outfit" / "textures" / "jacket_mask.png").write_bytes(b"m")
            spec = folder / "mh_materials.json"
            spec.write_text(json.dumps({"character": "bruce", "materials": [
                {"material_name": "Hair", "kind": "hair"}, {"material_name": "Jacket", "kind": "other"}]}))
            (folder / "outfit" / "mh_materials_outfit.json").write_text(json.dumps({"materials": [
                {"material_name": "Jacket", "kind": "cloth", "textures": {"mask": "textures/jacket_mask.png"}}]}))
            merged_spec, merged_maps = merge_outfit(folder, spec, maps, root / "work")
            got = json.loads(merged_spec.read_text())
            self.assertEqual(got["character"], "bruce")
            self.assertEqual({m["material_name"]: m["kind"] for m in got["materials"]}, {"Hair": "hair", "Jacket": "cloth"})
            self.assertEqual(sorted(p.name for p in (merged_maps / "textures").iterdir()), ["hair.png", "jacket_mask.png"])
            # Re-running replaces the merged maps (no stale files, no errors on existing links).
            merge_outfit(folder, spec, maps, root / "work")


if __name__ == "__main__":
    unittest.main()
