"""Bern line speeds, braking horizons and arrival clocks, without Unreal."""
from pathlib import Path
import math
import re
import unittest

if __package__:
    from .track_test import LINK, TRAM, tangent, rail
    from .bus_test import LENGTH, BUS, SERVICE
else:
    from track_test import LINK, TRAM, tangent, rail
    from bus_test import LENGTH, BUS, SERVICE

SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
STREET = (SRC/'SLBernStreet.h').read_text()
CITY = STREET.split('inline void CityTram(')[1].split('#include "SLBus.inl"')[0]
RIDE = (SRC/'SLRide.inl').read_text()
DELTA = float(re.search(r'CruiseDelta=([\d.]+)/\.036', SERVICE)[1])/.036


def length(points):
    return sum(math.dist(a[:2], b[:2]) for a, b in zip(points, points[1:]))


def north(offset):
    u,v = tangent((0,0), (5659,-1393))
    cross = 10858-.0859652*3000
    x,y = -92110+3000*u-cross*v, -21346+3000*v+cross*u
    a,b = tangent(TRAM[0],TRAM[1])
    platform = x-(offset-200)*b, y+(offset-200)*a
    first = TRAM[0][0]-b*offset, TRAM[0][1]+a*offset
    return length([platform, first]+[rail(TRAM,i,offset) for i in range(1,15)])


rows = STREET.split('struct FNorthLine')[1].split('const V Stops[]={')[1].split('};')[0]
south = [tuple(map(float,row.split(','))) for row in re.findall(r'\{([^{}]+)\}', rows)][2:]
city = north(200)
park = city+length(LINK)
hasler = park+(length(south[:21])+length(south[:22]))/2
stops = {3:[0,city,park,hasler,park+length(south)-2450], 9:[0,north(-200)], 19:[0,LENGTH]}


def cap(line, d):
    if line==19:
        return 829
    if line==9 or d<city:
        return 408 if 16500<d<24200 else 685
    if d<park:
        return 330 if 4100<d-city<10700 else 660
    return 389 if d-park<9500 or d-park>52000 else 745


def journey(line, dt, direction, delta):
    route = stops[line][::direction]
    brake, power, decel = (162.,123.,180.) if line==19 else (147.,111.,160.)
    d, v, seconds = route[0], 0., 0.
    for stop in route[1:]:
        while abs(stop-d)>=.5:
            free = abs(stop-d)
            goal = min(cap(line,d)+delta, math.sqrt(2*brake*free+(brake*dt)**2)-brake*dt)
            v += max(-decel*dt,min(power*dt,goal-v))
            d += direction*min(free, v*dt)
            seconds += dt
            assert seconds<400 and (stop-d)*direction>=-.001
        assert v < 20.
        d,v = stop,0.
    return seconds


class Speeds(unittest.TestCase):
    def test_all_stops_both_directions(self):
        self.assertIn('ApproachSpeed(CapSpeed,Free,147.,Dt)', CITY)
        self.assertIn('ApproachSpeed(829.,Free,162.,Dt)', BUS)
        self.assertIn('Limit+CruiseDelta,FMath::Sqrt(2.*Decel*Free+Step*Step)-Step',SERVICE)
        self.assertAlmostEqual(DELTA*.036,6.)
        for line in stops:
            for direction in (-1,1):
                for dt in (.1,1/30,1/90):
                    old = journey(line,dt,direction,0)
                    new = journey(line,dt,direction,DELTA)
                    self.assertLess(new,old*.90)
                    if line==19:
                        self.assertTrue(49<new<51)

    def test_safe_stop_with_one_frame_in_reserve(self):
        horizon = float(re.search(r'constexpr double Horizon=([\d.]+);',CITY)[1])
        parked = float(re.search(r'D.SizeSquared2D\(\)>FMath::Square\(([\d.]+)\)',RIDE.split('double ParkedAhead(')[1])[1])
        v = 745+DELTA
        self.assertGreater(horizon-2000-235-72, v*v/294+.1*v)
        self.assertGreater(parked-35-300-50, v*v/294+.1*v)
        v = 829+DELTA
        self.assertGreater(parked-590-300-50, v*v/324+.12*v)

    def test_board_and_motion_share_position(self):
        for source in (CITY,BUS):
            self.assertLess(source.index('Wait>0. || Service->Open>.001'),source.index('ApproachSpeed('))
            self.assertLess(source.rindex('Place(D)'),source.rindex('Service->Step(D,Wait,'))
        self.assertIn('Name(AtStop?Here:Next)',SERVICE)
        self.assertIn('Wait>.85 && Open>.96',SERVICE)
        self.assertIn('TravelTime(Path.Hirsch-Path.Station,60.)',BUS)
        for run,previous in ((LENGTH,60.),(city,63.),(hasler-park,63.)):
            duration = 1.5*run/(1.5*run/previous+DELTA)
            self.assertAlmostEqual(.036*(1.5*run/duration-1.5*run/previous),6.)


if __name__ == '__main__':
    unittest.main()
