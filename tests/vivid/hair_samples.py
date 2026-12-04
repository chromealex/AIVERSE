"""Compare unmodified --hair portraits at the native 678 x 576 fixture size."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image


def samples(run, view, box):
    path = run.with_name(f"{run.stem}-{view}.png")
    with Image.open(path) as image:
        if image.size != (678,576):
            raise ValueError(f"Unexpected framing: {path}")
        gray = np.array(image.convert("L"),dtype=np.int16)
    x,y,r,b = box
    window = np.lib.stride_tricks.sliding_window_view(gray[y-1:b+1,x-1:r+1],(3,3))
    center = window[:,:,1,1]
    count = ((window > center[:,:,None,None]+35).sum((2,3))>=7).sum()
    return int(count),float(center.mean())


if __name__=="__main__":
    if len(sys.argv)==4 and sys.argv[1]=="--idle":
        for actor,box in (("iris",(266,91,416,177)),("iris",(92,414,230,571)),
                          ("luca",(264,133,415,217))):
            for run in map(Path,sys.argv[2:]):
                values = [samples(run,f"{actor}-idle-{i}",box)[0] for i in range(24)]
                print(actor,box,run.stem,"min median max",min(values),np.median(values),max(values))
        sys.exit(0)
    if len(sys.argv)!=3:
        raise SystemExit("Expected two --hair run JSON paths")
    for view,box in (("luca-90",(310,174,499,278)),("iris-0",(265,103,417,166)),
                     ("ama-0",(260,143,420,194)),("iris-0",(92,414,230,571))):
        before,after = (samples(Path(run),view,box) for run in sys.argv[1:])
        print(view,box,"isolated dark pixels",before[0],"->",after[0],
              "mean grayscale",round(before[1],2),"->",round(after[1],2))
