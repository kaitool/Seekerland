"""Münsterplattform to the Aare via Mattentreppe and Badgasse, in cm.

Run python3 -B Tests/matte_access_test.py. These are geometric checks, not gameplay.
"""
from collections import defaultdict
import math
import re
import unittest

if __package__:
    from . import riverside_test as bern
    from .start_test import gap
    from .tram_museum_test import clip
else:
    import riverside_test as bern
    from start_test import gap
    from tram_museum_test import clip


flights, landings, world = bern.matte()
code = (bern.SRC/'SLBernStreet.h').read_text().split('void Mattentreppe()',1)[1].split('void Plaefe()',1)[0]
runner = (bern.SRC/'SLRunner.cpp').read_text()
radius, half = map(float, re.search(r'InitCapsuleSize\((\d+), (\d+)\)', runner).groups())
step = float(re.search(r'MaxStepHeight = ([\d.]+)f', runner)[1])
angle = float(re.search(r'SetWalkableFloorAngle\(([\d.]+)f', runner)[1])
walkable = math.cos(math.radians(angle))


def stop(name):
    text = (bern.SRC/'SLField.cpp').read_text()
    return tuple(map(float, re.search(r'\{\{([-\d.,]+)\},[^,]+,TEXT\("'+name+r'"\)', text)[1].split(',')))


def thresholds():
    """Stair edge, outward run, drop, lift over the last riser."""
    top = re.search(r'Part==0\)Threshold\(A,([\d.]+),([\d.]+)\)', code)
    toe = re.search(r'Part==4\)Threshold\(B\+Up\*([\d.]+),([-\d.]+),([\d.]+)\)', code)
    yield flights[0][0], float(top[1]), float(top[2]), 0.
    yield flights[-1][1], float(toe[2]), float(toe[3]), float(toe[1])


def stairs():
    """Centre line through the two right angles and the long switchback."""
    for i, (a,b,_) in enumerate(flights):
        if i:
            u,v,_,_,z,_ = landings[i-1]
            p = flights[i-1][1]
            if i == 1:
                yield p[0],a[1],z
            elif i == 2:
                yield (u+v)/2,p[1],z
                yield (u+v)/2,a[1],z
            elif i == 4:
                yield a[0],p[1],z
        yield a
        yield b


