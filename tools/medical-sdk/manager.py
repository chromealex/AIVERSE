"""Per-user Studio plugin operations. Only trusted host configuration selects a feed."""
import contextlib
import io
import json
import os
from pathlib import Path
import re
import ssl
import sys
import tempfile
from urllib.parse import urljoin, urlsplit

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "pkg"))
import aiverse_pkg as pkg
import package as sdk


@contextlib.contextmanager
def exclusive(root):
    root.mkdir(parents=True, exist_ok=True)
    with (root / ".manager.lock").open("a+b") as lock:
        try:
            if os.name == "nt":
                import msvcrt
                lock.seek(0)
                msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError as exc:
            raise ValueError("Plugin Manager is busy. Retry shortly.") from exc
        yield


def release(index):
    if index["id"] != sdk.ID or index["abi"] != sdk.ABI:
        raise ValueError("Incompatible plugin catalog")
    item = index["builds"].get(sdk.TARGET)
    if item is None:
        return None
    pkg.parse_version(item["version"])
    if (not re.fullmatch(r"[0-9a-f]{64}", item["sha256"])
            or not re.fullmatch(r"[A-Za-z0-9_-][A-Za-z0-9_.-]*\.zip", item["archive"])
            or not 0 < item["size"] <= 300 << 20):
        raise ValueError("Invalid plugin release")
    return item


REPO = "chromealex/AIVERSE"
RELEASES = "https://github.com/" + REPO + "/releases/download/plugin-medical-sdk-v"


def github_catalog(bundled):
    # Engine, museum and plugin releases share a repository. Never use /latest.
    best = bundled
    current = release(best)
    floor = pkg.parse_version(current["version"]) if current else (-1, -1, -1)
    page = 1
    while True:
        rows = json.loads(pkg.fetch_bytes(
            f"https://api.github.com/repos/{REPO}/releases?per_page=100&page={page}"))
        for row in rows:
            match = re.fullmatch(r"plugin-medical-sdk-v(\d+\.\d+\.\d+)", row["tag_name"])
            if not match or row["draft"] or row["prerelease"]:
                continue
            version = match[1]
            if pkg.parse_version(version) <= floor:
                continue
            index = json.loads(pkg.fetch_bytes(RELEASES + version + "/catalog.json"))
            if index.get("abi") != sdk.ABI:
                continue
            item = release(index)
            if not item:
                continue
            if item["version"] != version:
                raise ValueError("Release tag and catalog disagree")
            best, floor = index, pkg.parse_version(version)
        if len(rows) < 100:
            return best
        page += 1


def catalog(cache, refresh):
    bundled = json.loads((HERE / "catalog.json").read_bytes())
    source = os.environ.get("AIVERSE_STUDIO_PLUGIN_CATALOG")
    if source is None:
        saved = cache / "github.json"
        index = json.loads(saved.read_bytes()) if saved.is_file() else bundled
        if refresh:
            index = github_catalog(index)
            pkg.write_json(saved, index)
        item = release(index)
        if not item:
            return None, "", "GitHub"
        return item, RELEASES + item["version"] + "/" + item["archive"], "GitHub · " + REPO
    if source.startswith("https://"):
        saved = cache / (sdk.digest(source.encode()) + ".json")
        if not refresh and not saved.is_file():
            return None, "", urlsplit(source).hostname
        index = json.loads(pkg.fetch_bytes(source) if refresh else saved.read_bytes())
        item = release(index)
        if refresh:
            pkg.write_json(saved, index)
        return item, urljoin(source, item["archive"]) if item else "", urlsplit(source).hostname
    if not Path(source).is_absolute():
        raise ValueError("Use an HTTPS catalog or an absolute catalog path")
    item = release(json.loads(pkg.fetch_bytes(source)))
    folder = Path(source).parent
    return item, str(folder / item["archive"]) if item else "", str(folder)


