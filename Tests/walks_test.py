"""Atlas footpaths, route projections and camera geometry. No Unreal launch required."""
import math
import re
import unittest
from itertools import accumulate

if __package__:
    from . import sulgenau_test as cafe
    from . import matte_access_test as matte
    from . import riverside_test as bern
    from . import welle_access_test as station
else:
    import sulgenau_test as cafe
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


def from_axis(origin, axis, point):
    x,y,z=point
    c,s=(a/math.hypot(*axis) for a in axis)
    return origin[0]+x*c-y*s, origin[1]+x*s+y*c, z


def station_line():
    """Use the painted Hall and Welle bypasses as an independent reference."""
    def east(q):
        return from_axis((-92110,-21346),(5659,-1393),q)
    def west(q):
        return from_axis((-115764,-21138),(964,-268),q)
    z=station.ELEVATION+3.5
    line=[east(p) for p in bern.points('SLBahnhofWeg.inl','HallRoute')]
    for u,v in reversed(station.station_path()):
        line.append(east((u,v,station.ELEVATION if u==1820 else z)))
    rows=station.ROWS
    line.extend([west((22000,rows[10][5]+station.OFFSET,z)),
                 west((21000,rows[9][5]+station.OFFSET/3,z)),
                 west((20500,(rows[8][5]+rows[9][5])/2,z))])
    for j in range(8,-1,-1):
        line.append(west((rows[j][0],rows[j][5],station.LEVEL+(z-station.LEVEL)*min(1,j*.5))))
    line.extend(west(p) for p in bern.points('SLBahnhofWeg.inl','WestReturn'))
    return line


