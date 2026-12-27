"""Check actual Bern player starts against the exported SL01 triangles, in centimetres."""
import argparse
import ast
from math import cos, sin, radians, dist, sqrt, degrees, acos
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Tools"))
from prepare_world import prepare, VERTEX


def require(ok, message):
    if not ok:
        raise AssertionError(message)


def settings():
    script = (ROOT / "Content/Python/bootstrap_bern.py").read_text(encoding="utf-8")
    runner = (ROOT / "Source/Seekerland/SLRunner.cpp").read_text(encoding="utf-8")
    starts, = [ast.literal_eval(node.value) for node in ast.parse(script).body
               if isinstance(node, ast.Assign) and getattr(node.targets[0], "id", "") == "STARTS"]
    require(len(starts) == 2, "Expected two PlayerStarts")
    def numbers(pattern, source=runner):
        match = re.search(pattern, source)
        require(match, "Review changed source: " + pattern)
        return tuple(float(x) for x in match.groups())
    radius, half = numbers(r"InitCapsuleSize\(\s*([\d.]+),\s*([\d.]+)\s*\)")
    length, = numbers(r"Arm->TargetArmLength\s*=\s*([\d.]+)\s*;")
    probe, = numbers(r"Arm->ProbeSize\s*=\s*([\d.]+)\s*;")
    rise, = numbers(r"Arm->TargetOffset\s*=\s*FVector\(0,\s*0,\s*([\d.]+)\)")
    offset, = numbers(r"Arm->SocketOffset\s*=\s*FVector\(0,\s*(-?[\d.]+),\s*0\)")
    yaw, = numbers(r"Rotator\(pitch=0,\s*yaw=(-?[\d.]+),\s*roll=0\)", script)
    require(re.search(r"Arm->bDoCollisionTest\s*=\s*true", runner), "Enable spring arm traces")
    require(0 < radius <= half and 0 < probe < length, "Invalid capsule or probe")
    return starts, radius, half, length, probe, rise, offset, radians(yaw)


def sub(a,b):
    return a[0]-b[0],a[1]-b[1],a[2]-b[2]


def add(a,b,t=1):
    return a[0]+b[0]*t,a[1]+b[1]*t,a[2]+b[2]*t


def dot(a,b):
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]


def cross(a,b):
    return a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]


def clamp(t):
    return min(1,max(0,t))


def segment_gap(p,q,a,b):
    """Minimum separation of two closed line segments, including endpoints."""
    u,v,w = sub(q,p),sub(b,a),sub(p,a)
    uu,uv,vv,uw,vw = dot(u,u),dot(u,v),dot(v,v),dot(u,w),dot(v,w)
    if not vv:
        return dist(a,add(p,u,clamp(-uw/uu))) if uu else dist(p,a)
    denom = uu*vv-uv*uv
    s = clamp((uv*vw-vv*uw)/denom) if denom > 0 else 0
    t = clamp((uv*s+vw)/vv)
    if uu:
        s = clamp((uv*t-uw)/uu)
    return dist(add(p,u,s),add(a,v,t))


def gap(p,q,tri):
    """Closed segment to two-sided triangle. A swept sphere intersects when gap <= radius."""
    a,b,c = tri
    edges = ((a,b),(b,c),(c,a))
    normal = cross(sub(b,a),sub(c,a))
    area2 = dot(normal,normal)
    best = min(segment_gap(p,q,i,j) for i,j in edges)
    if not area2:
        return best
    def inside(point):
        return all(dot(cross(sub(j,i),sub(point,i)),normal) >= -1e-10*area2 for i,j in edges)
    d,e = dot(normal,sub(p,a)),dot(normal,sub(q,a))
    if d*e < 0 and inside(add(p,sub(q,p),d/(d-e))):
        return 0.0
    for endpoint,offset in ((p,d),(q,e)):
        if inside(endpoint):
            best = min(best,abs(offset)/sqrt(area2))
    return best


