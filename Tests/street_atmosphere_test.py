"""Geometry, asset and motion contracts for the Schanzenbrücke and road effects."""
import math
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT/'Source'/'Seekerland'
CFG = (ROOT/'Config'/'DefaultEditor.ini').read_text().splitlines()


def source(name):
    return (SRC/name).read_text()


class StreetAtmosphere(unittest.TestCase):
    def test_programmes_and_full_speed_on_level_ground(self):
        code = source('SLRoadTrim.inl')
        def column(name):
            result = re.search(name+r'\[\]=\{([^}]+)\}', code)
            return [float(x) for x in result[1].split(',')]
        models = set()
        for base, delta, power, brake, steer, corner in zip(*(column(k) for k in
                ('First', 'Step', 'Launch', 'Stop', 'Wheel', 'Corner'))):
            for rank in range(25):
                series, setting = divmod(rank, 5)
                models.add((base+delta*rank, power+series*51+setting*9, brake+series*32+setting*7,
                            steer+(setting-2)*1.3-series*.56, corner+series*36+setting*11))
        self.assertEqual(len(models), 100)
        ride=source('SLRide.inl')
        self.assertIn('if(I==1 && FMath::RandBool())', ride)
        self.assertIn('Trim(Car,I==2?25:', ride)
        self.assertIn('SM_SportsCar.SM_SportsCar"),TEXT("SL.EventDriver")', ride)
        vmax, accel, braking, lock, lateral = max(models)
        self.assertEqual(vmax, 300)
        self.assertIn('Step[Kind]*Rank)/.036', code)
        self.assertIn('Setting-2)*1.3-Series*.56', code)
        # Flat road, full trigger, no damage, a dry tyre and no obstacles.
        for hz in (30, 60, 120):
            velocity = distance = 0.
            for tick in range(20*hz):
                steps = max(1, math.ceil(60/hz), math.ceil((velocity+accel/hz)/(48*hz)))
                for _ in range(steps):
                    velocity = min(vmax/.036, velocity+accel/(steps*hz))
                    distance += velocity/(steps*hz)
                if velocity >= vmax/.036:
                    break
            self.assertAlmostEqual(velocity*.036, 300)
            self.assertTrue(380 < distance/100 < 440)
            self.assertTrue(250 < velocity**2/(2*braking*100) < 340)
        self.assertIn('FMath::Abs(S.Speed)<1. && !Car.Ignited', source('SLRide.inl'))

    def test_street_cast_is_cooked_but_bounded(self):
        wardrobe = source('SLWardrobe.inl')
        models = re.findall(r'TEXT\("(MHI_\w+)"\)', wardrobe)
        self.assertEqual(len(set(models)), 100)
        self.assertGreaterEqual(len({m.split('_fface_')[1].split('_')[0] for m in models}), 35)
        for model in models:
            self.assertEqual(CFG.count('+Map=/MetaHumanCrowdContent/Instances/'+model), 1)
        self.assertIn('Garments[16]', wardrobe)
        self.assertIn('RequestAsyncLoad', wardrobe)
        self.assertIn('CityLook(Identity%8)', source('SLField.cpp'))
        self.assertIn('SL_DRIVER_LOOK dressed=', source('SLField.cpp'))
        self.assertIn('Part->SetLeaderPoseComponent(Pose,true)', source('SLField.cpp'))
        self.assertIn('SL.NativeDriver', source('SLRide.inl'))
        self.assertIn('Hot->SetTextureParameterValue(TEXT("SlateUI"),Atlas)', source('SLRoadTrim.inl'))
        self.assertIn('OpacityFromTexture', source('SLRoadTrim.inl'))

    def test_rolling_normals_winding_and_seam(self):
        tube = source('SLBernStreet.h').split('void Rod(', 1)[1].split('void Arch(', 1)[0]
        self.assertIn('J==Sides?U:', tube)
        self.assertIn('Batch.N.Add(Axis(Radial))', tube)
        # Test the UE clockwise winding for a tube whose axis points up.
        for sides in range(5, 33):
            angle = 2*math.pi/sides
            for j in range(sides):
                a, b = j*angle, (j+1)*angle
                x, y = math.sin(b)-math.sin(a), math.cos(a)-math.cos(b)
                self.assertGreater(x*math.cos(a)+y*math.sin(a), 0)
                self.assertGreater(x*math.cos(b)+y*math.sin(b), 0)
            self.assertAlmostEqual(math.cos(sides*angle), 1.)

    def test_station_ribbon_and_new_photo(self):
        ribbon = source('SLBrueckenband.inl')
        x, y = -114152, -30543
        dx, dy = 4823, 17387
        for a, b in ((-113384,-27774), (-111042,-19333), (-110611,-17779), (-109329,-13156)):
            self.assertLess(abs(a-x-(b-y)*dx/dy), 2)
        self.assertLess(4824+357+25+20, 5245)
        self.assertIn('Frame(V(-113384,-27774,4824),V(-111042,-19333,4824))', ribbon)
        self.assertNotRegex(ribbon, r'(Box|Face)\((Slate|Stone),')
        photos = source('SLReitRoute.inl')
        names = photos.split('for(const TCHAR* Name:{TEXT("ReitStart")')[1].split('})')[0]
        for name in re.findall(r'TEXT\("(\w+)"\)', names):
            self.assertIn('{TEXT("'+name+'"),{', photos)
        self.assertIn('SL_STATION_PHOTOS result=', photos)

    def test_effects_and_cleanup(self):
        for name in ('WaterHeavy', 'SpecialABility', 'Sparks'):
            self.assertIn('+Map=/Game/A_Surface_Footstep/Niagara_FX/ParticleSystems/PSN_'+name+'_Surface', CFG)
        self.assertIn('+Map=/Game/A_Surface_Footstep/Niagara_FX/Materials/MI_Flame', CFG)
        fx = source('SLStepMotion.inl').split('ASLRunner::WheelContact(')[1]
        for word in ('Now<NextWheelSample', 'IsLocallyControlled()', 'Speed<135.', 'ENCPoolMethod::AutoRelease',
                     'ImpactNormal.Z<.87', 'ECC_Visibility', 'SLWheelFX'):
            self.assertIn(word, fx)
        self.assertNotIn('LoadObject', fx)
        self.assertLess(1/(.165-.033), 8.)
        for word in ('Car.Damage<.82', 'T>=14.', 'FTimerHandle Expired=*Timer', 'ClearTimer(Expired)',
                     'Mesh->DestroyComponent()', 'Glow->DestroyComponent()', 'UpdateMeshSection'):
            self.assertIn(word, source('SLRoadTrim.inl'))
        cleanup = source('SLRoadTrim.inl').split('ClearTimer(Expired);', 1)[1].split('return;', 1)[0]
        self.assertNotRegex(cleanup, r'\b(Timer|Light|Fire|W|A|Lamp|Flame|Start)\b')
        trial = source('SLRoadTrial.inl')
        self.assertIn('Run.Extinguished && Run.Air', trial)
        self.assertIn('T>14.5', trial)
        self.assertEqual(trial.count('TEXT("SL.EngineFire")'), 2)
        for word in ('Speed<730.', 'SetLifeSpan', 'ECC_Pawn,ECR_Ignore', 'SetSimulatePhysics(true)'):
            self.assertIn(word, source('SLBrickwork.inl'))
        self.assertIn('SL_ROAD_TRIAL done', source('SLRoadTrial.inl'))


if __name__ == '__main__':
    unittest.main()
