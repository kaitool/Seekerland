"""Local geometry and timing checks for the standalone street encounter."""
import math
from pathlib import Path
import re
import unittest


HERE = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
AI = (HERE / "SLStreetEncounter.inl").read_text()
TOWN = (HERE / "SLTownLife.inl").read_text()


def values(source, pattern):
    return tuple(map(float, re.search(pattern, source).groups()))


class Encounter(unittest.TestCase):
    def test_defence_buffer_expires_and_never_backdates_protection(self):
        slip = AI.split('void TrySlip(', 1)[1].split('void TakeBlow(', 1)[0]
        lead, = values(slip, r'Next-Now<=([.\d]+)')
        grace, = values(slip, r'DefenceUntil=Next\+([.\d]+)')
        self.assertEqual((lead, grace), (.12, .09))
        for token in ('Attacker.Get()==Player && Next<=SwingEnd', 'Now>DefenceUntil || Now<Next',
                      'Next>=(GuardKey?NextParry:NextSlip)', 'const int32 Chosen=DefenceSide',
                      'ParryAt=Now;', 'Evading=Now+.28', 'EKeys::LeftMouseButton))DefenceUntil=-1.'):
            self.assertIn(token, slip)
        self.assertIn('DefenceUntil=-1.', AI.split('void TakeBlow(', 1)[1].split('void Encounter(', 1)[0])
        self.assertLess(slip.index('DefenceUntil=-1.;\n    if(!Threat)'), slip.index('ParryAt=Now;'))
        for fps in (15, 24, 30, 60, 90, 120, 165):
            for recovery in (.60, .64):
                # A tap at least one frame before release survives a dropped key-up.
                press = math.floor((recovery-.04)*fps)/fps
                self.assertTrue(0 < recovery-press <= lead)
                until = recovery+grace
                fired = []
                for tick in range(math.ceil(press*fps), math.ceil((recovery+.20)*fps)):
                    now = tick/fps
                    if recovery <= now <= until:
                        fired.append(now)
                        until = -1.
                self.assertEqual(len(fired), 1)
                self.assertGreaterEqual(fired[0], recovery)
                self.assertLessEqual(fired[0]-recovery, 1/fps)
                self.assertLess(recovery-.001-fired[0], 0.)
                self.assertGreater(recovery+.15, recovery+grace)

    def test_defence_uses_the_instant_of_contact_across_delayed_frames(self):
        guard = AI.split("void UpdateGuard(", 1)[1].split("void TrySlip(", 1)[0]
        contact = AI.split("if(R.Contact>=0.", 1)[1]
        early, late = values(contact, r"GuardAge>=([\d.]+) && GuardAge<=([\d.]+)")
        held_until, = values(guard, r"Age>([\d.]+) \|\|")
        dodge, = values(AI, r"Evading=Now\+([\d.]+)")
        delay, = values(contact, r"Late<=([\d.]+)")
        self.assertEqual(delay, values(guard, r"Now-Other.Contact<=([\d.]+)")[0])
        self.assertIn("GuardTime=FMath::Min(GuardTime,Other.Contact)", guard)
        self.assertIn("Age=GuardTime-ParryAt", guard)
        self.assertIn("GuardTime<Now && PC->WasInputKeyJustReleased", guard)
        self.assertIn("GuardAge=ContactTime-ParryAt", contact)
        self.assertIn("ContactTime>=Evading", contact)
        self.assertLess(AI.index("TakeBlow(Player,"), AI.index("TrySlip(PC,Player,"))
        self.assertEqual(AI.count("TrySlip(PC,Player,"), 1)
        self.assertGreater(values(AI, r"NextCounter=Now\+([\d.]+)")[0], delay)

        def evaluate(contact_age, dt, holding=False, release=False, slip=None):
            now = contact_age+dt
            if dt > delay:
                return "miss"
            when = min(now, contact_age)
            if slip is not None and slip <= when < slip+dodge:
                return "evade"
            if early <= when <= late:
                return "parry"
            if late < when <= held_until and (holding or (release and when < now)):
                return "block"
            return "hit"

        for hz in (15, 24, 30, 60, 90, 120, 165):
            for dt in (.9/hz, .12, delay):
                self.assertEqual(evaluate(early-.002, dt), "hit")
                self.assertEqual(evaluate(late-.002, dt), "parry")
                self.assertEqual(evaluate(late-.002, dt, holding=True), "parry")
                self.assertEqual(evaluate(held_until-.002, dt, release=True), "block")
                self.assertEqual(evaluate(held_until+.002, dt, holding=True), "hit")
                self.assertEqual(evaluate(dodge-.002, dt, slip=0), "evade")
                self.assertEqual(evaluate(.04, dt, slip=.04+dt), "hit")
        self.assertEqual(evaluate(early+.01, delay+.001), "miss")

    def test_last_visible_corner_precedes_prediction_and_limits_search(self):
        lost = AI.split("if(R.Visible && !Seen)", 1)[1].split("if(R.Contact>=0.", 1)[0]
        goal = AI.split("else if(!R.Visible)", 1)[1].split("// Lead only", 1)[0]
        self.assertLess(goal.index("R.ReachedSighting=true"), goal.index("if(R.ReachedSighting)"))
        self.assertIn("R.ReachedSighting=false", lost)
        self.assertIn("FVector::Dist2D(Here,R.LastSeen)", lost)
        self.assertNotIn("Player->", goal)
        threshold, = values(goal, r"LastSeen\)<=([\d.]+)\*")
        timeout, cap = values(lost, r"Now-R.Saw>([\d.]+) && .* Now-R.Saw>([\d.]+)")
        minimum, = values(lost, r"Gap\+([\d.]+)<R.ClosestSighting")
        reward, = values(lost, r"Max\(R.SearchUntil,Now\+([\d.]+)\)")
        self.assertTrue(2. <= timeout < cap <= 4.5)

        # L corridor with an inside corner at (-90, 42). Approaching the
        # predicted position directly would cut through the solid quadrant.
        start, corner, guess = -860+0j, 0j, 129j
        def cuts_corner(p):
            return p.real < -90 and p.imag > 42
        self.assertTrue(cuts_corner((start+guess)/2))
        for hz in (15, 24, 30, 60, 90, 165):
            step = min(.054, math.ceil(.016*hz)/hz)
            for advancing in (False, True):
                pos, best, until = start, abs(start), timeout
                seen, look, now = False, .12, 0.
                while now <= min(until, cap):
                    if now >= look:
                        look = now+.12
                        if not seen and abs(pos)+minimum < best:
                            best = abs(pos)
                            until = max(until, now+reward)
                    seen |= abs(pos-corner) <= threshold
                    to = (guess if seen else corner)-pos
                    if advancing and abs(to) >= 1:
                        pos += to*min(1., 279*step/abs(to))
                    elif not advancing:
                        pos = start+32j*math.sin(4*now)
                    self.assertFalse(cuts_corner(pos))
                    now += step
                self.assertLessEqual(now, cap+step)
                if advancing:
                    self.assertGreater(now, timeout)
                    self.assertLess(abs(pos-guess), 2)
                else:
                    self.assertAlmostEqual(until, timeout)

    def test_escape_heading_changes_only_for_a_visible_interception(self):
        flee = AI.split("R.Mode==EResponse::Flee && Now>=R.LookAt", 1)[1].split("else if(Chasing)", 1)[0]
        self.assertLess(flee.index("ClearSight("), flee.index("R.LastSeen=Player"))
        self.assertIn("(Here-R.LastSeen).GetSafeNormal2D()", AI)
        limit, close, facing = values(flee, r"Range<([\d.]+) && \(Range<([\d.]+) \|\| .*?>([\d.]+)\*Range")
        for xy, clear, react in ((420, True, True), (580, True, False), (-140, True, False),
                                  (290, False, False), (-95, True, True), (380j, True, False)):
            self.assertEqual(abs(xy)<limit and (abs(xy)<close or xy.real>facing*abs(xy)) and clear, react)

    def test_crowd_broad_phase_keeps_the_same_swept_neighbours(self):
        lane = AI.split("static bool LaneFree(", 1)[1].split("static bool GroundStep(", 1)[0]
        self.assertLess(lane.index("Other.X<MinX-Sum"), lane.index("const double Approach="))
        self.assertIn("Other.Y>MaxY+Sum", lane)
        for direction in range(0, 360, 15):
            for length in (0., 14., 31., 79.5):
                step = complex(math.cos(math.radians(direction)), math.sin(math.radians(direction)))*length
                for x in range(-165, 166, 12):
                    for y in range(-165, 166, 12):
                        p = complex(x, y)
                        dot = (p.conjugate()*step).real
                        t = max(0, min(1, dot/max(.001, abs(step)**2)))
                        if (not length or dot > 0) and abs(p-t*step) < 72.:
                            self.assertLessEqual(min(0, step.real)-72, x)
                            self.assertGreaterEqual(max(0, step.real)+72, x)
                            self.assertLessEqual(min(0, step.imag)-72, y)
                            self.assertGreaterEqual(max(0, step.imag)+72, y)

    def test_swing_settles_before_the_layer_is_removed(self):
        end, = values(TOWN, r"Swing\?([\d.]+):Move==EMove::Stagger")
        reach, follow = values(TOWN.replace("\n", " "), r"Reach=Ramp\(Beat.*?Min\(([\d.]+),Beat\+\.21.*?Follow=Ramp\(Beat.*?Min\(([\d.]+),Beat\+\.28")
        for beat in (.171, .213, .33, .38):
            for stop, delay, begin in ((reach, .21, .022), (follow, .28, .066)):
                finish = min(stop, beat+delay)
                self.assertLessEqual(finish, end)
                self.assertGreater(finish-beat-begin, .12)

    def test_same_frame_hits_resolve_in_contact_order(self):
        update, resolve = TOWN.split("void ResolvePlayerBlow(", 1)
        first = update.index("FirstCounter=FMath::Min(FirstCounter,R.Contact)")
        early = update.index("ResolvePlayerBlow(W,Player,Crowd,Now)", first)
        encounter = update.index("Encounter(W,PC,Player,Crowd,Now", early)
        self.assertIn("FirstCounter<=Now && Impact<FirstCounter && !CannotStrike()", update[first:early])
        self.assertIn("if(Impact>=0. && Now>=Impact)ResolvePlayerBlow(", update[encounter:])
        self.assertLess(resolve.index("Impact=-1.;"), resolve.index("Late>.21"))
        self.assertIn("R->Contact=-1.", AI.split("void Respond(", 1)[1].split("static void Resume(", 1)[0])
        self.assertIn("Impact=ChainUntil=SwingEnd=ParryAt=-1.", AI.split("void TakeBlow(", 1)[1])
        player_limit, = values(resolve, r"Late>([\d.]+)")
        npc_limit, = values(AI, r"Late<=([\d.]+)")

        # Both contacts fall between successive samples. A miss or a hit
        # on a different resident cannot cancel the opposing strike.
        def result(now, player, npc, target="rival", npc_open=True):
            order = []
            if npc <= now and player < npc and player <= now:
                if now - player <= player_limit and target:
                    order.append("player")
                    if target == "rival":
                        npc = math.inf
                player = math.inf
            if 0 <= now - npc <= npc_limit and npc_open:
                order.append("npc")
                player = math.inf
            if 0 <= now - player <= player_limit and target:
                order.append("player")
            return order

        for hz in (15, 24, 30, 60, 120, 144):
            a, b = 1 - .75/hz, 1 - .25/hz
            self.assertEqual(result(1, a, b), ["player"])
            self.assertEqual(result(1, b, a), ["npc"])
            self.assertEqual(result(1, a, a), ["npc"])
            self.assertEqual(result(1, a, b, target=None), ["npc"])
            self.assertEqual(result(1, a, b, target="other"), ["player", "npc"])
            self.assertEqual(result(1, b, a, npc_open=False), ["player"])
            self.assertEqual(result(1, .70, b), ["npc"])
            self.assertEqual(result(1, a, .70), ["player"])

    def test_hand_corridor_has_no_blind_spot_behind_an_ineligible_target(self):
        check = AI.split("bool ClearPunch(", 1)[1].split("static bool LaneFree", 1)[0]
        self.assertIn("Other==Source || Other==Target", check)
        self.assertIn("L.Move==EMove::Down", check)
        self.assertIn("T<=0. || T>=1.", check)
        for channel in ("ECC_Pawn", "ECC_Visibility"):
            self.assertIn(channel + ",Fist,Q", check)
        self.assertIn("ClearPunch(Crowd,Player,Person", TOWN)
        self.assertEqual(AI.count("ClearPunch(Crowd,A,Player"), 2)
        radius, = values(check, r"SizeSquared2D\(\)>([\d.]+)\*")
        hand, = values(check, r"MakeSphere\(([\d.]+)f")
        # A 120 cm rail is below the eye ray, but intercepts a 123 cm punch.
        self.assertLess(120, min(151, 128))
        self.assertGreater(120, 123 - hand)
        for yaw in range(0, 360, 5):
            angle = math.radians(yaw)
            ray = 110 * complex(math.cos(angle), math.sin(angle))
            for x, y, blocked in ((62, 0, True), (40, 33, True), (54, 35, False),
                                  (-16, 0, False), (135, 0, False)):
                other = complex(x, y) * ray / abs(ray)
                t = (other.conjugate() * ray).real / abs(ray)**2
                self.assertEqual(0 < t < 1 and abs(other - t * ray) <= radius, blocked)

    def test_lost_sight_has_a_bounded_non_tracking_search(self):
        sample = AI.split("if(Now>=R.LookAt)", 1)[1].split("if(R.Contact>=0.", 1)[0]
        self.assertIn("if(Seen)R.LastMotion=Player->GetVelocity()", sample)
        lost = AI.split("else if(!R.Visible)", 1)[1].split("// Lead only", 1)[0]
        self.assertNotIn("Player->", lost)
        self.assertIn("R.LastMotion", lost)
        cap, = values(sample, r"GetClampedToMaxSize2D\(([\d.]+)\)")
        horizon, = values(lost, r"Clamp\(Now-R.Saw,0.,([\d.]+)\)")
        timeout, = values(sample, r"Now-R.Saw>([\d.]+)")
        self.assertTrue(.1 < horizon < timeout <= 2.5)
        for speed in (0, 140, 550, 900):
            guesses = [min(speed, cap) * min(age, horizon) for age in (0, .12, .3, 1., timeout)]
            self.assertLessEqual(max(guesses), 130)
            self.assertEqual(guesses[2], guesses[-1])

    def test_alternate_tangents_clear_a_head_on_wall(self):
        move = AI.split("const int32 Direct=Return", 1)[1].split("if(Advanced)continue", 1)[0]
        self.assertLess(move.index("if(!Safe)continue;"), move.index("R.Bypass=Along"))
        self.assertLess(move.index("GroundStep("), move.index("SetActorLocationAndRotation"))
        self.assertIn("Tangent:-Tangent)+Clearance", move)
        self.assertIn("R.Trail.Num()>1", AI)
        self.assertIn("if(!GroundStep(Crowd,A,Player,At,NextFoot))break", AI)
        duration, = values(move, r"R.BypassUntil=Now\+([\d.]+)")
        bias, = values(move, r"Clearance=Normal\*([\d.]+)")
        speed, = values(AI, r"Min\(TargetSpeed,([\d.]+)\)")
        # At capsule contact every former forward option goes into the wall.
        # With either side closed the alternate tangent must clear a 55 cm end.
        for hz in (15, 24, 30, 60, 90, 144):
            dt = min(.054, math.ceil(.016 * hz) / hz)
            for sign in (-1, 1):
                for angle in (0, 42, -54):
                    self.assertGreater(math.cos(math.radians(angle)) * speed * dt, 0)
                along = complex(-bias, sign)
                along /= abs(along)
                p, elapsed = 0j, 0.
                while elapsed < duration:
                    p += along * speed * dt
                    self.assertLess(p.real, 0.)
                    elapsed += dt
                self.assertGreater(sign * p.imag, 55.)
                self.assertLess(abs(p), 105.)

    def test_parried_arm_stays_open_until_buffered_counter_lands(self):
        pose = TOWN.split("else if(Move==EMove::Deflect)", 1)[1].split("else if(Move==EMove::Slip)", 1)[0]
        self.assertIn("K==Lead?Open:0.", pose)
        self.assertIn("Start(Body,EMove::Deflect,FVector::ZeroVector,Now,Player,R.Lead)", AI)
        self.assertIn("R.Stop=R.StepAt=Now+DeflectSeconds", AI)
        self.assertIn("Move==EMove::Deflect?DeflectSeconds", TOWN)
        self.assertIn("Layers[I].Move!=EMove::Deflect", AI)
        self.assertIn("Ramp(.46,DeflectSeconds)", pose)
        duration, = values(TOWN, r"DeflectSeconds=([\d.]+)")
        guard, = values(AI, r"NextParry=Now\+[\d.]+; Next=Now\+([\d.]+)")
        parry = AI.split("Start(Body,EMove::Deflect", 1)[1]
        delay, = values(parry, r"Next=FMath::Max\(Next,Now\+([\d.]+)")
        buffer, = values(parry, r"RiposteOpen=Next\+([\d.]+)")
        beat, = values(TOWN, r"Beat=Hand\?([\d.]+)")
        self.assertLess(duration, 1.)
        for hz in range(15, 166):
            for age in (.065, .10, .2, .30):
                unlock = max(guard-age, delay)
                # A queued swing, or a click on the very last valid frame.
                for start in (math.ceil(unlock*hz)/hz, unlock+buffer):
                    self.assertLess(start+math.ceil(beat*hz)/hz, duration)

    def test_rail_detours_avoid_dead_ends_and_bound_repeated_attempts(self):
        probe = AI.split("if(Try==Direct && !Following)", 1)[1].split("Along=((Try==Direct", 1)[0]
        self.assertIn("!OpenSide(Tangent) && OpenSide(-Tangent)", probe)
        reach, = values(probe, r"GetSafeNormal2D\(\)\*([\d.]+)")
        self.assertIn("if(Pursue && R.Visible && !Spreading)", probe)
        self.assertIn("R.Mode=EResponse::Return;", probe)
        timeout, = values(probe, r"Now-R.DetourStart>([\d.]+)")
        reset, = values(probe, r"Now-R.LastDetour>([\d.]+)")
        progress, = values(probe, r"Range\+([\d.]+)<R.BestGap")
        duration, = values(AI, r"R.BypassUntil=Now\+([\d.]+)")
        self.assertTrue(duration < reset < timeout <= 4.)
        for left, right, want in ((35, 150, -1), (150, 35, 1), (150, 150, 1)):
            self.assertEqual(-1 if left < reach <= right else 1, want)
        # Repeated side steps do not reset the timer. Approaching a real
        # opening or a long stretch of unobstructed movement does.
        for gaps, interval, give_up in (([130, 163]*8, duration, True),
                                        (range(730, 120, -48), duration, False),
                                        ([150]*5, reset+.1, False)):
            start = best = last = -1.
            for i, gap in enumerate(gaps):
                now = i*interval
                if last < 0 or now-last > reset or gap+progress < best:
                    start, best = now, gap
                elif now-start > timeout:
                    break
                last = now
            self.assertEqual(now-start > timeout, give_up)

    def test_knockout_cannot_bridge_a_gap_along_the_quay(self):
        landing = TOWN.split("const FVector End=Centre+FallDir*", 1)[1].split("for(auto It=Recent", 1)[0]
        self.assertIn("if(!HasLanding(Glance))continue;", TOWN)
        self.assertIn("bool Down=Repeated && HasLanding(Direction);", TOWN)
        distance = float(landing.split(";", 1)[0])
        n, = values(landing, r"Down && K<=([0-9]+)")
        self.assertIn("FMath::Lerp(Centre,End,K/%d.)" % n, landing)
        self.assertIn("!SLRegion::Aare::Surface(Floor.ImpactPoint,false,Water)", landing)
        samples = [distance*k/n for k in range(1, int(n)+1)]
        for edge in range(0, int(distance)-30):
            self.assertTrue(any(edge < p < edge+30 for p in samples))

    def test_missed_counter_remains_punishable_through_pose_fade(self):
        pose, = values(TOWN, r"PoseDuration=Swing\?([\d.]+)")
        times = {"PoseDuration": pose, "ResidentSwingSeconds": values(TOWN, r"ResidentSwingSeconds=([\d.]+)")[0]}
        stop = times[re.search(r"R.Contact=Now\+WindUp; R.Stop=R.StepAt=Now\+(\w+);", AI)[1]]
        end = times[re.search(r"LayerDuration=Swing && Mesh->GetOwner\(\)!=Source\?(\w+):PoseDuration", TOWN)[1]]
        self.assertIn("Now+LayerDuration,HoldsRoute", TOWN)
        self.assertIn("if(Move==EMove::Swing && T>=PoseDuration)return;", TOWN)
        self.assertIn("if(Now<Layer.End && Layer.Mesh.IsValid()) continue;", TOWN)
        self.assertIn("if(Now<R->Stop && R->Contact<0. && !Layers.ContainsByPredicate", TOWN)
        # The 35th frame at 60 Hz used to discard the layer before testing
        # contact, even though movement was still locked for one more frame.
        self.assertLess(pose, 35/60)
        self.assertGreater(stop, 35/60)
        for hz in (30, 60, 90, 120, 144, 165):
            for now in [pose, stop, *(i/hz for i in range(math.ceil(pose*hz), math.ceil(stop*hz)))]:
                layer_active = now < end
                movement_locked = now < stop
                self.assertFalse(movement_locked and not layer_active)

    def test_combo_fits_recovery_and_failed_windup_is_punishable(self):
        for code, actor, seconds in ((AI, "Body", "1.35"), (TOWN, "Player->GetMesh()", "1.45,true")):
            self.assertEqual(code.count("Player->FrameMelee("), 2 if code==TOWN else 1)
            call = "Player->FrameMelee(" + seconds + ");"
            before, after = code.split(call, 1)
            if code == TOWN:
                # Player animation consumes the captured aim in this same tick.
                lines = [line.strip() for line in after.strip().splitlines()[:2]]
                self.assertEqual(lines[0], "AimBlow(Player,Crowd,Now);")
                self.assertTrue(lines[1].startswith("Start(" + actor + ",EMove::Swing,InitialOffset,"))
            else:
                self.assertIn("Start(" + actor + ",EMove::Swing,", before.rstrip().splitlines()[-1])
        waits = values(TOWN, r"Next=Now\+\(Hand\?([\d.]+):([\d.]+)\)")
        beats = values(TOWN, r"Beat=Hand\?([\d.]+):([\d.]+);")
        swing, stun = values(TOWN, r"Swing\?([\d.]+):Move==EMove::Stagger\?([\d.]+)")
        self.assertEqual(stun, values(TOWN, r"Respond\(Body,Player,Group,Down,ReactionAt,Down\?5.3:([\d.]+)")[0])
        self.assertIn("const double ReactionAt=Down?Now:Now-Late;",TOWN)
        self.assertIn("EMove::Stagger,Direction,ReactionAt,Player)",TOWN)
        self.assertIn("Player->FrameMelee(2.45,false);",TOWN)
        # A screenshot spanning first contact must not steal the combo.
        for lag in (.064,.106,.153,.205):
            presented=beats[0]+lag
            next_hit=waits[0]+beats[1]
            self.assertLess(next_hit-presented,stun)
            self.assertGreater(next_hit-(presented-lag),stun)
        self.assertTrue(swing < min(waits) <= max(waits) < .68)
        self.assertIn("L.Subject.Get()==Person && (L.Move==EMove::Swing || L.Move==EMove::Deflect)", TOWN)
        windups = values(AI, r"WindUp=R.Lead\?([\d.]+):([\d.]+)")
        shared, repeat = values(AI, r"NextCounter=Now\+([\d.]+); R.AttackAt=Now\+([\d.]+)")
        self.assertTrue(min(windups) > .30 and max(windups) < swing < shared < repeat)
        for hz in range(15, 166):
            frame = lambda seconds: math.ceil(seconds * hz) / hz
            for i in (0, 1):
                separation = frame(waits[i]) + frame(beats[1-i]) - frame(beats[i])
                self.assertGreaterEqual(separation, stun)
                self.assertGreater(shared + frame(windups[i]) - frame(windups[1-i]), stun + .24)


if __name__ == "__main__":
    unittest.main()
