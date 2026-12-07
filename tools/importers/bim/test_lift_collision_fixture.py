"""Generate the actual synthetic lift collision fixture for native CTest."""
import json
from pathlib import Path
import sys
import lift_cabin as cabin
import lift_doors as doors
import lift_shaft as shaft
import orthogonal_mesh as kernel
from lift_motion_layout import collision_layout
from test_lift_doors import fixture

if __name__=='__main__':
    Path(sys.argv[1]).write_text(json.dumps(collision_layout(fixture(),doors,cabin,shaft,kernel),allow_nan=False))
