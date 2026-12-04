import base64
import hashlib
import hmac
import time
import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]/"tools"/"agent_bridge"))
from store import Store, BridgeError, proposal_auth_message
from package_plugin import package
from pack_texture import packet

# Header-only synthetic fixture; the mailbox does not decode PNG.
IMAGE=base64.b64encode(b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR"+
                       (1).to_bytes(4,"big")*2+b"\x08\x06\x00\x00\x00"+b"\x00"*4).decode()
PAYLOAD=base64.b64encode(b"material candidate").decode()


class BridgeTests(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.db=pathlib.Path(self.tmp.name)/"bridge.sqlite"
        self.store=Store(self.db)
        self.one=self.store.create_session("a"*40,"b"*64)
        self.two=self.store.create_session("c"*40,"d"*64)
        self.agent=self.one["agent_token"]
        self.device=self.one["device_token"]
        self.fb="1"*32
        self.patch="2"*32

    def submit(self, token=None, task="fix"):
        return self.store.submit_feedback(token or self.device,self.fb,1,7,42,0,task,IMAGE,IMAGE)

    def test_roundtrip(self):
        self.assertFalse(self.submit()["duplicate"])
        self.assertTrue(self.submit()["duplicate"])
        with self.assertRaises(BridgeError): self.submit(task="different")
        self.assertEqual(self.store.list_feedback(self.agent)[0]["tick"],42)
        self.assertEqual(self.store.get_feedback(self.agent,self.fb,"marked"),base64.b64decode(IMAGE))
        self.assertEqual(self.store.propose_patch(self.agent,self.fb,self.patch,"Material","material:wood",PAYLOAD)["status"],"queued")
        proposal=self.store.get_patch(self.device,self.patch)
        self.assertTrue(proposal["requires_local_approval"])
        self.assertGreater(proposal["expires"],int(time.time()))
        message=proposal_auth_message(self.fb,proposal["envelope"],proposal["expires"])
        self.assertEqual(proposal["mac"],hmac.new(self.device.encode(),message,hashlib.sha256).hexdigest())
        tampered=dict(proposal["envelope"],target="material:other")
        self.assertNotEqual(proposal["mac"],hmac.new(self.device.encode(),
            proposal_auth_message(self.fb,tampered,proposal["expires"]),hashlib.sha256).hexdigest())
        self.assertEqual(proposal["envelope"]["scope"]["sessionId"],self.one["session"])
        self.assertEqual(proposal["envelope"]["payloadSha256"],hashlib.sha256(b"material candidate").hexdigest())
        self.store.report_patch(self.device,self.patch,"accepted","verified locally")
        self.assertEqual(Store(self.db).list_patches(self.agent)[0]["status"],"accepted")
        with self.assertRaises(BridgeError): self.store.report_patch(self.device,self.patch,"failed","changed")
        with self.assertRaises(BridgeError): self.store.get_patch(self.device,self.patch)

    def test_roles_and_sessions(self):
        with self.assertRaises(BridgeError): self.submit(self.agent)
        self.submit()
        self.assertEqual(self.store.list_feedback(self.two["agent_token"]),[])
        with self.assertRaises(BridgeError): self.store.get_feedback(self.two["agent_token"],self.fb)
        with self.assertRaises(BridgeError): self.store.list_feedback(self.device)
        with self.assertRaises(BridgeError): self.store.propose_patch(self.device,self.fb,self.patch,"Material","wood",PAYLOAD)
        with self.assertRaises(BridgeError): self.store.propose_patch(self.agent,self.fb,self.patch,"NativeCode","wood",PAYLOAD)
        with self.assertRaises(BridgeError): self.store.propose_patch(self.agent,self.fb,self.patch,"Material","../file",PAYLOAD)
        self.store.revoke(self.one["session"])
        with self.assertRaises(BridgeError): self.store.identity(self.agent)
        self.assertEqual(self.store.purge_expired(),1)
        self.assertEqual(self.store.identity(self.two["agent_token"])["role"],"agent")

    def test_pairing_single_use_and_exact_build(self):
        grant=self.store.create_pairing(self.agent)
        with self.assertRaises(BridgeError):
            self.store.create_pairing(self.device)
        with self.assertRaises(BridgeError):
            self.store.redeem_pairing(grant["code"],"c"*40,"b"*64)
        with self.assertRaises(BridgeError):
            self.store.redeem_pairing(grant["code"],"a"*40,"d"*64)
        paired=self.store.redeem_pairing(grant["code"],"a"*40,"b"*64)
        self.assertEqual(paired["session"],self.one["session"])
        with self.assertRaises(BridgeError):
            self.store.identity(self.device)
        self.assertEqual(self.store.identity(paired["device_token"])["role"],"device")
        with self.assertRaises(BridgeError):
            self.store.redeem_pairing(grant["code"],"a"*40,"b"*64)
        with self.assertRaises(BridgeError):
            self.store.create_pairing(self.agent)
        self.store.submit_feedback(paired["device_token"],self.fb,1,7,42,0,"fix",IMAGE,IMAGE)
        self.assertEqual(self.store.list_feedback(self.agent)[0]["id"],self.fb)

    def test_pairing_expiry_and_revocation(self):
        grant=self.store.create_pairing(self.agent)
        with self.store.transaction() as db:
            db.execute("UPDATE bridge_pairing SET expires=0 WHERE session=?",(self.one["session"],))
        with self.assertRaises(BridgeError):
            self.store.redeem_pairing(grant["code"],"a"*40,"b"*64)
        grant=self.store.create_pairing(self.agent)
        self.store.revoke(self.one["session"])
        with self.assertRaises(BridgeError):
            self.store.redeem_pairing(grant["code"],"a"*40,"b"*64)

    def test_imported_texture_packet(self):
        image=base64.b64decode(IMAGE)
        raw=packet("12","4",{"color":image,"ao":image})
        self.assertTrue(raw.startswith(b"LPIMG1\n"))
        n=int.from_bytes(raw[7:11],"little")
        import json
        header=json.loads(raw[11:11+n])
        self.assertEqual(header["publication"],"12")
        self.assertEqual([x["output"] for x in header["maps"]],["ao","color"])
        self.assertEqual(raw[11+n:],image+image)
        with self.assertRaises(ValueError): packet("01","4",{"color":image})
        with self.assertRaises(ValueError): packet("12","4",{"../file":image})
        with self.assertRaises(ValueError): packet("12","4",{"normal":b"\xff\xd8"+b"0"*8})
        self.submit()
        self.store.propose_patch(self.agent,self.fb,self.patch,"Texture","material:1:0:2",base64.b64encode(raw).decode())
        proposal=self.store.get_patch(self.device,self.patch)
        self.assertEqual(base64.b64decode(proposal["payload"]),raw)
        self.assertEqual(proposal["envelope"]["payloadSha256"],hashlib.sha256(raw).hexdigest())

    def test_plugin(self):
        out=pathlib.Path(self.tmp.name)/"plugin"
        package("https://bridge.example.invalid/mcp",out)
        self.assertIn("api_key",(out/"mcp.json").read_text())
        self.assertNotIn(self.agent,(out/"mcp.json").read_text())
        with self.assertRaises(ValueError): package("http://bridge.example.invalid/mcp",out/"bad")


if __name__=="__main__":
    unittest.main()