def path(i):
    a, _, _, _, route = starts[i]
    b = starts[i ^ 1][0]
    if route == 'Matte':
        return [a, *(stairs if a[2] > b[2] else reversed(stairs)), b]
    if route == 'Sulgenau':
        via = bern.points('SLWalkGuide.inl','SulgenauTurns')
        return [a, *(via if a[1] < b[1] else reversed(via)), b]
    if route in ('Markt', 'Monbijou', 'Hallwyl', 'Flora', 'Weiher'):
        via=bern.points('SLWalkGuide.inl',route+'Turns')
        forward = a[0]>b[0] if route in ('Hallwyl', 'Weiher') else a[0]<b[0]
        return [a, *(via if forward else reversed(via)), b]
    if route in ('Transfer', 'NorthPlatform'):
        first=4 if route=='NorthPlatform' else 2
        centres='NorthCentres' if first==4 else 'TransferCentres'
        def leg(index):
            mid=bern.points('SLBahnhofWeg.inl',centres)[index-first]
            lo,hi,level=bern.points('BernPreview.h','PerronCuts')[index]
            z=level+3.5
            lane=140.
            west=[from_axis((-115764,-21138),(964,-268),(row[0],row[6-index]+offset,z))
                  for row,offset in zip(station.ROWS[8:11],(0,lane/3,lane))]
            east=[(u,v+lane,z) for u,v in zip((-500,0,1000),mid)]
            east.extend((u,mid[2]+(hi-mid[2])*(u-1000)/820+shift,z) for u,shift in ((1540,lane),(1740,0)))
            east.extend([(1820,hi,level),(2550,lo,3654),(3100,lo,3654)])
            return west+[from_axis((-92110,-21346),(5659,-1393),q) for q in east]
        via=leg(first)+leg(first+1)[::-1]
        return [a, *(via if a[1]>b[1] else reversed(via)), b]
    if route == 'Station':
        via = station_line()
        return [a, *(via if a[0]>b[0] else reversed(via)), b]
    if route == 'Kornhaus':
        via=bern.points('SLWalkGuide.inl','KornhausTurns')
        return [a, *(via if a[1]>b[1] else reversed(via)), b]
    if route == 'Shops':
        via = bern.points('SLWalkGuide.inl','SulgenauTurns')[:2]+bern.points('SLWalkGuide.inl','FloristTurns')
        return [a, *(via if a[1]<b[1] else reversed(via)), b]
    if route in ('Passage','Walder'):
        south=bern.points('SLWalkGuide.inl','PassageSouth')
        if route=='Passage':
            via=bern.points('SLWalkGuide.inl','NeuengasseTurns')+south[:-1]
            assert south[-1]==max((a,b),key=lambda p:p[1])
        else:
            via=bern.points('SLWalkGuide.inl','WalderSill')+south+bern.points('SLWalkGuide.inl','SpitalAisle')
        return [a, *(via if a[1]<b[1] else reversed(via)), b]
    if route == 'Reitschule':
        via = bern.points('SLWalkGuide.inl','ReitPath')
        assert via[-1] == min(a,b,key=lambda p:p[2])
        return [a, *(via[:-1] if a[2] > b[2] else reversed(via[:-1])), b]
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
    def test_atlas_is_local_and_keeps_pairs_on_the_same_page(self):
        rows = int(re.search(r'int Rows=(\d+)', atlas)[1])
        self.assertEqual(rows,8)
        self.assertEqual(len(set(p[2] for p in starts)), 36)
        self.assertEqual([p[-1] for p in starts], ['Matte']*2+['Direct']*4+['Welle']*2+['Sulgenau']*2+
                         ['Reitschule']*2+['Station']*2+['Shops']*2+['Passage']*2+['Walder']*2+['Kornhaus']*2+
                         ['Transfer']*2+['Markt']*2+['NorthPlatform']*2+['Monbijou']*2+['Hallwyl']*2+
                         ['Flora']*2+['Weiher']*2)
        for i in range(len(starts)):
            offset = i//rows*rows
            self.assertEqual(offset+((i-offset)^1),i^1)
        self.assertIn('Order.Add(Total+I)', atlas)
        self.assertIn('!Walking() && (FCString::Strcmp(Stops[Place]', atlas)
        self.assertIn('return Walks[Offset+Row]',atlas)
        self.assertEqual(atlas.count('const int Row=Order.IndexOfByKey(Target)-Offset;'),2)
        self.assertIn('if(Walking())return Walk(Row).Start;', atlas)
        self.assertIn('if(Walking())return Visit(W,PC,P,Target,&Walk(Row).Start)', atlas)
        self.assertIn('Guide.Start(P,RouteFor(Row),Walk(Row^1).Start.Name)', atlas)
        self.assertIn('Result.Emplace(Walks[I].Start,Walks[I^1].Start,Walks[I].Path)',atlas)
        self.assertIn('return Routes[Offset+Row]',atlas)
        self.assertIn('if(Pending!=INDEX_NONE)return Order.IndexOfByKey(Pending)-Offset;', atlas)
        self.assertIn('const int Selection=Map.ActiveRow();',field)
        self.assertIn('const bool Paired=Map.Walking() && Selection==(J^1);',field)
        self.assertIn('const bool Chosen=Selection==J || Selection==J+1;',field)
        self.assertIn('W->GetNetMode()!=NM_Standalone || !PC->IsLocalController()', field)
        self.assertIn('if(Action>=100 && Action<109)', field)
        self.assertIn('Sender->Rules.cash-=10', field)
        self.assertIn('if(Pages()>1 && Y>=559.', atlas)
        self.assertIn('Guide.Stop();', atlas.split('if(Owner.Get()!=PC)', 1)[1])
        self.assertIn('Walker.Get()!=P', guide)
        for command in ('TeleportTo', 'SetActor', 'AddMovementInput', 'ServerAction'):
            self.assertNotIn(command, guide)

    def test_cafe_walk_uses_the_checked_door_and_waiting_area(self):
        # Compare with the model built independently from the actual room, bus
        # axles, platform and tree in sulgenau_test.py. The whole arrival circle
        # must fit the boarding zone and stay clear of the driver's brake strip.
        expected = cafe.route(cafe.doors[0][0])
        walk = path(8)
        self.assertEqual(len(walk),len(expected))
        for q, uv in zip(walk,expected):
            self.assertLess(math.dist(q[:2],cafe.world(*uv)),.02)
        gap=math.dist(walk[-1][:2],cafe.world(*expected[-1]))
        radius=float(re.search(r'ArrivalRadius=Route==EWalkPath::Sulgenau && !Up \? ([\d.]+)',guide)[1])
        self.assertIn('Dist2D(Foot,Points.Last())<Route->ArrivalRadius', guide)
        self.assertGreater(265-gap-radius,190)
        self.assertLess(radius+gap,415)
        self.assertGreater(radius,35)
        self.assertEqual(walk[0][2],cafe.level+cafe.cafe)
        self.assertIn('!Driving && Walk.Walker.Get()==P',field)
        self.assertIn('for(const auto& Turn:SulgenauTurns)Points.Add(Turn)',guide)

    def test_map_and_arrow_share_lengths_and_bends(self):
        self.assertIn('const auto& Path=Map.RouteFor(J).Points',field)
        self.assertIn('Map.RouteFor(J).Distance.Last()',field)
        self.assertIn('const auto& Points=Route->Points',guide)
        self.assertIn('const auto& Distance=Route->Distance',guide)
        for i, expected in enumerate((83,10,11,24,31,545,511,24,244,96,31,220,175,223)):
            for j in (2*i,2*i+1):
                metres=sum(math.dist(a,b) for a,b in bern.segments(path(j)))*.01
                self.assertEqual(round(metres),expected)

    def test_following_the_arrow_passes_through_the_cafe_door(self):
        # The aim point rounds corners. Check a walker following the arrow,
        # independently of the centreline clearance tests in sulgenau_test.
        lead=float(re.search(r'Min\(Progress\+([\d.]+),Distance.Last',guide)[1])
        door,width,_=cafe.doors[0]
        for i in (8,9):
            line=path(i)
            lengths=list(accumulate([0]+[math.dist(a,b) for a,b in bern.segments(line)]))
            pos=line[0]
            crossed=False
            for _ in range(1000):
                if math.dist(pos,line[-1])<(64 if i==8 else 90):
                    break
                gap,along=project(pos,line,lengths)
                self.assertLess(gap,30)
                u,d,_=cafe.local(*pos)
                if abs(d-8)<cafe.radius:
                    crossed=True
                    self.assertLess(abs(u-door)+cafe.radius+4+9+2.1,width*cafe.fraction)
                ahead=min(along+lead,lengths[-1])
                k=next(k for k,s in enumerate(lengths) if s>=ahead)
                t=(ahead-lengths[k-1])/(lengths[k]-lengths[k-1])
                aim=[a+(b-a)*t for a,b in zip(line[k-1],line[k])]
                pos=[a+(b-a)*5/math.dist(pos,aim) for a,b in zip(pos,aim)]
            else:
                self.fail('Arrow never reached '+starts[i^1][2])
            self.assertTrue(crossed)

    def test_wayfinding_arrow_clears_the_arrival_message(self):
        y=float(re.search(r'WalkY=.*?\?([.\d]+)f',field)[1])
        top,height=map(float,re.search(r'DrawRect\(Ink,22\*S,(\d+)\*S,355\*S,(\d+)\*S',field).groups())
        self.assertGreater(y,top+height)

    def test_transit_and_walks_are_reachable_without_pointer(self):
        controls=atlas.split('bool Handle(ASLRunner*',1)[1]
        for key in ('Left','Right','Up','Down','Enter','Zero','PageDown','PageUp'):
            self.assertIn('Press(EKeys::'+key+')',controls)
        self.assertIn('Pending=Order[Offset+Pick]',controls)
        self.assertIn('Pick>=0 && Pick<Visible()',controls)
        self.assertIn('Filter((Sort+Count+TabStep)%Count',controls)
        self.assertIn('Pending=KeyRow=INDEX_NONE',atlas.split('void Move(int Step)',1)[1])
        self.assertLess(controls.index('W->GetNetMode()!=NM_Standalone'),controls.index('const int TabStep'))
        self.assertNotIn('ServerAction',controls)
        for places in (201,len(starts),8):
            for step in (-1,1):
                order=[]
                start=row=0
                for _ in range(places):
                    order.append(start+row)
                    row+=step
                    if not 0<=row<min(8,places-start):
                        start=8*((start//8+step)%math.ceil(places/8))
                        row=0 if step>0 else min(8,places-start)-1
                self.assertEqual(order,[(i*step)%places for i in range(places)])
                self.assertEqual(start+row,0)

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
            # Kornhaus includes the two short granite entrance steps.
            self.assertGreater(min(b-a for a,b in bern.segments(lengths)), 44 if kind=='Kornhaus' else 80)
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

    def test_kornhaus_crosses_both_thresholds_in_order(self):
        self.assertIn('Points.Append(KornhausTurns)',guide)
        self.assertIn('Route==EWalkPath::Kornhaus ? From.Ground.Y<To.Ground.Y',guide)
        for u,steps,other in ((1706,(3924,3908,3891),2968),(2968,(3924,3908,3898),1706)):
            line=path(20 if u==1706 else 21)
            for p,d,z in zip(line,(-700,40,98,164),(3924,*steps)):
                self.assertLess(math.dist(p,from_axis((-33792,-21827),(1259,-5797),(u,d,z))),.02)
            self.assertLess(math.dist(line[-1],from_axis((-33792,-21827),(1259,-5797),(other,-700,3924))),.02)
            for x,y,z in line[4:-4]:
                d=((x+33792)*5797+(y+21827)*1259)/math.hypot(5797,1259)
                self.assertAlmostEqual(d,208,delta=.02)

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
        for offset in range(0,len(starts),8):
            self.check_pins(starts[offset:offset+8])

    def check_pins(self,page):
        pins = []
        for (x,y,_), *_ in page:
            for k in range(97):
                angle = 2.39996323*k
                radius = 27+8*math.sqrt(k) if k else 0.
                candidate = (46+(x+200100)*.00156+radius*math.cos(angle),
                             113+(y+50100)*.00156+radius*math.sin(angle))
                candidate = (max(60,min(500,candidate[0])), max(89,min(567,candidate[1])))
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
