"""Atlas footpaths, route projections and camera geometry. No Unreal launch required."""
import math
import re
import unittest
from itertools import accumulate

if __package__:
    from . import matte_access_test as matte
    from . import riverside_test as bern
    from . import welle_access_test as station
else:
    import matte_access_test as matte
    import riverside_test as bern
    import welle_access_test as station


field = (bern.SRC/'SLField.cpp').read_text()
atlas = field.split('struct FAtlas {', 1)[1].split('inline FAtlas Atlas;', 1)[0]
body = atlas.split('FWalk Walks[]={', 1)[1].split('};', 1)[0]
guide = (bern.SRC/'SLWalkGuide.inl').read_text()
frame = (bern.SRC/'BernPreview.h').read_text().split('struct FMatteStairs', 1)[1].split('\n    };', 1)[0]
starts = [(tuple(map(float, xyz.split(','))), float(yaw), name, direction, route)
          for xyz, yaw, name, direction, route in re.findall(
              r'\{\{\{([-.\d,]+)\},([-.\d]+),TEXT\("([^"]+)"\),[-.\d]+\},TEXT\("([^"]+)"\),EWalkPath::(\w+)\}', body)]
stairs = [matte.world(*point) for point in matte.stairs()]


def path(i):
    a, _, _, _, route = starts[i]
    b = starts[i ^ 1][0]
    if route == 'Matte':
        return [a, *(stairs if a[2] > b[2] else reversed(stairs)), b]
    if route == 'Welle':
        top, bottom = sorted((a, b), key=lambda p: -p[2])
        x, y = [(v-u)/math.dist(top[:2], bottom[:2]) for u, v in zip(top, bottom)][:2]
        approach, apron = map(float, re.findall(r'Axis\*([\d.]+)\);', guide))
        line = [top, (top[0]+approach*x, top[1]+approach*y, top[2]),
                (bottom[0]-apron*x, bottom[1]-apron*y, bottom[2]), bottom]
        return line if a == top else line[::-1]
    return [a, b]


def project(pos, line, lengths):
    best, along = math.inf, None
    for i, (a, b) in enumerate(bern.segments(line)):
        t = sum((p-u)*(v-u) for p,u,v in zip(pos,a,b))/math.dist(a,b)**2
        point = [u+min(1,max(0,t))*(v-u) for u,v in zip(a,b)]
        gap = math.dist(pos,point)
        if gap < best:
            best, along = gap, lengths[i]+math.dist(a,point)
    return best, along


