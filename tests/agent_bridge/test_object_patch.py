import base64
import json
import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]/"tools"/"agent_bridge"))
from store import Store, BridgeError
import pack_object

IMAGE=base64.b64encode(b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR"+
                       (1).to_bytes(4,"big")*2+b"\x08\x06\x00\x00\x00"+b"\x00"*4).decode()


class ObjectPatchTests(unittest.TestCase):
    def test_pack_rules(self):
        data=json.loads(pack_object.build("entity:12:3",[pack_object.parse_set("Transform.pos=1,0,2.5"),
                                                         pack_object.parse_set("Unit.hp=40")]))
        self.assertEqual(data["ops"][0]["value"],[1,0,2.5])
        self.assertEqual(data["ops"][1]["value"],40)
        self.assertEqual(json.loads(pack_object.build("world",[pack_object.parse_spawn("marine:1:4,0,2")]))["ops"][0]["owner"],1)
        bad=[("world",[{"op":"remove"}]),("entity:012:3",[{"op":"remove"}]),("entity:1:2",[]),
             ("entity:1:2",[{"op":"remove"},{"op":"remove"}]),("entity:1:2",[{"op":"spawn","type":"a","owner":0,"point":[0,0,0]}]),
             ("entity:1:2",[{"op":"set","component":"../x","field":"y","value":1}]),("entity:1:2",[{"op":"exec"}])]
        for target,ops in bad:
            with self.assertRaises(pack_object.PackError): pack_object.build(target,ops)
        with self.assertRaises(pack_object.PackError): pack_object.number("1e3")
        with self.assertRaises(pack_object.PackError): pack_object.build("entity:1:2",[{"op":"remove"}]*17)

    def test_store_accepts_object_kind_and_carries_map_diff(self):
        with tempfile.TemporaryDirectory() as tmp:
            store=Store(pathlib.Path(tmp)/"bridge.sqlite")
            s=store.create_session("a"*40,"b"*64)
            agent,device=s["agent_token"],s["device_token"]
            fb="1"*32
            store.submit_feedback(device,fb,1,7,42,0,"move this unit",IMAGE,IMAGE)
            payload=base64.b64encode(pack_object.build("entity:5:0",[pack_object.parse_set("Transform.pos=3,0,4")])).decode()
            pid="2"*32
            self.assertEqual(store.propose_patch(agent,fb,pid,"Object","entity:5:0",payload)["status"],"queued")
            store.report_patch(device,pid,"accepted","receipt")
            diff=base64.b64encode(b"--- a/maps/duel.json\n+++ b/maps/duel.json\n").decode()
            files=[{"path":"maps/duel.json","sha256":"0"*64,"bytes":1}]
            self.assertEqual(store.record_project_patch(agent,pid,files,diff)["status"],"proposed")
            with self.assertRaises(BridgeError):
                store.propose_patch(agent,fb,"3"*32,"NativeCode","entity:5:0",payload)


if __name__=="__main__":
    unittest.main()
