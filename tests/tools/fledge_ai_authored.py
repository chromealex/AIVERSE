#!/usr/bin/env python3
"""Compare BehaviorData.h and the standalone authored assets API on macOS."""
import argparse
import json
import os
from pathlib import Path
import shlex
from statistics import median
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

DRIVER = r"""
#include <nemilib/BehaviorData.h>
#include <chrono>
#include <iostream>
using namespace nemi::lib;
using nemi::Json;

int main() {
    std::string text, plan;
    AiFrozenPolicy model;
    while (std::getline(std::cin,text)) {
        auto j=Json::parse(text.substr(1));
        try {
            switch(text[0]) {
                case 'p':
                    if (plan.empty()) plan=text.substr(1);
                    std::cout<<writeAiPlanning(readAiPlanning(j)).dump(-1);
                    break;
                case 'l': std::cout<<writeAiLivingProfile(readAiLivingProfile(j,"person")).dump(-1); break;
                case 'm':
                    model=readAiModel(j);
                    std::cout<<writeAiModel(model).dump(-1);
                    break;
                case 's': std::cout<<writeAiDataset(readAiDataset(j,model),model).dump(-1); break;
                case 'q': {
                    auto x=readAiQueryConfig(j);
                    std::cout<<x.requiredTags<<" "<<x.excludedTags<<" "<<x.maxPathCost<<" "<<x.maxExposure
                             <<" "<<x.pathWeight<<" "<<x.exposureWeight<<" "<<x.utilityWeight;
                    break;
                }
                case 'd': {
                    auto x=readAiDirectorConfig(j);
                    std::cout<<x.minimum<<" "<<x.maximum<<" "<<x.target<<" "<<x.deadband<<" "<<x.slew
                             <<" "<<x.restAt<<" "<<x.challengeAt<<" "<<x.interval<<" "<<x.cooldown;
                    break;
                }
            }
        } catch (const std::exception& e) { std::cout<<"error "<<e.what(); }
        std::cout<<"\n";
    }
    auto start=std::chrono::steady_clock::now();
    unsigned total=0;
    for (int i=0;i<200;++i) total+=readAiPlanning(Json::parse(plan)).definitions.size();
    auto elapsed=std::chrono::steady_clock::now()-start;
    const auto doc=Json::parse(plan);
    start=std::chrono::steady_clock::now();
    for (int i=0;i<200;++i) total+=readAiPlanning(doc).definitions.size();
    auto loaded=std::chrono::steady_clock::now()-start;
    std::cout<<total<<"\n"<<std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()
             <<"\n"<<std::chrono::duration_cast<std::chrono::nanoseconds>(loaded).count()<<"\n";
}
"""

PROBE = r'''
use fs
use time
use game/ai_authored as ai
use game/ai_policy_parts as policy
use game_data as data
use game_rows as doc

fn check(kind, text: str, models: [policy.Model]) -> str! {
    if kind=="p" { return data.write(ai.write_planning(ai.read_planning(text)?)?) }
    if kind=="l" { return data.write(ai.write_profile(ai.read_profile(text,"person")?)?) }
    if kind=="m" {
        let m = ai.read_model(text)?
        push(models,m)
        return data.write(ai.write_model(m)?)
    }
    if kind=="s" {
        let m = models[len(models)-1]
        return data.write(ai.write_dataset(ai.read_dataset(text,m)?,m)?)
    }
    if kind=="q" {
        let x = ai.read_query(text)?
        return $"{x.with} {x.without} {x.most_path} {x.most_exposure} {x.path} {x.exposure} {x.value}"
    }
    let d = ai.read_director(text)?
    var out = str(d[0])
    for i in 1..len(d) { out+=" "+str(long(d[i])&4294967295) }
    return out
}

fn main() {
    let models: [policy.Model] = []
    var plan = ""
    for line in split(fs.read("cases",0,2000000)?,"\n") {
        let text = slice(line,1,len(line))
        if plan=="" { plan=text }
        if let result=check(slice(line,0,1),text,models) { print(result) } else why { print("error "+why) }
    }
    let start = time.monotonic()
    var total = 0
    for i in 0..200 {
        let p = ai.read_planning(plan)?
        total+=len(p.definitions)
    }
    let elapsed = time.monotonic()-start
    let document = doc.read(data.bytes_of(plan))?
    let again = time.monotonic()
    for i in 0..200 {
        let p = ai.planning_at(document,doc.At { row:0 })?
        total+=len(p.definitions)
    }
    let loaded = time.monotonic()-again
    print(total)
    print(elapsed)
    print(loaded)
}
'''


def config(name):
    file = ROOT / "examples/native" / name / "rules.json"
    return json.loads(file.read_text())["nativeModules"][0]["config"]


