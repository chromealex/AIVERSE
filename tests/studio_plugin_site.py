"""Check the rendered site against the exact catalog shipped in Studio."""
import json
from pathlib import Path
import sys

root = Path(__file__).resolve().parents[1]
out = Path(sys.argv[1])
catalog = json.loads((root / "tools/medical-sdk/catalog.json").read_text())
build = catalog["builds"]["darwin-arm64"]
tag = "v" + build["version"]
release = "https://github.com/chromealex/AIVERSE-SDK-Medical/releases/"
languages = list((root / "site/i18n").glob("*.json"))
for file in languages:
    labels = json.loads(file.read_text())
    folder = out if file.stem == "en" else out / file.stem
    listing = (folder / "catalog.html").read_text()
    page = (folder / "plugins.html").read_text()
    assert 'href="plugins.html">' + labels["catNames"]["plugins"] in listing
    assert 'href="catalog.html">' + labels["pluginPage"]["packages"] in page
    assert 'href="plugins.html" aria-current="page"' in page
    assert 'data-plugin-index=' in page and 'AIVERSE-PACKAGES/main/index.json' in page
    assert 'fetch(cfg.index' in page and 'index.plugins.map' in page
    assert release + "download/" + tag + "/" + build["archive"] in page
    assert release + "tag/" + tag in page and build["sha256"] in page
    assert "python3 package.py install" in page and "Window → Plugin Manager" in page
    image = page.split('class="plugin-preview" href="')[1].split('"')[0]
    assert image.endswith("/medical-cutaway.png") and "BodyParts3D" in page
    assert (folder / image).is_file()
print("PASS localized plugin pages, navigation, preview, release URL and hash:", len(languages))
