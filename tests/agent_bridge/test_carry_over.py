import base64
import hashlib
import json
import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]/"tools"/"agent_bridge"))
from store import Store, BridgeError, project_path
import lua_policy

IMAGE=base64.b64encode(b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR"+
                       (1).to_bytes(4,"big")*2+b"\x08\x06\x00\x00\x00"+b"\x00"*4).decode()
PAYLOAD=base64.b64encode(b"candidate").decode()
DIFF=base64.b64encode(b"--- a/native/income/Income.cpp\n+++ b/native/income/Income.cpp\n").decode()


def entry(path, data=b"x"):
    return {"path":path,"sha256":hashlib.sha256(data).hexdigest(),"bytes":len(data)}


class CarryOverTests(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.store=Store(pathlib.Path(self.tmp.name)/"bridge.sqlite")
        s=self.store.create_session("a"*40,"b"*64)
        self.agent,self.device=s["agent_token"],s["device_token"]
        self.fb="1"*32
        self.store.submit_feedback(self.device,self.fb,1,7,42,0,"make income faster",IMAGE,IMAGE)

    def patch(self, pid, status):
        self.store.propose_patch(self.agent,self.fb,pid,"PresentationSettings","prisma-graph:3",PAYLOAD)
        if status: self.store.report_patch(self.device,pid,status,"receipt")

    def test_accepted_patch_carries_over(self):
        pid="2"*32
        self.patch(pid,"accepted")
        files=[entry("native/income/Income.cpp"),entry("native/income/CMakeLists.txt"),entry("ui/hud.lua")]
        self.assertEqual(self.store.record_project_patch(self.agent,pid,files,DIFF)["status"],"proposed")
        self.assertEqual(self.store.record_project_patch(self.agent,pid,list(reversed(files)),DIFF)["status"],"proposed")
        with self.assertRaises(BridgeError): self.store.record_project_patch(self.agent,pid,files[:1],DIFF)
        with self.assertRaises(BridgeError): self.store.record_project_patch(self.device,pid,files,DIFF)
        with self.assertRaises(BridgeError): self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"build-1")
        with self.assertRaises(BridgeError): self.store.mark_project_patch(self.agent,pid,"applied","short")
        self.assertEqual(self.store.mark_project_patch(self.agent,pid,"applied","c"*40)["status"],"applied")
        with self.assertRaises(BridgeError): self.store.mark_project_patch(self.agent,pid,"carried_over","d"*40,"build-1")
        with self.assertRaises(BridgeError): self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"../x")
        self.assertEqual(self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"build-1")["status"],"carried_over")
        with self.assertRaises(BridgeError): self.store.mark_project_patch(self.agent,pid,"refused")
        thread=self.store.history(self.agent,self.fb)
        item=thread["patches"][0]
        self.assertEqual((item["status"],item["project_patch"]["status"],item["project_patch"]["build"]),
                         ("accepted","carried_over","build-1"))
        self.assertEqual([f["path"] for f in item["project_patch"]["files"]],sorted(f["path"] for f in files))

    def test_rollback_and_pending_leave_no_project_patch(self):
        for pid,status in (("3"*32,"rolled_back"),("4"*32,"rejected"),("5"*32,"failed"),("6"*32,None)):
            self.patch(pid,status)
            with self.assertRaises(BridgeError):
                self.store.record_project_patch(self.agent,pid,[entry("native/m/M.cpp")],DIFF)
        self.assertTrue(all("project_patch" not in p for p in self.store.history(self.agent,self.fb)["patches"]))

    def test_policy_and_paths(self):
        pid="7"*32
        self.patch(pid,"accepted")
        for bad in ("scripts/game.lua","maps/../x.json","/abs/x.cpp","C:/x.cpp","a\\b.cpp","native/m/mod.dylib","./x"):
            with self.assertRaises(BridgeError,msg=bad):
                self.store.record_project_patch(self.agent,pid,[entry(bad)],DIFF)
        with self.assertRaises(BridgeError):
            self.store.record_project_patch(self.agent,pid,[entry("rules.json"),entry("rules.json")],DIFF)
        self.assertTrue(project_path("maps/arena.json") and not project_path(""))

    def test_lua_twin_travels_only_with_its_cpp(self):
        # LivePatch Stage 39: native/<module>/<id>.twin.lua is carried with that module's C++ change, never alone.
        pid="8"*32
        self.patch(pid,"accepted")
        for bad in ([entry("native/pulse/pulse.twin.lua")],
                    [entry("native/pulse/pulse.twin.lua"),entry("native/other/Other.cpp")],
                    [entry("native/pulse.twin.lua"),entry("native/sub/Pulse.cpp")],
                    [entry("scripts/pulse.twin.lua"),entry("native/pulse/Pulse.cpp")]):
            with self.assertRaises(BridgeError,msg=str(bad)):
                self.store.record_project_patch(self.agent,pid,bad,DIFF)
        ok=[entry("native/pulse/Pulse.cpp"),entry("native/pulse/pulse.twin.lua")]
        self.assertEqual(self.store.record_project_patch(self.agent,pid,ok,DIFF)["status"],"proposed")
        pid2="9"*32
        self.patch(pid2,"accepted")
        root=[entry("native/Income.cpp"),entry("native/income.twin.lua")]   # single module at the native/ root
        self.assertEqual(self.store.record_project_patch(self.agent,pid2,root,DIFF)["status"],"proposed")

    def test_lua_twin_edit_is_ported_to_cpp(self):
        # LivePatch Stage 45: an accepted lua:<id> edit is owed a C++ port carrying exactly the accepted twin,
        # and it counts as carried only with a passing --lua-twin-parity report of that build.
        twin=b"function tick(s) s.v['gold']=s.v['gold']+50 end\n"
        pid="5"*32
        self.store.propose_patch(self.agent,self.fb,pid,"Logic","lua:pulse",base64.b64encode(twin).decode())
        self.store.report_patch(self.device,pid,"accepted","receipt")
        logic=self.store.patch_state(self.agent,pid)["logic"]
        self.assertEqual((logic["state"],logic["cpp_port"]),("live_twin","required"))
        cpp=entry("native/pulse/PulseModule.cpp")
        for bad,why in (([cpp],"twin.lua"),
                        ([cpp,entry("native/pulse/pulse.twin.lua",b"function tick(s) end\n")],"differs"),
                        ([entry("native/pulse/pulse.twin.lua",twin)],"C\\+\\+"),
                        ([entry("native/pulse/pulse.twin.lua",twin),entry("native/other/Other.cpp")],"C\\+\\+")):
            with self.subTest(why=why), self.assertRaisesRegex(BridgeError,why):
                self.store.record_project_patch(self.agent,pid,bad,DIFF)
        files=[cpp,entry("native/pulse/pulse.twin.lua",twin)]
        self.assertEqual(self.store.record_project_patch(self.agent,pid,files,DIFF)["status"],"proposed")
        self.assertEqual(self.store.patch_state(self.agent,pid)["logic"]["cpp_port"],"recorded")
        self.store.mark_project_patch(self.agent,pid,"applied","c"*40)
        self.assertEqual(self.store.patch_state(self.agent,pid)["logic"]["cpp_port"],"committed")
        good={"ok":True,"ticks":1200,"twinned":["pulse"],"missing":[],"refused":[],"firstDivergence":-1,"seed":1}
        for bad in (None,dict(good,ok=False),dict(good,ticks=10),dict(good,twinned=["other"]),
                    dict(good,firstDivergence=7),dict(good,refused=["pulse"]),dict(good,ticks="1200")):
            with self.subTest(parity=bad), self.assertRaisesRegex(BridgeError,"lua-twin-parity"):
                self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"build-1",bad)
        self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"build-1",good)
        logic=self.store.patch_state(self.agent,pid)["logic"]
        self.assertEqual((logic["cpp_port"],logic["in_build"],logic["twin_parity"]["ticks"]),("in_build","build-1",1200))
        # "static" returns to the C++ hooks: nothing to port, no parity needed.
        sid="6"*32
        self.store.propose_patch(self.agent,self.fb,sid,"Logic","lua:pulse",base64.b64encode(b"static").decode())
        self.store.report_patch(self.device,sid,"accepted","receipt")
        self.assertEqual(self.store.patch_state(self.agent,sid)["logic"]["state"],"live_twin_static")
        self.store.record_project_patch(self.agent,sid,[cpp],DIFF)
        self.store.mark_project_patch(self.agent,sid,"applied","e"*40)
        self.assertEqual(self.store.mark_project_patch(self.agent,sid,"carried_over","e"*40,"build-2")["status"],"carried_over")

    def _accepted_fledge(self,pid,source):
        self.store.propose_patch(self.agent,self.fb,pid,"Logic","fledge:pulse",base64.b64encode(source).decode())
        self.store.report_patch(self.device,pid,"accepted","receipt")
        return self.store.patch_state(self.agent,pid)["logic"]

    def test_fledge_device_source_identifies_exactly_one_project_twin(self):
        source=b"fn tick(now,period,amount,pulse:long) -> long = pulse+amount\n"
        flat="native/pulse.twin.fdg"
        nested="native/pulse/pulse.twin.fdg"
        pid="a"*32
        logic=self._accepted_fledge(pid,source)
        self.assertEqual((logic["state"],logic["script"]),("live_twin","required"))
        self.assertNotIn("cpp_port",logic)
        for files in ([entry("native/pulse/Pulse.cpp")],
                      [entry("native/pulse/other.twin.fdg",source)],
                      [entry("native/other/pulse.twin.fdg",source)],
                      [entry("native/pulse/sub/pulse.twin.fdg",source)],
                      [entry("scripts/pulse.twin.fdg",source)],
                      [entry(flat,source),entry(nested,source)],
                      [entry(flat,source),entry(nested,b"other")]):
            with self.subTest(files=files), self.assertRaisesRegex(BridgeError,"twin.fdg"):
                self.store.record_project_patch(self.agent,pid,files,DIFF)
        for bad in (entry(flat,source.replace(b"+",b"-")),entry(nested,source.replace(b"\n",b"\r\n")),
                    dict(entry(nested,source),bytes=len(source)+1)):
            with self.subTest(bad=bad), self.assertRaisesRegex(BridgeError,"differs"):
                self.store.record_project_patch(self.agent,pid,[bad],DIFF)
        self.assertEqual(self.store.patch_state(self.agent,pid)["carry_over"]["state"],"none")
        # Either supported layout alone is sufficient, without C++ files.
        for patch,path in ((pid,nested),("b"*32,flat)):
            if patch!=pid:
                self._accepted_fledge(patch,source)
            self.store.record_project_patch(self.agent,patch,[entry(path,source)],DIFF)
            self.assertEqual(self.store.patch_state(self.agent,patch)["logic"]["script"],"recorded")

    def test_fledge_project_id_uses_the_same_receipt_checks(self):
        # headless_options.twin_name permits punctuation beyond Lua identifiers.
        source=b"fn tick(t,p,a,s:long) -> long = s\n"
        pid="7"*32
        self.store.propose_patch(self.agent,self.fb,pid,"Logic","fledge:custom.pack-2",base64.b64encode(source).decode())
        self.store.report_patch(self.device,pid,"accepted","receipt")
        self.assertEqual(self.store.patch_state(self.agent,pid)["logic"]["script"],"required")
        with self.assertRaises(BridgeError):
            self.store.record_project_patch(self.agent,pid,[entry("native/custom.twin.fdg",source)],DIFF)
        files=[entry("native/custom.pack-2.twin.fdg",source)]
        self.assertEqual(self.store.record_project_patch(self.agent,pid,files,DIFF)["status"],"proposed")

    def test_fledge_device_parity_is_specific_to_language_module_and_tick_count(self):
        pid="c"*32
        source=b"fn tick(t,p,a,s:long) -> long = s\n"
        self._accepted_fledge(pid,source)
        self.store.record_project_patch(self.agent,pid,[entry("native/pulse.twin.fdg",source)],DIFF)
        self.store.mark_project_patch(self.agent,pid,"applied","c"*40)
        self.assertEqual(self.store.patch_state(self.agent,pid)["logic"]["script"],"committed")
        good={"ok":True,"ticks":300,"twinned":["pulse"],"refused":[],"missing":[],"errors":[],
              "firstDivergence":-1,"seed":5,"language":"FLEDGE"}
        legacy={k:v for k,v in good.items() if k!="language"}
        for bad in (None,legacy,dict(good,language="LUA"),dict(good,ok=1),dict(good,ticks=299),
                    dict(good,ticks="300"),dict(good,ticks=300.0),dict(good,twinned="pulse"),
                    dict(good,twinned=["other"]),dict(good,firstDivergence=0),
                    dict(good,refused=["pulse"]),dict(good,missing=["pulse"])):
            with self.subTest(parity=bad), self.assertRaisesRegex(BridgeError,"fledge-twin-parity"):
                self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"build-1",bad)
        pending=self.store.patch_state(self.agent,pid)
        self.assertEqual(pending["carry_over"]["state"],"applied")
        self.assertNotIn("twin_parity",pending["logic"])
        self.store.mark_project_patch(self.agent,pid,"carried_over","c"*40,"build-1",good)
        logic=self.store.patch_state(self.agent,pid)["logic"]
        self.assertEqual((logic["script"],logic["in_build"]),("in_build","build-1"))
        parity=logic["twin_parity"]
        self.assertEqual((parity["language"],parity["ticks"],parity["twinned"]),("FLEDGE",300,["pulse"]))

    def test_fledge_device_only_exact_static_skips_source_and_parity(self):
        for suffix,source in (("d",b"static\n"),("e",b" static")):
            pid=suffix*32
            logic=self._accepted_fledge(pid,source)
            self.assertEqual(logic["script"],"required")
            with self.assertRaisesRegex(BridgeError,"twin.fdg"):
                self.store.record_project_patch(self.agent,pid,[entry("rules.json")],DIFF)
        pid="f"*32
        logic=self._accepted_fledge(pid,b"static")
        self.assertEqual(logic["state"],"live_twin_static")
        self.assertNotIn("script",logic)
        self.store.record_project_patch(self.agent,pid,[entry("rules.json")],DIFF)
        self.store.mark_project_patch(self.agent,pid,"applied","a"*40)
        result=self.store.mark_project_patch(self.agent,pid,"carried_over","a"*40,"build-2")
        self.assertEqual(result["status"],"carried_over")

    def test_lua_policy_twin_note(self):
        root=pathlib.Path(self.tmp.name)/"twins"
        (root/"native"/"pulse").mkdir(parents=True)
        (root/"native"/"pulse"/"pulse.twin.lua").write_text("function tick(s) end\n")
        (root/"rules.json").write_text("{}")
        self.assertEqual([(f["level"],f["rule"]) for f in lua_policy.audit(root)],[("note","lua-twin")])
        self.assertEqual(lua_policy.main([str(root)]),0)
        (root/"rules.json").write_text(json.dumps({"scripts":["native/pulse/pulse.twin.lua"]}))
        self.assertIn(("error","gameplay-lua"),[(f["level"],f["rule"]) for f in lua_policy.audit(root)])

    def test_lua_policy_audit(self):
        root=pathlib.Path(self.tmp.name)/"project"
        (root/"maps").mkdir(parents=True)
        (root/"ui").mkdir()
        (root/"scripts"/"view").mkdir(parents=True)
        (root/"rules.json").write_text(json.dumps({"scripts":["scripts/game.lua"],"viewScripts":["scripts/view/hud.lua","ui/menu.lua"]}))
        (root/"maps"/"a.json").write_text(json.dumps({"scripts":["scripts/map.lua"]}))
        for f in ("scripts/game.lua","scripts/map.lua","scripts/view/hud.lua","ui/menu.lua","ui/extra.lua","scripts/stray.lua"):
            (root/f).write_text("-- x\n")
        found={(f["rule"],f.get("script",f["file"])) for f in lua_policy.audit(root)}
        self.assertEqual(found,{("gameplay-lua","scripts/game.lua"),("gameplay-lua","scripts/map.lua"),
                                ("presentation-lua","scripts/view/hud.lua"),("unclassified-lua","scripts/stray.lua")})
        self.assertEqual(lua_policy.main([str(root)]),1)
        (root/"rules.json").write_text(json.dumps({"viewScripts":["ui/menu.lua"]}))
        (root/"maps"/"a.json").write_text("{}")
        for f in ("scripts/game.lua","scripts/map.lua","scripts/view/hud.lua","scripts/stray.lua"):
            (root/f).unlink()
        self.assertEqual(lua_policy.audit(root),[])
        self.assertEqual(lua_policy.main([str(root)]),0)

    def test_lua_policy_repository_projects(self):
        repo=pathlib.Path(__file__).resolve().parents[2]
        lab=repo/"tests"/"checksums"/"games"/"lua_lab"
        for project,registration in [(lab,"lab"),(lab/"bench","bench")]:
            self.assertEqual(lua_policy.audit(project),[])
            self.assertEqual(lua_policy.main([str(project)]),0)
            rules=json.loads((project/"rules.json").read_text(encoding="utf-8"))
            self.assertEqual(rules["fledgeRules"],[registration])
            self.assertNotIn("scripts",rules)
            self.assertFalse(list(project.rglob("*.lua")))
        # gameplay ported to C++ native modules (2026-12-05): no simulation Lua left
        ported=[repo/"examples"/"genres"/"rts"/g for g in ("idle","city-builder","tower-defense","colony","survival",
                                                           "survivors","moba","action-rpg")]
        ported+=[repo/"demos"/d for d in ("order-upgrade","campaign-encounter","selection-targeting")]
        for project in ported:
            errors=[f for f in lua_policy.audit(project) if f["level"]=="error"]
            self.assertEqual(errors,[],project.name)
            self.assertTrue((project/"native"/"CMakeLists.txt").is_file(),project.name)


if __name__=="__main__":
    unittest.main()
