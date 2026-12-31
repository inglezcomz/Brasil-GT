# Editable Wavefront OBJ -> Dreamcast static mesh. Triangulates convex faces.
from pathlib import Path
import sys
src=Path(sys.argv[1]); dst=Path(sys.argv[2])
verts=[]; uv=[]; faces=[]; mat=0
materials={"paint":0,"glass":1,"rubber":2,"metal":3,"red":4,"amber":5,"white":6,"trim":7}
for line in src.read_text().splitlines():
    p=line.split()
    if not p: continue
    if p[0]=="v": verts.append(tuple(map(float,p[1:4])))
    elif p[0]=="vt": uv.append(tuple(map(float,p[1:3])))
    elif p[0]=="usemtl": mat=materials[p[1]]
    elif p[0]=="f":
        ids=[tuple(map(int,x.split("/")[:2])) for x in p[1:]]
        for i in range(1,len(ids)-1): faces.append((mat,[ids[0],ids[i],ids[i+1]]))
def f(x): return f"{x:.6f}f"
out=["/* Generated from editable OBJ. */","static const AssetTri gol_mesh[]={"]
for m,ids in faces:
    out.append("{"+str(m)+",{"+",".join("{"+",".join(map(f,verts[v-1]+uv[t-1]))+"}" for v,t in ids)+"}},")
out.append("};")
dst.write_text("\n".join(out)+"\n")
