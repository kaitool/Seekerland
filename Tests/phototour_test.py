"""Survey and optional render checks for SLReitTest. Coordinates are in cm.

Use -SLReitTest -SLStationPhotos -SLLookPhotos -UseFixedTimeStep -FPS=30
-FixedSeed for both runs. SL_LOOK_COMPARE points to a directory containing
Vorher/ and Nachher/, each with Spiel.log and the ten original PNGs in Bilder/.
Append -SLReferencePhotos for five additional views after the paired tour.
"""
import math
import os
from pathlib import Path
import re
import struct
import unittest

if __package__:
    from . import riverside_test as bern
else:
    import riverside_test as bern


def vector(s):
    return tuple(map(float, s.split(',')))


code = (bern.SRC/'SLReitRoute.inl').read_text()
field = (bern.SRC/'SLField.cpp').read_text()
catalogue = code.split('FFrame Views[]={', 1)[1].split('};', 1)[0]
views = {name: (vector(eye), vector(target), float(fov))
         for name, eye, target, fov in re.findall(
             r'TEXT\("(\w+)"\),\{([-\d.,]+)\},\{([-\d.,]+)\},([\d.]+)f', catalogue)}
walks = {name: vector(xyz) for xyz, name in re.findall(
    r'\{\{\{([-\d.,]+)\},[-\d.]+,TEXT\("([^"]+)"\)', field.split('FWalk Walks[]={')[1].split('};')[0])}


def frame(x, y, a, b):
    length = math.hypot(a-x, b-y)
    c, s = (a-x)/length, (b-y)/length
    return lambda u, v, z: (x+c*u-s*v, y+s*u+c*v, z)


def in_frame(name, point):
    """Project onto the tripod camera with zero roll and a 16:9 aspect ratio."""
    eye, look, fov = views[name]
    dx, dy, dz = (b-a for a, b in zip(eye, look))
    x, y, z = (b-a for a, b in zip(eye, point))
    length, run = math.dist(eye, look), math.hypot(dx, dy)
    along = (x*dx+y*dy)/run
    depth = (along*run+z*dz)/length
    width = depth*math.tan(math.radians(fov/2))
    return abs(y*dx-x*dy)/run < width and abs(z*run-along*dz)/length < width*9/16


def distance_to_ray(point, a, b):
    x, y = point[0]-a[0], point[1]-a[1]
    dx, dy = b[0]-a[0], b[1]-a[1]
    t = max(0, min(1, (x*dx+y*dy)/(dx*dx+dy*dy)))
    return math.hypot(x-t*dx, y-t*dy)


