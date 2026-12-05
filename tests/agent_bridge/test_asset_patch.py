import json
import pathlib
import struct
import sys
import unittest

sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]/"tools"/"agent_bridge"))
import pack_asset
from store import PATCH_KINDS

WAV=b"RIFF"+b"\x00"*40
OBJ=b"v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n"


def header(packet, magic):
    n=struct.unpack("<I",packet[len(magic):len(magic)+4])[0]
    return json.loads(packet[len(magic)+4:len(magic)+4+n]), packet[len(magic)+4+n:]


class AssetPackTests(unittest.TestCase):
    def test_model(self):
        p=pack_asset.model_packet("model:crate","crate.obj",OBJ)
        h,body=header(p,pack_asset.MODEL_MAGIC)
        self.assertEqual(h,{"format":"obj","bytes":len(OBJ)})
        self.assertEqual(body,OBJ)
        for target,name,data in (("model:crate","crate.gltf",OBJ),("sound:x","a.obj",OBJ),
                                 ("model:crate","a.glb",OBJ),("model:../x","a.obj",OBJ),("model:a","a.obj",b"x")):
            with self.assertRaises(pack_asset.PackError): pack_asset.model_packet(target,name,data)

    def test_sound(self):
        p=pack_asset.sound_packet("sound:shot",[WAV,b"OggS"+b"\x00"*20])
        h,body=header(p,pack_asset.SOUND_MAGIC)
        self.assertEqual(h,{"clips":[len(WAV),24]})
        self.assertEqual(len(body),len(WAV)+24)
        for target,clips in (("sound:",[WAV]),("sound:x",[]),("sound:x",[b"MZ"+b"\x00"*20]),("sound:x",[WAV]*9)):
            with self.assertRaises(pack_asset.PackError): pack_asset.sound_packet(target,clips)

    def test_kinds(self):
        self.assertTrue({"Object","Model","Sound"}<=PATCH_KINDS)


if __name__=="__main__":
    unittest.main()
