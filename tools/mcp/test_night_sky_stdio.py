"""Exercise the same PRISMA authoring operations that Studio uses over MCP stdio."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[2]

def run(binary, project, edits):
    requests=[{"id":1,"method":"initialize","params":{"protocolVersion":"2024-11-05","capabilities":{},"clientInfo":{"name":"night-sky-test","version":"1"}}},
              {"method":"notifications/initialized","params":{}}]
    for i,(name,args) in enumerate([("open_game",{"game":str(project)}),*edits],2):
        requests.append({"id":i,"method":"tools/call","params":{"name":name,"arguments":args}})
    proc=subprocess.run([binary,"--no-editor","--port","0","--engine",str(root)],
        input="".join(json.dumps({"jsonrpc":"2.0",**r})+"\n" for r in requests),
        text=True,capture_output=True,timeout=60,check=True)
    by_id={row["id"]:row for line in proc.stdout.splitlines() if line.startswith("{") and "id" in (row:=json.loads(line))}
    def payload(i):
        result=by_id[i].get("result",{})
        if "error" in by_id[i] or result.get("isError"):return {"failure":by_id[i]}
        return json.loads(result["content"][0]["text"])
    opened=payload(2)
    assert "failure" not in opened,opened
    return [payload(i) for i in range(3,len(edits)+3)]

def main(binary):
    get="postfx_physical_sky_get"
    edit="postfx_physical_sky_set"
    with tempfile.TemporaryDirectory() as tmp:
        project=Path(tmp)/"test-game"
        shutil.copytree(root/"tests/checksums/games/triggerlab",project)
        game,local,_,invalid,reopened,reset=run(binary,project,[
            (edit,{"scope":"game","settings":{"enabled":True,"moonPhase":.25,"latitude":35}}),
            (edit,{"scope":"map","settings":{"moonPhase":.75,"stars":False}}),
            ("map_save",{}),(edit,{"settings":{"moonPhase":2}}),
            (get,{"scope":"map"}),(edit,{"scope":"map","inherit":["moonPhase"]})])
        assert game["values"]["moonPhase"]==.25 and game["values"]["enabled"]
        assert local["values"]["latitude"]==35 and local["values"]["moonPhase"]==.75
        assert "failure" in invalid and reopened["values"]==local["values"]
        assert reset["values"]["moonPhase"]==.25 and not reset["values"]["stars"]
        restored,base=run(binary,project,[(get,{"scope":"map"}),(get,{"scope":"game"})])
        assert restored["values"]==local["values"] and base["values"]==game["values"]
        assert len(base["fields"])==15
    print("PASS typed MCP/Studio sky fields: game save, map overrides, invalid patch, reset, reopen in fresh process")
if __name__=="__main__":main(sys.argv[1])
