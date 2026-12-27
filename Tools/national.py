#!/usr/bin/env python3
"""Index local swissALTI3D 2 m XYZ archives without extracting or modifying them."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import re
import sys
from zipfile import ZipFile, BadZipFile

PATTERN = re.compile(r"swissalti3d_(\d{4})_(2\d{3})-(1\d{3})_2_2056_5728\.xyz\.zip", re.I)
BASE = "https://data.geo.admin.ch/ch.swisstopo.swissalti3d"
ORIGIN = (2601001, 1199499, 500)
SIDE = 500


def tile_id(x, y):
    return f"{x}-{y}"


def identify(path):
    match = PATTERN.fullmatch(path.name)
    if not match:
        raise ValueError(f"Expected a 2 m LV95/LN02 swissALTI3D XYZ ZIP: {path.name}")
    year, x, y = map(int, match.groups())
    return x, y, year


def inspect_stream(stream, x, y):
    """Validate every point against the north-west to south-east cell-centre lattice."""
    if stream.readline(128).split() != [b"X", b"Y", b"Z"]:
        raise ValueError("Expected X Y Z header")
    lo, hi = math.inf, -math.inf
    west, east = [], []
    x0, y0 = 1000*x + 1, 1000*y + 999
    for j in range(SIDE):
        row = []
        northing = y0 - 2*j
        for i in range(SIDE):
            parts = stream.readline(128).split()
            easting = x0 + 2*i
            if len(parts) != 3 or float(parts[0]) != easting or float(parts[1]) != northing:
                raise ValueError(f"Missing, duplicate or displaced sample at {easting} {northing}")
            h = float(parts[2])
            if not 0 < h < 5000:
                raise ValueError(f"Unsupported or missing elevation at {easting} {northing}")
            row.append(h)
        if j == 0:
            north = row
        west.append(row[0])
        east.append(row[-1])
        lo, hi = min(lo, min(row)), max(hi, max(row))
    if stream.read(1):
        raise ValueError("Unexpected data after sample 250000")
    return [lo, hi], (west, east, row, north)


def scan(path):
    x, y, year = identify(path)
    digest = hashlib.sha256()
    with path.open("rb") as raw:
        for chunk in iter(lambda: raw.read(1048576), b""):
            digest.update(chunk)
        raw.seek(0)
        with ZipFile(raw) as archive:
            members = [m for m in archive.infolist() if m.filename.lower().endswith(".xyz")]
            if len(members) != 1 or members[0].file_size > 32000000:
                raise ValueError("Expected exactly one XYZ member, at most 32 MB")
            with archive.open(members[0]) as stream:
                heights, edges = inspect_stream(stream, x, y)
    key = tile_id(x, y)
    record = dict(id=key, year=year, sha256=digest.hexdigest(), file=path.name,
                  catalogue_url_candidate=f"{BASE}/swissalti3d_{year}_{key}/{path.name.lower()}",
                  lv95_bounds_m=[x*1000,y*1000,(x+1)*1000,(y+1)*1000],
                  northwest_sample_ue_xy_cm=[(x*1000+1-ORIGIN[0])*100,
                                            (ORIGIN[1]-y*1000-999)*100],
                  ln02_range_m=heights, samples=SIDE*SIDE, stage="survey_verified")
    return record, edges


def compare(before, after, direction, limit):
    """Two distinct samples 2 m apart. A large step is a review hint, never proof of a crack."""
    first, a = before
    second, b = after
    if len(a) != SIDE or len(b) != SIDE:
        raise ValueError("Incomplete seam")
    steps = [round(abs(u-v), 6) for u,v in zip(a,b)]
    largest = max(steps)
    review = [i for i, step in enumerate(steps) if step > limit]
    return dict(tiles=[first["id"],second["id"]], axis=direction, pairs=len(steps),
                max_step_m=round(largest,6), max_step_index=steps.index(largest),
                above_limit=len(review), first_review_indices=review[:10],
                mixed_year=first["year"] != second["year"])


def rectangle(box):
    x0,y0,x1,y1 = box
    if not (2000 <= x0 < x1 <= 3000 and 1000 <= y0 < y1 <= 2000):
        raise ValueError("Expected LV95 kilometre bounds west south east north, east and north exclusive")
    return {(x,y) for x in range(x0,x1) for y in range(y0,y1)}


def audit(paths, boxes=(), limit=5.0):
    if not math.isfinite(limit) or limit <= 0:
        raise ValueError("Expected a finite positive step threshold in metres")
    indexed = {}
    for path in paths:
        key = identify(path)[:2]
        if key in indexed:
            raise ValueError(f"Multiple archives for {tile_id(*key)}. Select a single edition.")
        indexed[key] = path
    if not indexed:
        raise ValueError("No matching 2 m XYZ archives")
    xs,ys = zip(*indexed)
    bounds = [min(xs),min(ys),max(xs)+1,max(ys)+1]
    requested = set()
    for box in boxes:
        requested.update(rectangle(box))
    gaps = (requested if boxes else rectangle(bounds)) - indexed.keys()
    records, seams, north_edges = [], [], {}
    left = None
    # Scan from south to north, keeping just the most recent north edge per easting.
    for x,y in sorted(indexed, key=lambda point: (point[1],point[0])):
        path = indexed[x,y]
        try:
            item, (west,east,south,north) = scan(path)
        except (ValueError, BadZipFile, OSError, RuntimeError, EOFError) as exc:
            raise ValueError(f"{path.name}: {exc}") from exc
        records.append(item)
        if (x-1,y) in indexed:
            seams.append(compare(left,(item,west),"east",limit))
        if (x,y-1) in indexed:
            seams.append(compare(north_edges[x],(item,south),"north",limit))
        left = item,east
        north_edges[x] = item,north
    return dict(schema="seekerland-survey-1", credit="© swisstopo, swissALTI3D",
                crs="EPSG:2056 + EPSG:5728", origin_lv95_ln02_m=ORIGIN,
                grid_m=2, samples=len(indexed)*SIDE*SIDE, tile_footprint_km2=len(indexed),
                observed_bounds_km=bounds, requested_boxes_km=boxes,
                gap_basis="requested_union" if boxes else "observed_envelope",
                absent_tile_ids=[tile_id(*p) for p in sorted(gaps)],
                review_step_m=limit, seams=seams, tiles=records)


def discover(inputs):
    for path in inputs:
        if path.is_dir():
            yield from (p for p in path.rglob("*") if PATTERN.fullmatch(p.name) and p.is_file())
        else:
            yield path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("inputs", nargs="+", type=Path)
    parser.add_argument("--expect", type=int, nargs=4, action="append", default=[],
                        metavar=("W","S","E","N"), help="Required half-open rectangle in LV95 km, repeatable")
    parser.add_argument("--review-step", type=float, default=5.0)
    parser.add_argument("--out", type=Path, help="Write a new JSON index instead of stdout")
    args = parser.parse_args()
    try:
        result = audit(discover(args.inputs), args.expect, args.review_step)
        output = json.dumps(result, ensure_ascii=False, indent=2, allow_nan=False) + "\n"
        if args.out:
            with args.out.open("x",encoding="utf-8") as destination:
                destination.write(output)
        else:
            print(output,end="")
    except (OSError, ValueError) as error:
        parser.error(str(error))
    if args.expect and result["absent_tile_ids"]:
        print("Required survey coverage incomplete. See absent_tile_ids.", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
