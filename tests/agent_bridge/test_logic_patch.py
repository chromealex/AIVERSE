import base64
import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]/"tools"/"agent_bridge"))
from store import Store, BridgeError
import pack_logic

IMAGE=base64.b64encode(b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR"+
                       (1).to_bytes(4,"big")*2+b"\x08\x06\x00\x00\x00"+b"\x00"*4).decode()


class LogicPatchTests(unittest.TestCase):
    def test_pack_rules_grammar(self):
        data=json.loads(pack_logic.build("rules",[pack_logic.parse_set("mushroom:move.speed=3.5"),
                                                  pack_logic.parse_set("a.b:weapons.0.damage=3")]))
        self.assertEqual(data["set"][0],{"type":"mushroom","field":"move.speed","value":3.5})
        self.assertEqual(data["set"][1]["type"],"a.b")
        for bad in ["x:name=1","x:health.max=0","x:sight=-1","x:sight=1e3","x:weapons.01.damage=1",
                    "x:move.speed=0","x:scripts=1"]:
            with self.assertRaises(pack_logic.PackError): pack_logic.build("rules",[pack_logic.parse_set(bad)])
        with self.assertRaises(pack_logic.PackError): pack_logic.build("rules",[])
        with self.assertRaises(pack_logic.PackError): pack_logic.build("rules",[pack_logic.parse_set("x:sight=1")]*65)
        self.assertEqual(json.loads(pack_logic.build("native:mod",config_text='{"rate": 2}')),{"rate":2})
        with self.assertRaises(pack_logic.PackError): pack_logic.build("native:mod",config_text="[1]")
        with self.assertRaises(pack_logic.PackError): pack_logic.build("graph/../x",config_text="{}")

    def test_fledge_file_roundtrip(self):
        with tempfile.TemporaryDirectory() as work:
            path=pathlib.Path(work)/"test module.twin.fdg"
            source="// Доход\r\nfn tick(now,rate,resource,amount:long) -> long = amount\r\n".encode()
            for payload in (source,b"static"):
                path.write_bytes(payload)
                output=io.StringIO()
                with contextlib.redirect_stdout(output):
                    self.assertEqual(pack_logic.main(["fledge:sample-1.v2","--script",str(path)]),0)
                self.assertEqual(json.loads(output.getvalue()),{
                    "kind":"Logic","target":"fledge:sample-1.v2",
                    "payload_base64":base64.b64encode(payload).decode()})
            for args in (["fledge:x"],["rules","--script",str(path)],
                         ["native:x","--script",str(path)],["fledge:x","--config",str(path)],
                         ["fledge:x","--script",str(path),"--set","x:sight=1"],
                         ["fledge:x","--script",str(path),"--config",str(path)]):
                out,err=io.StringIO(),io.StringIO()
                with contextlib.redirect_stdout(out),contextlib.redirect_stderr(err):
                    self.assertEqual(pack_logic.main(args),2)
                self.assertEqual(out.getvalue(),"")
                self.assertNotIn(str(path),err.getvalue())

    def test_fledge_envelope_limits(self):
        target="fledge:"+"a"*57
        header=b"fn tick(now,rate,resource,amount:long) -> long = amount\n//"
        full=header+b"x"*(262144-len(header))
        self.assertEqual(pack_logic.build(target,script=full),full)
        for payload in (None,b"",b"\t\r\n",b"static\n",b" static",b"\x00",header+b"\xff",full+b"x"):
            with self.assertRaises(pack_logic.PackError):
                pack_logic.build(target,script=payload)
        for name in ("","..",".","a..b","a.","a:b","a/b","a\\b","é","a"*58):
            with self.assertRaises(pack_logic.PackError):
                pack_logic.build("fledge:"+name,script=header)
        for name in ("lua:x","rules","native:x"):
            with self.assertRaises(pack_logic.PackError):
                pack_logic.build(name,script=header)

    def test_store_accepts_logic_kind_and_carries_rules_diff(self):
        with tempfile.TemporaryDirectory() as tmp:
            store=Store(pathlib.Path(tmp)/"bridge.sqlite")
            s=store.create_session("a"*40,"b"*64)
            agent,device=s["agent_token"],s["device_token"]
            fb="1"*32
            store.submit_feedback(device,fb,1,7,42,0,"mushrooms are too slow",IMAGE,IMAGE)
            payload=base64.b64encode(pack_logic.build("rules",[pack_logic.parse_set("mushroom:move.speed=3")])).decode()
            pid="2"*32
            self.assertEqual(store.propose_patch(agent,fb,pid,"Logic","rules",payload)["status"],"queued")
            store.report_patch(device,pid,"accepted","receipt")
            diff=base64.b64encode(b"--- a/rules.json\n+++ b/rules.json\n").decode()
            files=[{"path":"rules.json","sha256":"0"*64,"bytes":1}]
            self.assertEqual(store.record_project_patch(agent,pid,files,diff)["status"],"proposed")
            pid2="3"*32
            self.assertEqual(store.propose_patch(agent,fb,pid2,"Logic","rules",payload)["status"],"queued")
            store.report_patch(device,pid2,"accepted","receipt")
            with self.assertRaises(BridgeError):   # gameplay Lua is never the persisted form
                store.record_project_patch(agent,pid2,[{"path":"scripts/ai.lua","sha256":"0"*64,"bytes":1}],diff)


if __name__=="__main__":
    unittest.main()
