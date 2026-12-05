"""Record and validate test provenance. A digest is integrity, not trusted attestation."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def git(root, *args):
    return subprocess.check_output(["git", *args], cwd=root, text=True).strip()

def checkout_errors(root, head="HEAD", clean=True):
    """Validation reads the worktree, so it must represent the requested commit."""
    try:
        actual = git(root, "rev-parse", "HEAD^{commit}")
        requested = git(root, "rev-parse", "--verify", "--end-of-options", head + "^{commit}")
        errors = []
        if requested != actual:
            errors.append("requested head differs from checked-out HEAD")
        if clean and git(root, "status", "--porcelain", "--untracked-files=all"):
            errors.append("strict verification requires clean checkout")
        return errors
    except (OSError, subprocess.CalledProcessError):
        return ["cannot verify Git checkout"]

# Paths that may change after a test without invalidating it: records about features and tests
# (manifests, handoffs, evidence) and the two shared status registries that every feature edits
# (roadmap and feature policy). The registries are checked on HEAD by feature_policy readiness,
# not by a recorded test run.
RECORD_FOLDERS = ("docs/features/", "docs/agent-handoffs/", "docs/handoffs/", "docs/handoff/", "docs/evidence/")
RECORD_FILES = ("docs/devlog/systems.json", "docs/agents/feature-policy.json")

def is_record(path):
    return path.startswith(RECORD_FOLDERS) or path in RECORD_FILES
# A SHA quoted in a commit message must be at least this long to identify the tested commit.
MIN_RECORDED_SHA = 9
_message_cache = {}

def _git_ok(root, *args, env=None):
    return subprocess.run(["git", *args], cwd=root, stdout=subprocess.DEVNULL,
                          stderr=subprocess.DEVNULL, env=env).returncode == 0

def _git_out(root, *args, env=None):
    return subprocess.run(["git", *args], cwd=root, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                          text=True, env=env, check=True).stdout

def recorded_in_history(root, sha):
    """True when a commit message reachable from HEAD names the SHA (squash records)."""
    key = (str(Path(root).resolve()), _git_out(root, "rev-parse", "HEAD").strip())
    if key not in _message_cache:
        text = _git_out(root, "log", "--format=%B", "HEAD")
        _message_cache[key] = set(re.findall(r"(?<![0-9a-f])[0-9a-f]{%d,40}(?![0-9a-f])" % MIN_RECORDED_SHA, text))
    names = _message_cache[key]
    return any(sha.startswith(name) for name in names if len(name) >= MIN_RECORDED_SHA)

def provenance(root, sha):
    """How the tested commit is linked to the checked-out history, or None when it is not.

    ancestor: the commit is in HEAD's history (merge or fast-forward).
    published: the commit is on a fetched origin branch (the source branch of a squash).
    recorded: a commit message in HEAD's history names the commit (squash record).
    The commit object itself must exist locally in every case, because the tree is compared next.
    """
    if not _git_ok(root, "cat-file", "-e", sha + "^{commit}"):
        return None
    if _git_ok(root, "merge-base", "--is-ancestor", sha, "HEAD"):
        return "ancestor"
    if _git_out(root, "for-each-ref", "--contains", sha, "--count=1", "--format=%(refname)", "refs/remotes/origin/").strip():
        return "published"
    if recorded_in_history(root, sha):
        return "recorded"
    return None

def freshness_paths(root, report, scope):
    """Code paths whose content must be identical in the tested commit and HEAD.

    The feature's declared changed_paths plus repository files named in the test command,
    minus evidence-only records. None means no code scope was declared: compare the whole tree.
    """
    if scope is None:
        return None
    paths = {p for p in scope if isinstance(p, str) and not is_record(p)}
    for arg in report.get("argv") or []:
        if not isinstance(arg, str) or not arg or arg.startswith("-") or len(arg) > 1024 or re.search(r"[\s$*?]", arg) \
                or Path(arg).is_absolute() or ".." in Path(arg).parts or is_record(arg):
            continue
        try:
            if (Path(root) / arg).is_file():
                paths.add(Path(arg).as_posix())
        except OSError:
            continue
    return sorted(paths) or None

LANDING_WINDOW = 40
_landing_cache = {}

def landing(root, sha, paths):
    """Diagnostic for stale evidence: the first first-parent commit of HEAD whose feature paths
    equal the tested commit's (where the tested code entered main) and how many later first-parent
    commits changed those paths. Returns (None, None) when no commit in the window matches."""
    key = (str(Path(root).resolve()), sha, tuple(paths))
    if key not in _landing_cache:
        env = dict(os.environ, GIT_LITERAL_PATHSPECS="1")
        when = int(_git_out(root, "show", "-s", "--format=%ct", sha).strip())
        candidates = _git_out(root, "log", "--first-parent", "--reverse", "--format=%H", f"--since=@{when - 86400}",
                              "HEAD", "--", *paths, env=env).split()
        found = next((c for c in candidates[:LANDING_WINDOW]
                      if _git_ok(root, "diff", "--quiet", sha, c, "--", *paths, env=env)), None)
        later = None
        if found:
            later = len(_git_out(root, "rev-list", "--first-parent", found + "..HEAD", "--", *paths, env=env).split())
        _landing_cache[key] = (found, later)
    return _landing_cache[key]

def validate_report(report, root, verify_git=False, scope=None):
    """Validate one test report; scope is the owning manifest's changed_paths (None: whole tree)."""
    if not isinstance(report, dict) or set(report) != {"sha", "argv", "exit_code", "log", "sha256"}:
        return ["invalid test report fields"]
    errors = []
    sha = report["sha"]
    if not isinstance(sha, str) or not re.fullmatch("[0-9a-f]{40}", sha):
        errors.append("invalid tested SHA")
    elif verify_git:
        errors.extend(checkout_errors(root))
        try:
            link = provenance(root, sha)
            if link is None:
                if _git_ok(root, "cat-file", "-e", sha + "^{commit}"):
                    errors.append("tested SHA is not reachable from HEAD or a remote branch and no commit in HEAD's history records it")
                else:
                    errors.append("tested SHA is not a commit in this clone")
            else:
                paths = freshness_paths(root, report, scope)
                env = dict(os.environ, GIT_LITERAL_PATHSPECS="1")
                changed = _git_out(root, "diff", "--name-only", "--no-renames", sha, "HEAD", "--",
                                   *(paths or []), env=env).splitlines()
                stale = [p for p in changed if not is_record(p)]
                if stale:
                    where = "whole tree" if paths is None else "feature paths"
                    note = ""
                    if paths is not None:
                        found, later = landing(root, sha, paths)
                        note = (f"; tested code landed in {found[:9]}, {later} later commit(s) changed these paths"
                                if found else "; no main commit after the test has the tested feature paths")
                    errors.append(f"tested tree differs from HEAD ({where}, {len(stale)} path(s){note}): "
                                  + ", ".join(stale[:10]))
        except (OSError, subprocess.CalledProcessError):
            errors.append("cannot verify tested SHA against Git history")
    argv = report["argv"]
    if not isinstance(argv, list) or not argv or not all(isinstance(x, str) and x.strip() for x in argv):
        errors.append("missing test command")
    if type(report["exit_code"]) is not int or report["exit_code"] != 0:
        errors.append("test did not exit successfully")
    log = report["log"]
    if not isinstance(log, str) or not log.startswith("docs/evidence/") or ".." in Path(log).parts:
        return errors + ["invalid test log path"]
    target = (root / log).resolve()
    if not target.is_relative_to(root.resolve()) or not target.is_file():
        return errors + ["missing test log"]
    if digest(target) != report["sha256"]:
        errors.append("test log digest mismatch")
    return errors

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--id", required=True)
    parser.add_argument("--root", type=Path, default=Path.cwd())
    parser.add_argument("command", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    if not re.fullmatch(r"[a-z0-9][a-z0-9-]*", args.id):
        parser.error("invalid report id")
    command = args.command[1:] if args.command[:1] == ["--"] else args.command
    if not command:
        parser.error("missing command")
    root = args.root.resolve()
    if git(root, "status", "--porcelain"):
        parser.error("test recording requires clean checkout")
    sha = git(root, "rev-parse", "HEAD")
    done = subprocess.run(command, cwd=root, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if git(root, "rev-parse", "HEAD") != sha or git(root, "status", "--porcelain"):
        parser.error("test changed checkout; refusing to record provenance")
    folder = root / "docs/evidence"
    folder.mkdir(parents=True, exist_ok=True)
    log = folder / (args.id + ".log.txt")
    report = folder / (args.id + ".json")
    if log.exists() or report.exists():
        parser.error("report already exists; use a unique id")
    log.write_bytes(done.stdout)
    report.write_text(json.dumps(dict(sha=sha, argv=command, exit_code=done.returncode,
        log=log.relative_to(root).as_posix(), sha256=digest(log)), indent=2) + "\n", encoding="utf-8")
    print(report.relative_to(root))
    return done.returncode if done.returncode >= 0 else 1

if __name__ == "__main__":
    sys.exit(main())
