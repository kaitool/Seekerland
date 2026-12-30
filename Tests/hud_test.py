"""Explore HUD layout and state checks without starting Unreal."""
import itertools
from pathlib import Path
import re
import unittest


SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
DRAW = (SRC / 'SLField.cpp').read_text().split('void ASLHud::DrawHUD()', 1)[1]
HUD = DRAW.split('if (Explore && !P->bPhone)', 1)[1].split('else if(!Explore)', 1)[0]
RIDE = (SRC / 'SLRide.inl').read_text()


class Hud(unittest.TestCase):
    def test_help_only_while_held_and_address_entry_stays_available(self):
        self.assertIn('P->bHideFieldHud && !P->bPhone && !P->bJoinAddress', DRAW)
        self.assertIn('!P->bJoinAddress && PlayerOwner->IsInputKeyDown(EKeys::I)', HUD)
        address, rest = HUD.split('else if(Help){', 1)
        self.assertIn('P->JoinAddress+TEXT("_")', address)
        help_card, other = rest.split('}else if(GetWorld()->GetTimeSeconds()<', 1)
        for item in ('LAN eröffnen', 'Beitreten', 'Doppelsprung', 'Sitzen / aufstehen',
                     'Parieren / ausweichen', 'Rangieren', 'Im Stand aussteigen'):
            self.assertIn(item, help_card)
        self.assertNotIn('LAN eröffnen', other)
        self.assertNotIn('GetVelocity().Size2D()<5.', HUD)
        self.assertIn('P->SessionNoticeUntil', HUD)
        self.assertIn('!Explore || P->bPhone', DRAW)

    def test_speed_damage_and_depot_do_not_depend_on_a_parking_bay(self):
        driving = HUD.split('const auto& Car=Ride->Vehicles[Ride->Active];', 1)[1].split('return;', 1)[0]
        self.assertIn('Ride->Vehicles.IsValidIndex(Ride->Active)', HUD)
        self.assertIn('Ride->Pilot.Get()==P', HUD)
        for token in ('Car.Damage,0.,1.', 'Ride->RearProbe', 'Ride->BumperCm',
                      'Ride->BrakeUntil', 'Ride->LookingBack', 'Ride->UsingPad',
                      'FMath::Abs(Ride->Speed)', 'SLLanes::Ride::DepotHint(Car)'):
            self.assertIn(token, driving)
        self.assertNotIn('Bays[', driving)
        depot = RIDE.split('FString DepotHint(', 1)[1].split('FString Prompt(', 1)[0]
        self.assertLess(depot.index('Car.BayIndex==INDEX_NONE'), depot.index('Bays[Car.BayIndex]'))
        factor = float(re.search(r'RoundToInt\(Speed\*([\d.]+)\)', driving)[1])
        self.assertAlmostEqual(33. / .036 * factor, 33.)

    def test_progress_meets_each_displayed_stop_in_both_directions(self):
        for token in ('Line.Outward?K:Line.End()-K', 'Line.Mark(Segment+1)-Line.Mark(Segment)',
                      'FMath::Lerp(StopX(Segment),StopX(Segment+1),Alpha)',
                      'Line.StopKey(K),Line.Name(K)', 'Tram.PlannedStop==K', 'Tram.ExitStop==K',
                      'Fit(Tram.Tip', 'Tram.Sitting?', 'Tram.HasMarker'):
            self.assertIn(token, HUD)
        width = float(re.search(r'Slot=([\d.]+)f/\(Line.End\(\)\+1\)', HUD)[1])
        for stops, outward in itertools.product(((28, 147, 382, 415, 729), (10, 485)), (True, False)):
            slot = width / len(stops)
            ordered = stops if outward else stops[::-1]
            last = 0.
            for distance in range(ordered[0], ordered[-1] + (1 if outward else -1), 1 if outward else -1):
                i = next(k for k in range(len(stops)-1) if distance <= stops[k+1])
                frac = (distance-stops[i])/(stops[i+1]-stops[i])
                cursor = slot * (.5 + (i+frac if outward else len(stops)-1-i-frac))
                self.assertLess(last, cursor)
                self.assertLess(cursor, width)
                if distance in stops:
                    self.assertAlmostEqual(cursor, (ordered.index(distance)+.5)*slot)
                last = cursor

    def test_explore_panels_fit_and_clear_each_other(self):
        self.assertIn('Card(18,Y,538,94)', HUD)
        self.assertIn('Card(X,Y,243,98)', HUD)
        self.assertIn('Card(Left,18,333,Driving && Ride->Chaos.IsValid()?256:Driving || Passenger?234:350)', HUD)
        self.assertIn('Handbremse', HUD)
        self.assertIn('Sim->RPM', HUD)
        self.assertIn('Card(18,18,225,32)', HUD)
        resolutions = ((1024,768), (1280,720), (1920,1080), (2560,1080), (3840,2160), (900,1440))
        for (width,height), mode in itertools.product(resolutions, ('walk','drive','chaos','tram')):
            scale = min(width/1000, height/650)
            w, h = width/scale, height/scale
            panel = {'walk':350,'drive':234,'chaos':256,'tram':234}[mode]
            self.assertLessEqual(32 + 27 + 22 * {'walk':12,'drive':8,'chaos':9,'tram':6}[mode], 18 + panel)
            cards = [(w-351,18,333,panel), (w-351,376,333,32), (18,158,540,32)]
            if mode == 'walk':
                cards += [(18,18,225,32), (18,58,538,32), (18,98,222,32), (18,206,315,34),
                          (18,h-50,243,32), (w-311,h-117,290,94)]
            elif mode in ('drive','chaos'):
                cards.append((w-261,h-116,243,98))
            else:
                cards.append((18,h-112,538,94))
            for x,y,a,b in cards:
                self.assertGreaterEqual(min(x,y,w-x-a,h-y-b), 17.99)
            for (x,y,a,b),(u,v,c,d) in itertools.combinations(cards, 2):
                self.assertTrue(x+a <= u or u+c <= x or y+b <= v or v+d <= y)

    def test_rounded_surface_is_one_closed_fan(self):
        arc = [float(n) for n in re.findall(r'([\d.]+)f', re.search(r'Arc\[\]=\{(.+?)\};', HUD)[1])]
        self.assertEqual(len(arc), 5)
        self.assertEqual(4 * len(arc), int(re.search(r'Shape.TriangleList.SetNum\((\d+)\)', HUD)[1]))
        self.assertEqual(HUD.count('Canvas->DrawItem(Shape)'), 1)
        self.assertIn('SE_BLEND_Translucent', HUD)
        for a,b in zip(arc, reversed(arc)):
            self.assertAlmostEqual(a*a+b*b, 1.)
        self.assertEqual(HUD.count('for(int K=0;K<=4;++K)Edge('), 3)
        self.assertIn('for(int K=1;K<=4;++K)Edge(', HUD)
        self.assertIn('Edge(X+Width-R,Y);', HUD)


if __name__ == '__main__':
    unittest.main()
