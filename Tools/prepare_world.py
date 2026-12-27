"""Prepare Bern's 1:1 LV95 / LN02 preview cells for UE. No output unless --out is supplied."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct

ORIGIN = (2601001, 1199499, 500)
SIDE = 12600  # cm, 63 quads at 2 m
VERTEX = struct.Struct("<8f")


def project(e, n, h):
    return tuple(round(x * 100) for x in (e - ORIGIN[0], ORIGIN[1] - n, h - ORIGIN[2]))


def unit(a, b, c):
    length = math.hypot(a, b, c)
    return (a / length, b / length, c / length) if length else None


def read(path, sha):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != sha:
        raise ValueError(f"Unverified data: {path}")
    return data


def prepare(root, full=False, *, flat=False):
    raster = "Bern_1009x505.r16" if flat else "UnrealImport/Bern_1009x505.r16"
    buildings = "build.json" if flat else "geodata/build.json"
    raw = read(root / raster,
               "4e3206d106754115f76b9ce940dcdb4d4a177b3ba4914e25132bd405f7d0f456")
    groups = json.loads(read(root / buildings,
               "e87d6e712a3b25beaee13d4cd27ec3e551b1b2b88827fa63a4c51979fef8e5a5"))

    def h(i, j):
        i, j = min(504, max(-504, i)), min(252, max(-252, j))
        return (struct.unpack_from("<H", raw, 2*((j+252)*1009+i+504))[0]-32768)/2

    def ground(cx, cy):
        verts, idx = bytearray(), []
        for j in range(64):
            for i in range(64):
                x, y = cx*63+i, cy*63+j
                normal = unit(h(x-1,y)-h(x+1,y), h(x,y-1)-h(x,y+1), 400)
                verts.extend(VERTEX.pack(i*200,j*200,h(x,y),*normal,i*2,j*2))
                if i < 63 and j < 63:
                    a = j*64+i
                    idx.extend((a,a+64,a+1,a+1,a+64,a+65))
        return verts, idx

    w, d = (8,4) if full else (2,2)
    cells = {(x,y): [[],bytearray(),bytearray()] for y in range(-d,d) for x in range(-w,w)}
    for bid, faces in enumerate(groups):
        def convert(p):
            return project(2600864+p[0],1199728-p[2],500+p[1])
        tris = [(k,convert(a),convert(b),convert(c)) for k,a,b,c in faces]
        xs, ys, _ = zip(*(p for t in tris for p in t[1:]))
        if min(xs)<max(-100000,-w*SIDE) or max(xs)>min(99800,w*SIDE):
            continue
        if min(ys)<max(-50000,-d*SIDE) or max(ys)>min(49800,d*SIDE):
            continue
        cx = min(w-1,(min(xs)+max(xs))//(2*SIDE))
        cy = min(d-1,(min(ys)+max(ys))//(2*SIDE))
        section = cells[cx,cy]
        section[0].append(bid)
        for k,a,b,c in tris:
            x,y,z = (u-v for u,v in zip(c,a))
            p,q,r = (u-v for u,v in zip(b,a))
            normal = unit(y*r-z*q,z*p-x*r,x*q-y*p)
            if normal:
                normal = struct.unpack("<3f", struct.pack("<3f", *normal))
                axis = max(range(3), key=lambda n: abs(normal[n]))
                for e,s,hgt in (a,b,c):
                    u,v = ((s,-hgt),(e,-hgt),(e,s))[axis]
                    section[k].extend(VERTEX.pack(e-cx*SIDE,s-cy*SIDE,hgt,*normal,u/100,v/100))
    data = bytearray(struct.pack("<4sI",b"SL01",len(cells)))
    meta = dict(origin_lv95_ln02_m=ORIGIN, cell_cm=SIDE, credit="© swisstopo swissALTI3D 2025, swissBUILDINGS3D 3.0 2021",
                groups={},triangles=[0,0,0], replicated_edge_samples=9545 if full else 0)
    for (cx,cy),(ids,roof,wall) in cells.items():
        meta["groups"][f"{cx},{cy}"] = ids
        data.extend(struct.pack("<ii",cx*SIDE,cy*SIDE))
        for k,(vertices,indices) in enumerate((ground(cx,cy),(roof,None),(wall,None))):
            count = len(vertices)//VERTEX.size
            if indices is None:
                indices = range(count)
            data.extend(struct.pack("<ii",count,len(indices)))
            data.extend(vertices)
            data.extend(struct.pack(f"<{len(indices)}i",*indices))
            meta["triangles"][k] += len(indices)//3
    meta["sha256"] = hashlib.sha256(data).hexdigest()
    return data, meta


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("legacy",type=Path)
    parser.add_argument("--out",type=Path)
    parser.add_argument("--full",action="store_true",help="Include the padded outer survey")
    args = parser.parse_args()
    blob, report = prepare(args.legacy,args.full)
    if args.out:
        args.out.mkdir(parents=True,exist_ok=True)
        (args.out/"preview.bin").write_bytes(blob)
        (args.out/"manifest.json").write_text(json.dumps(report,indent=2),encoding="utf-8")
    print(len(blob), "bytes;", sum(map(len,report["groups"].values())), "groups;",
          report["triangles"], report["sha256"])
