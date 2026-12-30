"""Run python3 -B Tests/bus_test.py to verify the two-stop shuttle geometry."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
BUS = (SRC / "SLBus.inl").read_text(encoding="utf-8")
GRID = (SRC / "BernPreview.h").read_text(encoding="utf-8")
SERVICE = (SRC / "SLTramService.inl").read_text(encoding="utf-8")


def points(source, key):
    section = source.split(key, 1)[1].split("};", 1)[0]
    return [tuple(map(float, row)) for row in
            re.findall(r"\{(-?\d+),(-?\d+),(-?[\d.]+)\}", section)]


PATH = points(BUS, "const V Route[]={")
AXIS = points(GRID, "MonbijouTram[]={")
LENGTH = sum(math.dist(a[:2], b[:2]) for a, b in zip(PATH[1:-2], PATH[2:-1]))
SHIFTS, OFFSETS = [tuple(map(float,re.search(key+r'\[\]=\{([^}]+)\}', SERVICE)[1].split(',')))
                   for key in ('BusShifts','BusOffsets')]


class Bus(unittest.TestCase):
    def test_lane_and_grade(self):
        self.assertTrue(42480 < LENGTH < 42520)
        # Both bogies and the boarding tangent stay on the survey at each end.
        for a, b in ((PATH[0], PATH[1]), (PATH[-1], PATH[-2])):
            self.assertGreater(math.dist(a[:2], b[:2]), 600)
        for a, b in zip(PATH, PATH[1:]):
            self.assertGreater(a[1], b[1])
            self.assertLess(abs(b[2]-a[2])/math.dist(a[:2], b[:2]), .075)
            for i in range(16):
                x, y = [l+(r-l)*i/16 for l, r in zip(a, b)][:2]
                p, q = next((p, q) for p, q in zip(AXIS, AXIS[1:]) if p[1] <= y <= q[1])
                k = (q[0]-p[0])/(q[1]-p[1])
                east = (x-p[0]-k*(y-p[1]))/math.hypot(1, k)
                self.assertAlmostEqual(east, 195., delta=1.)
                self.assertLess(east+124, 334)  # painted platform kerb
        self.assertIn("D-334.", BUS)
        self.assertIn("D+334.", BUS)

    def test_door_aprons(self):
        # Existing MonbijouStop frames, also used by the ticket buyer paths.
        crowd=(SRC/'SLTownLife.inl').read_text()
        waiting=[float(v) for v in re.findall(r'Job\(TEXT\("SL\.(?:TicketBuyer|Timetable)"\),Stop\((-?[\d.]+),',crowd)]
        self.assertEqual(len(waiting),2)
        stops = [(PATH[1], -116227, 109000, .178, 2996., .046, 1000),
                 (PATH[-2], -121620.9, 67850, .122, 2056., -.005, 0)]
        for (x, y, z), x0, y0, k, base, rise, offset in stops:
            unit = math.hypot(k, 1)
            along = ((x-x0)*k+y-y0)/unit-offset
            east = (x-x0-(y-y0)*k)/unit
            self.assertAlmostEqual(along+63.5, 91.5, delta=1.)
            self.assertAlmostEqual(east, 195., delta=1.)
            self.assertAlmostEqual(z, base+(y-y0)*rise, delta=.2)
            # 35 cm capsule on first exit, between 334 cm kerb and 544 cm bench.
            landing = east+240.
            self.assertTrue(334.+35. < landing < 544.-35.)
            self.assertGreater(min(abs(along+63.5-u) for u in waiting), 130.)
        for token in ("Gate.TramLeaf(K,-1.)", "Service->Leaf[K]=Leaf",
                      "TramLines(W).Run[2]=Service", "Service->Bus=true",
                      "Service->Step(D,Wait,Direction,false,Dt)", "Line.Boards[K]",
                      "Oxblood,X-23,X+23,81,21,83,89", "-184.,-94.,184.",
                      "Signs.Towards(*Service,Direction>0.?1:0)"):
            self.assertIn(token, BUS)

    def test_board_from_the_actual_front_of_the_door(self):
        ride = (SRC/'SLTramRide.inl').read_text(encoding='utf-8')
        traffic = (SRC/'SLRide.inl').read_text(encoding='utf-8')
        x, y, _ = PATH[1]
        nx, ny, _ = PATH[0]
        axis = math.hypot(nx-x, ny-y)
        u, v = (nx-x)/axis, (ny-y)/axis
        # Regression at Wander. The old >202 cm gate rejected a character
        # standing flush with the stopped vehicle (124 cm hull + 35 cm radius).
        dx, dy = -115690.04-x, 109997.15-y
        across, along = dx*v-dy*u, dx*u+dy*v-63.5
        self.assertAlmostEqual(across, 159., delta=.1)
        self.assertLess(abs(along), 16.)
        body, pad = map(float, re.search(
            r'HullEdge=([\d.]+)\+P->GetCapsuleComponent\(\)->GetScaledCapsuleRadius\(\)-([\d.]+)',ride).groups())
        near = body+35.-pad
        far, radius = map(float, re.search(
            r'Across>=HullEdge && Across<=([\d.]+) && Distance<=([\d.]+)', ride).groups())
        def eligible(side, offset):
            return near <= side <= far and math.hypot(side-265., offset) <= radius
        self.assertTrue(eligible(across, along))
        for side in (240.,292.,364.,435.):
            self.assertTrue(eligible(side,0.))
        for side, offset in ((-265.,0.), (124.,0.), (265.,538.), (610.,0.)):
            self.assertFalse(eligible(side,offset))
        self.assertIn('DoorCrossing(Fleet,Foot,Ground,Radius,Half,Car)',ride)
        self.assertIn('if(OpenVehicle && T.Unit.Get()==OpenVehicle)continue;',traffic)
        self.assertIn('if(PedestrianCrossing(S,From,To,Radius,Half))return true;',traffic)
        self.assertIn('if(Rank>=Best)continue;',ride)
        self.assertIn('if(!Car || !Run->AtDoor())return false;',ride)
        self.assertIn('P->BeginCabinRide()',ride)
        self.assertIn('PlaySeat(60,false)',ride)
        self.assertIn('PlaySeat(61,false)',ride)
        self.assertNotIn('LoadObject<UAnimSequence>',ride)

    def test_door_threshold_and_short_approach(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        traffic=(SRC/'SLRide.inl').read_text()
        radius=float(re.search(r'InitCapsuleSize\(([\d.]+),',(SRC/'SLRunner.cpp').read_text())[1])
        gap=radius+float(re.search(r'WalkerRadius=([\d.]+)',traffic)[1])+float(
            re.search(r'Radius\+WalkerRadius\+([\d.]+)',traffic)[1])
        door=radius+float(re.search(r'Side\*\(([\d.]+)\+Radius\)',ride)[1])
        limit=float(re.search(r'Boarding && FVector::DistSquared2D\(Here,Door\)<=FMath::Square\(([\d.]+)\) && TryStep\(Door\)',ride)[1])
        self.assertLess(ride.index('PedestrianCrossing(Fleet,Door,Door,Radius,Half)'),ride.index('auto TryStep='))
        step=ride.split('auto TryStep=',1)[1].split('TryStep(Door)',1)[0]
        for check in ('Floor(W,Test','OverlapBlockingTestByChannel','SweepSingleByChannel(Hit,Here,Point',
                      'DoorCrossing(Fleet,Ground,Door,Radius,Half)','DoorCrossing(Fleet,Door,Ground,Radius,Half)',
                      'DoorCrossing(Fleet,Foot,Ground,Radius,Half,Car)'):
            self.assertIn(check,step)
        # A walker centred at the threshold would be missed by the escape
        # exception on every long exit. Every route shares that start.
        steps=[(ds,d-door) for ds in SHIFTS for d in OFFSETS]
        self.assertTrue(any(math.hypot(*p)>gap for p in steps))
        # Three stationary walkers block every candidate on the outer apron.
        # The direct 31 cm step from the hull to the door stays clear.
        walkers=[(x,295.-door) for x in (-76.,0.,76.)]
        def blocked(a,b):
            dx,dy=b[0]-a[0],b[1]-a[1]
            for x,y in walkers:
                t=min(1.,max(0.,((x-a[0])*dx+(y-a[1])*dy)/max(.0001,dx*dx+dy*dy)))
                if math.hypot(x-a[0]-dx*t,y-a[1]-dy*t)<gap:
                    return True
            return False
        here=(0.,124.+radius-door)
        self.assertLessEqual(math.hypot(*here),limit)
        self.assertTrue(all(blocked((0.,0.),step) for step in steps))
        self.assertFalse(blocked(here,(0.,0.)))
        walkers[:]=[(0.,0.)]
        self.assertTrue(blocked(here,(0.,0.)))
        self.assertTrue(all(blocked((0.,0.),step) for step in steps))

    def test_input_diagnostics_and_cancellation(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        self.assertEqual(ride.count('SL_BOARD input '),1)
        self.assertLess(ride.index('SL_BOARD input '),ride.index('Use=(Use!=Pending)'))
        self.assertIn('SL_BOARD blocked line=%d stop=%d reason=%s',ride)
        self.assertIn('WalkerBlocked?TEXT("npc")',ride)
        self.assertIn('Zum Einsteigen Karte schliessen',ride)
        self.assertIn('Zum Einsteigen Handy schliessen',ride)
        self.assertIn('Action=J.Queue==Ticket?TEXT("Vorgemerkt · T  Abbrechen")',ride)
        field=(SRC/'SLField.cpp').read_text()
        for bypass in ('if(!Player || Player->bJoinAddress){','if(SLLanes::RecoverAtHospital(Player,PC,World)){'):
            self.assertIn('Tram::CancelWaiting(World)',field.split(bypass,1)[1].split('return;',1)[0])
        cancel=ride.split('void CancelWaiting(',1)[1].split('void Leave(',1)[0]
        self.assertLess(cancel.index('Line->BoardingBlocked=false'),cancel.index('Trip=FJourney()'))
        reset=ride.index('Line->BoardingBlocked=false',ride.index('if(!J.Run){'))
        self.assertLess(reset,ride.index('if(P->bMap'))
        self.assertLess(reset,ride.index('if(!Close)'))
        self.assertLess(ride.index('if(Open && J.Queue==Ticket)'),ride.index('Choice->BoardingBlocked=J.BoardingBlocked'))
        self.assertLess(ride.index('if(Enter(J,W,P,PC,Choice'),ride.index('Choice->BoardingBlocked=J.BoardingBlocked'))

    def test_curb_input_cancels_before_and_on_landing(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        air=ride.split('if(!P->GetCharacterMovement()->IsMovingOnGround()){',1)[1].split('Use=(Use!=Pending);',1)[0]
        cancel=air.split('if(Use && (Pending || Previous!=INDEX_NONE)){',1)[1].split('}',1)[0]
        self.assertIn('J.LandingPawn.Reset(); J.BufferedUntil=-1.;',cancel)
        self.assertIn('return false;',cancel)
        self.assertLess(air.index(cancel),air.index('J.LandingPawn=P;'))
        hold=float(re.search(r'J.LandingPawn=P;J.BufferedUntil=Clock\+([\d.]+)',air)[1])
        # At a clear, open door every odd number of presses should board.
        # A queued passenger must also be able to cancel during the drop.
        for queued in (False,True):
            for fps in (15,30,60,120):
                for presses in range(8):
                    prior=queued
                    deadline=-1.
                    for frame in range(2):
                        if presses & (1<<frame):
                            if prior or frame/fps<=deadline:
                                prior,deadline=False,-1.
                            else:
                                deadline=frame/fps+hold
                    landing=bool(presses & 4)!=(2/fps<=deadline)
                    self.assertEqual(prior!=landing,queued ^ (bin(presses).count('1')%2==1))
        self.assertLess(hold,.5)

    def test_stop_frame_cache_keeps_selection_live(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        layout=SERVICE.split('void PreparePlatforms()',1)[1].split('int NextStop(',1)[0]
        update=ride.split('bool Update(',1)[1]
        self.assertIn('Platforms.Reset();',layout)
        self.assertIn('Stop<=End()',layout)
        self.assertIn('Path->At(D-Axle)-Path->At(D+Axle)',layout)
        self.assertIn('Bus?334.:269.',layout)
        self.assertIn('V(-Along.Y,Along.X,0.)*Side()',layout)
        self.assertIn('Base+Along*63.5+Out*265.',layout)
        self.assertLess(update.index('!Line->Car.IsValid()'),update.index('Line->Platforms[Stop]'))
        self.assertNotIn('Path->At(',update)
        for dynamic in ('Here-Frame.Base','Delta|Frame.Out','Dist2D(Here,Pad)',
                        'Previous==Ticket','Choice->Here==StopId && Choice->AtDoor()'):
            self.assertIn(dynamic,update)

    def test_all_stops_ready_before_service_is_visible_on_map(self):
        street=(SRC/'SLBernStreet.h').read_text()
        field=(SRC/'SLField.cpp').read_text()
        for code,route,assign in ((BUS,'Service->Path=&MonbijouBusPath()','Run[2]=Service'),
                                  (street,'Service->South=South','Run[Train?3:South?1:0]=Service')):
            self.assertLess(code.index(route),code.index('Service->PreparePlatforms()'))
            self.assertLess(code.index('Service->PreparePlatforms()'),code.index(assign))
        self.assertIn('int End() const {return South?4:1;}',SERVICE)
        self.assertIn('Service->Platforms[Stop]',street)
        dest=field.split('FStop Destination(',1)[1].split('bool Go(',1)[0]
        self.assertNotIn('Path->At(',dest)
        self.assertIn('Service->Platforms[Stop]',dest)
        self.assertIn('const int Stop=Row<5?Row:Row-5;',dest)
        for shared in (3,9):
            for row in range(7):
                line=19 if row>=5 else shared if row<2 else 3
                stop=row if row<5 else row-5
                self.assertIn(stop,range(5 if line==3 else 2))

    def test_walker_bounds_cover_the_sweeps_and_landing(self):
        source=(SRC/'SLRide.inl').read_text()
        probe=source.split('bool PedestrianCrossing(',1)[1].split('\n}',1)[0]
        speed=float(re.search(r'const double Limit=.*?\?([\d.]+):',source)[1])
        travel,hold=map(float,re.findall(r'Item.Velocity\*([\d.]+)',probe))
        max_speed,horizon=map(float,re.search(r'Margin=([\d.]+)\*([\d.]+)\+\(Radius\+WalkerRadius\+5\.\)',probe).groups())
        self.assertGreaterEqual(max_speed*horizon,speed*max(travel,hold))
        self.assertIn('Root.X<X0 || Root.X>X1 || Root.Y<Y0 || Root.Y>Y1',probe)
        self.assertLess(probe.index('Root.X<X0'),probe.index('auto Crosses='))
        radius=float(re.search(r'InitCapsuleSize\(([\d.]+),',(SRC/'SLRunner.cpp').read_text())[1])
        gap=radius+float(re.search(r'WalkerRadius=([\d.]+)',source)[1])+float(
            re.search(r'Radius\+WalkerRadius\+([\d.]+)',probe)[1])
        margin=max_speed*horizon+gap
        # Work backwards from contacts just inside the collision radius,
        # including a full-speed approach at the last instant of the hold.
        for dx,dy in ((0.,0.),(-76.,102.),(76.,-102.),(415.,-75.)):
            for t in (0.,.5,1.):
                for x,y,elapsed in ((dx*t,dy*t,t*travel),(dx,dy,t*hold)):
                    for i in range(16):
                        angle=math.pi*i/8.
                        reach=speed*elapsed+gap-.0001
                        for origin,delta in ((x+reach*math.cos(angle),dx),(y+reach*math.sin(angle),dy)):
                            self.assertLessEqual(min(0.,delta)-margin,origin)
                            self.assertGreaterEqual(max(0.,delta)+margin,origin)

    def test_retry_before_doors_close(self):
        ride = (SRC/'SLTramRide.inl').read_text(encoding='utf-8')
        interval, = map(float, re.search(r'J.NextProbe=W->GetTimeSeconds\(\)\+([\d.]+);',ride).groups())
        self.assertIn('if(Queued!=Use)',ride)
        self.assertIn('if(Open && J.Queue==Ticket)',ride)
        self.assertLess(ride.index('J.Queue=Ticket;'),ride.index('Enter(J,W,P,PC,Choice'))
        for fps in (15, 30, 60, 90, 144):
            for cancel in (True,False):
                queued, retry, probes, entered = False, 0., 0, False
                for k in range(6*fps):
                    t = k/fps
                    use = (k==0 or (cancel and k==fps))
                    queued = queued != use
                    if queued and .57<t<5.15 and t>=retry:
                        probes += 1
                        if t>=1.6:
                            entered=True
                            break
                        retry=t+interval
                self.assertEqual(entered, not cancel)
                self.assertLessEqual(probes, 7)

    def test_stop_request_and_bounded_door_hold(self):
        service=(SRC/'SLTramService.inl').read_text()
        ride=(SRC/'SLTramRide.inl').read_text()
        for line in (BUS,(SRC/'SLBernStreet.h').read_text()):
            self.assertIn('Service->TickDwell(Wait,Dt)',line)
            self.assertIn('Wait>0. || Service->Open>.001',line)
        self.assertIn('J.Request && J.ExitStop!=Target',ride)
        self.assertIn('Run.AtDoor() && J.ExitStop==Run.Here',ride)
        self.assertIn('(BoardingBlocked || (ExitBlocked && Requested)) && AtDoor()',service)
        self.assertIn('if(Here==INDEX_NONE){ExtraDwell=0.;ExitBlocked=BoardingBlocked=false;}',service)
        cut,limit=map(float,re.search(r'Left<=([\d.]+) && ExtraDwell<([\d.]+)',service).groups())
        self.assertEqual(limit,3.)
        for fps in (10,15,24,30,60,90,144):
            dt=1./fps
            for dwell in (6.,9.,12.):
                for clears in (0.,dwell+1.,float('inf')):
                    remaining,extra,door,retry=dwell,0.,0.,0.
                    exited=False
                    for frame in range(int((dwell+5)*fps)):
                        now=frame*dt
                        door=max(0.,min(1.,door+(1. if remaining>.8 else -1.)*dt*1.7))
                        if remaining<=0. and door<=.001:
                            break
                        ready=remaining>.85 and door>.96
                        if ready and not exited and now>=retry:
                            exited=now>=clears
                            retry=now+.22
                        delay=min(dt,limit-extra) if ready and not exited and remaining<=cut else 0.
                        extra+=delay
                        remaining=max(0.,remaining-(dt-delay))
                    self.assertLessEqual(door,.001)
                    self.assertLessEqual(abs(now-dwell-extra),dt+.0001)
                    self.assertEqual(exited,math.isfinite(clears))
                    if clears==0.:self.assertEqual(extra,0.)
                    elif exited:self.assertTrue(0.<extra<limit)
                    else:self.assertAlmostEqual(extra,limit)

    def test_late_boarding_shares_the_stop_budget(self):
        service=(SRC/'SLTramService.inl').read_text()
        ride=(SRC/'SLTramRide.inl').read_text()
        cut,limit=map(float,re.search(r'Left<=([\d.]+) && ExtraDwell<([\d.]+)',service).groups())
        delay=float(re.search(r'J.NextProbe=W->GetTimeSeconds\(\)\+([\d.]+);',ride)[1])
        close=float(re.search(r'Wait>([\d.]+) && Open>',service)[1])
        self.assertEqual(service.count('ExtraDwell+='),1)
        for fps in (10,15,30,60,144):
            for cancel in (False,True):
                remaining,extra,retry=12.,0.,0.
                queued,blocked,entered=True,False,False
                for i in range(17*fps):
                    now=i/fps
                    if remaining<=close:
                        break
                    if cancel and now>=11.:
                        queued=False
                    if queued and now>=retry:
                        blocked=now<12.3
                        retry=now+delay
                        if not blocked:
                            queued,entered=False,True
                    # Try to exit immediately after boarding. The very same
                    # stop already spent part of its allowance on boarding.
                    held=(queued and blocked) or entered
                    hold=min(1/fps,limit-extra) if held and remaining<=cut else 0.
                    extra+=hold
                    remaining-=1/fps-hold
                self.assertEqual(entered,not cancel)
                self.assertAlmostEqual(now,12.+extra-close,delta=1/fps+.0001)
                if cancel:self.assertTrue(0.<extra<.5)
                else:self.assertAlmostEqual(extra,limit)

    def test_blocked_entry_expires_with_one_visit_to_the_platform(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        cutoff=float(re.search(r'Choice->Here==StopId && Choice->Wait>([\d.]+)',ride)[1])
        self.assertEqual(cutoff,float(re.search(r'Wait>([\d.]+) && Open>',SERVICE)[1]))
        clear=ride.index('J.Queue=INDEX_NONE; J.Waiting.Reset();')
        expire=ride.index('if(Queued && J.WaitingAtStop && !Serving)')
        toggle=ride.index('else if(Queued!=Use)')
        retry=ride.index('if(Open && J.Queue==Ticket)')
        self.assertTrue(clear<expire<toggle<retry)
        self.assertIn('Use=false;',ride[expire:toggle])
        self.assertIn('reason=missed',ride[expire:toggle])
        self.assertIn('J.WaitingAtStop=J.Queue==Ticket && Serving;',ride[toggle:retry])
        self.assertIn('J.NextProbe=0.;J.BoardingBlocked=false;',ride[toggle:retry])
        # Follow a single platform at both ends. An intermediate stop of the
        # same line must not expire the ticket before the bus reaches us.
        for stop in (0,1):
            for press_at_cutoff in (True,False):
                for renew in (True,False):
                    queued=seen=False
                    def step(here, wait, opened=False, blocked=False, use=False):
                        nonlocal queued,seen
                        serving=here==stop and wait>cutoff
                        missed=queued and seen and not serving
                        queued=(queued!=use) and not missed
                        seen=queued and serving
                        return queued and seen and opened and not blocked
                    self.assertFalse(step(None,0.,use=True))
                    self.assertFalse(step(1-stop,9.,opened=True))
                    self.assertTrue(queued)
                    self.assertFalse(step(stop,12.))
                    self.assertTrue(seen)
                    for wait in (11.,1.35,1.35,1.35,cutoff+.01):
                        self.assertFalse(step(stop,wait,opened=True,blocked=True))
                        self.assertTrue(queued)
                    self.assertFalse(step(stop,cutoff,use=press_at_cutoff))
                    self.assertFalse(queued)
                    self.assertFalse(step(stop,cutoff-.1,use=renew))
                    self.assertFalse(step(None,0.))
                    self.assertFalse(step(1-stop,8.,opened=True))
                    self.assertEqual(step(stop,11.,opened=True),renew)

    def test_waiting_and_boarding_notices(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        enter=ride.split('bool Enter(',1)[1].split('bool Update(',1)[0]
        self.assertLess(enter.index('PC->SetViewTarget(Eye)'),enter.index('Eingestiegen'))
        self.assertIn('P->ClientNotice(',enter)
        self.assertIn('Einstieg verpasst',ride)
        lost=ride.index('if(!Close && Previous!=INDEX_NONE && !Use)')
        self.assertLess(ride.index('if(Rank>=Best)'),lost)
        self.assertIn('Einstiegsbereich verlassen',ride[lost:ride.index('if(!Choice){')])
        self.assertIn('Durchgang belegt  ·  Einstieg vorgemerkt',ride)
        self.assertIn('T  Nächste Fahrt',ride)
        self.assertIn('Ausstieg vorgemerkt  ·  T  Abbrechen',ride)
        self.assertIn('Tür schliesst',ride.split('const int Target=Here?Run.Here:Run.Next;',1)[1])

    def test_exit_request_cancel_before_open_and_on_departure(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        exit_code=ride.split('if(J.Request && J.ExitStop!=Target){',1)[1].split('if(J.Request && Run.AtDoor()',1)[0]
        self.assertIn('}else if(Use && Now>=J.UseAfter){',exit_code)
        self.assertIn('J.Request=!J.Request;',exit_code)
        self.assertIn('J.ExitStop=J.Request?Target:INDEX_NONE;',exit_code)
        self.assertIn('Run.Requested=J.Request; Run.ExitBlocked=false;',exit_code)
        self.assertIn('SL_BOARD exit_missed line=%d stop=%d',exit_code)
        for stop in (0,1):
            request=stop
            def step(target,use):
                nonlocal request
                if request is not None and request!=target:
                    request=None
                elif use:
                    request=target if request is None else None
            step(stop,True)  # cancel while doors are opening
            self.assertIsNone(request)
            step(stop,True)  # retry while a pedestrian blocks the door
            self.assertEqual(request,stop)
            step(1-stop,True)  # cancellation lands on the exact cutoff frame
            self.assertIsNone(request)
            step(1-stop,False)
            self.assertIsNone(request)
            step(1-stop,True)  # explicit new request
            self.assertEqual(request,1-stop)

    def test_window_and_seat_do_not_choose_the_side_of_the_exit(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        self.assertIn('J.Window*=-1.',ride)
        self.assertIn('P->GetMesh()->SetRelativeTransform(J.MeshHome)',ride)
        exit_code=ride.split('if(Platform(W,P,Run,Landing)){',1)[1].split('return true;',1)[0]
        self.assertNotIn('J.Window',exit_code)
        self.assertIn('J.Facing=(Car->GetActorRightVector()*Run.Side()).Rotation()',exit_code)
        self.assertIn('Leave(J,PC,Landing)',exit_code)
        # A window change selects the opposite cushion at the same row,
        # without changing which side of the vehicle opens onto the kerb.
        self.assertIn('return South || Bus?-1.:1.',SERVICE)
        side,height=map(float,re.search(r'FVector Anchor\(J.SeatX,([\d.]+)\*SeatSide\(J\),([\d.]+)\)',ride).groups())
        centres=tuple(map(float,re.search(r'for\(double X:\{(-184\.[^}]+)\}',BUS)[1].split(',')))
        self.assertIn('J.SeatX=FreeSeat(J)',ride)
        self.assertEqual(centres,(-184.,-94.,184.))
        self.assertIn('Strip(Oxblood,X-23,X+23,81,21,83,89)',BUS)
        self.assertEqual(side,81.)
        self.assertEqual(height-89,12.)
        self.assertIn('Cabin.TransformPosition(Anchor)',ride)

    def test_missed_stop_never_moves_to_the_next_one(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        cutoff=float(re.search(r'Run.Here!=INDEX_NONE && Run.Wait>([\d.]+)',ride)[1])
        self.assertEqual(cutoff,float(re.search(r'Wait>([\d.]+) && Open>',SERVICE)[1]))
        self.assertIn('const int Target=Here?Run.Here:Run.Next;',ride)
        expire=ride.split('if(J.Request && J.ExitStop!=Target){',1)[1].split('}',1)[0]
        self.assertIn('J.Request=Run.Requested=Run.ExitBlocked=false;',expire)
        self.assertIn('J.ExitStop=INDEX_NONE;',expire)
        for origin in (0,1):
            stop=1-origin
            for press_again in (False,True):
                wanted=stop
                # Incoming, opening, obstructed, closing, return trip, open at origin.
                for here,nxt,wait,open_door in ((None,stop,0,False),(stop,origin,12,False),
                        (stop,origin,cutoff+.01,True),(stop,origin,cutoff,False),
                        (None,origin,0,False),(origin,stop,10,True)):
                    target=here if here is not None and wait>cutoff else nxt
                    if wanted!=target:
                        wanted=None
                    if here==stop and wait>cutoff:
                        self.assertEqual(wanted,stop)
                    if here is None and nxt==origin:
                        self.assertIsNone(wanted)
                        if press_again:
                            wanted=target
                    if here==origin:
                        self.assertEqual(open_door and wanted==here,press_again)

    def test_oblique_exits_and_unobstructed_furniture(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        self.assertIn('for(double Shift:FTramRun::BusShifts)for(double Offset:FTramRun::BusOffsets)',ride)
        self.assertIn('Platform(W,P,Run,Landing)',ride)
        self.assertIn('const double Side=Run.Side()',ride)
        self.assertEqual(SHIFTS,(0.,-76.,76.))
        self.assertEqual(OFFSETS,(240.,292.))
        self.assertIn('DoorCrossing(Fleet,Door,Ground,Radius,Half)',ride)
        # The vehicle reverses on the same lane. Sweep the capsule from the
        # fixed door towards each exit on both platforms, including diagonals.
        for index,x0,y0,k,offset in ((1,-116227,109000,.178,1000),(-2,-121620.9,67850,.122,0)):
            x,y,_=PATH[index]
            unit=math.hypot(k,1.)
            along=((x-x0)*k+y-y0)/unit-offset+63.5
            east=((x-x0)-(y-y0)*k)/unit
            for shift in SHIFTS:
                for depth in OFFSETS:
                    for j in range(21):
                        u,d=along+shift*j/20,east+190+(depth-190)*j/20
                        self.assertGreater(d-35,334)
                        for bx,by,w,h in ((-488,564,19,19),(-860,590,31,23),(130,570,123,26),
                                         (-130,570,123,26),(0,610,428,6),(-890,590,36,18)):
                            self.assertGreater(math.hypot(max(0,abs(u-bx)-w),max(0,abs(d-by)-h)),35)

    def test_destination_is_armed_only_for_the_last_leg(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        self.assertIn('Index+(Bus?6:1)',SERVICE)
        self.assertIn('Outward?Index>=Next:Index<=Next',SERVICE)
        self.assertIn('Keys[Run.StopKey(K)-1]',ride)
        self.assertIn('!Run.Upcoming(Pick) && J.ExitStop!=Pick',ride)
        self.assertIn('J.PlannedStop=Clear?INDEX_NONE:Pick',ride)
        self.assertLess(ride.index('J.PlannedStop==Target'),ride.index('J.Request=Run.Requested=true'))
        self.assertLess(ride.index('J.Request=Run.Requested=true'),ride.index('if(J.Request && J.ExitStop!=Target)'))
        self.assertIn('J.ExitStop=Target; J.PlannedStop=INDEX_NONE',ride)
        self.assertIn('else if(!Run.Upcoming(J.PlannedStop))',ride)
        # Try every journey in each direction. On intermediate platforms,
        # an open door must not turn the later destination into a local exit.
        for line,last,first in ((3,4,1),(9,1,1),(19,1,6)):
            for sign in (-1,1):
                order=list(range(last+1))[::sign]
                for j,origin in enumerate(order[:-1]):
                    for dest in order[j+1:]:
                        self.assertIn(dest+first,range(1,8))
                        planned,exit_stop=dest,None
                        exits=[]
                        for k,stop in enumerate(order[j:],j):
                            for here,doors in ((True,False),(True,True),(False,False)):
                                target=stop if here else stop+sign
                                if planned==target:
                                    exit_stop,planned=target,None
                                if doors and exit_stop==stop:
                                    exits.append(stop)
                            if exits: break
                        self.assertEqual(exits,[dest],(line,origin,dest))

    def test_return_trip_and_vehicle_numbers_on_the_map(self):
        field=(SRC/'SLField.cpp').read_text()
        for part in ('Arrived || Service->Upcoming(StopId)','Service->Outward:!Service->Outward',
                     'Line.StopKey(K),Line.Name(K)','Line.Outward?K:Line.End()-K','Tram.PlannedStop==K'):
            self.assertIn(part,field)
        # The terminus shown is the one AFTER the selected platform, even
        # if a passenger must wait for the vehicle to return along the route.
        for last in (1,4):
            for sign in (-1,1):
                order=list(range(last+1))[::sign]
                for i,now in enumerate(order[:-1]):
                    upcoming=order[i:]+order[-2::-1]+order[1:]
                    for k in order:
                        j=upcoming.index(k)
                        direction=1 if upcoming[j+1]>k else -1
                        forward=False if k==last else True if k==0 else sign>0 if k in order[i:] else sign<0
                        self.assertEqual(direction,1 if forward else -1)

    def test_shuttle_and_braking(self):
        cap, braking = map(float, re.search(
            r"Goal=FTramRun::ApproachSpeed\(([\d.]+),Free,([\d.]+),Dt", BUS).groups())
        cap += float(re.search(r'CruiseDelta=([\d.]+)/.036', SERVICE)[1])/.036
        decel, accel = map(float, re.search(r"Goal<Speed\?([\d.]+):([\d.]+)\)", BUS).groups())
        self.assertIn("Service->Open>.001", BUS)
        self.assertIn("SL.TramPassenger", BUS)
        self.assertIn("SLLanes::ParkedAhead", BUS)
        for dt in (.12, 1/30, 1/90):
            for sign in (1, -1):
                stop = LENGTH if sign > 0 else 0.
                for obstruction in (None, 14860.):
                    d, speed, elapsed = LENGTH-stop, 0., 0.
                    target = stop if obstruction is None else obstruction
                    while abs(d-target) >= .5 and elapsed < 75:
                        free = abs(target-d)
                        goal = min(cap, math.sqrt(2*braking*free+(braking*dt)**2)-braking*dt)
                        speed += max(-decel*dt, min(accel*dt, goal-speed))
                        d += sign*min(free, speed*dt)
                        self.assertGreaterEqual((target-d)*sign, -.001)
                        elapsed += dt
                    self.assertAlmostEqual(d, target, delta=.5)
                    if obstruction is None:
                        self.assertTrue(49 < elapsed < 51)


if __name__ == "__main__":
    unittest.main()
