"""Run setup-fledge against a local Git remote and an offline Cargo stand-in."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


SCRIPT = Path(__file__).with_name("setup-fledge.sh")
REPO = "https://github.com/chromealex/fledge"
CARGO = """#!/usr/bin/env bash
set -eu
[[ "$*" == "build --locked --release --bin fledge" ]]
[[ "$CARGO_TARGET_DIR" == "$PWD/target" ]]
mkdir -p target/release
cat > target/release/fledge <<'EXE'
#!/usr/bin/env bash
set -eu
if [[ "$*" == "--version" ]]; then
    echo "$TEST_VERSION"
    exit 0
fi
[[ "$*" == "fetch --locked" && -f fledge.lock && ! -e "$FLEDGE_HOME/populated" ]]
mkdir -p "$FLEDGE_HOME"
echo "$PWD" > "$FLEDGE_HOME/populated"
[[ "$TEST_FETCH" == ok ]]
EXE
chmod +x target/release/fledge
"""


class Setup(unittest.TestCase):
    def setUp(self):
        work = tempfile.TemporaryDirectory()
        self.addCleanup(work.cleanup)
        self.root = Path(work.name).resolve() / "two words"
        scripts = self.root / ".github/scripts"
        scripts.mkdir(parents=True)
        shutil.copyfile(SCRIPT, scripts / SCRIPT.name)
        cargo = scripts / "cargo"
        cargo.write_text(CARGO)
        cargo.chmod(0o755)
        self.engine = self.root / "engine/fledge"
        (self.engine / "generated").mkdir(parents=True)
        remote = self.root / "source"
        remote.mkdir()
        self.output = self.root / "job"
        self.output.write_text("before=1\n")
        self.env = dict(os.environ, GITHUB_ENV=str(self.output), RUNNER_TEMP=str(self.root),
                        GITHUB_ACTIONS="false",
                        GIT_CONFIG_COUNT="1", GIT_CONFIG_KEY_0=f"url.{remote.as_uri()}.insteadOf",
                        GIT_CONFIG_VALUE_0=REPO, GIT_ALLOW_PROTOCOL="file", GIT_CONFIG_GLOBAL=os.devnull,
                        GIT_CONFIG_NOSYSTEM="1", PATH=str(scripts) + os.pathsep + os.environ["PATH"],
                        TEST_FETCH="ok", FLEDGE_HOME=str(self.root / "old-store"))
        def git(*args):
            return subprocess.check_output(["git", *args], cwd=remote, env=self.env, text=True).strip()
        git("init", "-q")
        git("-c", "user.name=Fixture", "-c", "user.email=fixture@example.invalid",
            "commit", "-q", "--allow-empty", "-m", "fixture")
        self.rev = git("rev-parse", "HEAD")
        version = f"fledge 1.0.0 ({self.rev[:10]})"
        self.env["TEST_VERSION"] = version
        (self.engine / "generated/VERSION").write_bytes((version + "\r\n").encode())
        self.entry = f'[[package]]\nsource = "git+{REPO}"\nrev = "{self.rev}"\n'
        self.lock = self.engine / "fledge.lock"
        self.lock.write_text(self.entry * 2)

    def invoke(self, error=None):
        previous = self.output.read_text()
        result = subprocess.run(["bash", ".github/scripts/setup-fledge.sh"], cwd=self.root, env=self.env,
                                text=True, capture_output=True, timeout=30)
        if str(self.root) in result.stdout + result.stderr:
            self.fail("runner path appeared in setup output")
        if error:
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(error, result.stderr)
            self.assertTrue(self.output.read_text() == previous)
            return
        self.assertEqual(result.returncode, 0, result.stderr)
        entries = self.output.read_text()[len(previous):].splitlines()
        exported = dict(line.split("=", 1) for line in entries)
        self.assertEqual(set(exported), {"FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE"})
        source = Path(exported["NEMI_FLEDGE_SOURCE"])
        home = Path(exported["FLEDGE_HOME"])
        self.assertTrue(source / "target/release/fledge" == Path(exported["FLEDGE"]))
        self.assertTrue((home / "populated").read_text().strip() == str(self.engine))
        self.assertTrue(home.parent == source.parent and source.parent.parent == self.root)
        return source

    def test_isolated_repeat(self):
        self.assertTrue(self.invoke() != self.invoke())

    def test_unrelated_or_ambiguous_pin(self):
        self.lock.write_text(self.entry.replace(REPO, "https://example.invalid"))
        self.invoke("expected one full public commit")
        suffix = "1" if self.rev[-1] == "0" else "0"
        self.lock.write_text(self.entry + self.entry.replace(self.rev, self.rev[:-1] + suffix))
        self.invoke("expected one full public commit")

    def test_wrong_full_checkout(self):
        # Even a checkout matching the short suffix must match the full lock.
        proxy = self.root / ".github/scripts/git"
        self.env["REAL_GIT"] = shutil.which("git")
        self.env["WRONG_SHA"] = self.rev[:10] + "0" * 30
        proxy.write_text("""#!/usr/bin/env bash
if [[ "$*" == *"rev-parse HEAD" ]]; then
    echo "$WRONG_SHA"
else
    exec "$REAL_GIT" "$@"
fi
""")
        proxy.chmod(0o755)
        self.invoke("compiler commit mismatch")

    def test_failed_install_keeps_job_env(self):
        self.env["TEST_FETCH"] = "fail"
        self.invoke("locked package fetch failed")
        self.env["TEST_VERSION"] = "unexpected"
        self.invoke("compiler version mismatch")


if __name__ == "__main__":
    unittest.main()