class Walks(unittest.TestCase):
    def test_atlas_is_local_and_uses_a_single_walk_page(self):
        rows = int(re.search(r'int Rows=(\d+)', atlas)[1])
        self.assertEqual(len(starts), rows)
        self.assertEqual(len(set(p[2] for p in starts)), rows)
        self.assertEqual([p[-1] for p in starts], ['Matte']*2+['Direct']*4+['Welle']*2)
        self.assertIn('Order.Add(Total+I)', atlas)
        self.assertIn('!Walking() && (FCString::Strcmp(Stops[Place]', atlas)
        self.assertIn('if(Walking())return Walks[Row].Start;', atlas)
        self.assertIn('if(Walking())return Visit(W,PC,P,Target,&Walks[Row].Start)', atlas)
        self.assertIn('Guide.Start(P,Walks[Row].Start,Walks[Row^1].Start', atlas)
        self.assertIn('W->GetNetMode()!=NM_Standalone || !PC->IsLocalController()', field)
        self.assertIn('if(Action>=100 && Action<109)', field)
        self.assertIn('Sender->Rules.cash-=10', field)
        self.assertIn('if(Pages()>1 && Y>=559.', atlas)
        self.assertIn('Guide.Stop();', atlas.split('if(Owner.Get()!=PC)', 1)[1])
        self.assertIn('Walker.Get()!=P', guide)
        for command in ('TeleportTo', 'SetActor', 'AddMovementInput', 'ServerAction'):
            self.assertNotIn(command, guide)

    def test_both_directions_follow_the_same_ground(self):
        self.assertIn('if(Up)Algo::Reverse(Points)', guide)
        self.assertIn('Stairs::Centreline', guide)
        self.assertIn('if(Part==2)', frame)
        self.assertIn('Add(FVector(Mid,End.Y,A.Z))', frame)
        self.assertIn('Add(FVector(Mid,A.Y,A.Z))', frame)
        for i, (origin, yaw, name, hint, kind) in enumerate(starts):
            line = path(i)
            self.assertEqual(line, path(i ^ 1)[::-1])
            heading = math.atan2(line[1][1]-origin[1], line[1][0]-origin[0])
            self.assertGreater(math.cos(heading-math.radians(yaw)), .9999, name)
            lengths = list(accumulate([0]+[math.dist(a,b) for a,b in bern.segments(line)]))
            self.assertGreater(min(b-a for a,b in bern.segments(lengths)), 80)
            if kind == 'Matte':
                self.assertIn(str(sum(run[2] for run in matte.flights)), hint)
                self.assertGreater(lengths[-1], 1.2*math.dist(origin,line[-1]))
            if kind == 'Welle':
                self.assertIn(str(int(station.COUNT)), hint)
                self.assertAlmostEqual(math.dist(line[1][:2],line[2][:2]), station.RUN*station.COUNT, delta=1)
            previous = 0.
            for p in bern.samples(line, 8):
                gap, progress = project(p, line, lengths)
                self.assertLess(gap, .001)
                self.assertGreaterEqual(progress+.001, previous)
                previous = progress
            self.assertAlmostEqual(previous, lengths[-1], places=3)

    def test_camera_clearance_on_every_turn(self):
        self.assertIn('Stairs::Flights(Flight)', matte.code)
        self.assertIn('Centreline([&](FVector B)', frame)
        self.assertIn('SLRegion::FMatteStairs::CameraCover(PawnBase)', matte.runner)
        self.assertIn('StairOrigin=FMatteStairs::Origin-FVector(X,Y,0)', (bern.SRC/'BernPreview.h').read_text())
        inside, outside = map(float, re.search(r'SmoothStep\(([\d.]+),([\d.]+),', frame).groups())
        x0,x1,y0,y1 = map(float, re.findall(r'Feet\.[XY][<>]\s*(-?[\d.]+)', frame))
        for x,y,z in stairs:
            self.assertGreater(min(x-x0,x1-x,y-y0,y1-y), outside)
        self.assertGreater(inside, 92)
        for i in (0,1):
            self.assertGreater(project(starts[i][0], stairs, [0]*len(stairs))[0], outside)
        arm = float(re.search(r'Min\(([\d.]+),StationLength\)', matte.runner)[1])
        probe = float(re.search(r'Arm->ProbeSize = (\d+)', matte.runner)[1])
        self.assertLess(arm, 170)
        self.assertGreater(arm, 110)
        self.assertIn('H+Ceiling+5.5,(D-U)*.5,(High-Low)*.5,5.5)', matte.code)
        # The old ceiling alone let the lens pass through the lintel at -50 degrees.
        self.assertIn('Block(4900,-960,A4+278.5,94,9,20.5)', matte.code)
        self.assertIn('Block(U,-958.5,A4+90.,9,9.5,205)', matte.code)
        pitch = math.radians(50)
        lens = (-869-arm*math.cos(pitch),154+arm*math.sin(pitch))
        self.assertLess(abs(lens[0]+960),9+probe)
        self.assertLess(abs(lens[1]-278.5),20.5+probe)
        self.assertGreater(4984-4816-18,2*matte.radius+2*probe)

    def test_each_walk_pin_can_be_clicked_independently(self):
        pins = []
        for (x,y,_), *_ in starts:
            for k in range(97):
                angle = 2.39996323*k
                radius = 27+8*math.sqrt(k) if k else 0.
                candidate = (46+(x+200100)*.00156+radius*math.cos(angle),
                             113+(y+50100)*.00156+radius*math.sin(angle))
                if all(math.dist(candidate,pin)>=30 for pin in pins):
                    break
            self.assertTrue(60 <= candidate[0] <= 500 and 89 <= candidate[1] <= 567)
            pins.append(candidate)
        for w,h in ((1024,768),(1280,720),(2560,1080),(3024,1964)):
            scale = min(w/1000, h/650)
            for i,(x,y) in enumerate(pins):
                click = ((round(w/2+scale*(x-500))-w/2)/scale+500,
                         (round(h/2+scale*(y-325))-h/2)/scale+325)
                self.assertEqual([j for j,pin in enumerate(pins) if math.dist(pin,click)<=14], [i])


if __name__ == '__main__':
    unittest.main()
