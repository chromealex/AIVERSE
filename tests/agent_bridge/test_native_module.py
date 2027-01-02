import base64
import hashlib
import json
import pathlib
import subprocess
import sys
import tempfile
import unittest

ROOT=pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/"tools"/"agent_bridge"))
from store import Store
import carry_over
import native_module
import pack_logic

IMAGE=base64.b64encode(b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR"+
                       (1).to_bytes(4,"big")*2+b"\x08\x06\x00\x00\x00"+b"\x00"*4).decode()
PARAMS=["period:int=20:1","amount:fixed=1.5:0","unit:type=mushroom"]
LOGIC={"SETUP":'state.values["pulse"] = 0;\n',
       "TICK":'const int64_t period = state.values.at("cfg.period");\n'
              'if (int64_t(sim.tick()) % period == 0) state.values["pulse"] += state.values.at("cfg.amount");\n'}
TWIN_TICK="if now%second==0 { return state+third }\nreturn state\n"


def project(tmp,rules='// demo\n{\n  "types": {}\n}\n'):
    p=pathlib.Path(tmp)/"repo"/"game"
    p.mkdir(parents=True)
    (p/"rules.json").write_text(rules)
    return p


def write(base,changes):
    for rel,_,new in changes:
        (base/rel).parent.mkdir(parents=True,exist_ok=True)
        (base/rel).write_text(new)


