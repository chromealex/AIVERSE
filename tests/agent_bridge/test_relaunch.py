"""LivePatch Stage 36: owner options (preview / relaunch), relaunch bundle upload, relaunch steps, device routes."""
import base64
import hashlib
import hmac
import json
import pathlib
import struct
import sys
import tempfile
import unittest

sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]/"tools"/"agent_bridge"))
from store import Store, BridgeError, proposal_auth_message, parse_relaunch
import relaunch

IMAGE=base64.b64encode(b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR"+
                       (1).to_bytes(4,"big")*2+b"\x08\x06\x00\x00\x00"+b"\x00"*4).decode()
BUILD,PROJECT="a"*40,"b"*64


def bundle(patch,tick=42,build=BUILD,project=PROJECT,save=b"SAVE-STATE",preview=True,**override):
    header={"version":1,"patchId":patch,"buildSha":build,"projectHash":project,"tick":tick,
            "checksum":"0"*16,"stateChecksum":"1"*16,"saveBytes":len(save),
            "saveSha256":hashlib.sha256(save).hexdigest(),
            "preview":{"tick":tick,"target":"native:pulse","payloadSha256":"","state":["2"*16],
                       "probes":["native:pulse/pulse"],"values":[[4]]} if preview else None}
    header.update(override)
    text=json.dumps(header,separators=(",",":")).encode()
    return b"LPRLN1\n"+struct.pack("<I",len(text))+text+save