class Tour(unittest.TestCase):
    def test_distinct_files_and_valid_views(self):
        self.assertEqual(len({k.lower() for k in views}), catalogue.count('TEXT("'))
        for name, (eye, target, fov) in views.items():
            self.assertGreater(math.dist(eye[:2], target[:2]), 100, name)
            self.assertTrue(40 <= fov <= 120, name)
        self.assertIn('SL_REIT_FILES result=', code)

    def test_mask_belongs_to_local_tripod_and_preserves_prior_exclusions(self):
        mask = code.split('void MaskPlayer(')[1].split('void Restore(')[0]
        self.assertIn('P->GetAllChildActors(Actors,true)', mask)
        self.assertIn('Actors.Add(P)', mask)
        self.assertIn('PC->HiddenActors.Contains(Actor)', mask)
        self.assertIn('Masked.Emplace(Actor)', mask)
        self.assertNotIn('SetActorHiddenInGame', code)
        self.assertNotIn('HiddenActors.Reset', code)
        capture = code.split('case EStep::Expose:')[1].split('case EStep::Save:')[0]
        self.assertLess(capture.index('MaskPlayer('), capture.index('RequestScreenshot('))
        restore = code.split('void Restore(')[1].split('static FVector FromHall')[0]
        for token in ('Actor:Masked', 'HiddenActors.RemoveSingle', 'bHideFieldHud=WasHidden',
                      'Tripod->Destroy()', 'void Cancel()', 'Restore();'):
            self.assertIn(token, restore)
        self.assertIn('Trial.Cancel()', field)
        self.assertIn('Restore();', code.split('if(Owner.Get()!=P')[1].split('*this=')[0])

    def test_walk_only_skips_visits_and_photos_before_station(self):
        self.assertIn('SLReitWalkOnly', field)
        arrive = code.split('case EStep::Arrive:')[1].split('Visit(')[0]
        self.assertIn('if(WalkOnly)', arrive)
        self.assertIn('Change(EStep::Station,Now);break;', arrive)
        self.assertNotIn('RequestScreenshot', arrive)

    def test_two_way_access_at_eye_level(self):
        for top, bottom, a, b in (
                ('MatteOben', 'MatteUnten', 'Mattentreppe oben', 'Mattentreppe unten'),
                ('KramWest', 'KramOst', 'Kramgasse West', 'Kramgasse Ost'),
                ('GerechtigkeitWest', 'GerechtigkeitOst', 'Gerechtigkeitsgasse West', 'Gerechtigkeitsgasse Ost'),
                ('WelleOben34', 'WellePerron34', 'Welle · Gleis 3/4', 'Gleis 3/4')):
            for name, anchor in ((top, walks[a]), (bottom, walks[b])):
                self.assertLess(math.dist(views[name][0][:2], anchor[:2]), 1, name)
                self.assertAlmostEqual(views[name][0][2]-anchor[2], 160, delta=1)
        _, landings, world = bern.matte()
        u, v, _, _, z, _ = landings[1]
        self.assertLess(math.dist(views['MattePodest'][0], world((u+v)/2, -200, z+160)), 1)
        on_step = frame(-115764,-21138,-114800,-21406)(-710-36*18.5, 2180, 4090+658/2+160)
        self.assertLess(math.dist(views['WelleTreppe34'][0], on_step), 1)
        for label, turn in zip(('SulgenauAusgang','SulgenauEinstieg'), (0,3)):
            x,y,z = bern.points('SLWalkGuide.inl','SulgenauTurns')[turn]
            self.assertLess(math.dist(views[label][0], (x,y,z+160)), 5)

    def test_station_obstacles_and_shop_entrances_in_frame(self):
        hall = frame(-92110,-21346,-86451,-22739)
        west = frame(-115764,-21138,-114800,-21406)
        # Both former intersections, stair transitions and the west turn.
        for name, point in (
                ('HallenAbzweig',hall(3677.5,-3500,3656)),
                ('TunnelPortal',hall(3100,-6724,3712)),
                ('TunnelMitte',hall(3100,-8943,3814)),
                ('TunnelTreppe34',hall(1820,-11200,4073)),
                ('PerronMitte34',west(8800,1680,4076.5)),
                ('WelleKehre34',west(-2304,2180,4090)),
                ('SulgenauBlumentuer',(-120632,66456,2063)),
                ('WanderBuskante',(-117138,109966,3287)),
                ('WandererEingang',(-117121,110330,3109)),
                ('WandererTheke',(-117542,110242,3239))):
            self.assertTrue(in_frame(name,point),name)
        for name, place in (('TunnelMitte','Hauptunterführung'),('PerronMitte34','Perron 3/4')):
            x,y,z = vector(re.search(r'\{\{([-\d.,]+)\},[-\d.]+,TEXT\("'+place+r'"\)',field)[1])
            self.assertLess(math.dist(views[name][0],(x,y,z+160)),1,name)

    def test_passage_eye_positions_and_targets(self):
        east=frame(-92110,-21346,-86451,-22739)
        court=frame(-77444,-20667,-78113,-23439)
        gallery=frame(-76553,-15949,-77494,-20033)
        shop=frame(-75724,-16144,-74709,-16383)
        for name,entry in (('Neuengang','Bahnhofhalle · Ost'),('WalderTheke','Walder · Theke'),
                           ('Panetteria','Spitalgasse 34 · Laden')):
            x,y,z=walks[entry]
            self.assertLess(math.dist(views[name][0],(x,y,z+160)),1,name)
        for name,point in [('Neuengang',east(4911,-5200,3914.5)),
                           ('NeuengasseStufen',east(10095,-5200,4030)),
                           ('WerdtNord',(-77561,-27265,4476)),('Glashof',court(1000,190,4644)),
                           ('WalderRampe',court(1320,42,4135)),('WalderTheke',court(1270,-413,4324)),
                           ('Panetteria',shop(505,-1428,4381))]:
            self.assertTrue(in_frame(name,point),name)
        for offset in (-90,0,90):
            self.assertTrue(in_frame('WerdtUhren',gallery(167+offset,-141,4291)))

    def test_kante_d_front_facing_and_fully_in_view(self):
        plaza = frame(-92110,-21346,-86451,-22739)
        x,y,z = plaza(1410,9650-.0859652*1410,4090+142)
        a,b,_ = plaza(1411,9650-.0859652*1411,z)
        dx,dy = a-x,b-y
        ex,ey,_ = views['KanteD'][0]
        self.assertGreater((ex-x)*dx+(ey-y)*dy, 300)
        for side in (-105,105):
            for height in (251,423):
                self.assertTrue(in_frame('KanteD', (x-dy*side,y+dx*side,z+height)))

    def test_terrace_and_gable(self):
        deck = float(re.search(r'double Deck=([\d.]+)', (bern.SRC/'SLHeitereFahne.inl').read_text())[1])
        self.assertAlmostEqual(views['HeitereFahne'][0][2]-deck,160,delta=5)
        roof = frame(-38335,203620,-39107,204464)
        for d,z in ((-678,6680),(0,6680),(-363,7439),(-169,7255),(-537,7255)):
            self.assertTrue(in_frame('WabernGiebel',roof(0,d,z)), (d,z))

    def test_vinoteca_sightline_between_columns(self):
        interior = frame(-33792,-21827,-32533,-27624)
        eye = views['Vinoteca'][0]
        for u in (2740,2910,3080):
            sign = interior(u,-1317,4204)
            self.assertTrue(in_frame('Vinoteca',sign))
            for k in (3,4):
                pier = interior(444+631*k+315.5,-735,4084)
                self.assertGreater(distance_to_ray(pier,eye,sign),75)