class MatteAccess(unittest.TestCase):
    def test_ramp_contacts_across_entire_tread(self):
        laps = tuple(map(float, re.search(r'Lap=CrossM\?([\d.]+):([\d.]+)', code).groups()))
        width, lift = map(float, re.search(r'W=Across\*([\d.]+),M=.*Up\*([\d.]+)', code).groups())
        breadth, depth = map(float, re.search(r'Size\(\)\*\.5\+Lap,([\d.]+),([\d.]+),B-A', code).groups())
        rail_inset = float(re.search(r'RA=A\+In\*([\d.]+)', code)[1])
        rail_radius = float(re.search(r'Rod\(Forged,RA,RB,([\d.]+),',code)[1])
        self.assertGreaterEqual(breadth,width)
        for i,(a,b,n) in enumerate(flights):
            length = math.dist(a,b)
            run = math.dist(a[:2],b[:2])
            cos, sin = run/length, (a[2]-b[2])/length
            cross = i in (0,4)
            lap = laps[0 if cross else 1]
            # Project both edges onto the long axis of the pitched UBoxComponent.
            # Its top face shifts downhill by depth*sin. Skew is worst at the wall.
            axis = 0 if cross else 1
            skew = width * abs(a[axis]-b[axis])/run
            self.assertGreater(cos,walkable)
            for end in (-1,1):
                self.assertGreater(lap*cos+end*depth*sin-skew,0,i)
            # Highest part of the box above a landing stays within a single rise.
            self.assertLess(lift+lap*sin+depth*cos,min(step,(a[2]-b[2])/n))
            perpendicular = (width-rail_inset)*math.sqrt(1-(skew/width)**2)
            self.assertGreater(perpendicular-rail_radius,radius)


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class MatteSurvey(unittest.TestCase):
    floor = bern.Survey.floor

    @classmethod
    def setUpClass(cls):
        cls.grid = bern.terrain()
        x,y,_ = world(0,0,0)
        u,v,_ = world(1,0,0)
        c,s = u-x,v-y
        cls.hill = [[((a-x)*c+(b-y)*s,(b-y)*c-(a-x)*s,z) for a,b,z in tri]
                    for tri in bern.survey_section((0,-12600),0)]
        cls.buildings = defaultdict(list)
        for cell in ((0,-12600),(0,0)):
            for layer in (1,2):
                for tri in bern.survey_section(cell,layer):
                    xs,ys,_ = zip(*tri)
                    if max(xs)<3000 or min(xs)>9800 or min(ys)>5700 or max(ys)<-6500:
                        continue
                    for i in range(int((min(xs)-100)//200),int((max(xs)+100)//200)+1):
                        for j in range(int((min(ys)-100)//200),int((max(ys)+100)//200)+1):
                            cls.buildings[i,j].append(tri)

    def test_last_landing_buried_corner_only(self):
        terrain = (bern.SRC/'BernPreview.h').read_text()
        x,right,back,y = map(float, re.findall(r'\bSlot\((\d+),(\d+),(\d+),(\d+),0\);',terrain)[-1])
        u,v,l,h,z,_ = landings[-1]
        self.assertEqual((right,back),(v,l))
        # Linear triangles attain their extrema at vertices after rectangle clipping.
        def peak(rect):
            return max(p[2] for poly in clip(self.hill,*rect) for p in poly)
        self.assertGreater(peak((x,v,-y,-l))-z,step)
        for rect in ((u,x,-h,-l),(x,v,-h,-y)):
            self.assertLess(peak(rect),z-3)

    def test_thresholds_seal_both_sides(self):
        self.assertIn('Face(Slate,A-W,A+W,B+W,B-W,Up)', code)
        width, skirt = map(float, re.search(r'W=South\*([\d.]+),Skirt=Up\*([\d.]+)',code).groups())
        for (u,v,z),run,drop,lift in thresholds():
            self.assertGreater(abs(run)/math.hypot(run,drop),walkable)
            for edge in (0,1):
                d = v+edge*run
                heights = [p[2] for poly in clip(self.hill,u-width,u+width,d,d) for p in poly]
                if edge:
                    self.assertLess(z+lift-drop,min(heights)-2)
                else:
                    self.assertGreater(z+lift,max(heights))
                    self.assertLess(z+lift-skirt,min(heights))

    def approach(self, threshold, marker, offset):
        """From the outermost riser across slate and terrain to the atlas point."""
        (u,v,z),run,drop,lift = threshold
        dx,dy,_ = world(offset,0,0)
        x0,y0,_ = world(0,0,0)
        a = world(u+offset,v,z+lift)
        b = world(u+offset,v+run,z+lift-drop)
        for x,y,top in bern.samples([a,b],2):
            yield x,y,max(top,self.floor(x,y)[0])
        for x,y in bern.samples([b[:2],(marker[0]+dx-x0,marker[1]+dy-y0)],2):
            h,n = self.floor(x,y)
            self.assertGreater(n,walkable,(x,y))
            yield x,y,h

    def test_both_approaches_across_capsule(self):
        for entry,name in zip(thresholds(),('Mattentreppe oben','Mattentreppe unten')):
            marker = stop(name)
            for offset in (-radius,0,radius):
                path = list(self.approach(entry,marker,offset))
                if not offset:
                    self.assertAlmostEqual(path[-1][2],marker[2],delta=.1)
                for p,q in bern.segments(path):
                    self.assertLess(abs(q[2]-p[2]),2.1,(p,q))

    def test_muenster_to_river_and_back(self):
        upper,lower = thresholds()
        bottom = stop('Mattentreppe unten')
        quay = stop('Zum Zähringer')
        path = list(self.approach(upper,stop('Mattentreppe oben'),0))[::-1]
        path.extend(world(*p) for p in bern.samples(list(stairs()),5))
        path.extend(self.approach(lower,bottom,0))
        # Turn down Badgasse between the terrace and Kaffeehalle to reach the quay.
        lane = [bottom[:2],(6290,360),(6510,1070),(8330,1430),(8740,1860),
                (8870,2900),(8900,4200),quay[:2]]
        for x,y in bern.samples(lane,5):
            z,n = self.floor(x,y)
            self.assertGreater(n,walkable,(x,y))
            path.append((x,y,z))
        self.assertAlmostEqual(path[-1][2],quay[2],delta=.1)
        # Same swept clearance both ways. Extra margin for sampling and ramp lift.
        for x,y,z in path:
            for tri in self.buildings[x//200,y//200]:
                if min(p[2] for p in tri)>z+2*half+100 or max(p[2] for p in tri)<z-100:
                    continue
                distance = gap((x,y,z+radius),(x,y,z+2*half-radius),tri)
                self.assertGreater(distance,radius+20,(x,y,z))
        for direction in (path,path[::-1]):
            for p,q in bern.segments(direction):
                self.assertLessEqual(math.dist(p[:2],q[:2]),5.01)
                self.assertLess(q[2]-p[2],step,(p,q))


if __name__ == '__main__':
    unittest.main()
