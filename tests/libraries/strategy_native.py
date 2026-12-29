#!/usr/bin/env python3
"""Execute ten libraries in a game-owned NativeModule, then repeat from relocated sources."""
import json
import shutil
import subprocess
import sys
from pathlib import Path

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/"tests/build"))
import exported_sources
sys.path.insert(0,str(ROOT/'tools/libraries'))
from gameplay import read_json
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools/pkg'))
from fetch_templates import default_dir as templates_dir  # noqa: E402
WORK=ROOT/'build/.temp/strategy-native'
WORK.mkdir(parents=True,exist_ok=True)
def run(args):
    result=subprocess.run([str(a) for a in args],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
    if result.returncode:
        print(result.stdout)
        raise RuntimeError('command failed: '+' '.join(str(a) for a in args))
    return result.stdout
def project(path):
    if path.exists():shutil.rmtree(path)
    shutil.copytree(templates_dir()/'skirmish',path)
    shutil.copytree(ROOT/'examples/native/strategy',path/'native')
    rules=read_json(path/'rules.json')
    rules['nativeModules']=[{'id':'strategy_demo','command':32768,'config':{'rate':1}}]
    (path/'rules.json').write_text(json.dumps(rules))
def build(engine,content,dest):
    flags=['-DNEMI_BUILD_CLIENT=OFF','-DNEMI_BUILD_EDITOR=OFF','-DNEMI_BUILD_TESTS=OFF','-DNEMI_BUILD_HEADLESS=OFF','-DNEMI_BUILD_SERVER=OFF','-DNEMI_BUILD_TOOLS=OFF']
    run(['cmake','-S',engine,'-B',dest,'-DCMAKE_BUILD_TYPE=Release','-DNEMI_CONTENT_DIR='+str(content),*flags])
    run(['cmake','--build',dest,'--target','nemi_strategy_native_probe','nemi_session_native_probe','--parallel','6'])
    binaries=list(dest.rglob('nemi_strategy_native_probe'))
    assert len(binaries)==1,binaries
    print(run([binaries[0],content]),flush=True)
    session_binaries=list(dest.rglob('nemi_session_native_probe'));assert len(session_binaries)==1
    print(run([session_binaries[0]]),flush=True)

game=WORK/'original-game';project(game)
build(ROOT,game,WORK/'build-external')
exported=WORK/'exported'
if exported.exists():shutil.rmtree(exported)
exported.mkdir()
exported_sources.copy_to(exported)
shutil.copytree(game/'native',exported/'native')
content=WORK/'relocated-game'
if content.exists():shutil.rmtree(content)
shutil.copytree(game,content,ignore=shutil.ignore_patterns('native'))
shutil.rmtree(game)
build(exported,content,WORK/'build-export')
print('Native integration and relocated source-export execution passed.',flush=True)