class LightingTour(unittest.TestCase):
    frames = ('Schanzenband', 'Perron56', 'HallenAbzweig', 'WandererTheke',
              'WandererInnen', 'Kocherbrunnen', 'Eigerpark', 'Aare', 'MarziliUfer', 'MarktGlas')
    extras = ('SchanzenNah', 'Bubenberg', 'AbfahrtBern', 'WellePerron34', 'Monbijouwiese')

    def test_tripods(self):
        selection = code.split('if(StationOnly){', 1)[1].split('return Selected;', 1)[0]
        primary, extra = selection.split('TEXT("SLReferencePhotos")')
        self.assertIn('TEXT("SLLookPhotos")', primary)
        self.assertEqual(tuple(re.findall(r'TEXT\("(\w+)"\)', primary.replace(
            'TEXT("SLLookPhotos")', ''))), self.frames)
        self.assertEqual(tuple(re.findall(r'TEXT\("(\w+)"\)', extra)), self.extras)
        self.assertTrue(set(self.frames[1:-1]).issubset(views))
        self.assertIn('WellePerron34', views)

    @unittest.skipUnless(os.environ.get('SL_LOOK_COMPARE'), 'optional Unreal captures')
    def test_map_look_pairs(self):
        base = Path(os.environ['SL_LOOK_COMPARE'])
        runs = (base/'Vorher', base/'Nachher')
        for folder in runs:
            log = (folder/'Spiel.log').read_text(errors='replace')
            expected = self.frames + self.extras if '-SLReferencePhotos' in log else self.frames
            self.assertIn(f'SL_STATION_PHOTOS result=PASS written={len(expected)} expected={len(expected)}', log)
            self.assertEqual({p.stem for p in (folder/'Bilder').glob('*.png')}, set(expected))
            self.assertNotRegex(log, r'SL_REIT_PHOTO (timeout|missing|focus-failed|camera-failed)')
            if folder == runs[1]:
                self.assertIn('SL_LOOK clouds=1 fog=1', log)
                if 'SL_ROAD_SURFACE quads=' in log:
                    self.assertRegex(log, r'SL_ROAD_SURFACE quads=\d+ source=M_BernFahrbahn_V3 ready=[01] bound=1')
                    self.assertRegex(log, r'SL_GRASS patch=.* instances=[1-9]')
            for name in expected:
                png = (folder/'Bilder'/(name+'.png')).read_bytes()
                self.assertEqual(png[:8], b'\x89PNG\r\n\x1a\n', name)
                self.assertGreater(len(png), 16384, name)
                self.assertIn(b'IEND', png[-12:], name)
        for name in self.frames:
            with self.subTest(view=name):
                pair = [(folder/'Bilder'/(name+'.png')).read_bytes() for folder in runs]
                self.assertEqual(struct.unpack('>II', pair[0][16:24]), struct.unpack('>II', pair[1][16:24]))
                self.assertTrue(pair[0] != pair[1], 'identical captures')


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class Survey(unittest.TestCase):
    def test_eye_above_surveyed_surface(self):
        # No deck, interior or station cut at these thirteen street viewpoints.
        for label in ('KanteD','UniWest','SchulhausKirchenfeld','GrandPalais','Turnhalle',
                      'Matteschulen','Werkhalle','WildhainGiebel','SulgenauFront','SulgenauEinstieg',
                      'KramVitrine','GerechtigkeitVitrine','ReitStart'):
            x,y,z = views[label][0]
            cell = x//12600*12600, y//12600*12600
            self.grid = {(x//200,y//200): bern.survey_section(cell,0)}
            height, _ = bern.Survey.floor(self,x,y)
            self.assertAlmostEqual(z-height,160,delta=5,msg=label)

    def test_tree_centres_clear_of_axis(self):
        # Crown centres are a proxy. This test cannot predict individual branches.
        raw = (bern.REGION.parent/'crowns.bin').read_bytes()
        self.assertEqual(raw[:4],b'SLC1')
        crowns = [((x-1000)*200,(y-250)*200) for x,y,_ in struct.iter_unpack('<HHB',raw[2250008:])]
        for name in ('UniWest','Turnhalle','Werkhalle','Matteschulen','SchulhausKirchenfeld'):
            eye, target, _ = views[name]
            self.assertGreater(min(distance_to_ray(p,eye,target) for p in crowns),350,name)


if __name__ == '__main__':
    unittest.main(verbosity=2)
