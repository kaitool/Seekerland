"""Contracts and boundary cases for the shared, world-time car fuse."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / "Source/Seekerland"
RIDE = (SRC / "SLRide.inl").read_text()
CHAOS = (SRC / "SLChaosRide.inl").read_text()
IMPACT = (SRC / "SLDriveDynamics.inl").read_text()
BLAST = (SRC / "SLCarBlast.inl").read_text()
ARM = BLAST.split("static void ArmBlast(", 1)[1].split("static FVector BlastCentre", 1)[0]
UPDATE = BLAST.split("static bool UpdateBlasts(", 1)[1]
RADIUS, DELAY = (float(re.search(name + r"=([.\d]+)", BLAST)[1])
                 for name in ("BlastRadius", "BlastDelay"))


class VehicleBlast(unittest.TestCase):
    def test_one_fuse_per_car_and_no_bikes(self):
        self.assertIn("return !Bike && Damage>=1.;", RIDE)
        self.assertIn("if(Car.Wrecked())ArmBlast(Car);", IMPACT)
        self.assertIn("!Car.Wrecked() || Car.Exploded || Car.BlastAt>0.", ARM)
        self.assertIn("Car.BlastAt=Now+BlastDelay", ARM)
        self.assertEqual((RADIUS, DELAY), (1100., 6.))
        self.assertIn("if(Now<Car.BlastAt)continue;", UPDATE)
        self.assertLess(UPDATE.index("S.Fuses.RemoveAtSwap(Slot);\n        if(Car.Exploded)"),
                        UPDATE.index("Car.Exploded=true;Car.BlastAt=0.;"))
        self.assertLess(UPDATE.index("Car.Exploded=true;"), UPDATE.index("BlastEffects("))
        self.assertEqual(UPDATE.count("BlastEffects("), 1)
        self.assertNotIn("GetDeltaSeconds", UPDATE)

    def test_hud_and_damage_share_live_3d_distance_and_seated_override(self):
        self.assertIn("Distance<=BlastRadius", BLAST)
        self.assertIn("Inside=S.Active==Index && S.Pilot.Get()==P", BLAST)
        self.assertIn("FVector::Dist(P->GetActorLocation(),BlastCentre(Car))", BLAST)
        self.assertEqual(BLAST.count("Exposure(S,Index,P,"), 2)
        self.assertIn("Alert.Danger!=Alarm.Danger?Alert.Danger", BLAST)
        self.assertIn("if(Alert.Danger)", UPDATE)
        self.assertIn("Leave(S,P,PC,P->GetActorLocation())", UPDATE)
        for dx, dz, seated, fatal in [(1100, 0, False, True), (1101, 0, False, False),
                                     (500, 1100, False, False), (2500, 0, True, True)]:
            self.assertEqual(seated or math.hypot(dx, dz) <= RADIUS, fatal)
        # Same runner, opposite outcomes as a rolling source passes by.
        for car, fatal in [(0, True), (1900, False), (-300, True)]:
            self.assertEqual(abs(car - 600) <= RADIUS, fatal)

    def test_vehicle_switch_and_rolling_wreck(self):
        self.assertIn("S.Fuses.Add(Index)", ARM)
        self.assertIn("ClearTimer(Car.LaneTimer)", ARM)
        self.assertIn("RetireTrafficHull(A)", ARM)
        self.assertIn("if(S.Runouts[I].Index!=Index)continue;", UPDATE)
        self.assertIn("ParkBody(Car,S.Runouts[I].Solver.Get())", UPDATE)
        self.assertNotIn("S.Runouts.Reset", UPDATE)
        self.assertNotIn("S.Fuses", RIDE.split("void Leave(", 1)[1].split("bool DoorCrossing(", 1)[0])

    def test_exit_available_without_acceleration_or_reentry(self):
        self.assertIn("if(Car.Wrecked())continue;", RIDE.split("int Nearest(", 1)[1].split("void Leave(", 1)[0])
        self.assertIn("if(Car.Wrecked())return;", RIDE.split("void Enter(", 1)[1])
        self.assertIn("Throttle=Car.Wrecked()?0.", RIDE)
        self.assertIn("if(Car.Wrecked()){Pedal=0.;Brake=true;}", CHAOS)
        escape = RIDE.split("else if(Use && S.Vehicles[S.Active].Wrecked())", 1)[1].split("else if", 1)[0]
        self.assertIn("JumpOff(", escape)
        self.assertIn("S.StopToExit=true;", escape)
        self.assertNotIn("S.StopToExit=true", ARM)

    def test_effect_cleanup_and_no_asset_load_at_detonation(self):
        self.assertIn("Ignite(Car,A)", ARM)
        self.assertIn("Now-Car.FireStarted>=10.-BlastDelay", ARM)
        self.assertIn("Wave->QueueAudio(", BLAST)
        self.assertIn("Voice->StopDelayed(", BLAST)
        self.assertIn("User.Flame_Size", BLAST)
        self.assertIn("W->GetTimerManager().ClearTimer(Expired)", BLAST)
        self.assertIn("Light->DestroyComponent()", BLAST)
        self.assertNotIn("LoadObject", BLAST)

    def test_independent_fireball_is_large_at_capture_time(self):
        self.assertIn("RequestAsyncLoad", ARM)
        self.assertIn("T_Flame_00000_6x6", BLAST)
        self.assertIn("auto* Ball=Fireball(A,Origin);", BLAST)
        self.assertIn("Lobes=16,Count=Lobes+28", BLAST)
        self.assertIn("if(BallMesh)DrawFireball", BLAST)
        self.assertIn("if(BallMesh)BallMesh->DestroyComponent()", BLAST)
        self.assertIn("T>=1.14", BLAST)
        self.assertIn("490.5*T*T", BLAST)
        self.assertIn("134.*Ring*Front", BLAST)
        self.assertIn("135.-28.*Ring", BLAST)
        # Ring diameter and two unrotated outer flame half-widths, in cm.
        for seconds in (.13, .2, .3):
            front = 1 - math.exp(-19 * seconds)
            width = 2 * (134 * front + (.25 + .75 * front) * (135 - 28))
            self.assertTrue(400 <= width <= 500, width)


if __name__ == "__main__":
    unittest.main()
