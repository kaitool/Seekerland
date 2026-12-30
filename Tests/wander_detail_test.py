"""Check Wander's two shop fronts, the open entrance and bus stop in cm.

Run python3 -B Tests/wander_detail_test.py. Height checks use local region.bin.
"""
import math
import re
import unittest

if __package__:
    from . import sulgenau_test as shop
else:
    import sulgenau_test as shop

bern = shop.bern
source = (bern.SRC / 'SLCafeWander.inl').read_text()
east, additions = source.split('void WanderPaving()')
apron, fit = additions.split('void WanderEntrance()')
fittings, room = fit.split('void CafeWander()')
platform = east.split('// Grilles over the light well')[1].split('void MonbijouTrees')[0]
left, right = (bern.points('SLCafeWander.inl', key) for key in ('Left', 'Right'))
origin, end = left[0], right[0]
c, s = [(q-p)/math.dist(end, origin) for p, q in zip(origin[:2], end[:2])]
ox, oy, k = shop.numbers(r'Road\(([-\d]+),(\d+),0\),Normal=V\(-1\.,([.\d]+),0\)', apron)
length = math.hypot(1, k)


def world(u, d):
    return origin[0]+c*u-s*d, origin[1]+s*u+c*d


def west(x, y):
    return (ox-x+k*(y-oy))/length


def ranges():
    for n, a, step, b, step2, depth in re.findall(
            r'I<(\d+);\+\+I\)Course\(([\d.]+)\+([\d.]+)\*I,([\d.]+)\+([\d.]+)\*I,([-.\d]+)\)', apron):
        for i in range(int(n)):
            yield float(a)+float(step)*i, float(b)+float(step2)*i, float(depth)


def tile(u, d):
    x, y = world(u, d)
    a, b = max(0, -117000-x), y-110400
    rise = (.025*a-.01*b+.031*max(0, a-b) if b > 0
            else .056*a-.024*max(0, a-600-b))
    return x, y, 2996+.046*(y-oy)+rise+1.35