def corpus():
    lab = config("universal_ai")
    yield "p", lab["planning"]
    yield "p", config("universal_ai_gather")["planning"]
    yield "d", config("universal_ai_director")["director"]
    yield "m", lab["learnedModel"]["model"]
    cap = (1 << 32) - 1
    mask = str((1 << 64) - 1)
    profile = dict(id=cap, traits=[1000, 0, 1, 2, 3, 4], recoveryPerTick=0,
                   memory=dict(capacity=64, decayInterval=cap, decayPerInterval=0))
    yield "l", profile
    yield "l", dict(profile, traits=[])
    actions = [dict(id=cap, cost=cap, set=mask), dict(id=7, cost=2, clear="1")]
    goap = dict(id=8, kind="goap", actions=actions)
    htn = dict(id=2, kind="htn", actions=actions, root=40,
               methods=[dict(id=50, task=40, subtasks=[7, cap]), dict(id=5, task=40, subtasks=[7])])
    tree = dict(id=12, kind="tree", actions=actions,
                nodes=[dict(kind="sequence", children=[1, 2]), dict(kind="condition", condition=dict(yes=mask)),
                       dict(kind="selector", children=[3]), dict(kind="intent", action=cap)])
    shared = dict(planning=4096, environment=0, influence=4097, director=1, learned=32,
                  social=20, negotiation=0, llmBridge=30, evolution=2)
    plan = dict(schema=1, definitions=[tree, goap, htn], sharedBudget=shared,
                livingProfiles=[profile, dict(profile, id=1)], capture=dict(labels=[cap, 2]))
    yield "p", plan
    for field, variants in {
        "definitions": [[goap, goap], [dict(tree, nodes=[dict(kind="intent", action=42)])],
                        [dict(htn, root=41)], [dict(goap, actions=actions * 2)], []],
        "sharedBudget": [dict(shared, **{k: 1}) for k in ("planning", "influence", "learned")],
        "capture": [dict(labels=[1, 1]), dict(labels=[])],
        "livingProfiles": [[profile, profile]],
        "tickCredits": [0, 4095, 6000],
    }.items():
        for value in variants:
            yield "p", dict(plan, **{field: value})
    action = dict(id=cap, weights=[1000000, -1000000, 1, 2, 3, 4, 5, 6])
    yield "m", dict(schema=1, actions=[action, dict(action, id=7)])
    yield "m", dict(schema=1, actions=[action, action])
    sample = dict(id=mask, features=[-1000, 1000, 1, 2, 3, 4, 5, 6], action=cap)
    for items in [[sample, dict(sample, id="1", action=7)], [sample, sample], [dict(sample, action=44)], []]:
        yield "s", dict(schema=1, samples=items)
    for x in [{}, dict(restAt=20), dict(interval=cap), dict(slew=0)]:
        yield "d", dict(schema=1, **x)
    for x in [{}, dict(requiredTags=mask), dict(requiredTags="1", excludedTags="1")]:
        yield "q", dict(schema=1, **x)


def compare():
    cases = list(corpus())
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--native-only", action="store_true")
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    arch = subprocess.check_output(["lipo", "-archs", build / "libnemi_engine.a"], text=True).split()
    with tempfile.TemporaryDirectory(dir=build, prefix="library-consumer-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        (d / "run.cpp").write_text(DRIVER)
        (d / "probe.fdg").write_text(PROBE)
        text = "\n".join(kind + json.dumps(case) for kind, case in cases)
        (d / "cases").write_text(text)
        for p in (ROOT / "engine/fledge").iterdir():
            if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock", "gpu.c"):
                (d / p.name).symlink_to(p)
        link = shlex.split((build / "CMakeFiles/nemi_headless.dir/link.txt").read_text())
        libraries = list(dict.fromkeys(build / arg for arg in link if arg.endswith(".a")))
        subprocess.run(["clang++", "-arch", arch[0], "-std=c++20", "-O2", "-DNDEBUG",
                        f"-DNEMI_NUMERIC_FLOAT={int(floating)}", "-I", ROOT, "-I", ROOT / "libraries/include",
                        "run.cpp", "-Wl,-dead_strip", *libraries, "-framework", "Foundation", "-o", "native"],
                       cwd=d, env=env, check=True)
        def reference_run():
            return subprocess.check_output(["./native"], cwd=d, env=env, input=text.encode())

        reference = reference_run()
        if args.native_only:
            print(reference.decode(), end="")
            return
        cmd = [os.environ.get("FLEDGE", "fledge"), "run"]
        if floating:
            cmd.extend(["--feature", "float"])
        if args.release:
            subprocess.run([cmd[0], "build", "--release", *cmd[2:], "probe.fdg", "-o", "probe"],
                           cwd=d, env=env, check=True)
            run = ["./probe"]
        else:
            run = [*cmd, "probe.fdg"]
        result = subprocess.run(run, cwd=d, env=env, stdout=subprocess.PIPE)
        if result.returncode:
            raise SystemExit(result.stdout.decode())
        old, new = reference.splitlines(), result.stdout.splitlines()
        assert len(old) == len(new) == len(cases) + 3
        for i, (a, b) in enumerate(zip(old[:-2], new[:-2])):
            if a != b:
                raise SystemExit(f"row {i}: native={a[:160]!r} Fledge={b[:160]!r}")
        for i in [0, 1, 2, 3, 4, 6, 21, 23]:
            assert not old[i].startswith(b"error"), (i, old[i])
        before, after = [old], [new]
        if args.release:
            for _ in range(4):
                a = reference_run().splitlines()
                b = subprocess.check_output(run, cwd=d, env=env).splitlines()
                assert a[:-2] == b[:-2] == old[:-2]
                before.append(a)
                after.append(b)
        print("float" if floating else "fixed", len(cases), "matching cases,", len(before), "x 200 reads")
        for idx, label in [(-2, "text"), (-1, "parsed")]:
            print(label, "native ns/read", median(int(r[idx]) for r in before) // 200,
                  "Fledge Release ns/read" if args.release else "Fledge JIT ns/read",
                  median(int(r[idx]) for r in after) // 200)


if __name__ == "__main__":
    compare()