class NativeModuleTests(unittest.TestCase):
    def test_golden_module_matches_generator(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=project(tmp)
            changes=native_module.generate(p,"pulse",[native_module.parse_param(x) for x in PARAMS],
                                           "Pulse (LivePatch Stage 34 golden)",LOGIC,fledge=False)
            cpp={rel:new for rel,_,new in changes}["native/pulse/PulseModule.cpp"]
            self.assertEqual(cpp,(ROOT/"tests/livepatch/generated/PulseModule.cpp").read_text())
            self.assertIn("NEMI_NATIVE_MODULE_EXPORT(pulse, 1, createPulseModule)",cpp)   # Stage 35 hot library
            v2=dict(LOGIC,TICK=LOGIC["TICK"].replace("+= state","+= 2 * state"))
            q=project(pathlib.Path(tmp)/"v2")
            cpp2={rel:new for rel,_,new in native_module.generate(q,"pulse",[native_module.parse_param(x) for x in PARAMS],
                                                                   "Pulse (LivePatch Stage 34 golden)",v2)}
            self.assertEqual(cpp2["native/pulse/PulseModule.cpp"],
                             (ROOT/"tests/livepatch/generated/v2/PulseModule.cpp").read_text())
            self.assertIn("nemi_native_module(ID pulse VERSION 1 ENTRY createPulseModule",
                          {rel:new for rel,_,new in changes}["native/pulse/CMakeLists.txt"])
            rules={rel:new for rel,_,new in changes}["rules.json"]
            self.assertTrue(rules.startswith("// demo\n{\n  \"nativeModules\": [{\"id\": \"pulse\""))

    def test_default_pulse_is_fledge_and_preserves_edited_twin(self):
        params = [native_module.parse_param(x) for x in PARAMS]
        with tempfile.TemporaryDirectory() as tmp:
            p = project(tmp)
            changes = native_module.generate(p, "pulse", params, twin_tick=TWIN_TICK)
            for mode in (None, True):
                self.assertEqual(changes, native_module.generate(p, "pulse", params,
                                                                 twin_tick=TWIN_TICK, fledge=mode))
            self.assertEqual({name for name, _, _ in changes}, {
                "native/project_native.fdg", "native/pulse/pulse.twin.fdg", "rules.json"})
            write(p, changes)
            self.assertEqual(native_module.generate(p, "pulse", params), [])
            twin = p / "native/pulse/pulse.twin.fdg"
            edited = twin.read_text().replace("state+third", "state+2*third")
            twin.write_text(edited)
            updated = native_module.generate(p, "pulse", params)
            self.assertEqual([name for name, _, _ in updated], ["native/project_native.fdg"])
            write(p, updated)
            self.assertEqual(twin.read_text(), edited)
            self.assertIn("state+2*third", (p / "native/project_native.fdg").read_text())
            self.assertEqual(native_module.generate(p, "pulse", params), [])
            for options in ({"fledge": False}, {"logic": LOGIC}):
                with self.assertRaises(native_module.GenError):
                    native_module.generate(p, "pulse", params, **options)
            self.assertFalse((p / "native/CMakeLists.txt").exists())

    def test_existing_cpp_project_keeps_mode_and_local_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = project(tmp)
            write(p, native_module.generate(p, "pulse", [], fledge=False))
            self.assertEqual(native_module.generate(p, "pulse", []), [])
            second = native_module.generate(p, "other", [])
            self.assertEqual(second, native_module.generate(p, "other", [], fledge=False))
            self.assertIn("native/other/OtherModule.cpp", [name for name, _, _ in second])
            with self.assertRaises(native_module.GenError):
                native_module.generate(p, "other", [], fledge=True)
            projection = p / "native/project_native.fdg"
            source = "// existing custom projection\n"
            projection.write_text(source)
            self.assertEqual(native_module.generate(p, "pulse", []), [])
            self.assertEqual(native_module.generate(p, "other", []), second)
            self.assertEqual(projection.read_text(), source)
            for index, name in enumerate(("PulseModule.cpp", "CMakeLists.txt")):
                q = project(pathlib.Path(tmp) / str(index))
                foreign = q / "native/pulse" / name
                foreign.parent.mkdir(parents=True)
                foreign.write_text("// private module implementation\n")
                for mode in (None, True, False):
                    with self.subTest(name=name, mode=mode), self.assertRaises(native_module.GenError):
                        native_module.generate(q, "pulse", [], fledge=mode)
                self.assertEqual(foreign.read_text(), "// private module implementation\n")

    def test_numeric_config_uses_q16_in_both_modes(self):
        params = [native_module.parse_param(p) for p in ("offset:int=-2", "rate:fixed=-0.125:-0.5")]
        body = native_module.read_params_body("example", params)
        self.assertIn("q16(v.fx()) % kQ16One", body)
        self.assertIn('const Real x = v.isNull() ? Json::numberText("-0.125").fx() : v.fx();', body)
        self.assertIn('out.values["cfg.rate"] = q16(x);', body)
        self.assertNotIn(".raw", body)

    def test_generated_fledge_twin_preserves_script_and_cpp_on_regeneration(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=project(tmp)
            params=[native_module.parse_param(x) for x in PARAMS]
            rel="native/pulse/pulse.twin.fdg"
            changes=native_module.generate(p,"pulse",params,None,LOGIC,TWIN_TICK)
            write(p,changes)
            self.assertFalse(list(p.rglob("*.lua")))
            twin=(p/rel).read_text()
            self.assertIn("fn tick(now,second,third,state:long) -> long",twin)
            self.assertIn("if now%second==0 { return state+third }",twin)
            self.assertEqual(native_module.generate(p,"pulse",params),[])
            helper="fn hooks() -> long = 1\n"
            (p/rel).write_text(twin+helper)
            write(p,native_module.generate(p,"pulse",[native_module.parse_param("period:int=10:1")]))
            self.assertIn("return state+third",(p/rel).read_text())
            self.assertIn(helper,(p/rel).read_text())
            self.assertIn('state.values["pulse"] +=',(p/"native/pulse/PulseModule.cpp").read_text())
            write(p,native_module.generate(p,"pulse",params,twin_tick=TWIN_TICK.replace("+third","+2*third")))
            self.assertIn("return state+2*third",(p/rel).read_text())
            self.assertIn(helper,(p/rel).read_text())
            with self.assertRaises(native_module.GenError):
                native_module.generate(p,"pulse",params,twin_tick="// LOGIC-TICK-END")

    def test_migration_requires_explicit_fledge_and_never_rewrites_lua(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=project(tmp)
            legacy=p/"native/pulse/pulse.twin.lua"
            legacy.parent.mkdir(parents=True)
            original=(ROOT/"tests/livepatch/twins/pulse.twin.lua").read_bytes()
            legacy.write_bytes(original)
            for body in [None,"","  "]:
                with self.assertRaises(native_module.GenError):
                    native_module.generate(p,"pulse",[],twin_tick=body)
            write(p,native_module.generate(p,"pulse",[],twin_tick=TWIN_TICK,fledge=False))
            self.assertEqual(legacy.read_bytes(),original)
            self.assertEqual(native_module.generate(p,"pulse",[]),[])
            twin=legacy.with_suffix(".fdg")
            self.assertIn("return state+third",twin.read_text())
            for malformed in ["custom script",twin.read_text()+"// LOGIC-TICK-END\n"]:
                twin.write_text(malformed)
                with self.assertRaises(native_module.GenError):
                    native_module.generate(p,"pulse",[])
                self.assertEqual(twin.read_text(),malformed)

    def test_flat_twin_cannot_be_shadowed_by_generated_script(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=project(tmp)
            flat=p/"native/pulse.twin.fdg"
            flat.parent.mkdir()
            original=(ROOT/"tests/livepatch/twins/pulse.twin.fdg").read_bytes()
            flat.write_bytes(original)
            for body in (None,TWIN_TICK):
                with self.assertRaisesRegex(native_module.GenError,"ambiguous Fledge twin"):
                    native_module.generate(p,"pulse",[],twin_tick=body)
            self.assertEqual(flat.read_bytes(),original)
            self.assertFalse((p/"native/pulse").exists())

    def test_regeneration_keeps_logic_and_rules_entry(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=project(tmp)
            write(p,native_module.generate(p,"pulse",[native_module.parse_param(x) for x in PARAMS],None,LOGIC))
            again=native_module.generate(p,"pulse",[native_module.parse_param("period:int=10:1")])
            cpp={rel:new for rel,_,new in again}["native/pulse/PulseModule.cpp"]
            self.assertIn('state.values["pulse"] = 0;',cpp)
            self.assertIn("default 10",cpp)
            self.assertNotIn("rules.json",[rel for rel,_,_ in again])   # already listed: no duplicate entry
            q=project(pathlib.Path(tmp)/"b",'{\n  "nativeModules": [],\n  "types": {}\n}\n')
            rules={rel:new for rel,_,new in native_module.generate(q,"a_b",[],fledge=False)}["rules.json"]
            self.assertIn('"nativeModules": [{"id": "a_b", "config": {}}]',rules)

    def test_standalone_predicates_preserve_independent_bodies(self):
        for mask in (5, 9, 13, 15):
            with self.subTest(mask=mask), tempfile.TemporaryDirectory() as tmp:
                p = project(tmp, '{}\n')
                options = {}
                if mask & 2:
                    options.update(command=40000, twin_command="return state+word(2)")
                if mask & 4:
                    options["twin_script_command"] = 'return name=="buy"'
                if mask & 8:
                    options["twin_filter"] = "return word(1)==2"
                write(p, native_module.generate(p, "pulse", [], fledge=True, **options))
                self.assertEqual(native_module.generate(p, "pulse", [], fledge=True), [])
                twin = p / "native/pulse/pulse.twin.fdg"
                compiled = p / "native/project_native.fdg"
                self.assertIn(f"fn hooks() -> long = {mask}\n", twin.read_text())
                rules = (p / "rules.json").read_text()
                write(p, native_module.generate(p, "pulse", [], fledge=True, twin_filter="return now>7"))
                self.assertEqual((p / "rules.json").read_text(), rules)
                for path in (twin, compiled):
                    source = path.read_text()
                    self.assertIn("return now>7", source)
                    self.assertNotIn("return word(1)==2", source)
                    if mask & 4:
                        self.assertIn('return name=="buy"', source)
                    if mask & 2:
                        self.assertIn("return state+word(2)", source)

    def test_compiled_tick_binding_survives_twin_edits_and_dispatcher(self):
        params = [native_module.parse_param(x) for x in PARAMS]
        symbol = "nemi_project_pulse"
        declaration = 'extern fn tick(now,second,third,state:long) -> long = "nemi_project_pulse"'
        with tempfile.TemporaryDirectory() as tmp:
            p = project(tmp, '{}\n')

            def pulse(**options):
                return native_module.generate(p, "pulse", params, fledge=True, **options)

            write(p, pulse(compiled_tick_symbol=symbol, twin_tick=TWIN_TICK))
            installer = p / "native/project_native.fdg"
            source = installer.read_text()
            twin = p / "native/pulse/pulse.twin.fdg"
            self.assertEqual(source.splitlines().count(declaration), 1)
            self.assertNotIn("state+third", source)
            self.assertNotIn("extern", twin.read_text())
            self.assertIn("state+third", twin.read_text())
            self.assertEqual(pulse(), [])
            self.assertEqual(pulse(compiled_tick_symbol=symbol), [])
            write(p, pulse(twin_tick=TWIN_TICK.replace("+third", "+2*third")))
            self.assertIn("state+2*third", twin.read_text())
            self.assertEqual(installer.read_text(), source)
            write(p, native_module.generate(p, "other", [], fledge=True))
            split = p / "fledge/nemi_install_pulse_module.fdg"
            self.assertEqual(split.read_text(), source)
            self.assertNotIn(symbol, installer.read_text())
            self.assertNotIn(symbol, (p / "fledge/nemi_install_other_module.fdg").read_text())
            self.assertEqual(pulse(), [])
            with self.assertRaisesRegex(native_module.GenError, "cannot replace"):
                pulse(compiled_tick_symbol="nemi_project_other", twin_tick=TWIN_TICK)
            write(p, pulse(twin_tick=TWIN_TICK))
            self.assertEqual(split.read_text(), source)
            self.assertIn("state+third", twin.read_text())

    def test_compiled_tick_requires_a_trusted_symbol_and_real_twin(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = project(tmp, '{}\n')
            symbol = "nemi_project_pulse"
            with self.assertRaisesRegex(native_module.GenError, "requires --fledge"):
                native_module.generate(p, "pulse", [], fledge=False, compiled_tick_symbol=symbol, twin_tick=TWIN_TICK)
            for body in (None, "", "  "):
                with self.assertRaises(native_module.GenError):
                    native_module.generate(p, "pulse", [], fledge=True, compiled_tick_symbol=symbol,
                                           twin_tick=body)
            for bad in ("", "tick", "nemi_script_tick", "nemi_project_", "nemi_project_2",
                        "nemi_project_Pulse", "nemi_project_pulse\n", 'nemi_project_pulse"'):
                with self.subTest(symbol=bad), self.assertRaisesRegex(native_module.GenError, "must match"):
                    native_module.generate(p, "pulse", [], fledge=True, compiled_tick_symbol=bad,
                                           twin_tick=TWIN_TICK)
            self.assertFalse((p / "native").exists())
            write(p, native_module.generate(p, "pulse", [], fledge=True, twin_tick=TWIN_TICK))
            twin = p / "native/pulse/pulse.twin.fdg"
            old = twin.read_bytes()
            write(p, native_module.generate(p, "pulse", [], fledge=True, compiled_tick_symbol=symbol))
            self.assertEqual(twin.read_bytes(), old)
            self.assertIn('= "nemi_project_pulse"', (p / "native/project_native.fdg").read_text())

    def test_predicates_reject_invalid_bodies_and_native_mode(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = project(tmp)
            for key in ("twin_script_command", "twin_filter"):
                with self.assertRaises(native_module.GenError):
                    native_module.generate(p, "pulse", [], fledge=False, **{key: "return true"})
                for bad in (" ", "// LOGIC-TICK-END", "return true\0", "x"*262145):
                    with self.assertRaises(native_module.GenError):
                        native_module.generate(p, "pulse", [], fledge=True, **{key: bad})
            self.assertFalse((p / "native").exists())

    def test_refusals(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=project(tmp)
            for bad in ["X:int=1","a:int=1.5","a:fixed=1e3","a:bool=yes","a:type=../x","a:bool=true:1","a:int=0:1"]:
                with self.assertRaises(native_module.GenError): native_module.parse_param(bad)
            for mid in ["Pulse","1x","a-b",""]:
                with self.assertRaises(native_module.GenError): native_module.generate(p,mid,[])
            with self.assertRaises(native_module.GenError):
                native_module.generate(p,"x",[native_module.parse_param("a:int=1")]*2)
            with self.assertRaises(native_module.GenError):
                native_module.generate(p,"x",[],None,{"TICK":"// LOGIC-TICK-END"})


class CarryOverTests(unittest.TestCase):
    def repo(self,tmp):
        p=project(tmp)
        r=p.parent
        for args in (["init","-q","-b","work"],["add","-A"],
                     ["-c","user.name=t","-c","user.email=t@t","commit","-q","-m","base"]):
            subprocess.run(["git",*args],cwd=r,check=True,capture_output=True)
        return p

    def accepted(self,store,bundle):
        s=store.create_session("a"*40,"b"*64)
        agent,device=s["agent_token"],s["device_token"]
        store.submit_feedback(device,"1"*32,1,7,42,0,"pulse faster",IMAGE,IMAGE)
        payload=base64.b64encode(pack_logic.build("native:pulse",config_text='{"period":5}')).decode()
        pid="2"*32
        store.propose_patch(agent,"1"*32,pid,"Logic","native:pulse",payload)
        store.report_patch(device,pid,"accepted","receipt")
        self.assertEqual(store.record_project_patch(agent,pid,bundle["files"],bundle["diff_base64"])["status"],"proposed")
        return agent,pid

    def test_generated_module_carries_over_through_the_store(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=self.repo(tmp)
            changes=native_module.generate(p,"pulse",[native_module.parse_param(x) for x in PARAMS],None,LOGIC)
            bundle=native_module.bundle(changes)
            store=Store(pathlib.Path(tmp)/"bridge.sqlite")
            agent,pid=self.accepted(store,bundle)
            got=store.get_project_patch(agent,pid)
            self.assertEqual((got["files"],got["status"]),(bundle["files"],"proposed"))
            db=str(pathlib.Path(tmp)/"bridge.sqlite")
            # The bundle carries the module's Fledge twin: without a parity command the build is not "carried".
            with self.assertRaisesRegex(carry_over.CarryError,"parity-cmd"):
                carry_over.carry(p,"9"*32,bundle,[sys.executable,"-c","pass"])
            subprocess.run(["git","checkout","-q","work"],cwd=p,check=True)
            subprocess.run(["git","branch","-q","-D","livepatch/"+"9"*32],cwd=p,check=True)
            subprocess.run(["git","reset","-q","--hard"],cwd=p,check=True)
            subprocess.run(["git","clean","-qfd"],cwd=p,check=True)
            parity='print("FLEDGE TWIN PARITY "+__import__("json").dumps({"ok":True,"ticks":1200,"twinned":["pulse"],"firstDivergence":-1}))'
            rc=carry_over.main(["--project",str(p),"--patch-id",pid,"--store",db,
                                "--token",agent,"--build-cmd",f"{sys.executable} -c pass","--build-id","build-7",
                                "--parity-cmd",f"{sys.executable} -c '{parity}'"])
            self.assertEqual(rc,0)
            self.assertTrue((p/"native/pulse/PulseModule.cpp").is_file())
            item=store.history(agent,"1"*32)["patches"][0]["project_patch"]
            self.assertEqual((item["status"],item["build"]),("carried_over","build-7"))
            log=subprocess.run(["git","log","--format=%s","-1"],cwd=p,capture_output=True,text=True).stdout
            self.assertIn("LivePatch carry-over "+pid,log)
            branch=subprocess.run(["git","branch","--show-current"],cwd=p,capture_output=True,text=True).stdout.strip()
            self.assertEqual(branch,"livepatch/"+pid)

    def test_twin_parity_failure_stays_applied(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=self.repo(tmp)
            bundle=native_module.bundle(native_module.generate(p,"pulse",[],None,LOGIC))
            fail='print("FLEDGE TWIN PARITY "+__import__("json").dumps({"ok":False,"ticks":3,"twinned":["pulse"],"firstDivergence":3})); raise SystemExit(1)'
            r=carry_over.carry(p,"8"*32,bundle,[sys.executable,"-c","pass"],parity_cmd=[sys.executable,"-c",fail])
            self.assertEqual((r["status"],r["build"],r["parity"]["firstDivergence"]),("applied","",3))
            self.assertEqual(carry_over.parse_parity("x\nLUA TWIN PARITY {\"ok\":true}\n"),{"ok":True})
            self.assertIsNone(carry_over.parse_parity("LUA TWIN PARITY nope"))

    def test_lua_report_cannot_approve_fledge_bundle(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=self.repo(tmp)
            bundle=native_module.bundle(native_module.generate(p,"pulse",[],None,LOGIC,TWIN_TICK))
            legacy='LUA TWIN PARITY '+json.dumps({"ok":True,"ticks":1200,"twinned":["pulse"],"firstDivergence":-1})
            self.assertIsNone(carry_over.parse_parity(legacy,language="FLEDGE"))
            report=carry_over.carry(p,"6"*32,bundle,[sys.executable,"-c","pass"],
                                   parity_cmd=[sys.executable,"-c","print("+repr(legacy)+")"])
            self.assertEqual((report["status"],report["build"]),("applied",""))

    def test_failed_build_stays_applied_and_refusals(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=self.repo(tmp)
            bundle=native_module.bundle(native_module.generate(p,"pulse",[],None,LOGIC))
            r=carry_over.carry(p,"3"*32,bundle,[sys.executable,"-c","raise SystemExit(4)"])
            self.assertEqual((r["status"],r["build_exit"],r["build"]),("applied",4,""))
        with tempfile.TemporaryDirectory() as tmp:
            p=self.repo(tmp)
            bundle=native_module.bundle(native_module.generate(p,"pulse",[],None,LOGIC))
            (p/"rules.json").write_text("{}\n")
            with self.assertRaises(carry_over.CarryError): carry_over.carry(p,"3"*32,bundle)   # dirty tree
            subprocess.run(["git","checkout","-q","--","."],cwd=p,check=True)
            lua=dict(bundle,files=[{"path":"scripts/game.lua","sha256":"0"*64,"bytes":1}])
            with self.assertRaises(carry_over.CarryError): carry_over.carry(p,"3"*32,lua)
            bad=dict(bundle,files=[dict(f,sha256="0"*64) for f in bundle["files"]])
            with self.assertRaises(carry_over.CarryError): carry_over.carry(p,"3"*32,bad)   # manifest mismatch
            with self.assertRaises(carry_over.CarryError): carry_over.carry(p,"zz",bundle)


    def test_project_relative_patch_paths_and_clean_index(self):
        for nested, autocrlf in ((False, "false"), (True, "false"), (False, "true"),
                                 (True, "true"), (True, "input")):
            with self.subTest(nested=nested, autocrlf=autocrlf), tempfile.TemporaryDirectory() as tmp:
                root = pathlib.Path(tmp)
                p = root / "game with spaces" if nested else root
                p.mkdir(exist_ok=True)
                (p / "rules.json").write_text("{}\n")
                if nested:
                    (root / "rules.json").write_text("outside\n")
                subprocess.run(["git", "init", "-q", "-b", "work"], cwd=root, check=True)
                subprocess.run(["git", "config", "core.autocrlf", autocrlf], cwd=root, check=True)
                subprocess.run(["git", "add", "."], cwd=root, check=True)
                subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t",
                                "commit", "-qm", "base"], cwd=root, check=True)
                bundle = native_module.bundle(native_module.generate(p, "pulse", [], None, LOGIC))
                extra = native_module.bundle([("extra.txt", None, "extra\n")])
                bad = dict(bundle, diff_base64=base64.b64encode(
                    base64.b64decode(bundle["diff_base64"]) +
                    base64.b64decode(extra["diff_base64"])).decode())
                with self.assertRaisesRegex(carry_over.CarryError, "diff paths"):
                    carry_over.carry(p, "4"*32, bad)
                self.assertFalse((p / "extra.txt").exists())
                if nested:
                    (root / "rules.json").write_text("staged outside\n")
                    subprocess.run(["git", "add", "rules.json"], cwd=root, check=True)
                    with self.assertRaisesRegex(carry_over.CarryError, "uncommitted"):
                        carry_over.carry(p, "4"*32, bundle)
                    subprocess.run(["git", "checkout", "HEAD", "--", "rules.json"], cwd=root, check=True)
                result = carry_over.carry(p, "4"*32, bundle)
                self.assertEqual(result["status"], "applied")
                self.assertTrue((p / "native/pulse/CMakeLists.txt").is_file())
                self.assertIn("add_subdirectory(pulse)", (p / "native/CMakeLists.txt").read_text())
                for entry in bundle["files"]:
                    name = (p / entry["path"]).relative_to(root).as_posix()
                    blob = subprocess.check_output(["git", "show", "HEAD:" + name], cwd=root)
                    self.assertEqual(hashlib.sha256(blob).hexdigest(), entry["sha256"])
                    self.assertEqual(len(blob), entry["bytes"])
                    expected = blob.replace(b"\n", b"\r\n") if autocrlf == "true" else blob
                    self.assertEqual((p / entry["path"]).read_bytes(), expected)
                if nested:
                    self.assertEqual((root / "rules.json").read_text(), "outside\n")
                    self.assertFalse((root / "native").exists())

    def test_manifest_verifies_exact_index_and_only_checkout_eol(self):
        blob = b"line 1\nline 2\n"
        entry = {"bytes": len(blob), "sha256": hashlib.sha256(blob).hexdigest()}
        self.assertTrue(carry_over.matches_manifest(entry, blob, blob))
        self.assertTrue(carry_over.matches_manifest(entry, blob, b"line 1\r\nline 2\r\n"))
        for bad in (None, b"line 1\r\nline 2\n", b"line 1 \r\nline 2\r\n",
                    b"line 1\nline 3\n", b"line 1\nline 2"):
            self.assertFalse(carry_over.matches_manifest(entry, blob, bad))
        self.assertFalse(carry_over.matches_manifest(entry, b"line 1\r\nline 2\r\n", blob))
        self.assertFalse(carry_over.matches_manifest(dict(entry, sha256="0"*64), blob, blob))

    def test_explicit_checkout_eol_attribute(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = self.repo(tmp)
            root = p.parent
            subprocess.run(["git", "config", "core.autocrlf", "false"], cwd=root, check=True)
            (p / ".gitattributes").write_bytes(b"*.txt text eol=crlf\n")
            subprocess.run(["git", "add", "."], cwd=root, check=True)
            subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t",
                            "commit", "-qm", "attributes"], cwd=root, check=True)
            bundle = native_module.bundle([("new.txt", None, "hello\nworld\n")])
            result = carry_over.carry(p, "5"*32, bundle)
            self.assertEqual(result["status"], "applied")
            self.assertEqual((p / "new.txt").read_bytes(), b"hello\r\nworld\r\n")
            self.assertEqual(subprocess.check_output(["git", "show", "HEAD:game/new.txt"], cwd=root),
                             b"hello\nworld\n")


if __name__=="__main__":
    unittest.main()