class Wander(unittest.TestCase):
    def test_existing_batches_and_collisions(self):
        parts = platform+apron+fittings
        self.assertNotRegex(parts, r'Block\(|(?:Face|Box|Rod)\((?:Stone|Slate),')
        self.assertNotRegex(parts, r'NewObject|LoadObject|QuartierProp\(|Letter\(|Glow\(|Commit\(')
        for name in ('WanderPaving', 'WanderEntrance', 'WanderWorkshop'):
            self.assertIn(name+'();', room.split('if(!Draw)return;')[1])

    def test_stairs_and_open_door(self):
        steps = [(int(a), int(b)) for a, b in re.findall(r'Box\(Stone,273,475,\d+,(\d+),3036,(\d+)\)', room)]
        d, pitch, z, rise = shop.numbers(r'D=([\d.]+)\+([\d.]+)\*I,Z=([\d.]+)-([\d.]+)\*I', fittings)
        self.assertEqual(steps, [(d+i*pitch, z-i*rise) for i in range(3)])
        lintel, = shop.numbers(r'Box\(Lead,280,468,1,8,(\d+),', room)
        self.assertGreater(lintel-3109, 2*shop.half_height+10)
        # Player, plus the shoulder camera, walk along the middle of the opening.
        solids = [tuple(map(float, line.split(','))) for line in re.findall(
            r'Block\(([-,\d]+)\)', room.split('Frame(Left[1]')[0])]
        self.assertGreater(len(solids), 12)
        for u, d in bern.samples([(374,-251), (374,431)], 2):
            for a, b, h, w, depth, high in solids:
                if h-high < 3109+2*shop.half_height:
                    self.assertGreater(shop.rectangle_gap(u,d,(a,b,w,depth)), max(60,shop.radius))
        frame, = shop.numbers(r'Box\(Oak,87,(\d+),2,12,Z,Z\+7\)', fittings)
        handle,width = shop.numbers(r'Rod\(Brass,V\((\d+),22,3187\),V\(262,22,3237\),([\d.]+),', fittings)
        self.assertLess(handle+width, frame)
        self.assertLess(frame, 280)

    def test_second_bay_and_workbench(self):
        a, b = left[1], right[1]
        tx, ty = [(q-p)/math.dist(a,b) for p,q in zip(a[:2],b[:2])]
        hooks = shop.numbers(r'for\(double U:\{([\d.]+),([\d.]+)\}\)Rod\(Brass,V\(U,-39,3328', fittings)
        for u in hooks:
            x,y = world(u,-39)
            self.assertTrue(0 < (x-a[0])*tx+(y-a[1])*ty < math.dist(a,b))
            self.assertTrue(2 < (y-a[1])*tx-(x-a[0])*ty < 61)
        self.assertIn('Box(Graphite,-3,Span+4,0,63,3350,3367)', room)
        l,r,back,front,top = shop.numbers(
            r'Box\(WalnutSeat,(\d+),(\d+),(-\d+),(-\d+),3199,(\d+)\)', room)
        a,b,y0,y1,z = shop.numbers(r'Box\(Oak,(\d+),(\d+),(-\d+),(-\d+),(\d+),3209\)', fittings)
        self.assertTrue(l < a < b < r and back < y0 < y1 < front and z == top)
        rail,radius = shop.numbers(r'Rod\(Brass,V\(392,(-\d+),3124\),V\(752,-384,3124\),([\d.]+),', fittings)
        self.assertLess(rail+radius, front)

    def test_flower_and_door_from_bus_edge(self):
        # Standing beside the boarding symbol with an empty carriageway.
        # Look at the door. The sign must clear the awning, return and crates.
        eye = -115626,110002,3204
        u,d,z = shop.numbers(r'Centre\((\d+),(-\d+),(\d+)\)', fittings)
        x,y = world(u,d)
        portal = world(374,0)
        yaw = math.atan2(portal[1]-eye[1],portal[0]-eye[0])
        theta = math.atan2(y-eye[1],x-eye[0])-yaw
        self.assertLess(abs(math.degrees(math.atan2(math.sin(theta),math.cos(theta)))), 25)
        for px,py,h in bern.samples([eye,(x,y,z)], 3):
            a,b = px-origin[0],py-origin[1]
            along,depth = a*c+b*s,b*c-a*s
            self.assertGreater(along, math.dist(origin,end)+10)
            if depth < 65:
                self.assertGreater(h, 3200)
                self.assertLess(h, 3350)
                self.assertGreater(depth,-45)

    def test_loading_edge_keeps_boarding_pad_clear(self):
        _, bus, _ = bern.points('SLBus.inl','Route')[:3]
        along = ((bus[0]-ox)*k+bus[1]-oy)/length+63.5
        runs = shop.numbers(r'for\(double U:\{([\d.]+),([\d.]+),([\d.]+)\}', platform)
        self.assertAlmostEqual(runs[1],along,delta=.5)
        near, far = shop.numbers(r'U-63,U\+63,(-\d+),(-\d+),1.6',platform)
        self.assertGreater(near, west(*bus[:2])-250+10)
        self.assertLess(far, -334-21)
        self.assertIn('Strip(6,0,Len,Edge,Edge+21.)',shop.grid)
        self.assertIn('Grate(B,101,1.6)',platform)
        self.assertIn('Block(U,106,Grade(U,106)+49.,Step*.5,4.,57.)',east)


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class Terrain(unittest.TestCase):
    def test_slabs_follow_mesh_and_stop_at_pavement(self):
        survey = bern.Survey()
        survey.grid = bern.terrain()
        self.assertEqual(len(list(ranges())),29)
        self.assertIn('Far=Platform?840.',shop.grid)
        self.assertIn('Normal)-840.',apron)
        def edge(u):
            return (west(*world(u,0))-840)*length/(-s-c*k)
        self.assertIn('D+47.>=FMath::Min(A,B)',apron)
        self.assertIn('Rise+1.35',apron)
        count=0
        for l,r,back in ranges():
            a,b=edge(l),edge(r)
            for u,d in ((l,a),(r,b)):
                self.assertAlmostEqual(west(*world(u,d)),840)
            self.assertTrue(0 < l < r < math.dist(left[0],right[0]) or 553 < l < r < 877)
            d = back
            while d < min(a,b):
                count += 1
                last = d+47 >= min(a,b)
                h,j = (a,b) if last else (d+38.5,d+38.5)
                pts = tile(l,d),tile(r,d),tile(r,j),tile(l,h)
                for indices in ((0,1,2),(0,2,3)):
                    tri = [pts[i] for i in indices]
                    for p in range(5):
                        for q in range(5-p):
                            x,y,z = [sum(t*w/4 for t,w in zip(axis,(p,q,4-p-q))) for axis in zip(*tri)]
                            clearance=z-survey.floor(x,y)[0]
                            self.assertTrue(.7 < clearance < 2.1, (x,y,clearance))
                if last:
                    break
                d += 39
        self.assertEqual(count,215)


if __name__ == '__main__':
    unittest.main()
