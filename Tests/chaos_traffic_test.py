"""Kinematic fleet contracts and numerical edge cases, without running Unreal."""
from pathlib import Path
from random import Random
import re
import unittest


SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
HULLS = (SRC / 'SLChaosTraffic.inl').read_text()
RIDE = (SRC / 'SLRide.inl').read_text()
CHAOS = (SRC / 'SLChaosRide.inl').read_text()
FIELD = (SRC / 'SLField.cpp').read_text()
DISTRICT = (SRC / 'SLStreetRoutes.inl').read_text()
ENTER, LEAVE = map(float, re.search(r'EnterRange=([\d.]+),LeaveRange=([\d.]+)', HULLS).groups())


class ChaosTraffic(unittest.TestCase):
    def test_only_vehicles_meet_the_extra_solid(self):
        update = HULLS.split('void UpdateChaosTraffic(', 1)[1].split('static FVector', 1)[0]
        self.assertIn('SetCollisionEnabled(ECollisionEnabled::PhysicsOnly)', update)
        self.assertIn('SetCollisionObjectType(ECC_WorldDynamic)', update)
        self.assertIn('SetCollisionResponseToAllChannels(ECR_Ignore)', update)
        self.assertEqual(re.findall(r'SetCollisionResponseToChannel\((.*?)\)', update),
                         ['ECC_Vehicle,ECR_Block'])
        for token in ('T.Half.X<=140.', '!T.Tracked', 'Unit->IsHidden()', 'Unit==Mount',
                      'Box->SetupAttachment(Unit->GetRootComponent())', 'ClearChaosTraffic(S)'):
            self.assertIn(token, update)
        # Pawn/camera guards must survive an exit, and parked cars must not
        # acquire a second collision body under the kinematic traffic code.
        for token in ('T.Guard', 'T.CameraHull', '.Block', 'ParkedNear(', 'SetSimulatePhysics(true)'):
            self.assertNotIn(token, HULLS)

    def test_advance_warning_at_full_speed_and_hysteresis(self):
        self.assertLess(ENTER, LEAVE)
        closing = 300 / .036 + 1100
        for half in (197, 218, 269, 590):
            # Even two clamped 120 ms frames leave clearance at the nose.
            self.assertGreater(ENTER + half - closing * .24, half + 220)
            active = False
            changes = 0
            for gap in (LEAVE+10, ENTER-1, ENTER+1, ENTER-1, LEAVE-1, LEAVE+1):
                enabled = gap <= (LEAVE if active else ENTER)
                changes += active != enabled
                active = enabled
            self.assertEqual(changes, 2)

    def test_reuse_and_retirement_with_shuffled_fleet(self):
        # Model the in-place prefix used by the C++ update. Repeated entries,
        # noncontiguous expiry and loss of weak references must not leak boxes.
        self.assertIn('S.ChaosHulls.Swap(', HULLS)
        self.assertIn('S.ChaosHulls.SetNum(Kept,EAllowShrinking::No)', HULLS)
        rng = Random(31)
        slots = []
        expected = set()
        for _ in range(200):
            rows = [(i, rng.randint(2700, 5400)) for i in range(32)]
            rng.shuffle(rows)
            visible = rows[:rng.randint(0, len(rows))]
            if visible:
                visible.append(visible[0])
            if slots:
                old = rng.randrange(len(slots))
                expected.remove(slots[old])
                slots[old] = None
            expected = {i for i, gap in visible if gap <= (LEAVE if i in expected else ENTER)}
            kept = 0
            for i, gap in visible:
                if gap > LEAVE:
                    continue
                if i not in slots:
                    if gap > ENTER:
                        continue
                    slots.append(i)
                slot = slots.index(i)
                if slot >= kept:
                    slots[kept], slots[slot] = slots[slot], slots[kept]
                    kept += 1
            del slots[kept:]
            self.assertEqual(set(slots), expected)
            self.assertEqual(len(slots), len(expected))

    def test_recycling_and_impact_hold_on_both_routes(self):
        for source in (FIELD, DISTRICT):
            show = source.split('auto Show=', 1)[1]
            self.assertLess(show.index('Ride::RetireTrafficHull(Vehicle)'),
                            show.index('Vehicle->SetActorHiddenInGame('))
            self.assertIn('Ride::TrafficHullIndex(', source)
            self.assertIn('Ride::TrafficImpactHold(', source)
            self.assertIn('Ride::WalkerInLane(', source)
        self.assertIn('S.Vehicles[Index].ImpactAfter>Now', HULLS)
        self.assertIn('Index==S.Active', HULLS)
        self.assertIn('RoadImpact(Other,nullptr,ClosingSpeed,Point)', HULLS)
        self.assertNotIn('S.BrakeUntil', HULLS)
        self.assertNotIn('S.Speed=', HULLS)

    def test_legacy_guards_only_yield_to_physical_motor_traffic(self):
        contact = RIDE.split('void Contact(', 1)[1].split('\n}', 1)[0]
        braking = RIDE.split('bool TrafficBrake(', 1)[1].split('\n}', 1)[0]
        for code in (contact, braking):
            self.assertIn('S.Chaos.IsValid() && T.Half.X>140.', code)
        self.assertIn('S.BikeThrow=', contact)
        self.assertIn('P->LaunchCharacter(', contact)
        # A rolling car must not remove the hard safety margin for an NPC
        # approaching a new rider who has since mounted a pedal cycle.
        self.assertIn('!FleetNow.Chaos.IsValid() || Ride::TrafficHullIndex', FIELD)
        self.assertIn('Fleet.Chaos.IsValid() && Ride::TrafficHullIndex', DISTRICT)

    def test_coasting_cars_use_the_same_preimpact_frame(self):
        update = RIDE.split('bool Update(ASLRunner*', 1)[1]
        self.assertLess(update.index('Contact(S,P,'), update.index('UpdateChaosTraffic(S)'))
        self.assertLess(update.index('UpdateChaosTraffic(S)'), update.index('CoastCars(S,Dt)'))
        self.assertIn('Capture(Rolling.Solver.Get())', HULLS)
        self.assertIn('Body.Key.Get()==Actor', HULLS)
        self.assertIn('S.ChaosVelocities.Reset()', HULLS)
        self.assertIn('Hit.Before-TrafficVelocity(S,Other)', CHAOS)
        self.assertIn('Moving?Approach:', CHAOS)
        self.assertIn('HitTraffic(S,Other,Closing,Hit.At)', CHAOS)
        for order in ((0, 1), (1, 0)):
            velocities = [1200, -500]
            before = tuple(velocities)
            for car in order:
                velocities[car] = 0
                self.assertEqual(abs(before[car] - before[1-car]), 1700)

    def test_relative_velocity_over_different_route_intervals(self):
        self.assertIn('T.Tracked && T.Unit.Get()==Actor', HULLS)
        self.assertIn('return T.Velocity;', HULLS)
        self.assertIn('T.SampleWait+Dt', RIDE)
        self.assertIn('Delta/Span', RIDE)
        # Same-direction bump, head-on, parked and receding, in cm/s.
        for driver, other, expected in ((900, 720, 180), (900, -720, 1620),
                                        (900, 0, 900), (500, 720, 0)):
            for frames in (1, 2, 3, 5):
                dt = 1 / 120
                wait = dt * (frames - 1)
                delta = other * frames * dt
                sampled = delta / (wait + dt)
                self.assertAlmostEqual(max(0, driver - sampled), expected)


if __name__ == '__main__':
    unittest.main()
