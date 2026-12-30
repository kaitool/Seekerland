"""Frame accounting and local collision/visibility invariants. No game launch."""
import math
from pathlib import Path
import re
import unittest


SRC = Path(__file__).resolve().parents[1]/'Source'/'Seekerland'
runner = (SRC/'SLRunner.cpp').read_text()
timing = runner.split('void ASLRunner::SampleBernFrame(',1)[1].split('#endif',1)[0]
tick = runner.split('void ASLRunner::Tick(',1)[1].split('void ASLRunner::ToggleInertia',1)[0]
recovery = (SRC/'SLRecovery.inl').read_text()
field = (SRC/'SLField.cpp').read_text()
grid = (SRC/'BernPreview.h').read_text()
street = (SRC/'SLBernStreet.h').read_text()


def values(pattern,text):
    return tuple(map(float,re.search(pattern,text).groups()))


class FrameWindows(unittest.TestCase):
    def test_rides_sample_before_locomotion_returns(self):
        self.assertLess(tick.index('SampleBernFrame(Mounted,Down)'),tick.index('if(Mounted)return'))
        self.assertIn('IsLocallyControlled() && GetWorld()->WorldType == EWorldType::Game',timing)
        self.assertIn('!Field->bSurveyLoaded || bPhone || bJoinAddress || !FApp::HasFocus()',timing)
        self.assertIn('ActorHasTag(TEXT("SL.TramPassenger"))',timing)
        self.assertIn('Pose->TravelPose==1',timing)
        self.assertEqual(re.findall(r'TEXT\("(\w+)"\)',timing),['foot','transit','bike','car','down'])
        self.assertEqual(timing.count('mode=%s'),2)
        self.assertNotIn('NextSample',timing)
        self.assertNotIn('SampleOrigin',timing)

    def test_long_trip_and_mode_boundary(self):
        # Two complete windows on the same tram, then a long exit frame.
        # Only completed intervals belong in the two 240-sample averages.
        count=int(re.search(r'if \(Frames == ([1-9]\d*)\)',timing)[1])
        jump,=values(r'DistSquared\(Here,PreviousLocation\)>FMath::Square\(([\d.]+)\)',timing)
        self.assertLess(timing.index('SL_MODE_CHANGE'),timing.index('Tracked=this; LastMode=Mode'))
        self.assertIn('Durations.Reset(); Frames=0; StartTime=Now; FirstLocation=Here;',timing)
        self.assertLess(timing.index('Durations.Add(Elapsed)'),timing.index('++Frames;'))
        self.assertEqual(count,240)
        trip=[('transit',i*40,1000/30) for i in range(481)]
        trip+=[('foot',19200+270,311.47)]+[('foot',19470+i*8,1000/60) for i in range(1,241)]
        windows,edges,buffer=[],[],[]
        for previous,current in zip(trip,trip[1:]):
            mode,x,dt=current
            if mode!=previous[0]:
                edges.append(dt)
                buffer.clear()
            elif abs(x-previous[1])>jump:
                buffer.clear()
            else:
                buffer.append(dt)
                if len(buffer)==count:
                    windows.append((mode,round(1000*count/sum(buffer))))
                    buffer.clear()
        self.assertEqual(windows,[('transit',30),('transit',30),('foot',60)])
        self.assertEqual(edges,[311.47])
        self.assertEqual(len(trip)-1,len(windows)*count+len(edges))
        self.assertIn('Durations[227]',timing)
        self.assertIn('Durations[237]',timing)


