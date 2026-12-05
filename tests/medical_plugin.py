"""Exercise one unmodified MCP host across install, rejection and uninstall."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import zipfile

root = Path(__file__).resolve().parents[1]
host, module, web = sys.argv[1:4]
manager = root / "tools/medical-sdk/package.py"
expected = {"anatomy_atlas_preview", "medical_viewer_preview"}


def tools():
    messages = [{"id": 1, "method": "initialize", "params": {"protocolVersion": "2024-11-05",
                 "capabilities": {}, "clientInfo": {"name": "sdk", "version": "1"}}},
                {"method": "notifications/initialized"}, {"id": 2, "method": "tools/list", "params": {}}]
    proc = subprocess.run([host, "--engine", str(root), "--port", "0", "--no-editor"],
                          input="".join(json.dumps(dict(m, jsonrpc="2.0"))+"\n" for m in messages),
                          capture_output=True, check=True, text=True, timeout=60)
    names = [t["name"] for r in map(json.loads, proc.stdout.splitlines()) if r.get("id") == 2
             for t in r["result"]["tools"]]
    assert "modeling_preview" in names and len(set(names)) == len(names), proc.stderr
    return set(names)


def run(*args, fail=False):
    proc = subprocess.run([sys.executable, "-B", manager, *args], timeout=120)
    assert (proc.returncode != 0) == fail


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    plugins = work / "plugins"
    os.environ["AIVERSE_STUDIO_PLUGIN_HOME"] = str(plugins)
    archive = work / "sdk.zip"
    if len(sys.argv) == 4:
        clean = tools()
        assert not clean.intersection(expected)
    run("build", module, web, archive)
    run("install", archive)
    if len(sys.argv) > 4:
        assert sys.argv[4] in {"medical_viewer", "anatomy_atlas"}
        subprocess.run([sys.executable, "-B", root / "tests/modeling" / (sys.argv[4]+"_mcp.py"),
                        host, root], check=True, timeout=180)
    else:
        run("install", archive)
        assert tools() == clean | expected
        folder = plugins / "medical-sdk"
        metadata = folder / "plugin.json"
        original = metadata.read_bytes()
        info = json.loads(original)
        info["abi"] = "incompatible"
        metadata.write_text(json.dumps(info))
        assert tools() == clean
        metadata.write_bytes(original)
        (folder / "panel.js").write_text("invalid")
        assert tools() == clean
        run("remove")
        assert tools() == clean
        with zipfile.ZipFile(archive) as src, zipfile.ZipFile(work / "bad.zip", "w") as out:
            for name in src.namelist():
                out.writestr(name, b"invalid" if name.endswith("/panel.css") else src.read(name))
        run("install", work / "bad.zip", fail=True)
        assert not folder.exists()
        print("PASS optional SDK installation, idempotency, isolation, corruption, ABI and removal")