class RelaunchTests(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory()
        self.db=pathlib.Path(self.tmp.name)/"bridge.sqlite"
        self.store=Store(self.db)
        s=self.store.create_session(BUILD,PROJECT)
        self.agent,self.device=s["agent_token"],s["device_token"]
        self.fb="1"*32
        self.store.submit_feedback(self.device,self.fb,1,7,42,0,"pulse twice as strong",IMAGE,IMAGE)
        self.payload=base64.b64encode(b'{"period":10,"amount":4}').decode()

    def tearDown(self):
        self.tmp.cleanup()

    def propose(self,pid,options=("preview","relaunch")):
        return self.store.propose_patch(self.agent,self.fb,pid,"Logic","native:pulse",self.payload,
                                        list(options) if options is not None else None)

    def test_options_are_canonical_logic_only_and_mac_covered(self):
        pid="2"*32
        self.assertEqual(self.propose(pid,("relaunch","preview"))["options"],["preview","relaunch"])
        self.assertEqual(self.propose(pid)["status"],"queued")   # idempotent
        with self.assertRaises(BridgeError): self.propose(pid,("preview",))   # conflict with recorded options
        for bad in (["later"],["preview","preview"],"preview",[1]):
            with self.assertRaises(BridgeError): self.store.propose_patch(self.agent,self.fb,"3"*32,"Logic","rules",self.payload,bad)
        with self.assertRaises(BridgeError):
            self.store.propose_patch(self.agent,self.fb,"3"*32,"Material","m:1",self.payload,["preview"])
        got=self.store.get_patch(self.device,pid)
        self.assertEqual(got["options"],["preview","relaunch"])
        message=proposal_auth_message(got["feedback_id"],got["envelope"],got["expires"],got["options"])
        self.assertTrue(message.endswith(b"\noptions:preview,relaunch"))
        self.assertEqual(got["mac"],hmac.new(self.device.encode(),message,hashlib.sha256).hexdigest())
        plain=proposal_auth_message(got["feedback_id"],got["envelope"],got["expires"])
        self.assertNotEqual(got["mac"],hmac.new(self.device.encode(),plain,hashlib.sha256).hexdigest())
        # Without options the MAC message is unchanged (Stage 1-35 devices).
        pid2="4"*32
        self.propose(pid2,None)
        got2=self.store.get_patch(self.device,pid2)
        self.assertEqual(got2["options"],[])
        self.assertEqual(got2["mac"],hmac.new(self.device.encode(),proposal_auth_message(
            got2["feedback_id"],got2["envelope"],got2["expires"]),hashlib.sha256).hexdigest())

    def test_preview_receipt_names_the_option(self):
        pid="2"*32
        self.propose(pid)
        with self.assertRaises(BridgeError): self.store.report_patch(self.device,pid,"accepted","r")   # no option named
        with self.assertRaises(BridgeError): self.store.report_patch(self.device,pid,"accepted","r","relaunch")
        self.assertEqual(self.store.report_patch(self.device,pid,"accepted","preview checked","preview")["option"],"preview")
        with self.assertRaises(BridgeError): self.store.report_patch(self.device,pid,"accepted","preview checked","")
        self.assertEqual(self.store.list_patches(self.agent)[0]["option"],"preview")
        # The C++ form is still the persisted form; gameplay Lua never is.
        diff=base64.b64encode(b"--- a/native/pulse/PulseModule.cpp\n").decode()
        self.store.record_project_patch(self.agent,pid,[{"path":"native/pulse/PulseModule.cpp","sha256":"0"*64,"bytes":1}],diff)
        pid3="5"*32
        self.store.propose_patch(self.agent,self.fb,pid3,"Logic","rules",self.payload,None)
        with self.assertRaises(BridgeError): self.store.report_patch(self.device,pid3,"accepted","r","preview")   # not offered
        self.store.report_patch(self.device,pid3,"rejected","r")

    def test_relaunch_bundle_flow(self):
        pid="2"*32
        self.propose(pid)
        data=bundle(pid)
        with self.assertRaises(BridgeError): self.store.report_patch(self.device,pid,"relaunch","r","relaunch")   # no bundle yet
        for bad in (bundle(pid,tick=41),bundle(pid,build="c"*40),bundle("9"*32),bundle(pid,project="d"*64),
                    data[:-1],b"LPRLX1\n"+data[7:],bundle(pid,extra=1),bundle(pid,saveSha256="0"*64)):
            with self.assertRaises(BridgeError): self.store.submit_relaunch(self.device,pid,base64.b64encode(bad).decode())
        enc=base64.b64encode(data).decode()
        with self.assertRaises(BridgeError): self.store.submit_relaunch(self.agent,pid,enc)   # device only
        first=self.store.submit_relaunch(self.device,pid,enc)
        self.assertFalse(first["duplicate"])
        self.assertTrue(self.store.submit_relaunch(self.device,pid,enc)["duplicate"])
        with self.assertRaises(BridgeError):
            self.store.submit_relaunch(self.device,pid,base64.b64encode(bundle(pid,save=b"OTHER")).decode())
        self.assertEqual(self.store.report_patch(self.device,pid,"relaunch","bundle uploaded","relaunch")["status"],"relaunch")
        # the C++ project patch is recorded for the relaunch-chosen patch
        diff=base64.b64encode(b"--- a/native/pulse/PulseModule.cpp\n").decode()
        self.assertEqual(self.store.record_project_patch(self.agent,pid,
            [{"path":"native/pulse/PulseModule.cpp","sha256":"0"*64,"bytes":1}],diff)["status"],"proposed")
        info=self.store.get_relaunch(self.agent,pid)
        self.assertEqual((info["tick"],info["status"],info["from_build"],info["preview"]),(42,"uploaded",BUILD,True))
        self.assertNotIn("bundle_base64",info)
        self.assertEqual(base64.b64decode(self.store.get_relaunch(self.agent,pid,True)["bundle_base64"]),data)
        with self.assertRaises(BridgeError): self.store.get_relaunch(self.device,pid)
        report={"restored":True,"comparable":True,"equal":False,"differences":[{"probe":"native:pulse/cfg.amount"}]}
        with self.assertRaises(BridgeError): self.store.mark_relaunch(self.agent,pid,"restored","b-2",report)   # not built yet
        self.assertEqual(self.store.mark_relaunch(self.agent,pid,"built","b-2")["status"],"built")
        with self.assertRaises(BridgeError): self.store.mark_relaunch(self.agent,pid,"restored","b-3",report)  # other build
        with self.assertRaises(BridgeError): self.store.mark_relaunch(self.agent,pid,"restored","b-2",{"x":1})
        self.assertEqual(self.store.mark_relaunch(self.agent,pid,"restored","b-2",report)["status"],"restored")
        item=self.store.history(self.agent,self.fb)["patches"][0]
        self.assertEqual(item["option"],"relaunch")
        self.assertEqual(item["relaunch"]["report"],report)
        self.assertEqual(item["relaunch"]["build"],"b-2")

    def test_relaunch_requires_offer(self):
        pid="2"*32
        self.propose(pid,("preview",))
        with self.assertRaises(BridgeError):
            self.store.submit_relaunch(self.device,pid,base64.b64encode(bundle(pid)).decode())

    def test_relaunch_tool(self):
        pid="2"*32
        path=pathlib.Path(self.tmp.name)/"r.lprl"
        path.write_bytes(bundle(pid,preview=False))
        self.assertEqual(relaunch.main(["inspect",str(path)]),0)
        cmds=relaunch.android_commands(path,"com.aiverse.game","R58X")
        self.assertEqual(cmds[0][:3],["adb","-s","R58X"])
        self.assertIn("files/livepatch/relaunch.lprl",cmds[2])
        with self.assertRaises(BridgeError): relaunch.android_commands(path,"com.x;rm -rf")
        self.assertEqual(relaunch.main(["android-deploy","--bundle",str(path),"--package","com.aiverse.game","--dry-run"]),0)
        self.assertIsNone(parse_relaunch(bundle(pid,preview=False))["preview"])

    def test_store_upgrades_earlier_schema(self):
        import sqlite3
        old=pathlib.Path(self.tmp.name)/"old.sqlite"
        db=sqlite3.connect(old)
        db.executescript("""CREATE TABLE bridge_patches(session TEXT NOT NULL, id TEXT NOT NULL, feedback TEXT NOT NULL,
            envelope TEXT NOT NULL, payload BLOB NOT NULL, created INTEGER NOT NULL,
            status TEXT NOT NULL DEFAULT 'queued', receipt TEXT NOT NULL DEFAULT '', PRIMARY KEY(session,id));""")
        db.close()
        Store(old)
        db=sqlite3.connect(old)
        columns={r[1] for r in db.execute("PRAGMA table_info(bridge_patches)")}
        db.close()
        self.assertTrue({"options","choice"}<=columns)


if __name__=="__main__":
    unittest.main()
