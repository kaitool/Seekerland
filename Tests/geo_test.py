"""Run with python3 Tests/geo_test.py <legacy-root> [--full]. No files are written."""
import argparse
import math
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Tools"))
from prepare_world import prepare, VERTEX, project


def check(root, full):
    if not __debug__:
        raise RuntimeError("Tests require assertions")
    assert project(2601033,1199583,533.65) == (3200,-8400,3365)
    data, meta = prepare(root, full)
    magic, count = struct.unpack_from("<4sI", data)
    assert magic == b"SL01" and count == (128 if full else 16)
    ids = [bid for buildings in meta["groups"].values() for bid in buildings]
    assert len(set(ids)) == len(ids) == (1599 if full else 416) and 484 in ids
    assert meta["triangles"] == ([1016064,65977,121303] if full else [127008,19607,39114])
    offset, grid = 8, {}
    for _ in range(count):
        ox, oy = struct.unpack_from("<ii", data, offset)
        offset += 8
        for section in range(3):
            n, m = struct.unpack_from("<ii", data, offset)
            offset += 8
            assert 0 <= n <= 500000 and m % 3 == 0
            vertices = []
            for _ in range(n):
                x,y,z,nx,ny,nz,u,v = VERTEX.unpack_from(data, offset)
                offset += VERTEX.size
                assert abs(math.hypot(nx,ny,nz) - 1) < 1e-5
                vertices.append((x,y,z,nx,ny,nz))
                if section == 0:
                    assert nz > 0 and (u,v) == (x/100,y/100)
                    point = z,nx,ny,nz
                    assert grid.setdefault((x+ox,y+oy),point) == point
                else:
                    axis = max(range(3), key=lambda i: abs((nx,ny,nz)[i]))
                    a,b = ((y+oy,-z),(x+ox,-z),(x+ox,y+oy))[axis]
                    assert math.dist((u,v),(a/100,b/100)) < 0.0001
            indices = struct.unpack_from(f"<{m}i", data, offset)
            if m:
                assert min(indices) >= 0 and max(indices) < n
            for i in range(0,m,3):
                a,b,c = (vertices[k] for k in indices[i:i+3])
                x,y,z = (c[k]-a[k] for k in range(3))
                p,q,r = (b[k]-a[k] for k in range(3))
                cross = y*r-z*q,z*p-x*r,x*q-y*p
                if section == 0:
                    assert cross[2] > 0
                else:
                    assert sum(v*n for v,n in zip(cross,a[3:])) > 0
            offset += m*4
    assert offset == len(data)
    assert len(grid) == (509545 if full else 64009)
    assert grid[3200,-8400][0] == 3365 and grid[3400,-8000][0] == 3379
    print(count, len(data), meta["triangles"], len(ids), len(grid), meta["sha256"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("legacy", type=Path)
    parser.add_argument("--full", action="store_true")
    args = parser.parse_args()
    check(args.legacy, args.full)