def neighbourhood(blob, starts, margin):
    magic,count = struct.unpack_from("<4sI",blob)
    require(magic == b"SL01", "Unsupported preview")
    i = 8
    ground,buildings = [],[]
    bounds = [(min(axis)-margin,max(axis)+margin) for axis in zip(*starts)][:2]
    for _ in range(count):
        ox,oy = struct.unpack_from("<ii",blob,i)
        i += 8
        for section in range(3):
            n,m = struct.unpack_from("<ii",blob,i)
            i += 8
            vertices = [(ox+x,oy+y,z) for x,y,z,*_ in
                        VERTEX.iter_unpack(memoryview(blob)[i:i+32*n])]
            i += 32*n
            for a,b,c in struct.iter_unpack("<3i",memoryview(blob)[i:i+4*m]):
                tri = vertices[a],vertices[b],vertices[c]
                if all(max(axis) >= low and min(axis) <= high
                       for axis,(low,high) in zip(zip(*tri),bounds)):
                    (buildings if section else ground).append(tri)
            i += 4*m
    require(i == len(blob) and ground and buildings, "Incomplete neighbourhood")
    return ground,buildings


def check(root,full=False):
    flat = ((0,0,0),(10,0,0),(0,10,0))
    require(gap((2,2,-1),(2,2,1),flat)==0, "Face intersection")
    require(gap((-1,2,3),(12,2,3),flat)==3, "Parallel sweep")
    require(gap((13,0,4),(13,0,4),flat)==5, "Vertex contact")
    require(gap((5,-7,4),(5,-3,4),flat)==5, "Edge contact")
    starts,r,h,length,probe,rise,side,yaw = settings()
    margin = max(1200,length+abs(side)+probe+500)
    ground,walls = neighbourhood(prepare(root,full)[0],starts,margin)
    def nearest(a,b,faces):
        return min(gap(a,b,t) for t in faces)
    def capsule(point,faces):
        return nearest(add(point,(0,0,r-h)),add(point,(0,0,h-r)),faces)-r
    require(dist(starts[0][:2], starts[1][:2])>2*r, "Overlapping starts")
    eyes = []
    for i,start in enumerate(starts,1):
        air = capsule(start,ground)
        wall = capsule(start,walls)
        require(air>0 and wall>0, f"Start {i} intersects survey")
        # Find the first downward terrain contact within the lower half of the capsule.
        lo,hi = 0.0,h-r
        require(capsule(add(start,(0,0,-hi)),ground)<=0, f"Start {i} lacks ground")
        for _ in range(16):
            mid = (lo+hi)/2
            if capsule(add(start,(0,0,-mid)),ground)>0:
                lo = mid
            else:
                hi = mid
        settled = add(start,(0,0,-lo))
        axis = add(settled,(0,0,r-h)),add(settled,(0,0,h-r))
        a,b,c = min(ground,key=lambda tri: gap(*axis,tri))
        normal = cross(sub(c,a),sub(b,a))
        slope = degrees(acos(normal[2]/sqrt(dot(normal,normal))))
        require(gap(*axis,(a,b,c))-r < 0.01 and slope<45, f"Start {i} lacks stable support")
        require(nearest(add(settled,(0,0,r-h)),add(start,(0,0,h-r)),walls)>r,
                f"Start {i} hits building while descending")
        cameras = []
        for origin in (start,settled):
            pivot = add(origin,(0,0,rise))
            for offset in (side,-side):
                end = add(pivot,(-length*cos(yaw)-offset*sin(yaw),
                                 -length*sin(yaw)+offset*cos(yaw),0))
                terrain = nearest(pivot,end,ground)-probe
                building = nearest(pivot,end,walls)-probe
                require(min(terrain,building)>0, f"Start {i} camera obstructed")
                cameras.append((round(terrain,2),round(building,2)))
        eyes.append(add(settled,(0,0,rise)))
        print(f"Start {i} cm: floor gap {air:.2f}, building gap {wall:.2f}, drop {lo:.2f}, slope {slope:.2f} deg, "
              f"camera (ground,building) spawn R/L, settled R/L {cameras}")
    sight = nearest(*eyes,ground+walls)
    require(sight>0, "Blocked line between settled shoulder pivots")
    print(f"Shoulder line {dist(*eyes):.2f} cm, minimum surface distance {sight:.2f} cm")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("legacy",type=Path)
    parser.add_argument("--full",action="store_true")
    args = parser.parse_args()
    check(args.legacy,args.full)