class Hospital(unittest.TestCase):
    def test_all_recovery_points_match_lobby_only(self):
        zone=recovery.split('static bool AtHospitalExit(',1)[1].split('static bool RecoverAtHospital',1)[0]
        self.assertIn('SLLanes::AtHospitalExit(Where)',field)
        self.assertLess(field.index('SLLanes::AtHospitalExit(Where)'),field.index('SLPlaces::Nearby(Where)'))
        origin=values(r'Where-FVector\(([-\d]+),([-\d]+),([-\d]+)\)',zone)
        ux,uy=values(r'Axis=FVector\(([-\d]+),([-\d]+),0\)',zone)
        ux,uy=ux/math.hypot(ux,uy),uy/math.hypot(ux,uy)
        lo,hi=values(r'Local.Z< ([-\d.]+) \|\| Local.Z>([\d.]+)',zone)
        bounds=[tuple(map(float,row)) for row in re.findall(
            r'D>=?([-\d.]+) && D<=([-\d.]+) && X>=([-\d.]+) && X<=([-\d.]+)',zone)]
        self.assertEqual(bounds,[(-604,0,65,835),(0,318,306,594)])
        def inside(q):
            dx,dy,dz=[a-b for a,b in zip(q,origin)]
            x,d=dx*ux+dy*uy,-dx*uy+dy*ux
            return lo<=dz<=hi and any(a<=d<=b and l<=x<=r for a,b,l,r in bounds)
        self.assertTrue(inside((-192013.5,-12756.8,4540.1)))
        for x in map(float,re.search(r'for\(double X:\{([\d.,]+)\}',recovery)[1].split(',')):
            q=(origin[0]+ux*x+uy*330,origin[1]+uy*x-ux*330,4540.)
            self.assertTrue(inside(q))
            self.assertFalse(inside((*q[:2],4900.)))
        dental=values(r'\{\{([-\d.]+),([-\d.]+),([-\d.]+)\},[-\d.]+,TEXT\("Zahnklinik"\)',field)
        self.assertFalse(inside((*dental[:2],4540.)))
        self.assertIn('IncidentState.Grace=Now+5.',recovery)

    def test_fall_framing_before_fade(self):
        down=tick.split('if(Down){',1)[1].split('FallBlend=0.',1)[0]
        rate,=values(r'Exp\(-([\d.]+)\*Dt\)',down)
        target,=values(r'TargetOffset.Z\+=\(([-\d.]+)-',down)
        arm,=values(r'Max\(([\d.]+)f,Arm->TargetArmLength',down)
        fade,=values(r'Age<([\d.]+)\)return true',recovery)
        self.assertNotIn('Rig.preferred',down)
        self.assertNotIn('SetControlRotation',down)
        self.assertIn('FallBlend>0.',runner.split('void ASLRunner::CalcCamera',1)[1])
        for hz in (15,30,60,120):
            z,length,blend=60.,12.,0.
            gain=1-math.exp(-rate/hz)
            for _ in range(int(fade*hz)):
                z+=(target-z)*gain
                length+=(arm-length)*gain
                blend+=(1-blend)*gain
                self.assertLess(abs(z)+14,90)
            self.assertGreater(blend,.99)
            self.assertGreater(length,325)
            self.assertLess(z,-20)


class MeshSections(unittest.TestCase):
    def test_material_callbacks_and_collision_slots(self):
        commit=street.split('void Commit(UMaterialInterface* Sandstone',1)[1].split('Mesh->RegisterComponent()',1)[0]
        self.assertIn('int32 NextSection=Slate+1;',commit)
        self.assertIn('const int32 Slot=Id<=Slate?Id:NextSection++',commit)
        self.assertIn('Mesh->CreateMeshSection(Slot,',commit)
        self.assertIn('CreateWeakLambda(Mesh,[Mesh,Slot,LibraryPath,WithUpgrade]',commit)
        self.assertIn('WithUpgrade?Upgrade:Pal[Id-Lamella]',commit)
        self.assertIn('Mesh->IsRegistered() && Mesh->GetProcMeshSection(Slot) && CoatingReady(Ready)',commit)
        self.assertIn('Mesh->SetMaterial(Slot,Ready)',commit)
        self.assertIn('Mesh->GetProcMeshSection(Slot)',commit)
        self.assertNotIn('Mesh->SetMaterial(Id,',commit)
        self.assertIn('Palette->Swatches[Id]',commit)
        self.assertIn('FinishBernCollision({Stone,Slate})',commit)
        # Reach the last colour with any combination of the two collision
        # materials and the optional cap. The material order stays stable.
        palette=street.split('enum EFinish : int32',1)[1].split('};',1)[0].split('{')[1].strip().split(',')
        last=next(i for i,key in enumerate(palette) if key.strip()=='BasinWater')
        for subset in range(1<<8):
            used=[m for bit,m in enumerate((0,1,2,8,22,39,55,last)) if subset & (1<<bit)]
            order=[m for m in used if m not in (0,2)]+[m for m in used if m in (0,2)]
            slots={}
            nxt=3
            for material in order:
                slot=material if material<=2 else nxt
                nxt+=material>2
                self.assertNotIn(slot,slots)
                slots[slot]=material
            self.assertEqual(sorted(slots.values()),used)
            for slot in (0,2):
                self.assertEqual(slots.get(slot),slot if slot in used else None)
            self.assertLessEqual(max(slots,default=-1),max(used,default=-1))

    def test_road_paint_is_not_a_second_shadow_caster(self):
        self.assertIn('if(Decor->Street)Layer->SetCastShadow(false);',grid)
        self.assertIn('else Layer->SetCullDistance(30200.f)',grid)
        self.assertIn('Only>=0?Mesh->GetNumSections():Id==7?28:',grid)
        self.assertIn('ApplyLines(Mesh,Marks,X,Y);',grid)
        self.assertIn('ApplyLines(Layer,Decor->Marks,Decor->X,Decor->Y,Slot)',grid)


if __name__=='__main__':
    unittest.main()
