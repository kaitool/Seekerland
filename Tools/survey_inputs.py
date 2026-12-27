"""Reconstruct the two pinned Bern preview inputs from original swisstopo archives."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import urllib.request
from zipfile import ZipFile

ALTI = "https://data.geo.admin.ch/ch.swisstopo.swissalti3d/swissalti3d_2025_{}-1199/swissalti3d_2025_{}-1199_2_2056_5728.xyz.zip"
CITY = ("https://data.geo.admin.ch/ch.swisstopo.swissbuildings3d_3_0/swissbuildings3d_3_0_2021_1166-42/"
        "swissbuildings3d_3_0_2021_1166-42_2056_5728.citygml.zip")
ARCHIVES = [
    (ALTI.format(2600,2600), "c2c3d9633ed6da4c60948d15b5b474dfce4b28e0768130cf676d8f88f1dedf2d"),
    (ALTI.format(2601,2601), "aa57bcc67778c935fe3b35f781a3209fff62dfbc090b652aa9e5b1d39c674bfd"),
    (CITY, "574e9fd790d745d19073573e2f79b5a63d504d61b611dfd4487273a2c9b540d1"),
]
OUTPUTS = {
    "UnrealImport/Bern_1009x505.r16": "4e3206d106754115f76b9ce940dcdb4d4a177b3ba4914e25132bd405f7d0f456",
    "geodata/build.json": "e87d6e712a3b25beaee13d4cd27ec3e551b1b2b88827fa63a4c51979fef8e5a5",
}


def acquire(root, fetch=False):
    paths = []
    for url, expected in ARCHIVES:
        dest = root / url.rsplit("/", 1)[1]
        if not dest.exists() and fetch:
            root.mkdir(parents=True, exist_ok=True)
            with urllib.request.urlopen(url, timeout=90) as response:
                data = response.read(200_000_001)
            if hashlib.sha256(data).hexdigest() != expected:
                raise ValueError("Unexpected download or updated data at " + url)
            with dest.open("xb") as out:
                out.write(data)
        if hashlib.sha256(dest.read_bytes()).hexdigest() != expected:
            raise ValueError("Input checksum mismatch for " + dest.name)
        paths.append(dest)
    return paths


def raster(west, east):
    rows = [[] for _ in range(500)]
    for tile, path in enumerate([west,east], start=2600):
        with ZipFile(path) as z:
            name, = [k for k in z.namelist() if k.lower().endswith(".xyz")]
            with z.open(name) as src:
                if next(src).split() != [b"X", b"Y", b"Z"]:
                    raise ValueError("XYZ header")
                for i, line in enumerate(src):
                    e, n, h = line.split()
                    row, col = divmod(i, 500)
                    if int(e) != tile*1000+2*col+1 or int(n) != 1199999-2*row:
                        raise ValueError("Unexpected elevation grid")
                    rows[row].append(32768 + 2 * (round(float(h)*100) - 50000))
    return b"".join(struct.pack("<1009H", *([r[0]]*4 + r + [r[-1]]*5))
                    for r in [rows[0]]*2 + rows + [rows[-1]]*3)


def members(stream):
    tail = b""
    for block in iter(lambda: stream.read(4*1024*1024), b""):
        parts = (tail+block).split(b"</core:cityObjectMember>")
        tail = parts.pop()
        yield from parts


def city(path):
    # This parser is intentionally specific to the checksummed triangular 2021 export.
    first = re.compile(rb"<gml:posList>(.*?)</gml:posList>")
    ring = re.compile(rb"<bldg:(Roof|Wall|Ground)Surface\b|<gml:posList>(.*?)</gml:posList>")
    groups = []
    with ZipFile(path) as archive, archive.open(archive.namelist()[0]) as stream:
        for member in members(stream):
            match = first.search(member)
            if not match:
                continue
            e, n, _ = map(float, match[1].split()[:3])
            if not (2600420 < e < 2602050 and 1199180 < n < 1200040):
                continue
            kind, faces = 0, []
            for surface in ring.finditer(member):
                if surface[1]:
                    kind = {b"Roof":1, b"Wall":2, b"Ground":0}[surface[1]]
                elif kind:
                    xyz = iter(map(float, surface[2].split()))
                    pts = [[round(x-2600864,2),round(z-500,2),round(1199728-y,2)]
                           for x,y,z in zip(xyz,xyz,xyz)]
                    if pts and pts[0] == pts[-1]:
                        pts.pop()
                    if len(pts) >= 3:
                        if len(pts) != 3:
                            raise ValueError("Unexpected n-gon")
                        faces.append([kind]+pts)
            if faces:
                groups.append(faces)
    return json.dumps(groups,separators=(",",":")).encode()


def reproduce(folder, fetch=False):
    west, east, buildings = acquire(folder, fetch)
    result = dict(zip(OUTPUTS, [raster(west,east),city(buildings)]))
    for name, payload in result.items():
        digest = hashlib.sha256(payload).hexdigest()
        if digest != OUTPUTS[name]:
            raise ValueError("Reconstruction failed for " + name + " " + digest)
        print(name, len(payload), digest)
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path, help="Input ZIP folder")
    parser.add_argument("--fetch", action="store_true", help="Download missing pinned swisstopo archives")
    parser.add_argument("--out", type=Path, help="Fresh generated input root")
    args = parser.parse_args()
    data = reproduce(args.folder, args.fetch)
    if args.out:
        for name, payload in data.items():
            target = args.out/name
            target.parent.mkdir(parents=True, exist_ok=True)
            if target.exists() and target.read_bytes() == payload:
                continue
            with target.open("xb") as stream:
                stream.write(payload)