def manage(action):
    root = sdk.home()
    target = root / sdk.ID
    backup = root / (sdk.ID + ".previous")
    cache = root / ".downloads"
    if action != "status" and backup.exists():
        sdk.check_owned(backup)
        if target.exists():
            sdk.check(target)
            sdk.remove_owned(backup)
        else:
            sdk.check(backup)
            backup.rename(target)
    if action == "removeDependent":
        child = root / "hospital-sdk"
        owned = {"plugin.module", "plugin.json", "panel.js", "panel.css"}
        if (child.is_symlink() or not child.is_dir() or {p.name for p in child.iterdir()} != owned
                or any(p.is_symlink() or not p.is_file() for p in child.iterdir())
                or json.loads((child / "plugin.json").read_text())["id"] != child.name):
            raise ValueError("Unrecognized files in dependent package")
        # Retire only this package. A running process keeps its mapped module until restart.
        with tempfile.TemporaryDirectory(dir=root) as temp:
            child.rename(Path(temp) / child.name)
        return manage("status")
    if action == "remove":
        sdk.remove()
    installed = ""
    warning = ""
    if target.exists() or target.is_symlink():
        try:
            installed = sdk.check(target)["version"]
            pkg.parse_version(installed)
        except Exception as error:
            if action not in ("refresh", "status"):
                raise
            return dict(installed="unknown", target=sdk.TARGET, warning=str(error), cached=False,
                        latest="", update=False, source="", size=0)
    try:
        item, url, source = catalog(cache, action == "refresh")
    except Exception as error:
        if action not in ("status", "remove"):
            raise
        item, source, warning = None, "", str(error)
    if backup.exists():
        warning = "Interrupted update. Check for updates to recover."
    latest = item["version"] if item else ""
    update = bool(item and installed and pkg.parse_version(latest) > pkg.parse_version(installed))
    archive = cache / (item["sha256"] + ".zip") if item else None
    cached = bool(archive and archive.is_file() and archive.stat().st_size == item["size"]
                  and pkg.sha256_file(archive) == item["sha256"])
    if action in ("download", "install", "update"):
        if not item:
            raise ValueError("No compatible release for " + sdk.TARGET)
        if action == "update" and not update:
            raise ValueError("No newer compatible release")
        if action == "install" and installed:
            raise ValueError("Already installed")
        if not cached:
            cache.mkdir(parents=True, exist_ok=True)
            with tempfile.TemporaryDirectory(dir=cache) as temp:
                staged = Path(temp) / "download.zip"
                pkg.download(url, staged, item["sha256"], item["size"], lambda _: None)
                if staged.stat().st_size != item["size"]:
                    raise ValueError("Unexpected download size")
                staged.replace(archive)
        if action != "download":
            sdk.install(archive, expected_version=latest, replace_version=installed or None)
        return manage("status")
    return dict(installed=installed, target=sdk.TARGET, latest=latest, source=source,
                size=item["size"] if item else 0, cached=cached, update=update, warning=warning)


def read_panel(folder, open_entry=False):
    if folder.is_symlink() or not re.fullmatch(r"[a-z0-9][a-z0-9-]{0,63}", folder.name):
        raise ValueError("Invalid panel folder")

    def read(name, limit):
        path = folder / name
        if path.is_symlink() or not path.is_file() or path.stat().st_size > limit:
            raise ValueError("Invalid panel file")
        with path.open("rb") as stream:
            data = stream.read(limit + 1)
        if not data or len(data) > limit:
            raise ValueError("Invalid panel size")
        return data

    info = json.loads(read("panel.json", 16384))
    if not isinstance(info, dict) or info.get("abi") != "aiverse-panel-1" or info.get("id") != folder.name:
        raise ValueError("Invalid panel manifest")
    result = {"id": folder.name}
    for key, limit in (("title", 80), ("version", 40), ("description", 1200)):
        field = info.get(key)
        if not isinstance(field, str) or not field.strip() or len(field) > limit:
            raise ValueError("Invalid panel metadata")
        field.encode("utf-8")
        result[key] = field
    if open_entry:
        data = read("panel.html", 1 << 20)
        if sdk.digest(data) != info.get("sha256"):
            raise ValueError("Panel integrity check failed")
        result["html"] = data.decode("utf-8")
    return result


def panels(home):
    result = []
    try:
        for folder in home.iterdir():
            try:
                result.append(read_panel(folder))
            except (OSError, ValueError, RecursionError):
                continue
            if len(result) == 64:
                break
    except OSError:
        pass
    return sorted(result, key=lambda x: x["id"])


if __name__ == "__main__":
    try:
        # Python.org macOS builds may have no CA bundle until Install Certificates runs.
        if (sys.platform == "darwin" and not ssl.get_default_verify_paths().cafile
                and Path("/etc/ssl/cert.pem").is_file()):
            os.environ.setdefault("SSL_CERT_FILE", "/etc/ssl/cert.pem")
        _, flag, action = sys.argv
        panel_id = action[10:] if re.fullmatch(r"openPanel:[a-z0-9][a-z0-9-]{0,63}", action) else ""
        if flag != "--json" or not panel_id and action not in ("status", "refresh", "download", "install", "update", "remove", "removeDependent"):
            raise ValueError("Invalid plugin operation")
        lock = contextlib.nullcontext() if panel_id or action == "status" else exclusive(sdk.home())
        with lock, contextlib.redirect_stdout(io.StringIO()):
            result = manage("status" if panel_id else action)
            result["panels"] = panels(sdk.home())
            if panel_id:
                result["panel"] = read_panel(sdk.home() / panel_id, True)
        print(json.dumps({"result": result}))
    except Exception as error:
        print(json.dumps({"error": str(error)}))
        sys.exit(1)
