#!/usr/bin/env python3
"""Agent Bridge on a local computer: run_bridge.py start (CA, TLS gateway, session, pairing code),
a simulated device over pinned TLS, limits, wake-up, and the scripted MCP agent (when the MCP SDK
is installed). Uses 127.0.0.1 and a temporary bridge home; no network beyond loopback."""
import base64
import hashlib
import hmac
import http.client
import json
import os
import shutil
import socket
import ssl
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools" / "agent_bridge"
sys.path.insert(0, str(TOOLS))
from store import proposal_auth_message  # noqa: E402

PNG = b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR" + (2).to_bytes(4, "big") * 2 + b"\x08\x06\x00\x00\x00" + b"\x00" * 4
MATERIAL = 'material:7:0:1 {"publication":"3","version":"5","baseColor":[0.2,0.3,0.4],"roughness":0.5,"metallic":0}'


def free_port():
    s = socket.socket()
    s.bind(("127.0.0.1", 0))
    port = s.getsockname()[1]
    s.close()
    return port


def have_mcp():
    try:
        import mcp  # noqa: F401
        return True
    except ImportError:
        return False


class GatewayTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not shutil.which("openssl"):
            try:
                import cryptography  # noqa: F401
            except ImportError:
                raise unittest.SkipTest("neither openssl nor cryptography available")
        cls.tmp = tempfile.TemporaryDirectory()
        cls.home = Path(cls.tmp.name) / "home"
        project = Path(cls.tmp.name) / "game"
        project.mkdir()
        (project / "game.json").write_text('{"id":"com.example.test","name":"Test"}')
        cls.port = free_port()
        cls.wake_out = Path(cls.tmp.name) / "woken.txt"
        wake = "%s -c \"import os;open(%r,'a').write(os.environ['AIVERSE_FEEDBACK_ID']+chr(10))\"" % (
            sys.executable, str(cls.wake_out))
        cls.proc = subprocess.Popen(
            [sys.executable, str(TOOLS / "run_bridge.py"), "--home", str(cls.home), "start",
             "--project", str(project), "--build", "a" * 40, "--host", "127.0.0.1", "--port", str(cls.port),
             "--code-file", str(Path(cls.tmp.name) / "code"), "--quiet", "--wake", wake],
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        line = cls.proc.stdout.readline()
        if '"listening": true' not in line:
            cls.proc.kill()
            raise RuntimeError("bridge did not start: " + line + cls.proc.stdout.read()[-2000:])
        cls.code = (Path(cls.tmp.name) / "code").read_text().strip()
        cls.project = hashlib.sha256((project / "game.json").read_bytes()).hexdigest()
        cls.ctx = ssl.create_default_context(cafile=str(cls.home / "ca.pem"))

    @classmethod
    def tearDownClass(cls):
        cls.proc.terminate()
        try:
            cls.proc.wait(10)
        except subprocess.TimeoutExpired:
            cls.proc.kill()
        cls.proc.stdout.close()
        cls.tmp.cleanup()

    def post(self, path, data, token=None, ctx=None, raw=None):
        c = http.client.HTTPSConnection("127.0.0.1", self.port, context=ctx or self.ctx, timeout=10)
        headers = {"Content-Type": "application/json"}
        if token:
            headers["Authorization"] = "Bearer " + token
        c.request("POST", path, body=raw if raw is not None else json.dumps(data).encode(), headers=headers)
        r = c.getresponse()
        body = r.read()
        return r.status, (json.loads(body) if body else None)

    def test_1_files_private_and_no_secret_output(self):
        if os.name == "posix":
            for name in ("ca.key", "server.key", "agent.token", "state.json", "mcp.json", "bridge.db"):
                self.assertEqual(os.stat(self.home / name).st_mode & 0o077, 0, name)
        cfg = (self.home / "mcp.json").read_text()
        self.assertNotIn((self.home / "agent.token").read_text().strip(), cfg)
        self.assertRegex(self.code, r"^[A-Z2-9]{4}-[A-Z2-9]{4}$")

    def test_2_untrusted_certificate_refused(self):
        with self.assertRaises(ssl.SSLError):
            self.post("/v1/pair", {}, ctx=ssl.create_default_context())

    def test_3_health_and_limits(self):
        c = http.client.HTTPSConnection("127.0.0.1", self.port, context=self.ctx, timeout=10)
        c.request("GET", "/v1/health")
        self.assertEqual(c.getresponse().status, 200)
        status, _ = self.post("/v1/pair", None, raw=b"x" * 4096)
        self.assertEqual(status, 413)

    def test_4_full_flow(self):
        build = "a" * 40
        bad = self.post("/v1/pair", {"code": "AAAA-AAAA", "build": build, "project": self.project})
        self.assertEqual(bad[0], 400)
        status, paired = self.post("/v1/pair", {"code": self.code.lower(), "build": build, "project": self.project})
        self.assertEqual(status, 200, paired)
        token = paired["device_token"]
        self.assertEqual(self.post("/v1/pair", {"code": self.code, "build": build, "project": self.project})[0], 400)
        task = "Marked units are too dark\n" + MATERIAL + "\n"
        fb = {"feedback_id": "f" * 32, "epoch": 1, "serial": 9, "tick": 120, "revision": 0, "task": task,
              "original": base64.b64encode(PNG).decode(), "marked": base64.b64encode(PNG).decode()}
        status, res = self.post("/v1/feedback", fb, token)
        self.assertEqual((status, res["duplicate"]), (200, False))
        for _ in range(50):
            if self.wake_out.exists():
                break
            time.sleep(0.1)
        self.assertEqual(self.wake_out.read_text().split(), ["f" * 32])
        if not have_mcp():
            print("MCP SDK not installed: scripted agent part NOT RUN")
            return
        agent = subprocess.run([sys.executable, str(TOOLS / "e2e_agent.py"), "--home", str(self.home),
                                "--feedback", "f" * 32], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               text=True, timeout=120)
        self.assertEqual(agent.returncode, 0, agent.stdout)
        self.assertIn("livepatch_propose", agent.stdout)
        status, queue = self.post("/v1/patches", {}, token)
        self.assertEqual(status, 200)
        pid = queue[0]["id"]
        self.assertIn("Brightened", queue[0]["note"])
        status, prop = self.post("/v1/patch", {"patch_id": pid}, token)
        self.assertEqual(status, 200)
        payload = json.loads(base64.b64decode(prop["payload"]))
        self.assertEqual(prop["envelope"]["target"], "material:7:0:1")
        self.assertEqual((payload["publication"], payload["version"]), ("3", "5"))
        self.assertAlmostEqual(payload["baseColor"][0], 0.32, places=5)
        mac = hmac.new(token.encode(), proposal_auth_message("f" * 32, prop["envelope"], prop["expires"], []),
                       hashlib.sha256).hexdigest()
        self.assertEqual(mac, prop["mac"])
        status, _ = self.post("/v1/receipt", {"patch_id": pid, "status": "accepted", "receipt": "ok"}, token)
        self.assertEqual(status, 200)
        agent = subprocess.run([sys.executable, "-c", (
            "import sys;sys.path.insert(0,%r);from store import Store;import json;"
            "s=Store(%r);t=open(%r).read().strip();print(json.dumps(s.list_patches(t)))") % (
            str(TOOLS), str(self.home / "bridge.db"), str(self.home / "agent.token"))],
            stdout=subprocess.PIPE, text=True)
        self.assertEqual(json.loads(agent.stdout)[0]["status"], "accepted")

    def test_5_pairing_attempts_limited(self):
        statuses = [self.post("/v1/pair", {"code": "ZZZZ-ZZZZ", "build": "a" * 40, "project": self.project})[0]
                    for _ in range(7)]
        self.assertIn(429, statuses)


if __name__ == "__main__":
    unittest.main(verbosity=2)
