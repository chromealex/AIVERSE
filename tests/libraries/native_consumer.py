#!/usr/bin/env python3
"""Build an external native module with the actual engine CMake, then relocate its source export."""
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/"tests/build"))
import exported_sources

def run(command):
    result=subprocess.run(command,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
    if result.returncode:
        print(result.stdout)
        raise RuntimeError('command failed: '+str(command))

with tempfile.TemporaryDirectory(prefix='rts-native-libraries-') as temp:
    tmp=Path(temp); project=tmp/'game'; project.mkdir()
    (project/'game.json').write_text('{}')
    shutil.copytree(ROOT/'examples/native/libraries',project/'native')
    flags=['-DNEMI_BUILD_CLIENT=OFF','-DNEMI_BUILD_EDITOR=OFF','-DNEMI_BUILD_TESTS=OFF',
           '-DNEMI_BUILD_HEADLESS=OFF','-DNEMI_BUILD_SERVER=OFF','-DNEMI_BUILD_TOOLS=OFF']
    def build(engine,content,build_dir):
        run(['cmake','-S',str(engine),'-B',str(build_dir),'-DNEMI_CONTENT_DIR='+str(content),*flags])
        run(['cmake','--build',str(build_dir),'--target','nemi_native_library_demo','--parallel','2'])
    build(ROOT,project,tmp/'build-external')
    print('External game native module compiled with selected per-skill libraries')
    # Use the real source-export directory list, so removing libraries from it breaks this test.
    exported=tmp/'exported';exported.mkdir()
    exported_sources.copy_to(exported)
    shutil.copytree(project/'native',exported/'native')
    # Original project is removed; content/native fallback must use the exported module.
    shutil.rmtree(project)
    content=tmp/'empty-content';content.mkdir();(content/'game.json').write_text('{}')
    build(exported,content,tmp/'build-export')
    print('Relocated source layout compiled without original project/native or engine include paths')
