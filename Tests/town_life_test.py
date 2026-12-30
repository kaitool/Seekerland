"""Source contracts and numerical checks for the street actors. No Unreal or Fab data required."""
from pathlib import Path
import math
import random
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Source" / "Seekerland"
TOWN = (SRC / "SLTownLife.inl").read_text(encoding="utf-8")
FIGHT = (SRC / "SLStreetEncounter.inl").read_text(encoding="utf-8")
RUN = (SRC / "SLRunner.cpp").read_text(encoding="utf-8")
CONFIG = (ROOT / "Config" / "DefaultEditor.ini").read_text(encoding="utf-8").splitlines()


def numbers(pattern):
    return tuple(map(float, re.search(pattern, TOWN).groups()))


def platform_jobs():
    for role in ("TicketBuyer", "Timetable"):
        route = TOWN.split('Job(TEXT("SL.' + role + '")', 1)[1].split(';', 1)[0]
        a, b = [tuple(map(float, p.split(','))) for p in re.findall(r'Stop\(([-\d.,]+)\)', route)]
        yield a, b


class TownLife(unittest.TestCase):
    def test_personal_clock_survives_actor_reuse(self):
        for token in ("Routine.Paused=S.Clock.Paused", "S.Clock.Paused=Routine.Paused",
                      "S.Clock.Paused=Diary[S.Route].Paused", "Clock=Now-S.Clock.Paused+R.Offset",
                      "FMath::Fmod(Clock,Routine.Period)", "Routine.AlertUntil>Entry",
                      "Routine.Welcome", "S.StopAmbient()", "Style[Partner]!=Style[I]"):
            self.assertIn(token, TOWN)
        for name in ("MatteGrocer", "WabernReader", "DepotGuest", "MuseumGuide"):
            self.assertEqual(TOWN.count('"SL.' + name + '"'), 1)
        self.assertIn("Diary.AddDefaulted_GetRef().SetUp(Routes.Last(),Name)", TOWN)
        self.assertNotIn("FMath::Fmod(.237*Id", TOWN)

    def test_closed_timetable(self):
        # Reconstruct the acceleration integral for long and very short walks.
        count = int(numbers(r"int32 Visits=(\d+)")[0])
        self.assertEqual(count, 6)
        cap, = numbers(r"Visit.Duration=Length/Visit.Speed\+FMath::Min\(([\d.]+),")
        self.assertEqual(cap, numbers(r"Ramp=FMath::Min\(([\d.]+),Leg")[0])
        trim, limit = numbers(r"Trim=FMath::Min\(([\d.]+),([\d.]+)/")
        base, spread = numbers(r"Visit.Speed=R.Speed\*\(([\d.]+)\+([\d.]+)\*Timing")
        self.assertIn("Routine.Day[(Part+1)%FRoutine::Visits]", TOWN)
        self.assertIn("FMath::Clamp(D/(Leg-Ramp),0.,1.)", TOWN)
        rng = random.Random(742)
        for run in (1.01, 77, 240, 367, 499, 1270, 1640, 2845):
            for _ in range(140):
                speed = rng.uniform(97, 130)
                stops = [0., 1.]
                for i in range(2, count):
                    inset = min(trim, limit / run) * rng.random()
                    stops.append(1 - inset if i % 2 else inset)
                for start, end in zip(stops, stops[1:] + stops[:1]):
                    v = speed * (base + spread * rng.random())
                    duration = run * abs(end - start) / v
                    leg = duration + min(cap, duration)
                    ramp = min(cap, leg / 2)
                    previous = 0.
                    for k in range(17):
                        t = leg * k / 16
                        left = leg - t
                        if t < ramp:
                            d = .5 * t * t / ramp
                        elif left < ramp:
                            d = leg - ramp - .5 * left * left / ramp
                        else:
                            d = t - .5 * ramp
                        fraction = d / (leg - ramp)
                        self.assertGreaterEqual(fraction, previous)
                        self.assertLessEqual(fraction, 1.)
                        previous = fraction
                    self.assertAlmostEqual((leg - ramp) * v, run * abs(end - start))
                    self.assertAlmostEqual(start + previous * (end - start), end)

    def test_only_exposed_jobs_seek_cover(self):
        sky = (SRC / "SLWeather.h").read_text(encoding="utf-8")
        self.assertIn("+ 232.0, 420.0", sky)
        outdoor = TOWN.split("if(Routine.Outdoors){", 1)[1].split("if(Routine.AlertUntil", 1)[0]
        self.assertIn("Seconds+232.,420.", outdoor)
        self.assertIn("SLWeather::AtPhase", outdoor)
        self.assertEqual(TOWN.count("Kind=Motion::Cover"), 1)
        self.assertIn("Kind=Motion::Cover", outdoor)
        self.assertNotIn("Outdoors=true", TOWN.split('"SL.MatteGrocer"')[1].split("Job(")[0])

    def test_atlas_click_cannot_start_or_queue_a_punch(self):
        field = (SRC / "SLField.cpp").read_text(encoding="utf-8")
        runner = (SRC / "SLRunner.h").read_text(encoding="utf-8")
        handle = field.split("bool Handle(ASLRunner*", 1)[1].split("inline FAtlas Atlas", 1)[0]
        self.assertIn("uint64 AtlasClickFrame = TNumericLimits<uint64>::Max()", runner)
        mouse = "PC->WasInputKeyJustPressed(EKeys::LeftMouseButton)"
        stamp = handle.index("if(Click)P->AtlasClickFrame=GFrameCounter;")
        self.assertLess(handle.index("const bool Click="+mouse), stamp)
        for action in ("Click && CloseHit", "Click && TabHit", "Click && Hovered", "if(Go("):
            self.assertLess(stamp, handle.index(action))
        # Only the exact frame is consumed. The next gameplay press is still eligible.
        self.assertEqual(TOWN.count(mouse), 1)
        self.assertIn("const bool Pressed=Player->AtlasClickFrame!=GFrameCounter && "+mouse, TOWN)
        self.assertIn("if(Pressed && Now<Next", TOWN)
        self.assertIn("if(Now>=Next && (Pressed ||", TOWN)

    def test_contact_window(self):
        beats = numbers(r"Beat=Hand\?([\d.]+):([\d.]+);")
        waits = numbers(r"Next=Now\+\(Hand\?([\d.]+):([\d.]+)\)")
        swing, stagger = numbers(r"Swing\?([\d.]+):Move==EMove::Stagger\?([\d.]+)")
        for fps in (20, 24, 30, 45, 60, 75, 90, 120, 144):
            for i in (0, 1):
                hit = math.ceil(beats[i] * fps)
                follow = math.ceil(waits[i] * fps) + math.ceil(beats[1-i] * fps)
                self.assertLess(hit / fps, swing)
                self.assertGreaterEqual((follow - hit) / fps, stagger)
        action = TOWN.split("Impact=Now+Beat", 1)[1].split("struct FTownLife", 1)[0]
        self.assertLess(action.index("Late>.21"), action.index("LineTraceTestByChannel"))
        self.assertLess(action.index("if(!Body) return"), action.index("PlayContactSound"))
        self.assertEqual(action.count("PlayContactSound("), 1)
        self.assertIn("Start(WitnessBody,EMove::Flinch", action)
        self.assertIn("FMath::Clamp(T-Beat", TOWN)
        self.assertIn("Sampled?&Sample:nullptr", TOWN)

    def test_only_a_witnessed_friendship_starts_pursuit(self):
        self.assertIn('GetNetMode()==NM_Standalone) Action.Update(', TOWN)
        self.assertIn('Action.Companions.Reset()', TOWN)
        self.assertIn('Action.Companions.Add(S.Person,Slots[S.Buddy].Person)', TOWN)
        self.assertIn('Friend=Companions.FindRef(Person).Get()', TOWN)
        partner = TOWN.split('if(Friend && Friend!=Person', 1)[1].split('const auto* Current=', 1)[0]
        self.assertIn('LineTraceTestByChannel(Eyes,Target', partner)
        self.assertIn('!ClearSight(W,Friend,Player,Eyes)', partner)
        self.assertIn('if(Joined)Respond(WitnessBody', TOWN)
        self.assertIn('Group?EResponse::Pursue:EResponse::Flee', FIGHT)
        for tag in ('SLMounted', 'SLKnockedOut', 'SL.TramPassenger'):
            self.assertIn(tag, TOWN)
            self.assertIn(tag, FIGHT)
        self.assertIn('Range<2950.', FIGHT)
        self.assertIn('if(Now-R.Saw>2.25 && (Now>=R.SearchUntil || Now-R.Saw>4.25))', FIGHT)
        self.assertIn('R.Contact=-1.', FIGHT)
        self.assertIn('Responses.Num()>=4', FIGHT)
        self.assertIn('BaseCapacity=12', TOWN)
        self.assertIn('Capacity=BaseCapacity+4', TOWN)

    def test_partner_clears_the_sightline_before_winding_up(self):
        move = FIGHT.split('FVector Goal=R.LastSeen;',1)[1]
        self.assertIn('Pursue && R.Visible && Range<=109. && !Spreading', move)
        self.assertIn('Mate->Mode==EResponse::Pursue && Mate->Visible', move)
        self.assertIn('Gap>0. || (Gap==0. && Second)', move)
        self.assertIn('LookDir=Spreading || Separate?Forward:', move)
        self.assertLess(move.index('else if(CanSwap)Along=-Flank'),
                        move.index('if(!GroundStep(Crowd,A,Player,Landing,Candidate))'))
        self.assertEqual(move.count('SetActorLocation'), 1)
        limit = float(re.search(r'Forward\|Other.GetSafeNormal2D\(\)\)>([\d.]+)', move)[1])
        lateral, gap, cap = map(float, re.search(
            r'Flank\*([\d.]+)\.\+Forward\*FMath::Clamp\(Gap-([\d.]+),0.,([\d.]+)\)', move).groups())
        # Complex coordinates, player at the origin, first partner already
        # in reach. Test a clear path and a wall on the preferred side.
        first = 96+0j
        for fps in (15, 30, 60, 120, 144):
            dt = min(.054, math.ceil(.016*fps)/fps)
            for start in (163., 176., 220., 275., 350.):
                for side in (-1., 1.):
                    for wall in (True, False):
                        p = complex(start)
                        for _ in range(math.ceil(1.8/dt)):
                            forward = -p/abs(p)
                            across = 1j*forward
                            spacing = abs(p)-abs(first)
                            dot = (forward.conjugate()*-first).real/abs(first)
                            offset = (across.conjugate()*-first).real
                            if spacing>0. and dot>limit:
                                flank = across*(math.copysign(1., offset) if abs(offset)>.01 else side)
                                options = [flank*lateral+forward*min(cap,max(0.,spacing-gap)),
                                           flank-forward*.38]
                                if abs(offset)<12.:
                                    options.append(-flank)
                            elif abs(p)<=109.:
                                self.assertGreater(math.degrees(math.acos(dot)), 53.)
                                self.assertGreater(abs(p.imag), 72.)
                                break
                            else:
                                options = [forward]
                            for option in options:
                                step = option/abs(option)*279*dt
                                q = p+step
                                if wall and q.imag*side < -1e-6:
                                    continue
                                u = ((first-p).conjugate()*step).real/abs(step)**2
                                closest = abs(p+step*min(1.,max(0.,u))-first)
                                if closest+1e-6 < 67. or abs(q)<72.:
                                    continue
                                p = q
                                break
                            else:
                                self.fail('Both sides blocked in an open half-plane')
                        else:
                            self.fail('Partner did not reach a separate attack position')

    def test_guard_trace_records_resolved_contacts_only(self):
        contact = FIGHT.split('if(R.Contact>=0.', 1)[1].split('// Test the full body', 1)[0]
        trace = contact.split('#if UE_BUILD_DEVELOPMENT', 1)[1].split('#endif', 1)[0]
        self.assertEqual(FIGHT.count('SL_GUARD '), 1)
        self.assertLess(contact.index('ClearSight('), contact.index('SL_GUARD '))
        self.assertLess(contact.index('SL_GUARD '), contact.index('if(Defended)'))
        for field in ('time=', 'late_ms=', 'guard_ms=', 'view_yaw=', 'body_yaw=',
                      'bearing_yaw=', 'result=', 'ParryAt<0.?-1.:GuardAge*1000.'):
            self.assertIn(field, trace)
        for result in ('block', 'parry', 'hit', 'grace'):
            self.assertIn('TEXT("'+result+'")', trace)

    def test_counter_timing_and_retreat(self):
        # Recreate the contact checks at the slowest supported update and after
        # a hitch. A wind-up must finish before recovery and allow a sidestep.
        beats = tuple(map(float, re.search(r"WindUp=R.Lead\?([\d.]+):([\d.]+)", FIGHT).groups()))
        late = float(re.search(r"Late<=([\d.]+)", FIGHT)[1])
        avoid = float(re.search(r"Evading=Now\+([\d.]+)", FIGHT)[1])
        cooldown = float(re.search(r"NextCounter=Now\+([\d.]+)", FIGHT)[1])
        repeat = float(re.search(r"Now-LastBlow<([\d.]+)", FIGHT)[1])
        for fps in (15, 20, 24, 30, 60, 120, 144):
            for beat in beats:
                contact = math.ceil(beat * fps) / fps
                self.assertLess(contact, .58)
                self.assertLess(contact - beat, late)
                self.assertGreater(contact + .32 - beat, late)
                self.assertGreater(math.ceil(.18 * fps) / fps + avoid, contact)
                self.assertTrue(avoid < cooldown < repeat)
        branch = FIGHT.split('if(R.Contact>=0.', 1)[1].split('TakeBlow(Player', 1)[0]
        for check in ("Late<=", "ContactTime>=Evading", "Range<132.", "FMath::Abs(Miss)<46.", "ClearSight("):
            self.assertIn(check, branch)
        self.assertIn('CounterHit(Player,Away,Knockout)', FIGHT)
        self.assertIn('HoldsRoute?5.3:2.', TOWN)
        self.assertIn('Move!=EMove::Slip', TOWN)

    def test_ground_and_rejoin(self):
        for token in ('Ground.ImpactNormal.Z<.82', 'Ground.ImpactPoint.Z-A.Z)>16.',
                      'SLRegion::Aare::Surface', 'Ride::Touch', 'FCollisionShape::MakeCapsule',
                      'Node->SetPosition(R.Position,false)', 'R.Trail.Pop(', 'Tags.Remove(FTownClock::Tag())'):
            self.assertIn(token, FIGHT)
        self.assertLess(FIGHT.index('!GroundStep(Crowd,A,Player'), FIGHT.index('A->SetActorLocationAndRotation'))
        self.assertLess(FIGHT.index('!GroundStep(Crowd,Player,Player'), FIGHT.index('Velocity=Across'))
        self.assertNotIn('SpawnActor', FIGHT)
        # Even at low frame rates, no proposed NPC step skips the width of a foot.
        dt = float(re.search(r'Dt=FMath::Min\(([\d.]+),Now-R.StepAt', FIGHT)[1])
        speeds = list(map(float, re.search(r'TargetSpeed=Return\?([\d.]+):Pursue\?([\d.]+):([\d.]+)', FIGHT).groups()))
        speeds += list(map(float, re.search(r'Sprint=Now<R.SprintUntil\?([\d.]+):([\d.]+)', FIGHT).groups()))
        spacing = float(re.search(r'CeilToInt\(Step/([\d.]+)\)', FIGHT)[1])
        self.assertLess(spacing, 16.)
        for speed in speeds:
            for fps in (10, 15, 20, 25, 30, 60, 90, 120):
                step = speed*min(1/fps, dt)
                intervals = max(1, math.ceil(step/spacing))
                self.assertLessEqual(step/intervals, spacing)
                self.assertLessEqual(intervals, 3)
        self.assertIn('if(!Safe)continue;', FIGHT)

    def test_pursuit_stamina_and_release(self):
        self.assertIn('if(Pursue && R.Visible && !Spreading)', FIGHT)
        self.assertIn('if(R.Visible){R.Saw=Now; R.LastSeen=Player->GetActorLocation();}', FIGHT)
        self.assertIn('Now>=R.Until', FIGHT)
        self.assertIn('R.Running=Mesh->RegisterOnBoneTransformsFinalizedDelegate', FIGHT)
        self.assertIn('UnregisterOnBoneTransformsFinalizedDelegate(R.Running)', FIGHT)
        self.assertIn('StopRunning(R);', FIGHT.split('static void Resume(', 1)[1].split('static void Pace', 1)[0])
        self.assertIn('Move==EMove::Sprint', TOWN)
        burst, jog = map(float, re.search(r'Sprint=Now<R.SprintUntil\?([\d.]+):([\d.]+)', FIGHT).groups())
        seconds = float(re.search(r'R->Until=R->Stop\+\(Group\?([\d.]+)', FIGHT)[1])
        duration = float(re.search(r'R->SprintUntil=R->Stop\+([\d.]+)', FIGHT)[1])
        limit = int(re.search(r'R.Trail.Num\(\)>=(\d+)', FIGHT)[1])
        self.assertGreater(burst, jog)
        self.assertGreater(jog, 2*279)
        self.assertGreater(seconds, duration)
        # A straight pursuit always fits the route memory. Sharp corners
        # can still terminate it early instead of dropping the home path.
        self.assertLess((burst*duration+jog*(seconds-duration))/28+2, limit)

    def test_vehicle_contact_and_witness(self):
        event = FIGHT.split('bool VehicleHit(', 1)[1].split('void Respond(', 1)[0]
        self.assertIn('Session(W).PedestrianImpact=', TOWN)
        self.assertIn('WeakCrew.Pin()', TOWN)
        self.assertIn('Owner->Phase!=ESLRound::Explore', TOWN)
        self.assertIn('EMove::Down || L.Move==EMove::Hurt', event)
        self.assertIn('Fall?EMove::Down:EMove::Hurt', event)
        self.assertIn('GroundStep(Crowd,Walker,nullptr,From,Target,35.)', event)
        self.assertIn('W->LineTraceTestByChannel(Eyes,Target', event)
        self.assertIn('Start(Witness,EMove::Flinch', event)
        self.assertNotIn('Respond(', event)
        slow = float(re.search(r'Speed<([\d.]+)', event)[1])
        fall = float(re.search(r'bool Fall=Speed>=([\d.]+)', event)[1])
        probes = int(re.search(r'Fall && J<=(\d+)', event)[1])
        step = float(re.search(r'Feet\+Travel\*\(([\d.]+)\*J\)', event)[1])
        self.assertGreater(fall, slow)
        self.assertLessEqual(step, 35)
        self.assertGreaterEqual(probes*step, 159)
        self.assertIn('Move==EMove::Hurt?3.25', TOWN)
        self.assertIn('Ramp(2.35,3.25)', TOWN)

    def test_local_budget_and_distance_updates(self):
        self.assertIn('S.Clock.Held(A,Now)', TOWN)
        self.assertIn('OnlyTickPoseWhenRendered', TOWN)
        self.assertIn('SetComponentTickInterval(Interval)', TOWN)
        self.assertIn('if(S.Last>=0. && Now-S.Last<Interval)continue;', TOWN)
        self.assertIn('Distant+G.Count>4', TOWN)
        self.assertIn('if(Left<G.Count) continue;', TOWN)
        self.assertIn('if(G.Range>3200.)Distant+=G.Count', TOWN)
        self.assertIn('S.Park(); S.Route=S.Buddy=INDEX_NONE', TOWN)
        self.assertIn('M->SetComponentTickEnabled(false)', TOWN)
        self.assertIn('Band==0 && Body->DoesSocketExist', TOWN)

    def test_station_walkers_clear_seats_platform_edges_and_walls(self):
        if __package__:
            from . import station_platform_test as t
        else:
            import station_platform_test as t
        routes = []
        for island in (1, 2, 3):
            pattern = r'Platform\(' + ('1' if island==1 else 'I') + r',([\d,-]+)\)'
            points = re.findall(pattern, TOWN)
            self.assertEqual(len(points), 4 if island == 1 else 8)
            for start, end in zip(points[::2], points[1::2]):
                segment = []
                for point in (start, end):
                    bay, along, across = map(int, point.split(','))
                    a, b = t.bay(island, bay), t.bay(island, bay+1)
                    axis = b[0]-a[0], b[1]-a[1]
                    segment.append(t.guide.from_axis(a[:2], axis, (along, across, a[2])))
                    self.assertTrue(80 < along < math.dist(a, b)-80)
                    width = (310, 320, 320)[bay-7]*(t.rail.ROWS[bay+1][0]-t.rail.ROWS[bay][0])/math.dist(a, b)
                    self.assertLess(abs(across)+t.rail.RADIUS, width-70)
                routes.append(segment)
        obstacles = list(t.obstacles())
        for pair in routes:
            for p in t.rail.samples(pair, 15):
                for origin, axis, rect in obstacles:
                    x, y, _ = t.walk.local(p, origin, axis)
                    self.assertGreater(t.guide.cafe.rectangle_gap(x, y, rect), t.rail.RADIUS+5)
        if not t.bern.REGION.is_file():
            return
        legs = [[t.walk.local(p, *t.west) for p in pair] for pair in routes]
        for section in range(3):
            for tri in t.bern.survey_section((-100800, -37800), section):
                poly = [t.walk.local(p, *t.west) for p in tri]
                x, y, z = zip(*poly)
                if min(z)>4280 or max(z)<4076 or min(x)>22400 or max(x)<17800:
                    continue
                pieces = [poly]
                if section == 2:
                    # The first doorway on 3/4 is removed before the two
                    # partial facade cuts (PassengerDoor in BernPreview.h).
                    if min(z)<4350 and all(abs(u-19198)<=4 and -1700<=v<=1090 for u,v,h in poly):
                        self.assertIn('Abs(A-19198.)<=4. && B>=-1700. && B<=1090.', t.rail.PREVIEW)
                        continue
                    for mid, half in t.portal(poly):
                        planes = (lambda p:p[2]-3997, lambda p:4532-p[2],
                                  lambda p:p[1]-mid+half, lambda p:mid+half-p[1])
                        pieces = [part for piece in pieces for part in t.shell.difference(piece, planes)]
                for a, b in legs:
                    for part in pieces:
                        self.assertFalse(t.shell.crossing(part, a, b), (section, a, b, part))


    def test_matte_pavement(self):
        def local(job):
            row = next(s for s in TOWN.splitlines() if '"' + job + '"' in s)
            for xyz in re.findall(r'\{([-\d.,]+)\}', row):
                x, y, z = map(float, xyz.split(','))
                yield (-.6*(x-40510)+.8*(y+11332), -.8*(x-40510)-.6*(y+11332))
                self.assertTrue(-54 < z < -35)
        a, b = local('SL.MatteLocal')
        self.assertTrue(110 < math.dist(a, b) < 180)
        self.assertTrue(max(a[0], b[0]) < -100)
        start, end = local('SL.MatteShopper')
        for i in range(51):
            u, d = [x+(y-x)*i/50 for x,y in zip(start, end)]
            self.assertGreater(math.dist((u,d),(701,62)), 100)   # high table
            self.assertGreater(math.dist((u,d),(1228,49)), 160)  # cycle
            self.assertTrue(800 < u < 1100 and 135 < d < 220)

    def test_street_walk_ramp_integral(self):
        field=(SRC/'SLField.cpp').read_text()
        self.assertIn('Brake+(Resume*Resume-Brake*Brake)/(2.*Ramp)',field)
        self.assertIn('KeepSide=Age+.46',field)
        self.assertEqual(TOWN.count('Diary.Last().TransitStop=Southbound?0:1'),2)
        self.assertIn('Run->Next==Routine.TransitStop',TOWN)
        for seed in (0.,.043,.294,.51,.87,.999):
            cruise,hold,ramp=27+19*seed,2.9+2.7*(seed*7%1),.58
            period=cruise+hold+2*ramp
            def arc(t):
                cycles,p=divmod(t,period)
                brake=min(ramp,max(0.,p-cruise))
                go=min(ramp,max(0.,p-period+ramp))
                return cycles*(cruise+ramp)+min(p,cruise)+brake+(go*go-brake*brake)/(2*ramp)
            self.assertAlmostEqual(arc(cruise+ramp),arc(period-ramp))
            self.assertAlmostEqual(arc(period*4),4*(cruise+ramp))
            for hz in (15,30,60,144):
                for boundary in (cruise,cruise+ramp,period-ramp,period):
                    for n in range(-6,7):
                        t=boundary+n/hz
                        self.assertTrue(-1.e-8<=arc(t+1./hz)-arc(t)<=1./hz+1.e-8)

    def test_guard_and_queued_counter_window(self):
        self.assertIn('Now<=RiposteOpen',TOWN)
        self.assertIn('R.RecoilLength=FMath::Clamp(123.-Range,0.,16.)',FIGHT)
        self.assertIn('Layers[J].Subject.Get()!=A',FIGHT)
        self.assertIn('InView && ClearSight(W,A,Player,Eyes)',FIGHT)
        for hz in (15,20,24,30,45,60,90,120,144):
            for ms in range(65,301):
                unlock=max(.46-ms*.001,.29)
                first=math.ceil(unlock*hz)/hz
                self.assertLessEqual(first,unlock+.09)
                self.assertTrue(.42<first+math.ceil(.213*hz)/hz<1.08)
        for radius in range(60,131):
            self.assertLess(radius+min(16,max(0,123-radius)),131)

    def test_held_guard_is_directional_single_use_and_bounded(self):
        guard = FIGHT.split("void UpdateGuard(",1)[1].split("void TrySlip(",1)[0]
        self.assertIn("!PC->IsInputKeyDown(EKeys::N)",guard)
        self.assertIn("Player->SetActorRotation(FMath::RInterpConstantTo",guard)
        self.assertIn("if(Player->GetVelocity().SizeSquared2D()<25.*25.)",guard)
        self.assertIn("Player->bMap || Player->bPhone",guard)
        self.assertIn("!Player->GetCharacterMovement()->IsMovingOnGround()",guard)
        self.assertIn("Move==EMove::Brace?1.",TOWN)
        edge = float(re.search(r"Age>([\d.]+) \|\| \(Age>",guard)[1])
        early, late = map(float,re.search(r"GuardAge>=([\d.]+) && GuardAge<=([\d.]+)",FIGHT).groups())
        raise_age = float(re.search(r"if\(Age<=([\d.]+)\)return",guard)[1])
        lower, = numbers(r"Move==EMove::Brace\?([\d.]+):Move==EMove::Slip")
        self.assertEqual(raise_age,late)
        self.assertTrue(0. < edge-late < lower)
        angle = float(re.search(r"-ToPlayer.GetSafeNormal2D\(\)\)>([\d.]+)",FIGHT)[1])
        self.assertIn("Frontal && (Timed || Braced)",FIGHT)
        absorbed=FIGHT.split("if(Braced){",1)[1].split("continue;",1)[0]
        self.assertIn("ReleaseGuard(Player,Now);",absorbed)
        release=FIGHT.split("void ReleaseGuard(",1)[1].split("void UpdateGuard(",1)[0]
        self.assertIn("LowerGuard();",release)
        self.assertIn("EMove::Parry,FVector::ZeroVector,Now-.30,Player",release)
        self.assertNotIn("RiposteOpen=",absorbed)
        self.assertNotIn("TakeBlow(",absorbed)
        self.assertIn("NextParry=FMath::Max(NextParry,Now+",guard)
        def outcome(age, degrees, held):
            if math.cos(math.radians(degrees)) <= angle:
                return 'hit'
            if early <= age <= late:
                return 'parry'
            return 'block' if held and late < age <= edge else 'hit'
        for fps in (15,20,24,30,60,120,144):
            frame = lambda sec: math.ceil(sec*fps)/fps
            self.assertEqual(outcome(0.,0.,True),'hit')
            self.assertEqual(outcome(frame(.14),45.,False),'parry')
            self.assertEqual(outcome(frame(.55),45.,False),'hit')
            self.assertEqual(outcome(frame(.55),45.,True),'block')
            self.assertEqual(outcome(frame(.55),61.,True),'hit')
            self.assertEqual(outcome(frame(.55),180.,True),'hit')
            self.assertEqual(outcome(frame(1.1),0.,True),'hit')

    def test_defence_cooldowns_and_hospital_recovery(self):
        slip = FIGHT.split("void TrySlip(",1)[1].split("void TakeBlow(",1)[0]
        self.assertLess(slip.index('NextParry=Now+'),slip.index('if(Now<NextSlip)return'))
        self.assertEqual(slip.count("if(!OpenSide())"),2)
        self.assertLess(slip.index("if(Chosen)return"),slip.index("Across=-Across"))
        self.assertLess(slip.rindex("if(!OpenSide())"),slip.index("Velocity=Across"))
        self.assertIn("GroundStep(Crowd,Player,Player,A,B,Capsule->GetScaledCapsuleRadius())",slip)
        hit = FIGHT.split("void TakeBlow(",1)[1].split("void Encounter(",1)[0]
        grace = hit.index('if(IncidentState.Victim.Get()==Player && Now<IncidentState.Grace)return;')
        for change in ("LastBlow=", "Player->PlayContactSound(", "Start(Player->GetMesh()", "CounterHit("):
            self.assertLess(grace, hit.index(change))

    def test_neighbourhood_crossing_prediction(self):
        motion = TOWN.split("static double GiveWay(",1)[1].split("static bool WatchBus(",1)[0]
        self.assertIn("Ahead>0.",motion)
        self.assertIn("FMath::Min(Length,Speed*",motion)
        self.assertIn("Sight.AddIgnoredActor(Visitor)",motion)
        self.assertLess(motion.index("!W->LineTraceTestByChannel("),motion.index("S.YieldUntil=Now+"))
        self.assertIn("if(Visitor && (Visitor->IsHidden()",TOWN)
        self.assertIn("if(S.Stride<.12 && Now<S.YieldUntil)Yaw=S.VisitorYaw",TOWN)
        self.assertIn("if(Vehicle.BayIndex!=Routine.KeeperBay)continue;",TOWN)
        self.assertNotIn('FName(Bay.Keeper)',TOWN)
        self.assertIn("Future.Y,0.)*Horizon-Forward",motion)
        self.assertIn("(Gap+Relative*U).SizeSquared2D()<FMath::Square(Clearance)",motion)
        horizon, = numbers(r"Horizon=([\d.]+), RunnerLimit=")
        gap, = numbers(r"Clearance=Now<S.YieldUntil\?[\d.]+:([\d.]+);")
        level, = numbers(r"Gap.Z-90.\)<([\d.]+)")
        def predict(dx,dy,vx=0.,vy=0.,z=0.,remaining=400.):
            # NPC walks along +X. Closest point between the two swept positions.
            vx = vx*horizon-min(remaining,125*horizon)
            vy *= horizon
            t = min(1.,max(0.,-(vx*dx+vy*dy)/max(.001,vx*vx+vy*vy)))
            return dx>0 and abs(z)<level and math.hypot(dx+t*vx,dy+t*vy)<gap
        self.assertTrue(predict(112,0))                 # stationary in a doorway
        self.assertTrue(predict(72,138,0,-415))       # crossing from the left
        self.assertTrue(predict(72,-138,0,415))
        self.assertTrue(predict(185,0,-270,0))        # approaching
        self.assertFalse(predict(72,138,0,415))       # clearing the aisle
        self.assertFalse(predict(135,0,270,0))        # walking away
        self.assertFalse(predict(-12,0))              # behind
        self.assertFalse(predict(46,0,z=215))         # another floor
        self.assertFalse(predict(115,0,remaining=15)) # beyond the route

    def test_crossing_keeps_full_sprint_and_steady_stops(self):
        motion = TOWN.split("static double GiveWay(",1)[1].split("static bool WatchBus(",1)[0]
        horizon, cap = numbers(r"Horizon=([\d.]+), RunnerLimit=([\d.]+)")
        restart, enter = numbers(r"Clearance=Now<S.YieldUntil\?([\d.]+):([\d.]+);")
        check, idle = numbers(r"S.CheckPathAt=Now\+([\d.]+);[\s\S]*?Future.SizeSquared2D\(\)<25.\)S.CheckPathAt=Now\+([\d.]+);")
        hold, = numbers(r"S.YieldUntil=Now\+([\d.]+)")
        self.assertIn("GetClampedToMaxSize2D(RunnerLimit)", motion)
        self.assertIn("Reach=Clearance+(Speed+RunnerLimit)*Horizon", motion)
        self.assertIn("Gap.SizeSquared2D()<FMath::Square(Reach)", motion)
        sprint = float(re.search(r"Move->MaxWalkSpeed = ([\d.]+)f",RUN)[1])
        self.assertGreater(cap, sprint+100/3.6)
        speed = 125.
        def yield_for(gap, velocity, clearance=enter):
            if abs(gap)>=clearance+(speed+cap)*horizon:
                return False
            drift=(velocity-speed)*horizon
            t=min(1.,max(0.,-(gap.conjugate()*drift).real/max(.001,abs(drift)**2)))
            return gap.real>0 and abs(gap+t*drift)<clearance
        # A fast head-on approach from 4.2 m was outside the previous 3.65 m
        # cutoff. Clamping the runner to 560 cm/s also invented a near miss
        # when the runner had already cleared a perpendicular crossing.
        self.assertTrue(yield_for(420,-sprint))
        self.assertFalse(yield_for(420,-560.))
        for side in (-1,1):
            self.assertFalse(yield_for(119+side*180j,-side*sprint*1j))
            self.assertTrue(yield_for(119+side*180j,-side*560j))
            self.assertTrue(yield_for(80+side*290j,-side*sprint*1j))
        self.assertLess(enter, restart)
        self.assertLess(check, idle)
        for hz in (15, 24, 30, 60, 90, 120, 165):
            dt=math.ceil(.014*hz)/hz
            wait=next_check=checks=0
            for i in range(math.ceil(6/dt)):
                now=i*dt
                if now>=next_check:
                    # Small movements at the edge of a shop aisle.
                    side=(enter-1 if i==0 else enter+3+3*math.sin(now*6)) if now<5 else restart+5
                    stopped=now<wait
                    if yield_for(29+side*1j,0.,restart if stopped else enter):
                        wait=now+hold
                    next_check=now+(idle if stopped else check)
                    checks+=1
                if now<5:
                    self.assertLess(now,wait)
                if now>5.3:
                    self.assertGreater(now,wait)
            self.assertLessEqual(checks,math.ceil(6/(math.ceil(check/dt)*dt))+1)

    def test_neighbourhood_wait_has_no_catch_up_jump(self):
        self.assertIn('R.Offset-Routine.Waited',TOWN)
        self.assertIn('Routine.Waited+=Wait',TOWN)
        self.assertIn('const double U=T-Hold-Wait',TOWN)
        self.assertIn('Rate=S.Stride*FMath::Clamp',TOWN)
        self.assertIn('return Elapsed*(1.-.5*(Previous+S.Stride))',TOWN)
        self.assertIn('Stride=1.; YieldUntil=CheckPathAt=-1.;',TOWN)
        decel,accel=numbers(r'YieldUntil\?-Elapsed/([\d.]+):Elapsed/([\d.]+)')
        check,=numbers(r'S.CheckPathAt=Now\+([\d.]+)')
        hold,=numbers(r'S.YieldUntil=Now\+([\d.]+)')
        ahead,=numbers(r"Horizon=([\d.]+), RunnerLimit=")
        width,=numbers(r"Clearance=Now<S.YieldUntil\?[\d.]+:([\d.]+);")
        for hz in (15,20,24,30,45,60,90,120,144):
            dt=math.ceil(.014*hz)/hz
            for speed in (89.,103.,127.,140.):
                until, next_test, stride, lost, previous = -1.,0.,1.,0.,0.
                for k in range(1,math.ceil(6./dt)):
                    t=k*dt
                    if t>=next_test:
                        next_test=t+check
                        if t<4. and 320.-previous<speed*ahead+width:
                            until=t+hold
                    prior=stride
                    stride=min(1.,max(0.,prior+(-dt/decel if t<until else dt/accel)))
                    lost+=dt*(1.-.5*(prior+stride))
                    pos=speed*(t-lost)
                    self.assertTrue(-1.e-6 <= pos-previous <= dt*speed+1.e-6)
                    if 3.35<t<4.:
                        self.assertGreaterEqual(320.-pos,width)
                        self.assertEqual(stride,0.)
                    if t>5.:
                        self.assertEqual(stride,1.)
                        self.assertGreater(lost,.7)
                    previous=pos

    def test_line_19_waiting_routes_clear_the_predicted_step(self):
        bus = (SRC / 'SLBus.inl').read_text()
        boarding = (SRC / 'SLTramRide.inl').read_text()
        ride = (SRC / 'SLRide.inl').read_text()
        road = bus.split('const V Route[]={', 1)[1].split('};', 1)[0]
        points = [tuple(map(float, p.split(','))) for p in re.findall(r'\{([-\d.,]+)\}', road)]
        service = (SRC / 'SLTramService.inl').read_text()
        shifts = re.search(r'BusShifts\[\]=\{([^}]+)\}', service)[1]
        door = float(re.search(r'Door=Frame.TransformPosition\(FVector\(([\d.]+),', boarding)[1])
        reach = max(abs(float(shift)) for shift in shifts.split(','))
        speed = float(re.search(r'const double Limit=.*?\?[\d.]+:([\d.]+);', ride)[1])
        horizon = float(re.search(r'Crosses\(Root-To,Item\.Velocity\*([\d.]+)', ride)[1])
        gap = (float(re.search(r'InitCapsuleSize\(([\d.]+),', RUN)[1]) +
               float(re.search(r'WalkerRadius=([\d.]+)', ride)[1]) +
               float(re.search(r'Gap=FMath::Square\(Radius\+WalkerRadius\+([\d.]+)', ride)[1]))
        anchors = TOWN.split('Anchor=Southbound?', 1)[1].split(';', 1)[0]
        origins = [tuple(map(float, p.split(','))) for p in re.findall(r'FVector\(([-\d.,]+)\)', anchors)]
        self.assertEqual(len(origins), 2)
        tangents = numbers(r'T=FVector\(Southbound\?([\d.]+):([\d.]+),1,0\)')
        offsets = numbers(r'U\+\(Southbound\?([\d.]+):([\d.]+)\)')
        for stop, (cx, cy, _), slope, offset in zip((1, -2), origins, tangents, offsets):
            x, y, _ = points[stop]
            centre = ((x-cx)*slope+y-cy)/math.hypot(1, slope) - offset + door
            self.assertAlmostEqual(centre, 91.5, delta=.5)
            for a, b in platform_jobs():
                # A and B bound the entire walk. Even a maximal projected
                # velocity toward the door must miss both oblique landings.
                # Reserve 1 cm for pitch and bus / shelter tangent differences.
                separation = max(min(a[0], b[0])-centre, centre-max(a[0], b[0]))
                self.assertGreater(separation-reach-1, gap+speed*horizon)
                # A player can still walk along D=-400 beside these jobs.
                drift = speed*horizon*abs(a[1]-b[1])/math.dist(a, b)
                self.assertGreater(-400-max(a[1], b[1])-drift, gap)

    def test_line_19_shelter_furniture_and_reading_positions(self):
        # Actual shelter and sales blocks below head height, in the same
        # frame as the two walks. Include the extra board at Sulgenau.
        street = (SRC / 'SLBernStreet.h').read_text()
        shelter = street.split('void MonbijouStop(', 1)[1].split('const V Post=', 1)[0]
        machine = street.split('void TicketMachine(', 1)[1].split('if(!FApp::CanEverRender()', 1)[0]
        base = float(re.search(r'A=Ground\(U,([-\d.]+)\)', shelter)[1])
        terminal = tuple(map(float, re.search(r'Sales=Ground\(U\+([\d.]+),([-\d.]+)\)', shelter).groups()))
        seats = re.search(r'for\(double X:\{([^}]+)\}\)\{\s+const double H=X\*Grade;', shelter)[1]
        boxes = []
        for body, (ox, oy) in ((shelter, (0, base)), (machine, terminal)):
            for block in re.findall(r'Block\(([^)]+)\)', body):
                x, y, z, sx, sy, sz = block.split(',')
                if z.isnumeric() and float(z)-float(sz) > 200:
                    continue
                for u in seats.split(',') if x == 'X' else [x]:
                    boxes.append((ox+float(u), oy+float(y), float(sx), float(sy)))
        self.assertEqual(len(boxes), 8)
        targets = re.findall(r'ReadingPoint=Stop\((-?[\d.]+),(-?[\d.]+)\)', TOWN)
        self.assertEqual(len(targets), 2)
        for (a, b), (x, y) in zip(platform_jobs(), targets):
            for i in range(101):
                u, d = (v+(w-v)*i/100 for v, w in zip(a, b))
                for cx, cy, sx, sy in boxes:
                    self.assertGreater(math.hypot(max(0,abs(u-cx)-sx), max(0,abs(d-cy)-sy)), 40)
                if i >= 90:  # up to 9.5% short of the mark
                    self.assertLess(float(y), d)
                    self.assertTrue(55 < math.dist((u, d), (float(x), float(y))) < 105)
        self.assertIn('if(Back)Yaw=(Routine.ReadingPoint-Feet).Rotation().Yaw', TOWN)

    def test_line_19_gaze_requires_a_visible_bus_and_time_to_turn(self):
        gaze = TOWN.split('static bool WatchBus(', 1)[1].split('void Plan(', 1)[0]
        for token in ('Run->Bus', 'Run->Here!=Routine.TransitStop', 'Run->Next==Routine.TransitStop',
                      'Run->MetresTo(Routine.TransitStop)<18', 'Coach->IsHidden()', 'Now>=S.TraceAt',
                      'S.GlanceUntil=-1.', 'Sight.AddIgnoredActor(Coach)', '(Door-Eyes)|',
                      '!W->LineTraceTestByChannel(Eyes,Door,ECC_Visibility,Sight)',
                      'if(Now>=S.GlanceUntil)return false', 'Yaw=(Door-Feet).Rotation().Yaw'):
            self.assertIn(token, gaze)
        self.assertIn('if(AtPlatform && Rest>TurnTime)', TOWN)
        self.assertIn('else WatchingBus=WatchBus(', TOWN)
        self.assertIn('DoGesture=!WatchingBus', TOWN)
        self.assertIn('if(Rest<=TurnTime) Yaw=(To-From).Rotation().Yaw', TOWN)
        turn, = numbers(r'TurnTime=AtPlatform\?([\d.]+):')
        rate, = numbers(r'RInterpConstantTo\(A->GetActorRotation\(\),Facing,float\(Dt\),([\d.]+)f')
        self.assertGreaterEqual((turn-1/15)*rate, 180.)

    def test_street_parry_impulse_and_followup(self):
        self.assertIn('Move==EMove::Parry', TOWN)
        self.assertIn('EKeys::N', FIGHT)
        low, high = map(float, re.search(r'GuardAge>=([\d.]+) && GuardAge<=([\d.]+)', FIGHT).groups())
        self.assertIn('Mate->Mode==EResponse::Pursue', FIGHT)
        self.assertIn('if(!GroundStep(Crowd,A,Player,At,Target))', FIGHT)
        self.assertIn('Impact=ChainUntil=SwingEnd=ParryAt=-1.', FIGHT)
        speed, = numbers(r'Player->GetVelocity\(\).Size2D\(\)>([\d.]+)')
        self.assertLess(345., speed)
        self.assertLess(speed, 828.)
        self.assertIn('Source->ContactPose(3,0.,Lead,Probe)', TOWN)
        self.assertIn('ComboStep==2', TOWN)
        self.assertIn('Id=FSLContactLibrary::MotionCount+(Variant+J)%3', RUN)
        self.assertIn('MotionCount=5;', RUN)
        for fps in (15, 24, 30, 60, 90, 144):
            for beat in (.33, .38):
                age = (math.ceil(beat*fps)-math.ceil(.18*fps))/fps
                self.assertTrue(low <= age <= high)
            for window in numbers(r"Next=Now\+\(Hand\?([\d.]+):([\d.]+)\)"):
                self.assertLessEqual(math.ceil(window*fps)/fps, window+.09)
            done = 0.
            for frame in range(1, math.ceil(.19*fps)+1):
                u = min(1., frame/fps/.19)
                goal = 24.*u*(2.-u)
                self.assertTrue(done <= goal <= 24.)
                while goal-done > .001:
                    done += min(8.,goal-done)
            self.assertAlmostEqual(done,24.,delta=.0011)

    def test_pedestrian_wait_and_pass(self):
        city = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        flow = city.split('struct FFootCourtesy', 1)[1].split('void Residents(', 1)[0]
        for token in ('FTownAction::GroundStep(', 'Free(Last,Centre)', 'Free(Centre,Ahead)',
                      'Free(Last,Side)', 'Free(Side,Pass)', 'Delay+=Pace*Dt', 'Travel.Size2D()'):
            self.assertIn(token, flow)
        self.assertIn('Journey=Age-Courtesy.Delay', city)
        self.assertIn('Courtesy.Guide(', city)
        for fps in (15, 30, 60, 120):
            delay = 0.
            for k in range(1, 3*fps+1):
                delay += 1./fps
                self.assertAlmostEqual(k/fps-delay, 0.)
            self.assertAlmostEqual((3.+1./fps-delay)*142.,142./fps)

    def test_knockdown_samples_a_bounded_window_of_the_session(self):
        self.assertIn("Duration>(Knock?30.:5.)", RUN)
        self.assertIn("Take.Start+Index/Take.Hz", RUN)
        self.assertIn("Take.ProbeIndex<=End)return false", RUN)
        self.assertIn("Take.LastHip-Height>Take.FastestDrop",RUN)
        self.assertIn("TakeId=4;", TOWN)
        duration=25.
        width=float(re.search(r'Span=Knock\?FMath::Min\(([\d.]+),Duration\)', RUN)[1])
        self.assertLessEqual(math.ceil(width*30)+1,39)
        for index in range(251):
            peak=index*.1
            begin=max(0,min(duration-width,peak-.69))
            self.assertLessEqual(begin,peak)
            self.assertLessEqual(peak,begin+width)
            self.assertLessEqual(begin+width,duration)

    def test_contact_cook_contract(self):
        clips = RUN.split("void ASLRunner::RequestContactClips()", 1)[1].split("bool ASLRunner::ContactPose", 1)[0]
        paths = re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"', clips)
        expected = ["H2H_PunchCombo01", "H2H_PunchCombo02", "Paired_PushShove_Vic", "H2H_PunchCombo03",
                    "am_Ready_Fight_01_Knockdown_A", "foley_punch_01", "foley_punch_02", "foley_punch_03"]
        self.assertEqual([p.rsplit(".", 1)[1] for p in paths], expected)
        for path in paths:
            package, asset = path.split(".")
            self.assertEqual(package.rsplit("/", 1)[1], asset)
            self.assertEqual(CONFIG.count("+Map=" + package), 1, package)
        for token in ("GetNetMode()!=NM_Standalone", "RequestAsyncLoad", "CreateWeakLambda"):
            self.assertIn(token, clips)
        for token in ("TryLoad(", "LoadObject<", "WaitUntilComplete(", "LoadSynchronous("):
            self.assertNotIn(token, clips)
        for token in ("Sequence->GetBoneTransform(", "Take.Peak=Index", "Strip.Peak+Seconds*Strip.Hz",
                      "if(!Strip.Ready)return false", "ContactAssets[Take]=nullptr"):
            self.assertIn(token, RUN)


if __name__ == "__main__":
    unittest.main()
