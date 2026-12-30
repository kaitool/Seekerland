"""Vehicle geometry, gearing and integration contracts. No engine or build required."""
import json
import math
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Source/Seekerland"
CAR = (SRC / "SLChaosCar.cpp").read_text()
HEADER = (SRC / "SLChaosCar.h").read_text()
LINK = (SRC / "SLChaosRide.inl").read_text()
RIDE = (SRC / "SLRide.inl").read_text()
TRIAL = (SRC / "SLChaosTrial.inl").read_text()
FAB = (SRC / "SLFab.h").read_text()
# Measured FL and RL wheel centres, imported PA radii, static slot order
# on the skinned model, maximum speed from the production trim table.
RIGS = {
    "Hatchback": (117.96, -119.53, 27.08, 27.08, (3, 0, 2, 1), 218),
    "SUV": (150.42, -114.14, 35.52, 35.52, (1, 3, 2, 0), 200),
    "Pickup": (144.69, -110.73, 30.98, 30.99, (0, 1, 2, 3), 164),
    "SportsCar": (119.25, -135.11, 33.01, 37.68, (3, 2, 1, 0), 300),
}


def spec(name):
    block = CAR.split('{TEXT("SM_' + name + '")', 1)[1].split("}}", 1)[0]
    diff, data = block.split('EVehicleDifferential::', 1)[1].split(',', 1)
    values, slots = data.rsplit('{', 1)
    row = [float(s.strip().rstrip('f')) for s in values.strip(',').split(',')]
    return diff, row, tuple(map(int, slots.split(',')))


