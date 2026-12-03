"""Offline manager lifecycle, release selection and interrupted replacement."""
import json
import os
from pathlib import Path
import sys
import tempfile
from unittest.mock import patch
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools/medical-sdk"))
import manager as m
from manager import sdk, pkg


def fails(action):
    try:
        m.manage(action)
    except (OSError, ValueError, pkg.PkgError):
        return
    raise AssertionError(action + " should fail")


with tempfile.TemporaryDirectory() as tmp:
    base = Path(tmp)
    home = base / "plugins"
    index = base / "catalog.json"
    target = home / sdk.ID
    os.environ.update(AIVERSE_STUDIO_PLUGIN_HOME=str(home), AIVERSE_STUDIO_PLUGIN_CATALOG=str(index),
                      AIVERSE_PACKAGES_OFFLINE="1")

    def publish(version, inner=None):
        archive = base / ("plugin-" + version + ".zip")
        data = {name: (name + version).encode() for name in sdk.FILES}
        info = dict(id=sdk.ID, target=sdk.TARGET, abi=sdk.ABI, version=inner or version,
                    files={name: sdk.digest(value) for name, value in data.items()})
        with zipfile.ZipFile(archive, "w") as z:
            for name, value in data.items():
                z.writestr(sdk.ID + "/" + name, value)
            z.writestr(sdk.ID + "/plugin.json", json.dumps(info))
        item = dict(version=version, size=archive.stat().st_size, archive=archive.name,
                    sha256=pkg.sha256_file(archive))
        catalog = dict(id=sdk.ID, abi=sdk.ABI, builds={sdk.TARGET: item})
        index.write_text(json.dumps(catalog))
        return catalog

    first = publish("1.0.0")
    assert not m.manage("status")["installed"] and not home.exists()
    assert m.manage("download")["cached"] and not target.exists()
    (base / "plugin-1.0.0.zip").unlink()
    assert m.manage("install")["installed"] == "1.0.0"
    fails("update")
    publish("1.1.0", "1.0.0")
    fails("update")
    publish("1.1.0")
    (base / "plugin-1.1.0.zip").write_bytes(b"damaged")
    fails("update")
    assert sdk.check(target)["version"] == "1.0.0"
    newer = publish("1.1.0")
    assert m.manage("refresh")["update"]
    extra = target / "notes.txt"
    extra.write_text("user file")
    fails("update")
    fails("remove")
    assert extra.read_text() == "user file"
    extra.unlink()
    rename = Path.rename

    def fail_stage(path, dest):
        if dest == target and path.name == sdk.ID:
            raise OSError("simulated rename failure")
        return rename(path, dest)

    with patch.object(Path, "rename", fail_stage):
        fails("update")
    assert sdk.check(target)["version"] == "1.0.0"
    target.rename(home / (sdk.ID + ".previous"))
    assert m.manage("refresh")["installed"] == "1.0.0"
    assert m.manage("update")["installed"] == "1.1.0"
    index.write_text(json.dumps(first))
    fails("update")
    assert not m.manage("status")["update"]
    assert not m.manage("remove")["installed"] and not target.exists()
    rows = [dict(tag_name=tag, draft=False, prerelease=preview) for tag, preview in
            [("v9.0.0", False), ("plugin-medical-sdk-v1.2.0", True), ("plugin-medical-sdk-v1.1.0", False)]]
    with patch.object(pkg, "fetch_bytes", side_effect=[json.dumps(rows), json.dumps(newer)]) as fetch:
        assert m.github_catalog(first) == newer
        assert fetch.call_args.args == (m.RELEASES + "1.1.0/catalog.json",)
    print("PASS download, offline install, checksums, rollback, crash recovery, update, downgrade refusal, removal, GitHub tags")
