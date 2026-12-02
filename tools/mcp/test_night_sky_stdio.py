"""Exercise the same PRISMA authoring operations that Studio uses over MCP stdio."""
from pathlib import Path
import shutil
import sys
import tempfile

from workspace_stdio import root, run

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
