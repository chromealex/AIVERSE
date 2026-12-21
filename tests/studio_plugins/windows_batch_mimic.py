"""Hosted WebView2 playback with synthetic REEL frames. No screenshots or device access."""
import json
from pathlib import Path
import subprocess
import tempfile
import shutil

ROOT = Path(__file__).resolve().parents[2]
BIN = ROOT / 'build/windows-msvc/Release'
expected = {}

WIDGETS = """
if (args.action === 'mimic') {
  const panel = document.querySelector('.vm-panel');
  const q = s => panel?.querySelector(s);
  const tabs = [...(panel?.querySelectorAll('.vm__head button') || [])];
  const item = name => tabs.find(el => el.textContent.trim() === name);
  const slider = q('input[aria-label="Sequence time"]');
  const svg = q('.vm__overlay svg');
  const transport = q('.vm__transport button');
  const picture = svg?.querySelector('image')?.getAttribute('href') || '';
  if (args.command === 'cut' || args.command === 'wide') item(args.command)?.click();
  if (args.command === 'play') transport?.click();
  if (args.command === 'seek' && slider) {
    Object.getOwnPropertyDescriptor(HTMLInputElement.prototype,'value').set.call(slider,String(args.index));
    slider.dispatchEvent(new Event('input',{bubbles:true}));
    slider.dispatchEvent(new Event('change',{bubbles:true}));
  }
  if (args.command === 'show') svg?.scrollIntoView({block:'center',behavior:'instant'});
  const rect = svg?.getBoundingClientRect();
  const valid = picture.startsWith('data:image/png;base64,');
  return {ready: !!item('cut') && !!item('wide'),
          selected:!!item(args.take)?.classList.contains('is-on'),
          index:Number(slider?.value ?? -1), last:Number(slider?.max ?? -1),
          joints:svg?.querySelectorAll('circle').length ?? 0,
          visible:!!rect && rect.width>0 && rect.height>0 && rect.top<innerHeight && rect.bottom>0,
          stopped:!!transport && transport.textContent.trim()==='Play',
          size:valid ? picture.length : 0,
          chunk:valid && args.command==='part' ? picture.slice(args.offset,args.offset+4096) : ''};
}
"""


def prepare(project):
    def invoke(*args, line=''):
        p = subprocess.run(args, text=True, input=line, capture_output=True, timeout=120)
        assert not p.returncode, 'native fixture preparation failed'
        return p.stdout

    with tempfile.TemporaryDirectory() as td:
        folder = Path(td)
        (folder / 'game.json').write_text('{"name":"Mocap","id":"mocap","maps":[]}')
        (folder / 'rules.json').write_text('{"types":{"object":{}}}')
        (folder / 'video').mkdir()
        (folder / 'models').mkdir()
        video = 'video/mimicqa.mov'
        model = 'models/mimicqa.onnx'
        invoke(BIN/'aiverse_video_core_test.exe', '--write', folder/video, '15', '96','64','90')
        invoke(BIN/'aiverse_video_mocap_estimate_tests.exe', '--write-model', folder/model)

        def operation(op, **kw):
            line = json.dumps(dict(op=op,arguments=kw)) + '\n'
            reply = json.loads(invoke(BIN/'aiverse_modeling.exe',folder,ROOT,line=line).splitlines()[-1])
            assert 'error' not in reply, op
            return reply

        for name, start in [('cut', .081), ('wide', .18)]:
            take = operation('mocap_estimate',name=name,video=video,start=start,stride=2,maxFrames=3,
                             options=dict(model=model,preset='rtmpose-coco17',simcc_ratio='1',
                                          mean='0,0,0',std='255,255,255'))
            assert take['pictures']==3 and take['capture']['image']==[64,96]
            data = operation('mocap_get',name=name,count=3)['frameData']
            expected[name] = [operation('mocap_frame',video=video,time=f['videoTime'],maxSize=640)['image'] for f in data]
            assert len(set(expected[name]))==3
        (project/'video').mkdir(exist_ok=True)
        shutil.copyfile(folder/video,project/video)
        shutil.copytree(folder/'mocap',project/'mocap',dirs_exist_ok=True)
    print('PASS two synthetic three-sample takes prepared with distinct native PNGs')


def check(call, until, frame, project):
    call('editor_ui',panel='video_mocap')
    for name in ['cut','wide','cut']:
        def read(command='', **kw):
            return call('reviewer_controls',action='mimic',command=command,take=name,**kw)

        until(lambda: read()['ready'],'MIMIC take list')
        read(name)
        until(lambda: (r:=read())['selected'] and r['last']==2 and r['size'],'take and image')
        read('show')

        def compare(index):
            def matches():
                r = read()
                if not (r['selected'] and r['stopped'] and r['index']==index and r['joints']
                        and r['size']==len(expected[name][index]) and r['visible']):
                    return False
                image = ''.join(read('part',offset=i)['chunk'] for i in range(0,r['size'],4096))
                return image == expected[name][index]
            until(matches,'WebView2 visible joints and exact native frame')
            print('PASS WebView2 overlay',name,index,flush=True)

        for index in (0,1,0,2):
            read('seek',index=index)
            compare(index)
        read('seek',index=0)
        compare(0)
        read('play')
        compare(2)
        print('PASS WebView2 automatic playback stopped at final sample',name,flush=True)
