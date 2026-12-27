"""Generate the in-phone Bern relief map from SL01 terrain and roof geometry."""
from pathlib import Path
import argparse
import hashlib
import json
import math
import struct
import zlib

SIZE, HALF = 504, 252
# Final PNG has one pixel per metre, north at the top.
PALETTE = [(23,43,48), (31,54,59), (38,64,68), (45,73,75)]


def render(data):
    if data[:4] != b"SL01":
        raise ValueError("Unsupported survey format")
    count, = struct.unpack_from("<I",data,4)
    cursor = 8
    heights, roofs = {}, set()
    for _ in range(count):
        ox,oy = struct.unpack_from("<ii",data,cursor)
        cursor += 8
        for group in range(3):
            n,m = struct.unpack_from("<ii",data,cursor)
            cursor += 8
            if n < 0 or m < 0 or m%3 or cursor+32*n+4*m > len(data):
                raise ValueError("Corrupt cell")
            if group != 2 and -25200 <= ox < 25200 and -25200 <= oy < 25200:
                points = []
                for i in range(n):
                    x,y,z = struct.unpack_from("<3f",data,cursor+32*i)
                    x,y = HALF+(ox+x)/100, HALF+(oy+y)/100
                    if group == 0:
                        heights[round(x),round(y)] = z/100+500
                    else:
                        points.append((x,y))
                if group == 1:
                    for j in range(0,m,3):
                        a,b,c = [points[k] for k in struct.unpack_from("<3i",data,cursor+32*n+4*j)]
                        top = max(0,math.floor(min(a[1],b[1],c[1])))
                        bottom = min(SIZE,math.ceil(max(a[1],b[1],c[1])))
                        for row in range(top,bottom):
                            scan = row+.5
                            cuts = [x+(u-x)*(scan-y)/(v-y) for (x,y),(u,v) in [(a,b),(b,c),(c,a)]
                                    if min(y,v) <= scan < max(y,v)]
                            if len(cuts) == 2:
                                for x in range(max(0,math.ceil(min(cuts)-.5)),min(SIZE,math.ceil(max(cuts)-.5))):
                                    roofs.add((x,row))
            cursor += 32*n + 4*m
    if len(heights) != 253*253 or cursor != len(data) or not roofs:
        raise ValueError("Incomplete phone map")
    raw = bytearray()
    for y in range(SIZE):
        raw.append(0)
        for x in range(SIZE):
            i,j = x//2*2,y//2*2
            h,e,s = heights[i,j],heights[i+2,j],heights[i,j+2]
            if (x,y) in roofs:
                rgb = (171,180,169)
            elif h//5 != e//5 or h//5 != s//5:
                rgb = (69,94,91)
            else:
                rgb = PALETTE[max(0,min(3,round(1.5+h-(s+e)*.5)))]
            raw.extend(rgb)
    def chunk(tag,body):
        return struct.pack(">I",len(body))+tag+body+struct.pack(">I",zlib.crc32(tag+body))
    png = b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",SIZE,SIZE,8,2,0,0,0))
    return png+chunk(b"IDAT",zlib.compress(raw,9))+chunk(b"IEND",b""),len(roofs)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("folder",type=Path)
    args = cli.parse_args()
    source = (args.folder/"preview.bin").read_bytes()
    expected = json.loads((args.folder/"manifest.json").read_text(encoding="utf-8"))["sha256"]
    if hashlib.sha256(source).hexdigest() != expected:
        raise ValueError("Invalid source digest")
    image,pixels = render(source)
    (args.folder/"field.png").write_bytes(image)
    print("Phone map",len(image),"bytes",pixels,"roof pixels")