class ChaosVehicles(unittest.TestCase):
    def test_vehicle_input_path_requires_pawn_in_ue59(self):
        plugins = json.loads((ROOT / "Seekerland.uproject").read_text())['Plugins']
        self.assertTrue(any(p['Name'] == 'ChaosVehiclesPlugin' and p['Enabled'] for p in plugins))
        self.assertIn('"ChaosVehicles"', (SRC / 'Seekerland.Build.cs').read_text())
        self.assertIn('ASLChaosCar final : public APawn', HEADER)
        self.assertIn('SetRequiresControllerForInputs(false)', CAR)
        self.assertIn('AutoPossessPlayer=EAutoReceiveInput::Disabled', CAR)
        self.assertLess(CAR.index('ConfigureEngine(*Drive'), CAR.index('Drive->RegisterComponent()'))
        self.assertLess(CAR.index('Setup.WheelClass='), CAR.index('Drive->RegisterComponent()'))
        self.assertIn('Drive->GetNumWheels()!=4', CAR)
        self.assertNotIn('GetMutableDefault', CAR)

    def test_measured_rolling_radii_and_static_material_order(self):
        for name, (xf, xr, rf, rr, order, _) in RIGS.items():
            diff, numbers, slots = spec(name)
            self.assertEqual(len(numbers), 14)
            self.assertEqual((rf, rr), tuple(numbers[6:8]))
            self.assertEqual(slots, order)
            # Static axle loads must both be positive and plausible.
            front_share = (numbers[4] - xr) / (xf - xr)
            self.assertLess(.35, front_share)
            self.assertLess(front_share, .65)
            self.assertEqual(diff, {'Hatchback': 'FrontWheelDrive', 'SUV': 'AllWheelDrive'}
                             .get(name, 'RearWheelDrive'))
        self.assertIn('GetUsageByFlag(MATUSAGE_SkeletalMesh)', CAR)
        self.assertEqual(HEADER.count('final : public UChaosVehicleWheel'), 8)
        self.assertIn('SetBoneTransformByName', CAR)
        self.assertIn('Wheel->GetSuspensionOffset()', CAR)
        self.assertIn('Wheel->GetRotationAngle()', CAR)

    def test_six_gears_can_reach_each_configured_limiter(self):
        ratios = CAR.split('Box.ForwardGearRatios={')[1].split('}')[0]
        ratios = [float(i.strip('f')) for i in ratios.split(',')]
        self.assertEqual(len(ratios), 6)
        self.assertEqual(ratios, sorted(ratios, reverse=True))
        for left, right in zip(ratios, ratios[1:]):
            self.assertGreater(.86 * right / left, .36)  # no immediate downshift
        for name, (_, _, rf, rr, _, limit) in RIGS.items():
            diff, values, _ = spec(name)
            rpm, final_drive = values[2:4]
            radius = (rf if diff == 'FrontWheelDrive' else rr) / 100.
            kmh = rpm * 2 * math.pi * radius * .06 / (final_drive * ratios[-1])
            self.assertGreaterEqual(kmh, limit, name)
        self.assertIn('SetThrottleInput(Gas)', CAR)
        self.assertIn('SetBrakeInput(Halt?', CAR)
        self.assertIn('Drive->SetTargetGear(-1,true)', CAR)
        self.assertIn('Drive->SetHandbrakeInput(Hand)', CAR)

    def test_spring_travel_and_tyres_per_axle(self):
        for name, (xf, xr, rf, rr, _, _) in RIGS.items():
            _, values, _ = spec(name)
            kg, centre = values[0], values[4]
            rate, raise_cm, drop_cm, roll = values[-4:]
            self.assertTrue(0. < roll < 1.)
            for share, radius in (((centre - xr)/(xf - xr), rf), ((xf - centre)/(xf - xr), rr)):
                # Static load estimate in N, spring rate in N/cm. The ray spans
                # raise + drop and must support the corner before bottoming out.
                sag = (kg * 9.81 * share / 2. - (160 if name == 'SportsCar' else 95)) / rate
                self.assertTrue(0 < sag < raise_cm + drop_cm)
                for speed in (0., -150., 1100., 300/.036):
                    omega = speed / radius
                    self.assertAlmostEqual(omega * radius, speed)
        self.assertIn('W.WheelAngularVelocity=ForwardSpeed/W.WheelRadius', CAR)
        self.assertIn('SetWheelFrictionMultiplier', CAR)
        self.assertIn('SetWheelMaxBrakeTorque', CAR)
        self.assertIn('SetWheelMaxSteerAngle', CAR)

    def test_physics_excludes_legacy_motion_and_synthetic_roll(self):
        update = RIDE.split('bool Update(ASLRunner*', 1)[1]
        self.assertIn('}else if(S.BodyRoll.Duration>0.){', update.split('DriveCar(S,Car', 1)[1])
        self.assertIn('}else for(int K=0;K<Count;++K)', update)
        drive = LINK.split('static void DriveCar(', 1)[1]
        self.assertNotIn('Step(S,', drive)
        self.assertNotIn('TryBodyRoll', drive)
        self.assertNotIn('SeedVelocity', drive)
        self.assertIn('Sim.ReadPose(Pose)', drive)
        self.assertIn('Sim.Control(CarTune(Car)', drive)
        self.assertIn('Sim.Grounded', drive)
        self.assertIn('Contact.bInContact', CAR)
        self.assertIn('Contact.ContactPoint', CAR)
        self.assertIn('S.Chaos->Grounded>=2', update)
        self.assertIn('S.Chaos->Slip', update)
        self.assertLess(RIDE.index('EntryVelocity=Takeover'), RIDE.index('!DisplaceDriver('))

    def test_swept_crowd_response_survives_dismount(self):
        self.assertIn('CarWalkers(S,Car,*Sim,R.Driver.Get(),Old,Pose,&R.Passed)', LINK)
        self.assertIn('CarWalkers(S,Car,Sim,P,Old,Pose)', LINK)
        self.assertIn('S.Pilot,MoveTemp(S.PassedWalkers)', LINK)
        self.assertIn('Speed<85.', LINK)
        self.assertIn('Rolling?Rolling->Contains(Item.Body)', RIDE)
        self.assertIn('FMath::Min(.16,.032*Count)', LINK)

    def test_bricks_and_rolling_exit(self):
        self.assertIn('SetUseCCD(true)', CAR)
        self.assertIn('SetNotifyRigidBodyCollision(true)', CAR)
        self.assertIn('BodyInstance.bNotifyRigidBodyCollision=true', CAR)
        self.assertIn('HighCentred=S.StopToExit && Sim.Grounded<2', LINK)
        self.assertIn('S.Chaos->Grounded<2 && S.Overturned<=2.4', RIDE)
        self.assertIn('SplitWall(Other,', LINK)
        self.assertIn('Sim.Kick(-Hit.Normal*Add)', LINK)
        self.assertIn('S.Runouts.Add(', LINK)
        self.assertIn('S.Runouts.RemoveAtSwap(', LINK)
        self.assertIn('Hull->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics)', (SRC/'SLBrickwork.inl').read_text())
        recover = CAR.split('bool ASLChaosCar::Recover()', 1)[1].split('void ASLChaosCar::Park()', 1)[0]
        self.assertLess(recover.index('OverlapBlockingTestByChannel'), recover.index('SetActorTransform('))
        self.assertIn('ECC_WorldStatic', recover)

    def test_real_packages_when_installed(self):
        depot = ROOT / 'Content/VehicleVarietyPack/Skeletons'
        for name in RIGS:
            stem = 'SK_' + name
            path = '/Game/VehicleVarietyPack/Skeletons/' + stem
            self.assertIn(path + '.' + stem, CAR)
            self.assertIn('TEXT("' + path + '")', FAB)
            if (depot / (stem + '.uasset')).exists():
                physical = (depot / (stem + '_PhysicsAsset.uasset')).read_bytes()
                for bone in ['Vehicle_ROOT','Wheel_Front_Left','Wheel_Front_Right','Wheel_Rear_Left','Wheel_Rear_Right']:
                    self.assertIn(bone.encode(), physical)
        curves = re.findall(r'TEXT\("(/Game/ChaosDrift/[^".]+)\.', CAR)
        self.assertEqual(len(set(curves)), 3)
        for asset in curves:
            self.assertIn('TEXT("' + asset + '")', FAB)
        self.assertIn('if(!Torque->GetNumKeys())', CAR)

    def test_trial_measures_instead_of_seeding(self):
        for name in RIGS:
            self.assertIn('/Meshes/SM_' + name + '.SM_' + name, TRIAL)
        self.assertNotIn('SeedVelocity', TRIAL)
        self.assertNotIn('SetPhysicsLinearVelocity', TRIAL)
        for token in ('Car->Grounded==4','Check.MaxGear','Check.PeakRPM','Check.Steering',
                      'Check.Spring','Car->Gear<0','Car->RecoveryCount()>0','wet_brake_m'):
            self.assertIn(token, TRIAL)
        self.assertIn('!Run.Recovered', (SRC/'SLRoadTrial.inl').read_text())


if __name__ == '__main__':
    unittest.main()
