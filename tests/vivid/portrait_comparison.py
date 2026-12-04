"""Build a private offline comparison from two paired native Studio runs."""
import argparse
import base64
import json
import re
import struct
from pathlib import Path

PEOPLE = ("ada", "iris", "ama", "luca")
LIGHTS = ("neutral", "dramatic")


def collect(folder, run, angles):
    if not re.fullmatch(r"v[a-z0-9]+", run):
        raise ValueError("expected a Studio run ID")
    log = json.loads((folder / (run+".json")).read_text())
    expected = {f"{run}-{actor}-eyes-{light}-{angle}"
                for actor in PEOPLE for light in LIGHTS for angle in angles}
    if len(log["records"]) != 24 or {r["id"] for r in log["records"]} != expected:
        raise ValueError("incomplete or incorrect portrait series")
    frames = {}
    sizes = set()
    for key in sorted(expected):
        png = (folder / (key+".png")).read_bytes()
        if not png.startswith(b"\x89PNG\r\n\x1a\n") or png[-8:-4] != b"IEND":
            raise ValueError("incomplete native PNG "+key)
        sizes.add(struct.unpack(">II", png[16:24]))
        frames[key.removeprefix(run+"-")] = "data:image/png;base64,"+base64.b64encode(png).decode()
    if len(sizes) != 1 or len(set(frames.values())) != 24:
        raise ValueError("duplicate frames or viewport size changed")
    return frames, sizes.pop()


PAGE = """<!doctype html><html lang="ru"><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>VIVID и MetaHuman · Портреты Studio</title>
<style>
*{box-sizing:border-box}body{margin:auto;padding:3vw;max-width:1470px;background:#10161e;color:#f4f7fb;font:16px/1.5 system-ui}
small{color:#86ded2;letter-spacing:.12em}h1{letter-spacing:-.04em;font-size:clamp(25px,4vw,44px);margin:.25em 0}
p{color:#bdc9d5;max-width:90ch}nav,main{display:flex;gap:14px;flex-wrap:wrap}
label{font-size:14px;color:#bdc9d5}select{display:block;margin:4px 0;padding:9px 14px;background:#202d3d;color:white;border:1px solid #415977;border-radius:8px;font:inherit}
figure{flex:1 1 320px;min-width:0;margin:0}img{width:100%;height:auto;display:block;border-radius:9px}
figcaption{padding:12px 0;font-weight:650}footer{color:#99aabb;font-size:13px}
</style><small>STUDIO · METAL · 48 КАДРОВ</small><h1>VIVID и MetaHuman</h1>
<p>Одна сцена и две схемы света. Камера ориентируется по глазам модели. Изображения показаны целиком без ретуши.</p>
<nav><label>Персонаж<select id="actor"><option value="ama">Ама</option><option value="iris">Ирис</option><option value="luca">Лука</option></select></label>
<label>План<select id="mode"><option value="wide">Портрет</option><option value="close">Крупный план</option></select></label>
<label>Поворот<select id="angle"></select></label>
<label>Освещение<select id="light"><option value="neutral">Нейтральное</option><option value="dramatic">Контрастное</option></select></label></nav>
<main><figure><figcaption>MetaHuman · Ada</figcaption><img id="ada" alt="Ada в Studio"></figure>
<figure><figcaption id="name"></figcaption><img id="vivid" alt="Персонаж VIVID"></figure></main>
<p>Сравните контур носа и подбородка в профиль, затем посмотрите на веки, поры щёк и отражения в глазах крупным планом.</p>
<footer>Локальный импорт Ada в Studio. Материалы и освещение отличаются от исходного рендера Epic. Кадры предназначены для локального просмотра.</footer>
<script id="frames" type="application/json">FRAMES</script><script>
const el=id=>document.getElementById(id),frames=JSON.parse(el('frames').textContent);
function draw(){
 const set=frames[el('mode').value],key='-eyes-'+el('light').value+'-'+el('angle').value;
 el('ada').src=set['ada'+key];el('vivid').src=set[el('actor').value+key];
 el('name').textContent='VIVID · '+el('actor').selectedOptions[0].textContent;
}
function reset(){
 const angles=el('mode').value==='wide'?[0,45,90]:[0,-16,30];
 el('angle').replaceChildren(...angles.map(a=>new Option(a+'°',String(a))));draw();
}
el('mode').onchange=reset;
for(const id of ['actor','light','angle'])el(id).onchange=draw;
reset();</script></html>"""


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("profiles")
    parser.add_argument("match")
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    wide, size = collect(args.folder, args.profiles, (0,45,90))
    close, detail_size = collect(args.folder, args.match, (0,-16,30))
    if size != detail_size or args.output.suffix != ".html":
        parser.error("expected matching viewport sizes and .html output")
    args.output.write_text(PAGE.replace("FRAMES",json.dumps(dict(wide=wide,close=close))),encoding="utf-8")
    print("48 original Studio frames", size, args.output)
