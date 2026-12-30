"""Geometry checks for the Bern riverside and station. Run python3 -B Tests/riverside_test.py.

Route checks also work in a source-only checkout. Survey checks require the local
region.bin. These checks do not replace gameplay tests with Unreal collision.
"""
from collections import defaultdict
import math
import os
from pathlib import Path
import re
import struct
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'Source' / 'Seekerland'
REGION = ROOT / 'Content' / 'Geo' / 'Bern' / 'region.bin'


def points(file, name):
    """Read the actual authored anchor lists. Do not maintain a second copy."""
    text = (SRC / file).read_text(encoding='utf-8')
    body = text.split(name + '[]=', 1)[1].split('};', 1)[0]
    rows = re.findall(r'\{\s*([-+\d.]+)\s*,\s*([-+\d.]+)\s*,\s*([-+\d.]+)\s*\}', body)
    if not rows:
        raise ValueError(name)
    return [tuple(map(float, row)) for row in rows]


MAIN = points('BernPreview.h', 'AarePath')
BRANCH = points('BernPreview.h', 'Bypass')
SEATS = points('BernPreview.h', 'Seats')[8:15]
POSTS = points('SLBernStreet.h', 'Posts')


def segments(path):
    return zip(path, path[1:])


def samples(path, step=20):
    for a, b in segments(path):
        n = math.ceil(math.dist(a[:2], b[:2]) / step)
        for i in range(n):
            yield tuple(start + (end - start) * i / n for start, end in zip(a, b))
    yield path[-1]


def water_sections():
    """Reconstruct the two shorelines from the game's cross sections in centimetres."""
    source=(SRC/'BernPreview.h').read_text()
    top=source.split('inline double WeirLip',1)[1].split('int J=',1)[0]
    xs,ys,widths=[list(map(float,v.split(','))) for v in re.findall(r'\[\]=\{([^{}]+)\}',top)]
    def profile(x,values=ys):
        j=1
        while j<len(xs)-1 and x>xs[j]: j+=1
        return values[j-1]+(values[j]-values[j-1])*(x-xs[j-1])/(xs[j]-xs[j-1])
    quay=points('BernPreview.h','TychQuay')
    def edge(name,width):
        path=points('BernPreview.h',name)
        upper=name=='Upper'
        def across(i):
            a,b=path[max(i-1,0)],path[min(i+1,len(path)-1)]
            scale=({16000:4400,22800:3500,25500:4000,31500:6500,35500:3920}.get(path[i][1],width)
                   if upper else width)/math.dist(a[:2],b[:2])
            return (a[1]-b[1])*scale,(b[0]-a[0])*scale
        for j,(a,b) in enumerate(segments(path)):
            n=max(2,round(math.dist(a[:2],b[:2])/300))
            for k in range(int(j>0),n+1):
                def lerp(p,q):
                    return tuple(l+(r-l)*k/n for l,r in zip(p,q))
                x,y,z=lerp(a,b)
                u,v=lerp(across(j),across(j+1))
                lip=profile(x-u)-(y-v) if upper and j<3 and xs[0]<=x-u<=xs[-1] else 0
                retreat=0
                if upper and j<2 and x+u>7100:
                    X=x+u
                    t=min(1,(X-7100)/1440)
                    i=1
                    while i+1<len(quay) and X>quay[i][0]:i+=1
                    a0,b0,_=quay[i-1]
                    a1,b1,_=quay[i]
                    north=b0+(b1-b0)*(X-a0)/(a1-a0)-12
                    retreat=(north-(y+v))*t*t*(3-2*t)
                row=[]
                for i in range(-8,9):
                    t=i/8
                    row.append((x+t*u,y+t*v+max(t,0)*retreat+max(-t,0)*lip))
                yield j,row
    main,upper=map(float,re.search(r'MainWidth=([\d.]+), UpperWidth=([\d.]+)',source).groups())
    return list(edge('Main',main)),list(edge('Upper',upper)),profile,widths


class MaterialAndMotion(unittest.TestCase):
    def test_animation_and_effect_sources(self):
        runner=(SRC/'SLRunner.cpp').read_text()
        config=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        clips=runner.split('BernMotion = {',1)[1].split('};',1)[0]
        names=re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"',clips)
        self.assertEqual(len(names),64)
        for name, foot in zip(names[62:64], ('Lfoot','Rfoot')):
            self.assertIn('M_Neutral_Jump_F_Land_Roll_'+foot,name)
        self.assertIn('M_interaction_bench_into_F_Lfoot',names[60])
        self.assertIn('M_interaction_bench_out_to_stand',names[61])
        self.assertIn('Slope_up',names[34])
        self.assertIn('Slope_down',names[35])
        for i,mode in enumerate(('Walk','Run','Sprint')):
            for j,foot in enumerate(('Lfoot','Rfoot')):
                self.assertIn(mode+'_Stop_F_'+foot,names[36+2*i+j])
        effects=runner.split('StepSources = {',1)[1].split('};',1)[0]
        paths=re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"',effects)
        self.assertEqual(len(paths),16)
        for i,kind in enumerate(('Grass','Gravel','Leaves','WaterLight')):
            self.assertIn('PSN_'+kind+'_Surface',paths[i])
        for src in paths+names[34:]:
            path,obj=src.split('.')
            self.assertEqual(obj,path.rsplit('/',1)[1])
            self.assertEqual(config.count('+Map='+path),1)
            if (ROOT/'Content'/path.split('/')[2]).is_dir():
                self.assertTrue((ROOT/'Content'/(path[6:]+'.uasset')).is_file(),path)

    def test_contact_take_order_and_recovery(self):
        runner=(SRC/'SLRunner.cpp').read_text()
        paths=runner.split('BernMotion = {',1)[1].split('};',1)[0]
        names=[s.split('.')[-1] for s in re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"',paths)]
        table=runner.split('SLFootTakes[3][4][2] = {',1)[1].split('};',1)[0]
        takes=[(int(i),float(s)) for i,s in re.findall(r'\{(\d+),([\d.]+)f\}',table)]
        self.assertEqual(len(takes),24)
        self.assertEqual(len(set(i for i,s in takes)),24)
        for k,(i,contact) in enumerate(takes):
            group=k//8
            gait=('Stand','Walk','Run','Sprint')[k%8//2]
            foot=('Lfoot','Rfoot')[k%2]
            event='Start_'+gait if not group else 'Land_'+gait+('_Light' if group==1 else '_Heavy')
            self.assertEqual(names[i],'M_Neutral_Jump_F_'+event+'_'+foot)
            lead=.018 if group else .055
            duration=((.27,.51) if gait=='Stand' else (.152,.285))[group-1] if group else .08
            self.assertGreater(contact,lead)
            self.assertLess(contact-max(0,contact-lead),duration)
            if group:
                # Regression: playing from frame zero missed the entire contact.
                self.assertGreater(contact,duration)
        self.assertIn('SLTakeStart(*Sequence,Index,Phase)',runner)
        self.assertIn('SLIsLanding(StreetClip) && Elapsed<ContactDuration',runner)
        self.assertIn('JustLanded?PickContact(Heavy?2:1):StreetClip',runner)
        self.assertIn('Mark.GetTriggerTime()',runner)
        jump=runner.split('void ASLRunner::OnJumped_Implementation()',1)[1].split('\n}',1)[0]
        for reset in ('StreetClip=-1','GroundedAt=-20.','HadImpact=0.','FallRate=0.'):
            self.assertIn(reset,jump)

    def test_idle_and_braking_clips(self):
        runner=(SRC/'SLRunner.cpp').read_text()
        clips=runner.split('BernMotion = {',1)[1].split('};',1)[0]
        names=[s.split('.')[-1] for s in re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"',clips)]
        self.assertEqual(names[57:60],['M_Neutral_Crouch_Idle_Break_v0'+s for s in '124'])
        motion=runner.split('void ASLRunner::UpdateStreetMotion()',1)[1].split('void ASLRunner::Tick',1)[0]
        for token in ('TryLoad(', 'LoadObject<', 'NewObject<', 'WaitUntilComplete(', 'LoadSynchronous('):
            self.assertNotIn(token,motion)
        for guard in ('Low!=WasLow','if(Clip(I)) Options.Add(I)','Options.RemoveSingle(IdleVariant)',
                      'Options.IsEmpty()?-1','Speed>4. || Motor->bJustTeleported'):
            self.assertIn(guard,motion)
        entries=runner.split('constexpr float Entry[]={',1)[1].split('}',1)[0]
        times=[float(s.strip('f')) for s in entries.split(',')]
        self.assertEqual(len(times),6)
        self.assertTrue(all(.45<t<1. for t in times))
        self.assertIn('Entry[Slot-36]',runner)

    def test_hot_path_uses_resident_data(self):
        steps=(SRC/'SLStepMotion.inl').read_text().split('::DetectStep(',1)[1]
        grid=(SRC/'BernPreview.h').read_text()
        # SetRoadColour now creates the fallback material on the game thread.
        # Check the worker entry points as well as both geometry functions.
        lines=grid.split('static void ShapeLines(',1)[1].split('static void SetRoadColour(',1)[0]
        panels=grid.split('static void ShapePanels(',1)[1].split('void Facades(',1)[0]
        jobs=re.findall(r'UE::Tasks::Launch\(TEXT\("Bern\.(Road|Facades)"\),(.*?),UE::Tasks::ETaskPriority::BackgroundNormal\);',grid,re.S)
        self.assertCountEqual([name for name,_ in jobs],['Road','Facades'])
        self.assertIn('ShapeLines(Out->Marks',dict(jobs)['Road'])
        self.assertIn('ShapePanels(Out->Panels',dict(jobs)['Facades'])
        for section in (steps,lines,panels,*(body for _,body in jobs)):
            for token in ('TryLoad(', 'LoadObject<', 'NewObject<', 'WaitUntilComplete(', 'LoadSynchronous(',
                          'SetRoadColour(', 'ApplyLines(', 'ApplyPanels(', 'UMaterialInstanceDynamic::Create('):
                self.assertNotIn(token,section)
        self.assertIn('ENCPoolMethod::AutoRelease',steps)
        self.assertIn('!MovingOnFloor',steps)
        self.assertIn('IsReadyToRun()',steps)
        self.assertIn('Only>=0 && Only!=I',grid)
        self.assertIn('if(!Load(C,!Boot))',grid)
        self.assertRegex(grid,r'if\(Slice\)\s*\{\s*QueueRoad\(Mesh,P,Indices,X,Y\);')
        self.assertIn('while(!Decor && !RoadQueue.IsEmpty())',grid)
        self.assertIn('if(!Decor || !DecorTask.IsCompleted())return;',grid)

    def test_station_double_skin_and_drainage(self):
        station=(SRC/'SLBernStreet.h').read_text().split('void Station()',1)[1].split('// Keep the surveyed 203',1)[0]
        self.assertEqual(station.count('#include "SLBahnhofFassade.inl"'),1)
        self.assertNotIn('Face(ClearPane,',station)
        front=(SRC/'SLBahnhofFassade.inl').read_text()
        self.assertIn('Pane(ShopPane,L+1,R-1,104',front)
        self.assertIn('I<32',front)
        self.assertIn('J<3',front)
        garden=(SRC/'SLDampfGarten.inl').read_text()
        self.assertIn('Draw(11,0.,Length,-126.,126.)',garden)
        self.assertIn('InRoad(Point,62.)',garden)
        self.assertNotIn('LoadObject<',garden)

    def test_pavement_rain_wear(self):
        import ast
        art=(ROOT/'Content/Python/sl_art.py').read_text()
        shader=next(n for n in ast.parse(art).body if isinstance(n,ast.FunctionDef) and n.name=='shader')
        env={}
        exec(compile(ast.Module(body=[shader],type_ignores=[]),'street','exec'),env)
        setts=env['shader'](False,'gasse')
        self.assertEqual(setts.count('{'),setts.count('}'))
        for name in ('GasseProfile.x','GasseProfile.y','ChiselNormal.xy','bcJoint','bcOxide',
                     'bcPool=saturate(GradeMask)','bcGully','bcScuff','StoneAO=','StoneRough=','StoneNormal='):
            self.assertIn(name,setts)
        self.assertIn('B.Setts.Get()', (SRC/'SLWeather.h').read_text())
        self.assertIn('Ink==3 || Ink==8 || Ink==6',(SRC/'BernPreview.h').read_text())
        self.assertIn('M_BernGassen_V5',(ROOT/'Content/Python/sl_prepare_ground.py').read_text())
        self.assertIn('T_Rock_Slate_N',(ROOT/'Config/DefaultEditor.ini').read_text())
        hlsl=env['shader'](False,'footway')
        self.assertEqual(hlsl.count('{'),hlsl.count('}'))
        for name in ('WalkProfile.x','WalkProfile.y','swTraffic','TileColour.rgb','TileRelief.xy',
                     'swSilt','swPool *= saturate(GradeMask)','StoneNormal=','StoneRough=','StoneAO='):
            self.assertIn(name,hlsl)
        header=(SRC/'BernPreview.h').read_text()
        self.assertIn('Id==8?FootwayFinish.Get()',header)
        self.assertIn('Id==3 || Id==8',header)
        weather=(SRC/'SLWeather.h').read_text()
        self.assertIn('Walk.Get()) M->SetScalarParameterValue(Wetness',weather)
        self.assertIn('B.Walk.Get()',weather)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for key in ('D','N'):
            self.assertIn('+Map=/Game/A_Surface_Footstep/Environment_Assets/Textures/T_Concrete_Tiles_'+key,cfg)
        self.assertIn('M_BernTrottoir_V4',(ROOT/'Content/Python/sl_prepare_ground.py').read_text())

    def test_zone_paint_material_and_generation(self):
        code=(SRC/'BernPreview.h').read_text()
        self.assertIn('if(Blue && Ink==5)Batch.BlueStarts.Append',code)
        self.assertIn('Dye[J]=FColor::Blue',code)
        self.assertIn('Dye.Init(Id==0?FColor::Red:FColor::Black',code)
        source=(ROOT/'Content/Python/sl_art.py').read_text()
        self.assertIn('saturate(ZoneBlue)',source)
        self.assertIn('"B" if key == "ZoneBlue"',source)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        self.assertIn('+Map=/Game/Seekerland/Materials/M_BernMarkierung_V4',cfg)
        self.assertIn('M_BernMarkierung_V4',(SRC/'SLField.cpp').read_text())
        self.assertIn('M_BernMarkierung_V4',(ROOT/'Content/Python/sl_prepare_ground.py').read_text())

    def test_window_material_contract(self):
        import ast
        art=(ROOT/'Content/Python/sl_art.py').read_text()
        mod=ast.parse(art)
        shader=next(n for n in mod.body if isinstance(n,ast.FunctionDef) and n.name=='shader')
        env={}
        exec(compile(ast.Module(body=[shader],type_ignores=[]),'sl_art.py','exec'),env)
        text=env['shader'](False,'interior')
        for p in ('StoneAO','StoneNormal','StoneRough','Radiance'):
            self.assertRegex(text,r'\b'+p+r'\s*=')
        for p in ('Gaze','Evening','RainAmount','PaneUV','PaneSize','PaneAxis','PaneColour','DropTex','GrimeTex'):
            self.assertIn(p,text)
            self.assertIn(p,art[art.index('inputs = [("StoneUV"'):])
        grid=(SRC/'BernPreview.h').read_text()
        for i in (1,2,3):
            self.assertIn(f'Vertex.UV{i}=',grid)
        self.assertIn('BeforePane+4',grid)
        weather=(SRC/'SLWeather.h').read_text()
        self.assertIn('SetScalarParameterValue(Twilight,bDusk?',weather)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for mask in ('DirtMask/T_DirtMask_03','RainMask/T_RainDroplets_M'):
            self.assertIn('+Map=/Game/AdvancedGlassPack/Textures/'+mask,cfg)
            if (ROOT/'Content/AdvancedGlassPack').is_dir():
                self.assertTrue((ROOT/'Content/AdvancedGlassPack/Textures'/(mask+'.uasset')).is_file())
        updater=ast.parse(Path(os.environ.get('SL_TEST_UPDATER',ROOT/'Tools/bern_update.py')).read_text())
        target=next(n.value for n in ast.walk(updater) if isinstance(n,ast.Assign)
                    and any(getattr(t,'id','')=='generated' for t in n.targets) and isinstance(n.value,ast.SetComp))
        generated=eval(compile(ast.Expression(target),'bern_update.py','eval'),{'__builtins__':{}})
        pane='/Game/Seekerland/Materials/M_BernFenstertiefe_V4'
        self.assertIn(pane,generated)
        self.assertIn('+Map='+pane,cfg)
        self.assertIn(pane,(SRC/'SLField.cpp').read_text())
        self.assertIn(pane.split('/')[-1],(ROOT/'Content/Python/sl_prepare_ground.py').read_text())

    def test_projection_at_pane_edges(self):
        # A fragment on the glass must always intersect the bounded room, even
        # when a camera is grazing a side jamb or looking straight up.
        for retail in (0,1):
            for size in ((.28,.32),(1.2,1.7),(6.5,3.9)):
                radius=[s*.5+d for s,d in zip(size,(.14,.13) if retail else (.52,.44))]
                for px,py in ((0,0),(1,0),(.5,.5),(0,1),(1,1)):
                    start=[(a-.5)*s for a,s in zip((px,py),size)]
                    for dx,dy in ((0,0),(-10.,0),(10.,.00001),(0,10.),(-.3,-.7),(1,1)):
                        depth=.76 if retail else 3.55
                        hit=min([depth]+[(r-math.copysign(1,d)*s)/max(abs(d),.001)
                                         for r,s,d in zip(radius,start,(dx,dy))])
                        self.assertGreater(hit,0.)
                        for r,s,d in zip(radius,start,(dx,dy)):
                            self.assertLessEqual(abs(s+hit*d),r+.000001)

    def test_basin_rain_and_masonry(self):
        import ast
        art=(ROOT/'Content/Python/sl_art.py').read_text()
        compiled=next(d for d in ast.parse(art).body if getattr(d,'name',None)=='shader')
        scope={}
        exec(compile(ast.Module(body=[compiled],type_ignores=[]),'sl_art.py','exec'),scope)
        stone=scope['shader'](False,'facade')
        pool=scope['shader'](False,'basin')
        for s in (stone,pool):
            self.assertEqual(s.count('{'),s.count('}'))
            for output in ('StoneNormal','StoneAO','StoneRough','RainAmount'):
                self.assertIn(output,s)
        for token in ('WallBand.x','WallBand.y','WallAspect.x','WallAspect.y','StonePits.xy','Runoff.r','SurfaceTone.rgb'):
            self.assertIn(token,stone)
        self.assertNotIn('FlowTime',stone)
        self.assertIn('FlowTime',pool)
        self.assertIn('rippleDetail*wet',pool)
        # The greatest jitter plus each rain-ring support radius stays in its
        # own cell. This allows a single evaluation instead of nine neighbours.
        self.assertIn('-.5)*.27',pool)
        self.assertLess(.27*.5+.36,.5)
        grid=(SRC/'BernPreview.h').read_text()
        self.assertIn('const double Street=StreetLevel(P[Vertex])',grid)
        self.assertIn('UV,Canopy,Exposure,',grid)
        self.assertIn('Canopy.Init(FVector2D(9.,9.),P.Num())',grid)
        self.assertIn('Exposure.Init(FVector2D(.5,.4),P.Num())',grid)
        self.assertIn('PoolFinish.IsValid()',(SRC/'SLBernStreet.h').read_text())
        self.assertIn('Fan(BasinWater,2807.8)',(SRC/'SLKocherWeiher.inl').read_text())
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for family in ('Becken','Haustein'):
            name='M_Bern'+family+'_V3'
            self.assertIn('+Map=/Game/Seekerland/Materials/'+name,cfg)
            self.assertIn(name,(ROOT/'Content/Python/sl_prepare_ground.py').read_text())
            for script in ('Tools/studio.py',os.environ.get('SL_TEST_UPDATER','Tools/bern_update.py')):
                self.assertIn('"'+family+'"',(ROOT/script).read_text())
        paths=re.findall(r"\('(?:SurfaceTone|StonePits|Runoff)', '(/Game/[^']+)'",art)
        self.assertEqual(len(paths),3)
        for p in paths:
            self.assertIn('+Map='+p,cfg)
            asset=ROOT/'Content'/(p[6:]+'.uasset')
            if (ROOT/'Content'/p.split('/')[2]).exists():
                with asset.open('rb') as f: header=f.read(32768)
                self.assertNotIn(b'VirtualTextureStreaming\0\x05\0\0\0True',header)

    def test_courthouse_fan_joint(self):
        code=(SRC/'BernPreview.h').read_text()
        self.assertIn('Ink==6 && Mode==721?-HalfWidth:HalfWidth',code)
        shader=(ROOT/'Content/Python/sl_art.py').read_text()
        self.assertIn('[branch] if(bcFan>.5)',shader)
        self.assertIn('bcArc*16.+8.*bcAngle+bcOffset*saturate',shader)
        for arc in range(-15,15):
            ends=[(arc+i)*16+8*math.asin((1-i*2)*.86/1.19)/math.asin(.86/1.19) for i in (0,1)]
            self.assertAlmostEqual(*ends)

    def test_ground_shader_channels(self):
        import ast
        art=(ROOT/'Content/Python/sl_art.py').read_text()
        shader=next(n for n in ast.parse(art).body if isinstance(n,ast.FunctionDef) and n.name=='shader')
        env={}
        exec(compile(ast.Module(body=[shader],type_ignores=[]),'sl_art.py','exec'),env)
        hlsl=env['shader'](False,'commons')
        self.assertEqual(hlsl.count('{'),hlsl.count('}'))
        for name in ['Canopy.y','StoneAO=','StoneRough=','StoneNormal=','slRain','slPx']:
            self.assertIn(name,hlsl)
        grid=(SRC/'BernPreview.h').read_text()
        self.assertIn('FVector2D(0.,-1.)',grid)
        self.assertIn('Canopy.Emplace(FMath::Max(Shade,Bank),Shade)',grid)


class Route(unittest.TestCase):
    def test_connections(self):
        for path, metres in ((MAIN, 304.18), (BRANCH, 45.73)):
            self.assertTrue(all(a[0] < b[0] for a, b in segments(path)))
            self.assertAlmostEqual(sum(math.dist(a[:2], b[:2]) for a, b in segments(path)) / 100,
                                   metres, delta=.05)
        for x, y, _ in (BRANCH[0], BRANCH[-1]):
            a, b = next((a, b) for a, b in segments(MAIN) if a[0] <= x <= b[0])
            centre = a[1] + (b[1] - a[1]) * (x - a[0]) / (b[0] - a[0])
            self.assertLess(abs(y - centre), 2.)

    def test_furniture_clearance(self):
        self.assertEqual(len(SEATS), 7)
        self.assertEqual(len(POSTS), 7)
        for path in (MAIN, BRANCH):
            for x, y, _ in samples(path, 5):
                for px, py, _ in POSTS:
                    self.assertGreater(math.hypot(x - px, y - py), 50, (x, y, px, py))
                for sx, sy, _ in SEATS:
                    # Same horizontal frame as FBuilder::Bench, plus the player's capsule.
                    u, v = x - sx, y - sy
                    along = abs(u - .09 * v) / math.hypot(1, .09)
                    across = abs(.09 * u + v) / math.hypot(1, .09)
                    self.assertGreater(math.hypot(max(0, along - 94), max(0, across - 35)), 35)


def district_roads():
    source=(SRC/'BernPreview.h').read_text()
    table=source.split('static const FDistrictRoad Roads[]={',1)[1].split('};',1)[0]
    return re.findall(r'\{(\w+),(\d+),(\d+)\}',table)


def valley_bridges():
    code=(SRC/'SLBernStreet.h').read_text().split('void ValleyBridge(bool High){',1)[1]
    frames=re.findall(r'Frame\(V\((-?\d+),(-?\d+),0\),V\((-?\d+),(-?\d+),0\)\)',code.split('const V* Profile=')[0])
    if len(frames)!=2:
        raise ValueError('Expected two bridge frames')
    for frame,name,label,kerb,rise in zip(frames, ('MonbijouDeck','DalmaziDeck'),
                                             ('Monbijoubrücke','Dalmazibrücke'),(700,240),(14,8)):
        x,y,ex,ey=map(float,frame)
        length=math.hypot(ex-x,ey-y)
        yield label,points('SLBernStreet.h',name),kerb,rise,x,y,(ex-x)/length,(ey-y)/length


def baths():
    s=(SRC/'BernPreview.h').read_text()
    table=s.split('FBath Pools[]={',1)[1].split('};',1)[0]
    rows=[tuple(map(float,q.split(','))) for q in re.findall(r'\{([^{}]+)\}',table)]
    x,y,a,b=map(float,re.search(r'Badi\((-?\d+),(\d+),0\),BadiAxis=FVector\((-?\d+),(\d+),0\)',s).groups())
    return rows,x,y,a/math.hypot(a,b),b/math.hypot(a,b)


def smooth(a,b,x):
    t=min(1.,max(0.,(x-a)/(b-a)))
    return t*t*(3.-2.*t)


def eiger(x,y,z):
    if 12600<=x<25200 and 12600<=y<25200:
        a,b=x-16664.,y-24440.
        if -2600<=b<760 and abs(a)<=3000:
            u,v=-.96133477865*a+.27538235847*b,-.27538235847*a-.96133477865*b
            w=430.+.18*max(0.,u-335.)+.13*max(0.,-u-400.)
            back=w-236.-354.*(1.-smooth(287.,607.,abs(u)))
            weight=(1.-smooth(1550.,2130.,abs(u)))*smooth(back-515.,back,v)*(1.-smooth(239.,680.,v-w))
            h=1444.+.05*min(u,300.)-.06*max(u-300.,0.)+.135*max(0.,u-1100.)-.016*(v-310.)
            return z+weight*(h-z)
    if -146000<x<-120000 and 61500<y<77000:
        c,s=1334/math.hypot(1334,627),627/math.hypot(1334,627)
        u=c*(x+135411)+s*(y-72602)
        v=c*(y-72602)-s*(x+135411)
        w=min(1.,(u+4500)/1000,(12500-u)/900,(v+6260)/660,(-2450-v)/550)
        if w>0:return z+(2119.-.005*u-z)*w
    if -111000<x<-91500 and 73000<y<80500:
        c,s=33704/math.hypot(33704,1769),-1769/math.hypot(33704,1769)
        u=c*(x+81930)+s*(y-75476)
        v=c*(y-75476)-s*(x+81930)
        w=min(1.,(u+26800)/900,(-9950-u)/900,(1650-abs(v))/320)
        if w>0:return z+(2262.-.016*(u+25000)-z)*w
    return z

def eiger_curve(t):
    c,s=1334/math.hypot(1334,627),627/math.hypot(1334,627)
    d,e=33704/math.hypot(33704,1769),-1769/math.hypot(33704,1769)
    ax,ay=-135411+10800*c+4290*s,72602+10800*s-4290*c
    bx,by=-81930-25000*d,75476-25000*e
    rx,ry=bx-ax,by-ay
    h=3*t*t-2*t**3
    px=ax+h*rx+17500*t*(1-t)*((1-t)*c-t*d)
    py=ay+h*ry+17500*t*(1-t)*((1-t)*s-t*e)
    vx=6*t*(1-t)*rx+17500*((1-4*t+3*t*t)*c+(3*t*t-2*t)*d)
    vy=6*t*(1-t)*ry+17500*((1-4*t+3*t*t)*s+(3*t*t-2*t)*e)
    return px,py,vx/math.hypot(vx,vy),vy/math.hypot(vx,vy),1513+199*h-284*t*(1-t)

def road_surface(x,y,z,axis,heights):
    """Evaluate the grading at mesh vertices before indexing the actual triangle diagonals."""
    z=eiger(x,y,z)
    if x==-116400 and y==-30000 and z>5500:return 5418.
    if (x,y,z)==(-123600,-46200,6302):return 6172.
    if -146400<=x<=-145800 and 1800<=y<=2400:return max(2790.,min(z,2804.))
    if (x,y,z)==(-183000,88200,4699):return 4611.
    if (x,y,z)==(-183200,88200,4727):return 4655.
    if (x,y,z)==(-181800,86400,4715):return 4617.
    if -72600<=x<=-70800 and 94800<=y<=96600:return min(342.,z)
    if 64800<=y<=70800 and abs(x+121620.9-.122*(y-67850))<=1200:return 2056.-.005*(y-67850)
    if 106200<=y<=111600 and (abs(x+116227.-.178*(y-109000))<=1080 or
                                (x==-115200 and y<=108600) or
                                (x==-114600 and 108600<=y<=111000)):return 2996.+.046*(y-109000)
    if (x,y,z)==(-105600,-4200,4178):return 4154.
    if (x,y,z)==(-105600,-3600,4246):return 4141.
    if (x,y,z)==(-108600,6600,3908):return 3854.
    ku=.217188837*(x+29631.)-.976129607*(y+31080.)
    kd=.976129607*(x+29631.)+.217188837*(y+31080.)
    if abs(ku)<=255 and abs(kd)<=790:return 3971.+.047*ku
    if -46000<=x<=-42000 and 17600<=y<=22400 and 58<z<=63:return 58.
    if (x,y,z)==(-53400,59400,151):return 193.
    if (x,y,z)==(-53400,60000,162):return 198.
    if (x,y,z)==(-53400,60600,98):return 188.
    if (x,y,z)==(-54600,61800,169):return 260.
    if (x,y,z)==(-57600,172800,4111):return 4795.
    if (x,y,z)==(-57600,173400,4055):return 4812.
    if -84200<=x<=-83600 and -29000<=y<=-28400 and z<4010:return 4023+.008*(y+28700)
    if (x,y)==(-31600,-29600):return min(3988.,z)
    if (x,y,z)==(-32600,-25200,3913):return 3870.
    if (x,y,z)==(-32800,-25400,3894):return 3878.
    if (x,y,z)==(-57000,-17600,4234):return 4166.
    if (x,y,z)==(-56800,-17600,4182):return 4161.
    if (x,y,z)==(-57000,-17400,4183):return 4165.
    if -20200<=x<=-19000 and 24600<=y<=27000:
        dx,dy=x+18883.,y-25751.
        r=math.hypot(dx,dy)
        u=(dx*104.+dy*581.)/math.hypot(104,581)
        d=(-dx*581.+dy*104.)/math.hypot(104,581)
        t=smooth(320.,482.,d)*(1.-smooth(980.,1290.,r))*(1.-smooth(160.,375.,abs(u)-d))
        h=3131.+.084*max(0.,830.-r)+.057*max(0.,r-830.)
        return z+t*min(0.,h-z)
    if 36400<=x<=40200 and -24400<y<-23000:
        u=(38300.-x-.1*(y+23500.))*.99503719021
        d=(.1*(x-38300.)-y-23500.)*.99503719021
        if abs(u)<=1830. and -245.<d<690.:
            return 1582. if d>0 else 2094.+.025*u
    if -175400<x<-169300 and -7000<y<7800:
        d=abs(x+172354.-.177*y)
        t=max(0.,min(1.,(1630.-d)/355.,(y+7000.)/1100.,(7800.-y)/1800.))
        h=3361.-.056*y-.014*max(0.,y-750.)+.042*max(0.,y-5750.)-.01*d
        return z+(h-z)*t
    if -179700<x<-155500 and 63000<y<84200:
        best,h=1200.,z
        for j in range(1,23):
            a,b,_=axis[j-1]
            dx,dy=axis[j][0]-a,axis[j][1]-b
            t=min(1.,max(0.,((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy)))
            dist=math.hypot(x-a-dx*t,y-b-dy*t)
            if dist<best:
                best=dist
                h=heights[j-1]+(heights[j]-heights[j-1])*t-.009*dist
        return z+(h-z)*(1.-smooth(1060.,1200.,best))*min(1.,(y-63000.)/900.,(84200.-y)/900.)
    if -34000<x<-29000 and -27100<y<-15400:
        d=x+31865.+.224*(y+21000.)
        weight=(1.-smooth(355.,995. if d<0 else 814.,abs(d)))*smooth(-27100.,-26000.,y)*(1.-smooth(-16500.,-15400.,y))
        h=3813.+221.*smooth(-22400.,-14900.,y)+.0000025*max(0.,-22400.-y)**2+.065*max(0.,-d-255.)-.018*max(0.,d-255.)
        return z+(h-z)*weight
    return z


def matte():
    street=(SRC/'SLBernStreet.h').read_text().split('void Mattentreppe()',1)[1].split('\n    void ',1)[0]
    code=(SRC/'BernPreview.h').read_text().split('struct FMatteStairs',1)[1].split('static double CameraCover',1)[0]
    levels=dict(re.findall(r'\b(A\d+)\s*=\s*([\d.]+)',code))
    def values(line):
        return tuple(float(levels.get(t.strip(),t)) for t in line.split(','))
    flights=[(values(a),values(b),int(n)) for a,b,n in
             re.findall(r'Flight\(V\(([^)]+)\),V\(([^)]+)\),(\d+),\d+\);',code)]
    landings=[values(row) for row in re.findall(r'\bLand\(([^)]+)\);',street)]
    x,y,_,u,v,_=values(','.join(re.search(r'Origin\{([^}]+)\},AxisPoint\{([^}]+)\}',code).groups()))
    length=math.hypot(u-x,v-y)
    c,s=(u-x)/length,(v-y)/length
    def world(a,b,z):
        return x+c*a-s*b,y+s*a+c*b,z
    return flights,landings,world


def survey_section(cell,layer):
    """Read one mesh without assumptions about the order of the 576 terrain cells."""
    with REGION.open('rb') as f:
        _,count=struct.unpack('<4sI',f.read(8))
        for _ in range(count):
            x,y=struct.unpack('<ii',f.read(8))
            for section in range(3):
                nv,ni=struct.unpack('<II',f.read(8))
                if section!=layer or (x,y)!=cell:
                    f.seek(32*nv+4*ni,1)
                    continue
                pts=[(a+x,b+y,z) for a,b,z,*_ in struct.iter_unpack('<8f',f.read(32*nv))]
                return [tuple(pts[i] for i in ids) for ids in struct.iter_unpack('<3I',f.read(4*ni))]
    raise ValueError((cell,layer))


def eichholz_mesh(triangles):
    """Reconstruct the break lines at low water and on both sides of the bank path."""
    line=points('BernPreview.h','EichUfer')
    def offset(p):
        x,y,z=p
        for a,b in segments(line):
            if x<=b[0]:break
        return x,y,z,y-a[1]-(x-a[0])*(b[1]-a[1])/(b[0]-a[0])
    def split(a,b):
        if a[k]>b[k]:a,b=b,a
        if not a[k]<h<b[k]:return None
        f=(h-a[k])/(b[k]-a[k])
        q=[u+(v-u)*f for u,v in zip(a,b)]
        q[k]=h
        x=q[0]
        if k==2:
            if not (-37800<x<-800 and abs(q[3])<1840):return None
        elif not (-36900<x<-1650 and not -28600<=x<=-26700):return None
        return tuple(q)
    def blend(lo,hi,v):
        t=max(0.,min(1.,(v-lo)/(hi-lo)))
        return t*t*(3.-2.*t)
    def shape(p):
        x,y,z,d=p
        w=blend(255,378,z)*(1-blend(178,685,abs(d)))*min(blend(-36900,-35400,x),
            1-blend(-4250,-1650,x),1-blend(-29700,-28600,x)+blend(-26700,-25600,x))
        return x,y,z+w*(502+.0007*(x+44700)+.015*d-z)
    corners={p:offset(p) for tri in triangles for p in tri}
    work=[tuple(corners[q] for q in t) for t in triangles]
    for k,h in ((2,248.),(3,-178.),(3,178.)):
        out=[]
        for t in work:
            cuts=[split(t[j],t[(j+1)%3]) for j in range(3)]
            if not any(cuts):
                out.append(t)
                continue
            i=next(i for i,q in enumerate(cuts) if q)
            a,b,c=t[i:]+t[:i]
            l,m,n=cuts[i:]+cuts[:i]
            if m:out.extend(((a,l,c),(l,b,m),(l,m,c)))
            elif n:out.extend(((a,l,n),(l,b,c),(l,c,n)))
            else:out.extend(((a,l,c),(l,b,c)))
        work=out
    return [tuple(shape(q) for q in t) for t in work]


def terrain():
    """Index the surveyed terrain at both resolutions, preserving each triangle diagonal."""
    axis=points('BernPreview.h','Schwarzenburg')
    heights=list(map(float,re.search(r'SchwarzenZ\[\]=\{([^}]+)\}',(SRC/'BernPreview.h').read_text()).group(1).split(',')))
    if len(axis)!=len(heights) or len(axis)<23:
        raise ValueError('Incomplete Schwarzenburg profile')
    needed={(-100800,100800),(-100800,113400),(-100800,-25200),(0,-12600),(0,0),(12600,0),(12600,12600),(-25200,12600)}
    stops=(SRC/'SLField.cpp').read_text().split('static const FStop Stops[]={')[1].split('};',1)[0]
    for line in re.findall(r'\{\{([-\d.,]+)\}',stops)[115:]:
        x,y,_=map(float,line.split(','))
        for i in (-100,100):
            for j in (-100,100):
                needed.add(((x+i)//12600*12600,(y+j)//12600*12600))
    needed.update({(-12600,63000),(-12600,-12600),(-25200,-37800),(-75600,-50400),(-63000,-50400),(25200,0),(25200,-12600)})
    for name,kind,width in district_roads():
        for x,y,_ in samples(points('BernPreview.h',name),400):
            for dx in (-250.,0.,250.):
                for dy in (-250.,0.,250.):
                    needed.add(((x+dx)//12600*12600,(y+dy)//12600*12600))
    for _,profile,_,_,x,y,c,s in valley_bridges():
        for u,w,z in (profile[0],profile[-1]):
            for i in range(-20,21):
                v=w*i/20
                needed.add(((x+c*u-s*v)//12600*12600,(y+s*u+c*v)//12600*12600))
    needed.update({(-113400,-50400),(-126000,-50400),(-75600,0),(-75600,12600),(-176400,37800),(-176400,12600),(-163800,12600)})
    needed.update({(-126000,-37800),(-113400,-37800),(-113400,-25200),(-126000,-25200),(-12600,-25200),(-75600,-25200),(-63000,-25200),(-88200,-12600),(-88200,-25200),
                   (12600,-12600),(-113400,-12600),(-37800,-25200),(-50400,-25200),(-63000,-12600)})
    needed.update({(-88200,-12600),(-113400,0),(-138600,0),(-151200,25200),(-163800,50400)})
    needed.update({(12600,-25200),(50400,-25200),(25200,-12600),(-88200,12600),(-25200,37800),(-63000,50400),(0,-25200),(-163800,50400),(63000,-50400),(-25200,138600),(25200,138600)})
    needed.update({(-37800,-37800),(-37800,-25200)})
    needed.update({(-37800,-50400),(-25200,-50400),(-37800,37800),(50400,-37800),(-50400,12600),(-37800,0)})
    needed.update({(-63000,163800),(-113400,-37800),(-126000,-37800),(37800,-50400),(50400,-37800)})
    needed.update({(-100800,-37800),(-88200,-37800),(-88200,-25200)})
    needed.update({(-88200,-50400),(-50400,126000),(-50400,138600),(-37800,126000)})
    needed.update({(-126000,-50400),(-138600,-50400),(-37800,25200),(-25200,25200),(37800,126000)})
    needed.update({(-176400,113400),(-163800,113400),(-25200,25200),(-25200,12600)})
    needed.update({(50400,-12600),(-37800,113400),(-37800,126000),(-50400,-37800),
                   (-50400,-25200),(-113400,-50400),(-113400,-37800),(-100800,-50400),
                   (-37800,-37800),(-25200,113400)})
    needed.update({(-151200,-12600),(-151200,0),(-50400,201600),(-37800,189000),(-50400,189000),(-37800,201600)})
    needed.update((x,y) for x in range(-151200,-88199,12600) for y in (63000,75600))
    cells = defaultdict(list)
    with REGION.open('rb') as stream:
        magic, count = struct.unpack('<4sI', stream.read(8))
        if (magic, count) != (b'SL01', 576):
            raise ValueError('Expected the 3 km Bern region')
        for _ in range(count):
            ox, oy = struct.unpack('<ii', stream.read(8))
            for section in range(3):
                nv, ni = struct.unpack('<II', stream.read(8))
                required = (ox,oy) in needed or ((-50400 <= ox <= -25200 and 0 <= oy <= 12600) or
                            (ox in (-63000,-50400) and oy==37800) or
                            (ox in (-25200,-37800) and oy==-25200) or
                            (ox==-63000 and oy in (-25200,-12600)) or
                            (ox,oy) in {(-126000,-37800),(-113400,-50400),(25200,138600),
                                       (37800,126000),(-25200,25200),(37800,-25200),
                                       (25200,-25200),(50400,-12600),(50400,-25200)})
                if section or not required:
                    stream.seek(32 * nv + 4 * ni, 1)
                    continue
                pts = [(ox + x, oy + y, road_surface(ox+x,oy+y,z,axis,heights)) for x, y, z, *_ in
                       struct.iter_unpack('<8f', stream.read(nv * 32))]
                faces=(tuple(pts[j] for j in idx) for idx in struct.iter_unpack('<3I', stream.read(ni * 4)))
                if -50400<=ox<=-12600 and 138600<=oy<=151200:faces=eichholz_mesh(list(faces))
                for tri in faces:
                    xx, yy, _ = zip(*tri)
                    # Cover each two-metre lookup bin touched by a coarse triangle.
                    # Outer cells use 6 m spacing and include transition strips.
                    for ix in range(math.floor(min(xx)/200),math.ceil(max(xx)/200)):
                        for iy in range(math.floor(min(yy)/200),math.ceil(max(yy)/200)):
                            cells[ix,iy].append(tri)
    return cells


@unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
class ParkService(unittest.TestCase):
    @staticmethod
    def anchors():
        h=(SRC/'SLBernStreet.h').read_text()
        return [tuple(map(float,re.search(name+r'\{([^}]+)\}',h)[1].split(',')))
                for name in ('BearLow','BearHigh')]

    def test_lift_clearance_and_doors(self):
        code=(SRC/'SLBernStreet.h').read_text().split('inline bool BearLift(')[1].split('inline void CityTram(')[0]
        self.assertIn('W->GetNetMode()!=NM_Standalone',code)
        self.assertIn('TG_PrePhysics',code)
        self.assertIn('Phase-Hold*.5',code)
        self.assertIn('Hold*.5-(I%2?49.-Phase:Phase)',code)
        start,stop=self.anchors()
        length=math.dist(start,stop)
        self.assertAlmostEqual(length,4600,delta=1)
        travel,hold=map(float,re.search(r'Trip=([\d.]+),Hold=([\d.]+)',code).groups())
        cycle=float(re.search(r'SetTimelineLength\(([\d.]+)f',code)[1])
        self.assertEqual(cycle,2*(travel+hold))
        cruise=float(re.search(r'Size\(\)/([\d.]+);',code)[1])
        self.assertEqual(cruise,120.)
        ramp=travel-length/cruise
        self.assertTrue(0<ramp<travel/2)
        opened=[0,0]
        last=None
        for i in range(round(cycle*100)+1):
            phase=min(i/100,cycle-i/100)
            t=min(max(0,phase-hold/2),travel)
            end=travel-t
            run=t*t/(2*ramp) if t<ramp else travel-ramp-end*end/(2*ramp) if end<ramp else t-ramp/2
            distance=run*cruise
            if last is not None:
                self.assertLessEqual(abs(distance-last)*100,120.00001)
            for side,age in enumerate((phase,cycle/2-phase)):
                if age<hold/2:
                    self.assertAlmostEqual(distance,side*length)
                    opened[side]+=1
            last=distance
        self.assertEqual(last,0.)
        for samples in opened:
            self.assertAlmostEqual(samples/100,hold,delta=.02)

    def test_door_reverses_before_departure(self):
        h=(SRC/'SLBernStreet.h').read_text().split('inline bool BearLift(')[1].split('inline void CityTram(')[0]
        self.assertIn('GetSimpleCollisionCylinder(Radius,HalfHeight)',h)
        self.assertIn('Seconds+Delta>=OpenUntil && Seconds<=OriginTime+3.5',h)
        self.assertIn('if(Occupied){Recover=true;ClearTime=0.;}',h)
        self.assertIn('Seconds=FMath::Max(OpenUntil,Seconds-Delta)',h)
        self.assertIn('if(ClearTime>=.6)',h)
        # Two barriers per landing. The sensor must include both steel edges
        # and a full capsule radius with room for a rider at the deck centre.
        for x,y,z in self.anchors():
            d=-1 if z==0 else 1
            line=x+d*110.5
            for offset in (105,116):
                for radius in (35,42):
                    self.assertLess(abs(x+d*offset-line)+3+radius,14+radius)
                    self.assertLess(98+radius,103+radius)
                    self.assertGreater(abs(x-line),14+radius)
            self.assertGreater(abs(y+6365),103+42)
        hud=(SRC/'SLField.cpp').read_text()
        self.assertIn('!P->bJoinAddress && !P->bSeated && SLLanes::AtSeat',hud)
        self.assertIn('!P->bPhone && P->SessionNoticeUntil',hud)

    def test_neighbourhood_gestures_and_ride_hints(self):
        people=(SRC/'SLTownLife.inl').read_text()
        for cue in ('Service','CheckIn','Monitor','Watch','CheckTime','Hail'):
            self.assertIn('ECue::'+cue+');',people)
        self.assertIn('UnregisterOnBoneTransformsFinalizedDelegate(Ambient)',people)
        self.assertIn('S.StopAmbient(); S.Body=Mesh',people)
        held=people.index('const bool Reacting=S.Clock.Held(A,Now);')
        paused=people.index('if(Reacting){S.StopAmbient();continue;}',held)
        self.assertLess(paused,people.index('if(S.Last>=0. && Now-S.Last<Interval)continue;',held))
        base=int(re.search(r'BaseCapacity=(\d+);',people)[1])
        extra=int(re.search(r'Capacity=BaseCapacity\+(\d+);',people)[1])
        self.assertEqual((base,base+extra),(12,16))
        self.assertIn('FSlot Slots[Capacity]',people)
        self.assertIn('Left-G.Count<Capacity-BaseCapacity',people)
        self.assertIn('LineTraceSingleByChannel',people)
        for name in ('CheckIn','Watches','Brasserie','DoorVisitor','Neighbour','NeighbourGuest',
                     'Errands','CoffeeBreak','CafeRegular','Florist'):
            self.assertEqual(people.count('"SL.'+name+'"'),1)
        ride=(SRC/'SLRide.inl').read_text()
        self.assertLess(ride.index('LineTraceSingleByChannel(Hit,Hand,Grip'),ride.index('S.Guide=I;'))
        self.assertIn('if(!CanBoard)S.Guide=INDEX_NONE',ride)
        self.assertIn('S.Nearby=S.Guide=INDEX_NONE',ride)


class Survey(unittest.TestCase):
    def test_generationenhaus_paired_cuts(self):
        def portal(q):
         x,y,z=q;x+=94510;y+=11635
         u,d=.9714568*x-.2372165*y,.2372165*x+.9714568*y
         return 1 if -1<u<975 and abs(d)<2 and z<=5642 else 2 if 303.5<u<663 and -1436.5<d<-1433 and z<=5728 else 0
        facade=survey_section((-100800,-25200),2)
        for i in (1,2):
         wall=[p for p in facade if all(portal(q)==i for q in p)]
         self.assertEqual(len(wall),7 if i==1 else 4)
        grid=(SRC/'BernPreview.h').read_text()
        self.assertIn('if(Hits[1]==7 && Hits[2]==4)Indices=MoveTemp(Kept);',grid)
        self.assertIn('Arch(C,4,4500,132,94,52,4609)',(SRC/'SLGenerationentor.inl').read_text())
        for depth in range(0,1436,5):
            for u in (415,485,555):
                x=-94510+.9714568*u-.2372165*depth
                y=-11635-.2372165*u-.9714568*depth
                self.assertLess(self.floor(x,y)[0],4216+16)

    def test_kunstmuseum_seam_and_approach(self):
        code=(SRC/'SLKunstmuseum.inl').read_text()
        lip=list(map(int,re.findall(r'\d+',code.split('int Lip[]={')[1].split('};')[0])))
        self.assertEqual(lip,[self.floor(x,-50400)[0] for x in range(-68800,-64999,200)])
        self.assertIn('MuseumEdge(X)',(SRC/'SLReitschule.inl').read_text())
        self.assertIn('X>=-68700. && X<=-65100.',code)
        length=math.hypot(760,650)
        def foundation(u,v):
            x=-66500+(760*u-650*v)/length
            y=-50220+(650*u+760*v)/length
            self.assertTrue(-68700<x<-65100 and y>=-51700)
            return self.floor(x,y)[0] if y>=-50400 else None
        for v in range(-530,510,10):
            for u in (-85,0,85):
                h=foundation(u,v)
                if h is not None:
                    self.assertLess(h,3656 if v<190 else 3544+16*((509-v)//40))
        for u in range(600,1681,5):
            for v in (25,110,190):
                self.assertLess(foundation(u,v)+4,3656-(u-600)*83/1080)

    def test_matte_quay_profile(self):
        edge=points("BernPreview.h","TychQuay")
        posts=points("SLTychGelaender.inl","Coping")
        self.assertEqual(len(posts),58)
        for x,y,z in posts:
            height,n=self.floor(x,y)
            self.assertAlmostEqual(z,height,delta=.015)
            pair=next((a,b) for a,b in segments(edge) if a[0]<=x<=b[0])
            (l,r,_),(p,q,_)=pair
            self.assertLess(abs(y-r-(q-r)*(x-l)/(p-l)),.1)
        self.assertGreater(math.dist(posts[-1][:2],(22500,2540)),270)
        # Same shore sample used in swimming, rendering and clipping.
        core=(SRC/'BernPreview.h').read_text()
        self.assertIn('Foot.Y<TychCut(Foot.X,',core)
        self.assertIn('Corridor(Aare::TychQuay,686)',core)
        self.assertIn('TychCut(North.X,North.Y)',(SRC/'SLBernStreet.h').read_text())
        for a,b in segments(posts):
            dx,dy=b[0]-a[0],b[1]-a[1]
            span=math.hypot(dx,dy)
            self.assertTrue(205<span<305)
            for u in (.2,.5,.8):
                x,y=a[0]+u*dx,a[1]+u*dy
                h,n=self.floor(x+dy*122/span,y-dx*122/span)
                self.assertGreater(h,27.5,(x,y,h))
                self.assertGreater(n,.93,(x,y,n))

    def test_schifflaube_portals(self):
        rows=(SRC/'SLSchifflaube.inl').read_text().split('FMatteLot Row[]={')[1].split('};')[0]
        lots=[tuple(map(float,row.split(','))) for row in re.findall(r'\{([-\d., ]+)\}',rows)]
        self.assertEqual(len(lots),13)
        self.assertEqual(sum(r[6] for r in lots if r[-1]),13)
        self.assertEqual(sum(r[6] for r in lots if not r[-1]),7)
        faces=[tri for x in (0,12600) for tri in survey_section((x,0),2)
               if 12328<=tri[0][0]<=19330 and 2038<=tri[0][1]<=3899]
        total=0
        for x,y,x1,y1,z,roof,bays,axes,floors,opened in lots:
            if not opened:continue
            span=math.hypot(x1-x,y1-y)
            u,v=(x1-x)/span,(y1-y)/span
            aligned=[tri for tri in faces if all(-2<=(a-x)*u+(b-y)*v<=span+2
                      and abs((b-y)*u-(a-x)*v)<=1.5 for a,b,_ in tri)]
            self.assertTrue(aligned)
            total+=len(aligned)
            for j in range(int(bays)):
                for d in (-43.,0.,43.):
                    t=(j+.5)*span/bays+d
                    h,n=self.floor(x+t*u-v*49,y+t*v+u*49)
                    self.assertLess(abs(h-z),41,(x,y,h,z))
                    self.assertGreater(n,.8)
        self.assertEqual(total,40)

    def test_badgasse_stair_and_kloesterli_cut(self):
        street=(SRC/'SLZaehringer.inl').read_text()
        self.assertIn('Box(Slate,7250,7480,Front,Front+39,80,207.-15.*I)',street)
        for x in range(7290,7441,25):
            for i in range(8):
                foot=self.floor(x,3780+39*i)[0]
                top=207-15*min(6,i)
                self.assertGreater(top,foot)
                if i==7:self.assertLess(top-foot,22)
        triangle={(57657,-27470,1649),(57629,-27565,-150),(57405,-28321,754)}
        self.assertEqual(sum(set(tri)==triangle for tri in survey_section((50400,-37800),2)),1)
        cafe=(SRC/'SLKloesterli.inl').read_text()
        self.assertIn('if(Cut!=INDEX_NONE)Indices.RemoveAt(Cut,3',cafe)
        self.assertIn('Box(Stone,360,528,-18,30,1087,1649)',cafe)
        self.assertIn('Box(Stone,360,528,-18,30,-151,F)',cafe)

    def test_spitalgasse_portal_and_matte_landing(self):
        bays=[tri for tri in survey_section((-88200,-25200),2)
              if all(-75947<=x<=-74709 and abs(y+16144+(x+75724)*239/1015)<1 for x,y,z in tri)]
        self.assertEqual(len(bays),10)
        store=(SRC/'SLSpital34.inl').read_text()
        self.assertIn('Bays.Num()==10',store)
        self.assertIn('WellFragments(',store)
        self.assertGreater(599-411,2*42+80)
        for s in (-.7,0,.7):
            z,n=self.floor(-75152+75*s,-15919-17*s)
            self.assertLess(abs(z-4176.),20)
        hall=(SRC/'SLKraftwerkMatte.inl').read_text()
        xy={(int(x),int(y)) for x,y in re.findall(r'Q.X==(\d+)\. && Q.Y==(\d+)\.',hall)}
        self.assertEqual(len(xy),7)
        hits=[tri for tri in survey_section((25200,0),2)
              if all((x,y) in xy for x,y,z in tri) and max(p[2] for p in tri)>740]
        self.assertEqual(len(hits),11)
        self.assertIn('RemovedHall.Num()==11',hall)
        self.assertIn('416+38*J,454+38*J,24,136-15*J',hall)
        length=math.hypot(1624,1199)
        for u in (319,409,499):
            for v in (606,648):
                z,n=self.floor(36193+(-1624*u-1199*v)/length,1251+(1199*u-1624*v)/length)
                self.assertLess(abs(z-(136-15*4)),20)
                self.assertGreater(n,.95)

    def test_brunn_wall_pairs(self):
        # Classify both skins of the shared walls as well as the three fronts.
        code=(SRC/'SLBrunngasse.inl').read_text()
        spans=[tuple(map(int,line.split(','))) for line in re.findall(r'OnWall\(([-\d,]+)\)\?',code)]
        self.assertEqual(len(spans),5)
        counts=[0]*5
        for tri in survey_section((-25200,-37800),2):
            for i,(a,b,c,d,tol,end) in enumerate(spans):
                if max(y for x,y,z in tri)<=end:continue
                if all(min(a,c)-1<=x<=max(a,c)+1 and d-1<=y<=b+1 and
                       abs((x-a)*(d-b)-(y-b)*(c-a))<=tol for x,y,z in tri):
                    counts[i]+=1
                    break
        self.assertEqual(counts,[4,15,4,6,10])
        self.assertIn('Edge==2?D+319.:-D-42.',code)
        self.assertAlmostEqual(sum(math.dist(s[:2],s[2:4]) for s in spans[:3]),1762,delta=3)

    def test_falken_bus_platform_and_shop(self):
        cell=(-126000,-50400)
        terrain={p for tri in survey_section(cell,0) for p in tri if p[:2]==(-123600,-46200)}
        self.assertEqual(terrain,{(-123600,-46200,6302)})
        self.assertAlmostEqual(self.floor(-123600,-46200)[0],6172)
        edges={(-124390,-47552),(-124602,-47793)}
        self.assertEqual(2,sum(all(p[:2] in edges for p in tri) for tri in survey_section(cell,2)))
        for x,y,z in points('BernPreview.h','Seats')[54:57]:
            h,n=self.floor(x,y)
            self.assertGreater(n,.99)
            self.assertTrue(41<=6214-h<=48)
            self.assertAlmostEqual(h,z,delta=.01)
        code=(SRC/'SLFalkenplatz.inl').read_text()
        self.assertIn('Point.Z==6302.)Point.Z=6172.',code)
        self.assertIn('U-628.:Edge==1?828.-U',code)
        self.assertIn('Box(WalnutSeat,-1303,-780,D,D+6.6,6208,6214)',code)

    def test_matte_sport_crossfall(self):
        hall=(SRC/'SLMatteTurnhalle.inl').read_text()
        self.assertIn('Paint(8,-82.,2207.,-675.,675.)',hall)
        length=math.hypot(1194,1721)
        ux,uy=1194/length,1721/length
        for u in (0,408,1062.5,1717,2125):
            for d in (175,700,850,1000,1525):
                z,n=self.floor(24156+u*ux-d*uy,-4635+u*uy+d*ux)
                self.assertGreater(n,.985)
                if d==850 and (u==0 or u==2125):
                    self.assertLess(abs(z-(87 if u==0 else 49)),12)
        self.assertIn('for(const auto& Site:PavementSites())',(SRC/'BernPreview.h').read_text())

    def test_church_field_porch_and_basin(self):
        gym=(SRC/'SLGymKirchenfeld.inl').read_text()
        n=math.hypot(2425,435)
        ux,uy=2425/n,-435/n
        def uv(x,y,z):return ((x+15193)*ux+(y-67338)*uy-1232,(y-67338)*ux-(x+15193)*uy)
        def grade(u,v):return self.floor(-15193+ux*(u+1232)-uy*v,67338+uy*(u+1232)+ux*v)[0]
        walls=[[uv(*p) for p in tri] for tri in survey_section((-25200,63000),2)]
        for mid in (-370.5,-10.5,349.5):
            self.assertEqual(sum(all(abs(x-mid)<122 and abs(y-199)<2 for x,y in tri) for tri in walls),2)
            for step in range(7):
                for edge in (395,434):
                    self.assertLess(grade(mid,edge+step*39),3043-step*15)
            self.assertLess(abs(2936-grade(mid,711)),43)
        self.assertIn('Face(BasinWater,A0,B0,B,A,Up)',gym)
        for k in range(33):
            t=(k-16)/16.
            for v in (2642,2642+536*(1.-t*t)):
                self.assertGreater(2911-grade(45+1150*t,v),10)

    def test_rex_and_bookseller_walks(self):
        length=math.hypot(825,3319)
        def cinema(x,y,z):
            x+=96545
            y+=3178
            return 1060<=(825*x+3319*y)/length<=2367 and abs(825*y-3319*x)/length<=5
        self.assertEqual(sum(all(cinema(*p) for p in wall) for wall in survey_section((-100800,-12600),2)),16)
        rex=(SRC/'SLKinoRex.inl').read_text()
        self.assertIn('D-1088.:Edge==1?2340.-D',rex)
        self.assertIn('J<18;++J',rex)
        self.assertIn('Z=4173.+J*17.,Y=-580.-30.*J',rex)
        self.assertEqual(4173+17*17,4462)
        self.assertEqual(-580-18*30,-1120)
        rows=survey_section((-12600,-12600),2)
        books=[t for t in rows if all(-11064<=x<=-10435 and abs(y+9459+(x+10435)*26/629)<1 for x,y,z in t)]
        self.assertEqual(len(books),8)
        length=math.hypot(629,26)
        for u in range(5,590,15):
            z,n=self.floor(-10435+(-629*u-26*57)/length,-9459+(26*u-629*57)/length)
            tread=3685+max(u-160,0)*4/107.5
            self.assertTrue(0<tread-z<18,(u,tread-z))
            # The old slope touched 21 degrees. Check the actual overlay over
            # its entire width and the return to the raw street at the toe.
            for v in (57,69,91,112,136,152,168):
                collision=tread-6-22*(v-57)/111
                raw,normal=self.floor(-10435+(-629*u-26*v)/length,-9459+(26*u-629*v)/length)
                self.assertGreater(collision-raw,1.,(u,v))
                if v==168:
                    self.assertLess(collision-raw,15)
                    self.assertGreater(normal,.97)
            self.assertGreater(1/math.hypot(1,22/111),.98)
        self.assertIn('P1+111.*N-22.*Up',(SRC/'SLBuchhandlung.inl').read_text())

    def test_north_machine_hall_water_access(self):
        src=(SRC/'SLDampfNord.inl').read_text()
        self.assertIn('D=545.+55.*I,H=209.-12.9*I',src)
        length=math.hypot(82,501)
        for i in range(11):
            for u in (*range(876,1094,22),1094):
                for v in (0,27.5,55):
                    d=545+55*i+v
                    ground,_=self.floor(-54106+(82*u+501*d)/length,60813+(82*d-501*u)/length)
                    self.assertGreater(209-12.9*i-ground,3.,(u,d))

    def test_hotelbar_splayed_entry(self):
        code=(SRC/'SLPeleMele.inl').read_text()
        self.assertIn('Q.Z-518.:Edge==1?805.-Q.Z',code)
        wings=survey_section((50400,-37800),2)
        def count(predicate):
            return sum(all(predicate(x,y) for x,y,z in tri) for tri in wings)
        self.assertEqual(count(lambda x,y:52526<=x<=53290 and abs((x-52526)*1026-(y+37816)*764)<1300),2)
        self.assertEqual(count(lambda x,y:53317<=x<=53613 and abs((x-53317)*51-(y+36754)*296)<345),5)
        self.assertEqual(count(lambda x,y:53613<=x<=54751 and abs((x-53613)*780+(y+36703)*1125)<1700),2)
        self.assertIn('Bands[0]==2 && Bands[1]==5 && Bands[2]==2',code)

    def test_schanzen_switch_between_stair_runs(self):
        length=math.hypot(1433,435)
        code=(SRC/'SLSchanzentreppe.inl').read_text()
        self.assertIn('Tread(3804,3990,5593,true)',code)
        treads=[(3136,3500,5725)]+[(3500+i*38,3538+i*38,5708.5-16.5*i) for i in range(8)]
        treads+=[(3804,3990,5593)]+[(3990+i*42,4032+i*42,5576.5-16.5*i) for i in range(12)]
        self.assertEqual(treads[0][2]-treads[-1][2],330)
        for left,right,level in treads:
            for u in (left,(left+right)*.5,right):
                for delta in (0,26,88,129,185,232,258):
                    v=390+min(76,max(0,.33*(u-4060)))+delta
                    ground,_=self.floor(-120703+(1433*u+435*v)/length,-28709+(1433*v-435*u)/length)
                    self.assertGreater(level-ground,3.,(u,v,ground,level))

    def test_eiger_bore_and_lips(self):
        source=(SRC/'SLEigerPassage.inl').read_text()
        self.assertIn('WellFragments(Tri,DeckIndices,Boundary)',source)
        self.assertIn('Strip(Slate,-404.,404.,0.)',source)
        self.assertIn('1513.+199.*H-284.*T*(1.-T)',source)
        # Check both edges and lanes beneath the crossing, including the
        # actual diagonal of each coarse surface triangle. No bridge snaps.
        for i in range(153):
            x,y,c,s,z=eiger_curve(i/152)
            for d in (-404,-290,-120,0,120,290,404):
                h,_=self.floor(x-d*s,y+d*c)
                self.assertGreater(h-z,514.,(i,d,h,z))
                if i in (0,152):self.assertAlmostEqual(h-z,552 if i==0 else 550,delta=.01)
        for end,start,span,top,slope,drop in ((0,-1250,12050,2125.25,.005,552),(1,-25000,13300,2262.,.016,550)):
            x,y,c,s,_=eiger_curve(end)
            last=None
            for j in range(121):
                t=j/120
                u=span*(t-(1-end))
                a=t if not end else 1-t
                grade=top-slope*t*span
                level=grade-drop*a*(.86+a*(.88-.74*a))
                if last is not None:self.assertLess(abs(level-last)/(span/120),.065)
                last=level
                for d in (-404,404):
                    h,nz=self.floor(x+u*c-d*s,y+u*s+d*c)
                    self.assertAlmostEqual(h,grade,delta=.08)
                    self.assertGreater(nz,.998)
                if a==0:self.assertEqual(level,grade)

    def test_atlas_spread_and_selection(self):
        field=(SRC/'SLField.cpp').read_text()
        self.assertIn('static constexpr int Rows=8;',field)
        self.assertIn('PC->GetMousePosition(MX,MY)',field)
        click=field.split('if(Click && Hovered!=INDEX_NONE){',1)[1].split('if(Pending==INDEX_NONE)',1)[0]
        self.assertLess(click.index('const int Place=Order[Offset+Hovered]'),click.index('if(BusHit)'))
        self.assertLess(click.index('Filter(Timetable,'),click.index('Pending=Place;'))
        self.assertIn('PC->SetInputMode(FInputModeGameOnly())',field)
        self.assertIn('W->GetNetMode()!=NM_Standalone',field.split('bool Handle(ASLRunner*')[1])
        self.assertIn('if(Go(W,PC,P,Target))',field)
        self.assertIn('return Visit(W,PC,P,Target);',field)
        self.assertEqual(field.count('if(Visit(W,PC,P,Target,&Near,&ReadyPlatform))'),2)
        stops=field.split('static const FStop Stops[]={')[1].split('};',1)[0]
        items=[(name,float(x),float(y)) for x,y,name in re.findall(r'\{\{([-\d.]+),([-\d.]+),[^"]+"([^"]+)"',stops)]
        self.assertGreaterEqual(len(items),175)
        orders=[items[::-1],sorted(items)]+[sorted(items,key=lambda p:(p[1]-x)**2+(p[2]-y)**2) for _,x,y in items[::8]]
        for order in orders:
            self.assertCountEqual(order,items)
            for page in range(0,len(items),8):
                pins=[]
                for name,x,y in order[page:page+8]:
                    for k in range(97):
                        th=2.39996323*k
                        r=27+8*math.sqrt(k) if k else 0.
                        a=max(60,min(500,46+(x+200100)*.00156+r*math.cos(th)))
                        b=max(89,min(567,113+(y+50100)*.00156+r*math.sin(th)))
                        if all(math.hypot(a-u,b-v)>=30 for u,v in pins):break
                    else:self.fail('Unreachable pin '+name)
                    pins.append((a,b))
                    for w,h in ((1280,720),(1440,900),(3024,1964),(2560,1080)):
                        scale=min(w/1000,h/650)
                        for q,d in ((a,b),(744,140+(len(pins)-1)*51+23)):
                            mx=round((q-500)*scale+.5*w)
                            my=round((d-325)*scale+.5*h)
                            self.assertLess(math.hypot((mx-.5*w)/scale+500-q,(my-.5*h)/scale+325-d),1.)

    def test_englische_anlagen_crossfall(self):
        source=(SRC/'SLWaldbrunnen.inl').read_text()
        self.assertIn('Paint(11,0,Len,-110,110)',source)
        for side in (-108,-53,0,53,108):
            last=None
            for u in range(-1550,1501,10):
                d=430+.18*max(0,u-335)+.13*max(0,-u-400)+side
                h,nz=self.floor(16664-.96133477865*u-.27538235847*d,24440+.27538235847*u-.96133477865*d)
                if last is not None:self.assertLess(abs(h-last),1.1)
                self.assertGreater(nz,.91)
                last=h

    def test_sulgenbach_treads_and_titanic(self):
        school=(SRC/'SLSulgenbach.inl').read_text()
        rise=list(map(float,school.split('constexpr double Rise[]={')[1].split('}')[0].split(',')))
        self.assertEqual(len(rise),18)
        L=math.hypot(1334,627)
        for i,z in enumerate(rise):
            if i:self.assertTrue(0<z-rise[i-1]<=17)
            for v in (1500+62*i,1531+62*i,1562+62*i):
                for u in range(574,903,41):
                    h,nz=self.floor(-135411+(1334*u-627*v)/L,72602+(627*u+1334*v)/L)
                    self.assertGreater(z-h,2.,(u,v,z,h))
        self.assertIn('Frame(V(-134000,66746,0),V(-122270,72207,0))',(SRC/'SLEigerNord.inl').read_text())
        self.assertAlmostEqual(math.hypot(11730,5461),12939,delta=2.)

    def test_insel_entry_and_escape(self):
        # Only the measured façade can be cut. Keep a full capsule clear
        # through the centre, including both ends of the threshold.
        axis=math.hypot(818,369)
        u,v=818/axis,-369/axis
        def belongs(pt):
            x,y,z=pt
            x+=192288;y+=12271
            return abs(y*u-x*v)<.5 and -.5<=x*u+y*v<=898 and 4120<=z<=5440
        hits=[sum(all(belongs(pt) for pt in tri) for tri in survey_section((-201600,y),2))
              for y in (-25200,-12600)]
        self.assertEqual(sorted(hits),[0,2])
        corridor=(SRC/'SLInselExit.inl').read_text()
        self.assertIn('if(Removed==2)Indices=MoveTemp(Clean)',corridor)
        self.assertIn('306,594',corridor)
        for depth in range(-330,319,6):
            z=4446-(depth+300)/16 if depth<-300 else 4420-depth*(26/300 if depth<0 else 28/318)
            for x in (344,450,555):
                ground,nz=self.floor(-192288+u*x-v*depth,-12271+v*x+u*depth)
                self.assertLess(ground,z+2,(depth,x,ground,z))
                if depth==318:self.assertLess(abs(ground-z),24)
        recovery=(SRC/'SLRecovery.inl').read_text()
        for bit in ('SLRegion::Focus','OverlapBlockingTestByChannel','EnableInput(PC)','Age<5.', 'Grace=Now+5.'):
            self.assertIn(bit,recovery)

    def test_lighting_and_ridership(self):
        controller=(SRC/'SLRunner.cpp').read_text()
        transit=(SRC/'SLTramRide.inl').read_text()
        weather=(SRC/'SLWeather.h').read_text()
        network=(SRC/'SLBernStreet.h').read_text()
        field=(SRC/'SLField.cpp').read_text()
        self.assertIn('PostProcessSettings=P->View->PostProcessSettings',transit)
        self.assertIn('Grade.AutoExposureMinBrightness=4.f',controller)
        self.assertIn('Grade.AutoExposureMaxBrightness=13.5f',controller)
        self.assertIn('ContactShadowLength=12.f',network)
        for code in (weather,network):self.assertIn('FRotator(-24.,-47.,0.)',code)
        for token in ('MeshHome','SeatAlpha','FVector Anchor(J.SeatX,81.*SeatSide(J),101.)','GetSocketTransform','Run.Side()'):
            self.assertIn(token,transit)
        self.assertIn('Service->NextStop(D,Dir)',network)
        self.assertIn('ConnectTracks(Link)',(SRC/'SLTramService.inl').read_text())
        starts=list(map(float,field.split('Begins[Moving]={')[1].split('}')[0].split(',')))
        self.assertEqual(len(starts),10)
        for k in (0,1):
            row=sorted(v for i,v in enumerate(starts) if i%2==k and i not in (2,3))
            self.assertEqual([b-a for a,b in zip(row,row[1:]+[row[0]+30800])],[7700]*4)
        self.assertIn('Ahead-585.',field)
        self.assertIn('EntryClear && (End-At)*Dir<40.',field)

    def test_tram_boarding_levels(self):
        # Reconstruct both paths including the 2 m offset at the Hirschengraben curve.
        def unit(a,b):
            d=math.dist(a[:2],b[:2])
            return ((b[0]-a[0])/d,(b[1]-a[1])/d)
        rail=(SRC/'SLBernStreet.h').read_text().split('struct FNorthLine')[1]
        nodes=[tuple(map(float,x.split(','))) for x in re.findall(r'\{([-\d.,]+)\}',rail.split('const V Stops[]={')[1].split('};')[0])]
        r=points('BernPreview.h','TramRoute')
        u,v=unit((0,0),(5659,-1393));s=10858-.0859652*3000
        g=[(-92110+3000*u-s*v,-21346+3000*v+s*u,4221,*unit((0,0),(u+.0859652*v,v-.0859652*u)))]
        def scaled(i):
            x,y,z=r[i]
            a,b=unit(r[i-1],r[i])
            c,d=unit(r[i],r[i+1])
            f=200/(1+a*c+b*d)
            return (x-f*(b+d),y+f*(a+c))
        A,B,C=scaled(13),scaled(14),scaled(15)
        g.append((*B,3962,*unit(C,A)))
        g.append((*nodes[2],*unit(nodes[3],nodes[1])))
        g.append((*[(a+b)/2 for a,b in zip(nodes[22],nodes[23])],*unit(nodes[23],nodes[22])))
        k=len(nodes)-1;left=2450
        while left>math.dist(nodes[k-1][:2],nodes[k][:2]):
            left-=math.dist(nodes[k-1][:2],nodes[k][:2]);k-=1
        a,b=nodes[k],nodes[k-1];alpha=left/math.dist(a[:2],b[:2])
        g.append((*[x+(y-x)*alpha for x,y in zip(a,b)],*unit(a,b)))
        self.assertIn('SL_BOARDING_GUIDES platforms=%d',rail)
        # Validate nine door sides against the local survey. Hirschengraben
        # has a separate elevated deck, not captured by the bare earth file.
        pads=[(*p,-1) for p in g]
        pads.extend((x-v*400,y+u*400,z,u,v,1) for x,y,z,u,v in g[:2])
        bus=points('SLBus.inl','Route')
        for j in (1,len(bus)-2):
            pads.append((*bus[j],*unit(bus[j+1],bus[j-1]),-1))
        self.assertEqual(len(pads),9)
        layout=rail.split('Rise[9][10]={',1)[1].split('};',1)[0]
        rises=[tuple(map(float, row.split(','))) for row in re.findall(r'\{([-\d.,]+)\}',layout)]
        self.assertEqual([len(row) for row in rises],[10]*9)
        for idx,(x,y,z,u,v,side) in enumerate(pads):
            for i,dx in enumerate((-84,-42,0,42,84)):
                for j,dy in enumerate((210,264) if idx==4 else (250,304)):
                    a=63.5+side*dx
                    h,nz=self.floor(x+u*a-v*dy*side,y+v*a+u*dy*side)
                    self.assertLess(abs(z-h),30.)
                    self.assertGreater(nz,.94)
                    if idx!=1:
                        self.assertAlmostEqual(z+rises[idx][2*i+j],h,delta=1.)
        ride=(SRC/'SLTramRide.inl').read_text()
        offsets=list(map(float,ride.split('for(double Offset:{')[1].split('}')[0].split(',')))
        self.assertEqual(len(g),5)
        self.assertEqual(len(offsets),4)
        self.assertIn('Platform(W,P,Run,Landing)',ride)
        platform=ride.split('bool Platform(',1)[1].split('bool Enter(',1)[0]
        self.assertIn('const double Side=Run.Side()',platform)
        self.assertNotIn('J.Window',platform)
        for x,y,z,u,v in g:
            for side in (-1,1):
                for offset in offsets:
                    h,nz=self.floor(x+63.5*u-v*side*offset,y+63.5*v+u*side*offset)
                    self.assertLess(abs(h-z),25)
                    self.assertGreater(nz,.92)
                    self.assertGreater(offset-124,58)
            # All four landing centres must fit between carriage and far curb.
            self.assertTrue(all(202<offset<465 for offset in offsets))

    def test_bus_links_from_neighbourhood_lists(self):
        field=(SRC/'SLField.cpp').read_text()
        page=field.split('struct FAtlas {',1)[1].split('inline FAtlas Atlas;',1)[0]
        names=re.findall(r'TEXT\("([^"]+)"\)',field.split('static const FStop Stops[]={')[1].split('};',1)[0])
        transit=re.findall(r'TEXT\("([^"]+)"\)',page.split('TramStops[]={')[1].split('};',1)[0])
        self.assertIn('!Transit() &&',page.split('bool HasBusLink',1)[1].split('}',1)[0])
        self.assertIn('HasBusLink(Order[Offset+Hovered])',page)
        self.assertIn('BusHit=X>=BusX && X<BusX+BusWidth',page)
        self.assertIn('Panel(Map.BusX,Y+6,Map.BusWidth,35',field)
        left,width=map(int,re.search(r'BusX=(\d+),BusWidth=(\d+)',page).groups())
        self.assertGreater(left,590+155)
        self.assertLess(left+width,883)  # separate from the ordinary "Los" action
        for order in (list(reversed(names)),sorted(names)):
            for stop,name in enumerate(('Wander','Sulgenau')):
                offset,row=divmod(order.index(name),8)
                place=order[offset*8+row]
                self.assertEqual(transit.index(place)-5,stop)
                for w,h in ((1024,768),(1280,720),(1440,900),(3024,1964),(2560,1080)):
                    scale=min(w/1000,h/650)
                    for x,link in ((590,False),(left+width/2,True),(900,False)):
                        mx=round((x-500)*scale+.5*w)
                        my=round((163+row*51-325)*scale+.5*h)
                        px=(mx-.5*w)/scale+500
                        py=(my-.5*h)/scale+325
                        self.assertEqual(int((py-140)//51),row)
                        self.assertEqual(left<=px<left+width and 146<=py-row*51<181,link)
        self.assertIn('GetNetMode()==NM_Standalone && NewPlayer->IsLocalPlayerController()',field)
        self.assertIn('AddTickPrerequisiteActor(NewPlayer)',field)
        self.assertIn('RemoveTickPrerequisiteActor(Exiting)',field)
        solo=field.split('void Update(ASLFieldState* Field, UWorld* World)',1)[1].split('void ASLGameMode::Tick',1)[0]
        self.assertLess(solo.index('NM_Standalone && Field->Phase==ESLRound::Explore'),solo.index('Tram::Update(Player,PC,World)'))
        runner=(SRC/'SLRunner.cpp').read_text()
        lan=runner.split('if(GetNetMode()!=NM_Standalone)',1)[1].split('else if(bJoinAddress)',1)[0]
        self.assertIn('Press(EKeys::T)',lan)
        self.assertIn('SL_BOARD unavailable mode=LAN',lan)
        self.assertNotIn('Tram::Update',lan)

    def test_line_19_map_approach_on_both_platforms(self):
        field=(SRC/'SLField.cpp').read_text()
        route=points('SLBus.inl','Route')
        go=field.split('bool Go(UWorld*',1)[1].split('void Filter(',1)[0]
        service=(SRC/'SLTramService.inl').read_text()
        shifts,sides=[list(map(float,service.split(name+'[]={',1)[1].split('}',1)[0].split(',')))
                       for name in ('BusShifts','BusOffsets')]
        self.assertIn('for(double Shift:Service->BusShifts)',go)
        self.assertIn('Destination(W,Row,Service->BusOffsets[K],Shift)',go)
        self.assertIn('Frame.Base+Frame.Along*(63.5+Shift)+Frame.Out*Side',field)
        self.assertIn('const V Out=V(-Along.Y,Along.X,0.)*Side()',service)
        self.assertEqual(len(shifts)*len(sides),6)
        for i in (1,len(route)-2):
            x,y,z=route[i]
            # FNorthLine samples an equal axle distance on each side of the stop.
            def direction(other):
                d=math.dist(other[:2],(x,y))
                return (other[0]-x)/d,(other[1]-y)/d
            a,b=direction(route[i-1]),direction(route[i+1])
            u,v=((p-q)/math.dist(a,b) for p,q in zip(a,b))
            for shift in shifts:
                for side in sides:
                    self.assertTrue(334+35 < 195+side < 544-35)  # kerb, capsule, bench
                    self.assertLessEqual(math.hypot(shift,side-265),415)
                    for j in range(11):
                        # Walk each fallback back to the centre of the boarding marker.
                        along=63.5+shift*j/10
                        across=265+(side-265)*j/10
                        ground,nz=self.floor(x+u*along+v*across,y+v*along-u*across)
                        self.assertLess(abs(ground-z),10)
                        self.assertGreater(nz,.96)
            # A stationary walker blocking both centre choices must leave a side option.
            for walker in sides:
                free=[(s,d) for s in shifts for d in sides if math.hypot(s,d-walker)>=75]
                self.assertTrue(free)
                self.assertTrue(all(s!=0 for s,d in free))

    def test_transit_filter_and_positions(self):
        field=(SRC/'SLField.cpp').read_text()
        labels=re.findall(r'TEXT\("([^"]+)"\)',field.split('TramStops[]={')[1].split('};',1)[0])
        names=re.findall(r'TEXT\("([^"]+)"\)',field.split('static const FStop Stops[]={')[1].split('};',1)[0])
        self.assertEqual(labels,['Tramperron','Hirschengraben','Kocherpark','Hasler','Eigerplatz','Wander','Sulgenau','Tramremise Weissenbühl'])
        for name in labels:
            self.assertEqual(names.count(name),1)
        self.assertIn('Sort==Timetable',field)
        self.assertIn('Transit() && Row>=0 && Row<7',field)
        self.assertIn('Pages()>1 && Y>=559.',field)
        self.assertIn('Row>=5?2:(Row<2 && SharedLine==9?0:1)',field)
        self.assertIn('Pending=INDEX_NONE; SharedLine=LineHit;',field)
        for line in (3,9):
            routes=[2 if i>=5 else 0 if i<2 and line==9 else 1 for i in range(7)]
            self.assertEqual(routes[:2],[0,0] if line==9 else [1,1])
            self.assertEqual(routes[2:],[1,1,1,2,2])
            for i,run in enumerate(routes):
                self.assertLessEqual(i if i<5 else i-5,(1,4,1)[run])
        for left in (786,874):
            self.assertIn('X>='+str(left)+'. && X<'+str(left+80)+'.',field)
        self.assertIn('Panel(X,558,80,36',field)
        self.assertIn('DoorCrossing(SLLanes::Ride::Session(W),Hit.ImpactPoint',field)
        self.assertIn('if(Row==4)Side=FMath::Min(280.,Side)',field)
        self.assertIn('if(Row==4 && Side>292.)break',field)
        # Drawing and hit testing share the same tab geometry, including narrow viewports.
        tabs=re.findall(r'TEXT\("([^"]+)"\)',field.split('TCHAR* Tabs[]={',1)[1].split('};',1)[0])
        self.assertEqual(tabs,['Neueste','Nähe','A – Z','ÖV','Wege'])
        start,pitch,span=map(int,re.search(r'TabX=(\d+),TabPitch=(\d+),TabWidth=(\d+)',field).groups())
        for snippet in ('Left=TabX+K*TabPitch','Left=Map.TabX+J*Map.TabPitch',
                        'X>=Left && X<Left+TabWidth','Panel(Left,86,Map.TabWidth,36'):
            self.assertIn(snippet,field)
        self.assertGreaterEqual(start,544)
        self.assertLess(span,pitch)
        self.assertLessEqual(start+pitch*(len(tabs)-1)+span,954)
        for width,height in ((1280,800),(1440,900),(1920,1080),(2560,1080),(1024,768)):
            scale=min(width/1000,height/650)
            for tab in range(len(tabs)):
                for at in (1,span/2,span-1):
                    x=round((width-1000*scale)/2+(start+pitch*tab+at)*scale)
                    screen=(x-width/2)/scale+500
                    self.assertEqual([k for k in range(len(tabs)) if 0<=screen-start-pitch*k<span],[tab])

    def test_shuttle_distance_on_return(self):
        service=(SRC/'SLTramService.inl').read_text()
        self.assertIn('FMath::Abs(Turn-Distance)+FMath::Abs(Turn-Target)',service)
        self.assertIn('if(Here==Index)return 0;',service)
        # A tram leaving the middle stop has to reverse at the terminus before returning.
        for distance in range(101,999,23):
            for sign in (1,-1):
                turn=1000 if sign>0 else 100
                for target in (100,530,1000):
                    position=distance
                    direction=sign
                    stepped=0
                    while position!=target:
                        if position in (100,1000):
                            direction=-direction
                        position+=direction
                        stepped+=1
                        self.assertLess(stepped,1801)
                    expected=abs(target-distance) if (target-distance)*sign>=0 else abs(turn-distance)+abs(turn-target)
                    self.assertEqual(stepped,expected)

    def test_shuttle_door_interlock(self):
        code=(SRC/'SLTramService.inl').read_text()
        ride=(SRC/'SLTramRide.inl').read_text()
        street=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Service->Step(D,Wait,Dir,Served,Dt)',street)
        self.assertIn('Wait>.85 && Open>.96',code)
        self.assertIn('Wait>.8?1.:0.,Dt,1.7',code)
        self.assertIn('Panel.TramLeaf(I,Service->Side())',street)
        self.assertIn('Shell.TramLeaf(I,-Service->Side())',street)
        for rate in (10,15,24,30,60,90,144):
            for dwell in (6,9):
                dt=1./rate
                gap=opened=0
                for frame in range(rate*dwell):
                    wait=dwell-frame*dt
                    gap=min(1,max(0,gap+(1.7 if wait>.8 else -1.7)*dt))
                    if wait>.85 and gap>.96:
                        opened+=dt
                        self.assertGreater(120*gap*gap*(3-2*gap),112)
                self.assertAlmostEqual(gap,0)
                self.assertGreater(opened,dwell-1.65)
        for check in ('OverlapBlockingTestByChannel','SweepSingleByChannel','DoorCrossing','Floor(W,Test',
                      'Run.AtDoor()', 'SetActorEnableCollision(true)','P->EnableInput(PC)','MOVE_Walking'):
            self.assertIn(check,ride)
        self.assertIn('Previous==Ticket',ride)
        self.assertIn('Waiting.Get()==P',ride)

    def test_museum_benches_and_exhibits(self):
        grid=(SRC/'BernPreview.h').read_text()
        self.assertEqual(grid.count('#include "SLTramMuseum.inl"'),2)
        self.assertIn('if(Seat==57 || Seat==58)return 135.1934;',grid)
        for (x,y,z),u,back in zip(points('BernPreview.h','Seats')[57:],(206,1330),(-2778,-2688)):
            dx,dy=x+142777,y-125377
            self.assertAlmostEqual(-.704715908*dx-.709489598*dy,u,delta=.1)
            d=.709489598*dx-.704715908*dy
            self.assertGreater(back-(d-67),50)
            self.assertLess(abs(d-back),20)
            self.assertEqual(z,4204)
        guide=(SRC/'SLMuseumVisit.inl').read_text()
        signs=re.findall(r'\{(\d+),(-\d+)\}',guide)
        self.assertEqual(len(signs),4)
        for i,(u,d) in enumerate(signs):
            for v,y in signs[:i]:
                self.assertGreater(math.hypot(int(u)-int(v),int(d)-int(y)),316)
        self.assertNotIn('cash',guide.split('namespace Museum')[1])

    def test_belp_passage_and_foyer(self):
        skin=(SRC/'SLHaslerMarkt.inl').read_text()
        self.assertIn('Frame(C,A)',skin)
        self.assertIn('HaslerStop.HaslerMarkt();',(SRC/'SLBernStreet.h').read_text())
        self.assertAlmostEqual(math.dist((-142727,20165),(-143452,21475)),1497,delta=1)
        for x,y,z in samples([(-142946,19694,2609),(-142404,19994,2641)],10):
            h,nz=self.floor(x,y)
            self.assertGreater(nz,.87)
            self.assertLess(abs(h-z),32)

    def test_kornhaus_foyer_and_terrace(self):
        site=(SRC/'SLKornhausFoyer.inl').read_text()
        self.assertIn('if(CompleteKH)Indices=MoveTemp(KeptKH)',site)
        self.assertIn('K==0 || K==2 || K==4 || K==6',site)
        c,s=1259/math.hypot(1259,5797),5797/math.hypot(1259,5797)
        def local(p):
            x,y,z=p
            x+=33792
            y+=21827
            return c*x-s*y,s*x+c*y,z
        def height(u,d):
            return self.floor(-33792+c*u+s*d,-21827-s*u+c*d)[0]
        walls=[list(map(local,tri)) for tri in survey_section((-37800,-25200),2)]
        self.assertIn('Segment(FVector(-33792,-21827,0),FVector(-32533,-27624,0),742)',site)
        self.assertIn('Paint(12,1986,5521,75,578)',site)
        terrace=site.split('void KornhausTerrasse()')[1]
        tables=list(map(float,terrace.split('for(double U:{')[1].split('})')[0].split(',')))
        self.assertEqual(len(tables),5)
        for k in range(9):
            centre=444+631*k
            hits=[a for a in walls if all(abs(u-centre)<235 and -55<d<-16 for u,d,z in a)
                  and min(p[2] for p in a)==3608 and max(p[0] for p in a)-min(p[0] for p in a)>405]
            self.assertEqual(len(hits),2,k)
            self.assertLess(min(q[0] for a in hits for q in a),centre-220)
            self.assertGreater(max(q[0] for a in hits for q in a),centre+220)
            for d in range(-1380,35,21):
                for u in range(centre-290,centre+291,29):
                    self.assertLess(height(u,d),3924)
            if k in (0,2,4,6):
                self.assertGreater(min(abs(centre-u) for u in tables),239)
                for dx in range(-100,101,10):
                    u=centre+dx
                    steps=[height(u,165),3898 if k==4 else 3891,3908,3924]
                    for a,b in zip(steps,steps[1:]):
                        self.assertLessEqual(b-a,24)
                        self.assertGreater(b,a)
                    for d in range(40,165,4):
                        self.assertLess(height(u,d),steps[1 if d>=98 else 2])
        for y in (-25200,-37800):
            seam=[p[2] for a in survey_section((-37800,y),0) for p in a if p[:2]==(-32600,-25200)]
            self.assertEqual(set(seam),{3913.})
        self.assertEqual(self.floor(-32600,-25200)[0],3870)
        self.assertEqual(self.floor(-32800,-25400)[0],3878)

    def test_aarbergerhof_tunnel_and_glass_roof(self):
        site=(SRC/'SLPassageLokal.inl').read_text()
        self.assertIn('WellFragments(HofTri,HofKeep',site)
        c,s=247/math.hypot(247,80),80/math.hypot(247,80)
        def local(p):
            x,y,z=p
            x+=70274.5
            y+=37538
            return c*x+s*y,c*y-s*x,z
        walls=[list(map(local,a)) for a in survey_section((-75600,-37800),2)]
        for lo,hi,w in [(-4,4,115),(2140,2205,219),(2948,3133,232)]:
            cuts=[a for a in walls if all(lo<=v<=hi for _,v,_ in a)
                  and min(q[0] for q in a)<w and max(q[0] for q in a)>-w
                  and min(q[2] for q in a)<4290 and max(q[2] for q in a)>4010]
            self.assertEqual(len(cuts),2,(lo,hi))
        roof=[list(map(local,a)) for a in survey_section((-75600,-37800),1)]
        cuts=[a for a in roof if all(z==4781 for _,_,z in a)
              and min(q[0] for q in a)<121 and max(q[0] for q in a)>-121
              and min(q[1] for q in a)<2060 and max(q[1] for q in a)>78]
        self.assertEqual(len(cuts),8)
        for v in range(-600,3057,11):
            for u in (-80,0,80):
                base=self.floor(-70274.5+c*u-s*v,-37538+s*u+c*v)[0]
                self.assertLess(base,3999+43*max(0,min(1,v/2180)),(u,v))

    def test_wabern_gallery_and_approaches(self):
        site=(SRC/'SLSuedOrtskern.inl').read_text()
        self.assertIn('if(Porch.Num()==5)',site)
        wall=survey_section((-25200,189000),2)
        faces=[a for a in wall if all(-18334<=x<=-16792 and 5008<=z<=5777 and
               abs((x+16792)*1030-(y-199818)*1542)<=120 for x,y,z in a)]
        self.assertEqual(len(faces),5)
        c,s=-1542/math.hypot(1542,1030),-1030/math.hypot(1542,1030)
        def level(u,d):
            return self.floor(-16792+c*u-s*d,199818+s*u+c*d)[0]
        steps=re.findall(r'Flight\((-?\d+),(-?\d+),(\d+),(\d+),(\d+)\);',site)
        self.assertEqual(len(steps),2)
        for spec in steps:
            l,r,n,run,rise=map(int,spec)
            for u in range(l+42,r-40,10):
                for i in range(n):
                    for offset in (0,run/2,run):
                        self.assertLess(level(u,460+i*run+offset),5430-rise*(i+1))
                self.assertLess(5430-n*rise-level(u,460+n*run+1),26)

    def test_gerberngasse_front_and_side_doors(self):
        site=(SRC/'SLMatteGasse.inl').read_text()
        self.assertIn('WellFragments(Tri,ShopKept',site)
        self.assertIn('Box(Stone,427,572,-266,-224,191,222)',site)
        def local(p):
            x,y,z=p
            x-=40510
            y+=11332
            return -.6*x+.8*y,-.8*x-.6*y,z
        walls=[list(map(local,t)) for t in survey_section((37800,-12600),2) if min(p[2] for p in t)<=220]
        for n,check in [(33,lambda u,d:-1<=u<=686 and abs(d)<=1.4),
                        (2,lambda u,d:-246<=d<=1 and abs(u-685+.09625*d)<=1.4),
                        (2,lambda u,d:715<=u<=911 and abs(d+286.2-.117*(u-716.6))<=1.4),
                        (2,lambda u,d:-1766<=d<=-263 and abs(u-909.8+.11859*(d+263.6))<=1.4)]:
            self.assertEqual(sum(all(check(u,d) for u,d,z in a) for a in walls),n)
        for centre,start in ((490,10),(813,-225)):
            for d in range(start,-526,-5):
                for u in (centre-36,centre,centre+36):
                    self.assertLess(self.floor(40510-.6*u-.8*d,-11332+.8*u-.6*d)[0],-24,(u,d))

    def test_werdt_passage_entry_to_entry(self):
        source=(SRC/'SLWerdt.inl').read_text()
        edges=re.findall(r'Segment\(FVector\((-?\d+),(-?\d+),0\),FVector\((-?\d+),(-?\d+),0\),73[5-8]',source)
        self.assertEqual(len(edges),5)
        length=0.
        last=(-77530,-27531)
        for edge in edges:
            x,y,a,b=map(int,edge)
            self.assertEqual((x,y),last)
            last=(a,b)
            span=math.hypot(a-x,b-y)
            length+=span
            for i in range(math.ceil(span/13)):
                u=i*13/span
                for d in (-42,0,42):
                    h,nz=self.floor(x+u*(a-x)-d*(b-y)/span,y+u*(b-y)+d*(a-x)/span)
                    self.assertGreater(nz,.92)
        self.assertEqual(last,(-76495,-15710))
        self.assertAlmostEqual(length,12121.,delta=4.)

    def test_city_pack_footprints(self):
        code=(SRC/'BernPreview.h').read_text()
        card=code.split('static constexpr FPavementSite Sites[]={')[1].split('};')[0]
        items=re.findall(r'\{(-?\d+),(-?\d+),(-?[\d.]+),-?\d+,TEXT\("(\w+)"\),(\d+),(\d+)\}',card)
        self.assertEqual(len(items),84)
        self.assertIn('Path.ResolveObject()',code)
        self.assertIn('Hit.ImpactNormal.Z<.992',code)
        self.assertIn('Film->GetMaterial()->MaterialDomain!=MD_DeferredDecal',code)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        lookup=dict(re.findall(r'Strcmp\(Short,TEXT\("(\w+)"\)\)==0\)return TEXT\("(/Game/CityDecalPack/[^"]+)"\)',code))
        pack=ROOT/'Content/CityDecalPack'
        for key,path in lookup.items():
            self.assertTrue(path.endswith('_'+key))
            self.assertIn('+Map='+path,cfg)
            if not (pack/'Materials/M_CityDecal.uasset').is_file():
                continue
            instance=pack/(path.split('/CityDecalPack/')[1]+'.uasset')
            data=instance.read_bytes()
            self.assertIn(b'/Game/CityDecalPack/Materials/M_CityDecal',data)
            for channel in ('BaseColor','Normal','Roughness'):
                texpath=path.replace('/Materials/','/Textures/').replace('/MI_Decal_','/Decal_')+'_'+channel
                self.assertIn(texpath.encode(),data)
                self.assertTrue((pack/(texpath.split('/CityDecalPack/')[1]+'.uasset')).is_file())
        sites=[]
        for x,y,z,key,w,h in items:
            self.assertIn(key,lookup)
            x,y,z=int(x),int(y),float(z)
            radius=.5*math.hypot(int(w),int(h))
            self.assertGreater(min(x%12600,12600-x%12600,y%12600,12600-y%12600),radius+12)
            self.assertTrue(all(math.dist((x,y),p)>3900 for p in sites))
            sites.append((x,y))
            ground,n=self.floor(x,y)
            self.assertAlmostEqual(ground,z,delta=.006)
            self.assertGreaterEqual(n,.993)
            gx=(self.floor(x+2,y)[0]-ground)/2
            gy=(self.floor(x,y+2)[0]-ground)/2
            for k in range(12):
                dx=radius*math.cos(k*math.pi/6)
                dy=radius*math.sin(k*math.pi/6)
                q,n=self.floor(x+dx,y+dy)
                self.assertLess(abs(ground+dx*gx+dy*gy-q),1.91)
                self.assertGreaterEqual(n,.993)

    def test_progr_wintergarten_and_red_steps(self):
        code=(SRC/'SLProgr.inl').read_text()
        self.assertIn('Deck=4041.,Landing=4026.',code)
        self.assertIn('Landing-16.*(I+1)',code)
        self.assertIn('924./11.',code)
        self.assertIn('Mode==682',(SRC/'BernPreview.h').read_text())
        length=math.hypot(1389,1171)
        def h(u,d):
            x=-62034+(1389*u-1171*d)/length
            y=-42246+(1171*u+1389*d)/length
            self.assertEqual(y//12600,-4)
            self.assertIn(x//12600,(-5,-6))
            return self.floor(x,y)[0]
        for x in range(-2764,-1840,7):
            for y in range(134,503,8):
                self.assertLess(h(x,y)+1.1,4041)
        for x in range(-1808,-1550,9):
            last=4026
            for y in range(218,731):
                z=4026 if y<504 else 4026-16*(1+(y-504)//45) if y<729 else h(x,y)
                self.assertGreaterEqual(z+.01,h(x,y))
                self.assertLessEqual(abs(last-z),18.)
                last=z
        self.assertGreater(450-50-(185+50),157)
        self.assertGreater(4284-4041,220)
        self.assertGreaterEqual(729-504,5*42)
        self.assertIn('SM_CoffeMug.SM_CoffeMug',code)

    def test_eigerpark_gravel_and_seat_exits(self):
        source=(SRC/'SLEigerpark.inl').read_text()
        nodes=[tuple(map(float,row.split(','))) for row in re.findall(r'\{([-0-9.,]+)\}',source.split('double Nodes[][3]={')[1].split('};')[0])]
        ix=list(map(int,re.findall(r'\d+',source.split('uint8 Tri[]={')[1].split('};')[0])))
        self.assertEqual(len(ix),249)
        area=0.
        for i in range(0,len(ix),3):
            a,b,c=[nodes[ix[i+j]] for j in range(3)]
            area+=abs((b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0]))*.00005
            for p in range(9):
                for q in range(9-p):
                    x,y,z=[(u*p+v*q+w*(8-p-q))*.125 for u,v,w in zip(a,b,c)]
                    level=self.floor(x-158675,y+50550)[0]
                    self.assertTrue(1.62<z-level<1.88,(x,y,z-level))
        self.assertAlmostEqual(area,374.85,delta=.1)
        seats=points('BernPreview.h','Seats')[39:52]
        yaw=(SRC/'BernPreview.h').read_text().split('double LocalYaw39[]={')[1].split('};')[0]
        angles=list(map(float,yaw.split(',')))
        self.assertEqual((len(seats),len(angles)),(13,13))
        for (x,y,z),angle in zip(seats,angles):
            for radius in (0,67,110):
                theta=math.radians(angle)
                h,n=self.floor(x+radius*math.cos(theta),y+radius*math.sin(theta))
                self.assertGreater(n,.8)
                self.assertLess(abs(h-z),28.)

    def test_laeuferplatz_and_church_access(self):
        walk=math.hypot(643,766)
        original={p for tri in survey_section((37800,-37800),0) for p in tri}
        affected=[]
        for x,y,z in original:
            u=((x-44993)*643+(y+33237)*766)/walk
            d=((y+33237)*643-(x-44993)*766)/walk
            if abs(u)<628 and -430<d<440 and 320<z<429:
                affected.append((u,d))
                self.assertLess(abs((362+.011*u+.012*d)-z),71)
        self.assertEqual(len(affected),28)
        header=(SRC/'BernPreview.h').read_text()
        self.assertIn('Emplace(45326,-33374,D[4]*20.)',header)
        self.assertIn('Mode==683',header)
        self.assertIn('for(int K=0;K<12;++K)',(SRC/'SLDreifaltigkeit.inl').read_text())
        for k in range(161):
            x,y=-91664-1263*k/160,15548+999*k/160
            z,n=self.floor(x,y)
            self.assertTrue(3500<z<3700 and n>.81,(k,z,n))

    def test_wanderer_openings_and_entry(self):
        mesh=survey_section((-126000,100800),2)
        for x,y,a,b,width in ((-117139,110705,.0489430896,-.9988015689,552),
                              (-117189,110149,.0616111253,-.9981002301,325)):
            def on_plane(p):
                u,d=p[0]-x,p[1]-y
                return abs(d*a-u*b)<=.5 and -.5<=u*a+d*b<=width
            hits=[tri for tri in mesh if all(on_plane(p) for p in tri)]
            self.assertEqual(len(hits),2)
            self.assertEqual({p[2] for tri in hits for p in tri},{2679,4245})
        cafe=(SRC/'SLCafeWander.inl').read_text()
        self.assertIn('CafePlanes[0]==2 && CafePlanes[1]==2',cafe)
        self.assertIn('Box(Stone,273,475,98,138,3036,3075)',cafe)
        for u in range(329,414,6):
            z=3107
            for d in range(-305,280):
                h,n=self.floor(-117139+.0489430896*u+.9988015689*d,110705-.9988015689*u+.0489430896*d)
                level=3107 if d<58 else 3091 if d<98 else 3075 if d<138 else h
                self.assertGreaterEqual(level,h)
                self.assertLessEqual(abs(level-z),24)
                self.assertGreater(3340-level,215)
                z=level
        self.assertGreater(491-23-(159+121),2*42+80)

    def test_bellevue_portico_and_floor(self):
        mesh=survey_section((-50400,0),2)
        def north(q):
            return -40649<=q[0]<=-37718 and -2016<=q[1]<=-2010 and q[2] in (3792,5958)
        cut=[tri for tri in mesh if all(north(q) for q in tri)]
        self.assertEqual(len(cut),6)
        code=(SRC/'BernPreview.h').read_text()
        self.assertIn('Indices.Num()-HotelKept.Num()==18',code)
        self.assertIn('Block(432*S,-471,F+201,304,7,201)',(SRC/'SLBellevue.inl').read_text())
        for x in range(-39274,-39087,11):
            for d in range(-1550,181,5):
                h,n=self.floor(x,-2011-d)
                level=4206 if d<=48 else 4206-8*(d-48)/132
                self.assertGreater(level,h)
                if d==180:self.assertLess(level-h,9)

    def test_bear_channel_in_bank(self):
        path=points('SLBernStreet.h','BearBank')[:11]
        path[-1]=tuple(a+(b-a)*1050/1220 for a,b in zip(path[-2],path[-1]))
        self.assertLess(path[-1][1],-6500)
        self.assertAlmostEqual(sum(math.dist(p,q) for p,q in zip(path,path[1:])),10239,delta=4)
        for p,q in zip(path,path[1:]):
            steps=math.ceil(math.dist(p,q)/10)
            for i in range(steps+1):
                x,y,z=[a+(b-a)*i/steps for a,b in zip(p,q)]
                self.assertLess(self.floor(x+550,y)[0],z-92)
                self.assertGreater(self.floor(x+1320,y)[0],z-92)

    def test_park_south_connection(self):
        h=(SRC/'SLBernStreet.h').read_text()
        low,high=ParkService.anchors()
        west,east,north,south,divide=map(float,re.search(
            r'West=([\d.]+),East=([\d.]+),North=(-[\d.]+),South=(-[\d.]+),Divide=(-[\d.]+)',h).groups())
        self.assertEqual(low[0]-110-west,2)
        self.assertEqual(east-high[0]-110,2)
        self.assertTrue(divide+103<low[1]<south-103)
        self.assertGreater(divide-north,200)
        rise=(high[2]-low[2])/120
        step=(east-west-11*80)/120
        self.assertLess(math.degrees(math.atan2(rise,step)),35)
        self.assertIn('if(Bank && S<0.)',h)
        self.assertIn('(-6510.-GA.Y)',h)
        self.assertIn('(-5940.-GA.Y)',h)
        # Check corners and centre of the moving deck against actual terrain.
        for i in range(101):
            x,y,z=[a+(b-a)*i/100 for a,b in zip(low,high)]
            for dx in (-110,0,110):
                for dy in (-103,0,103):
                    self.assertLess(self.floor(x+dx,y+dy)[0],z)
        for i in range(12):
            for j in range(11):
                x=west+i*(10*step+80)+j*step
                z=(10*i+j)*rise
                for y in (north+15,divide-15,(divide+north)/2):
                    self.assertLess(self.floor(x,y)[0],z)
        for x in range(57910,58301,10):
            z=high[2]+max(0,x-58100)*.2
            for y in range(int(north),int(south)+1,25):
                gap=z-self.floor(x,y)[0]
                self.assertGreater(gap,0)
                if x==58300:
                    self.assertLess(gap,40)


    def test_schweizerhof_entries(self):
        h=(SRC/'SLQuartiere.inl').read_text()
        def row(name):
            return list(map(float,re.search(name+r'\[\]=\{([^}]+)\}',h).group(1).split(',')))
        edges=list(zip(row('U'),row('H')))
        c,s=1176/math.hypot(1176,4761),4761/math.hypot(1176,4761)
        self.assertIn('Frame(V(-83839,-26628,0),V(-82663,-21867,0))',h)
        self.assertIn('Q.Z-3900.:Edge==1?4520.-Q.Z',h)
        for mid,end,top in [(751,-882,4103),(2452,-1048,4103),(4050,-1250,4147)]:
            self.assertGreater(min(abs(mid-p) for p in row('AxisU')),58+35)
            for x in (mid-35,mid,mid+35):
                z=next(a+(b-a)*(x-i)/(j-i) for (i,a),(j,b) in segments(edges) if i<=x<=j)
                last=None
                for y in [*range(310,end,-10),end]:
                    g,_=self.floor(-83839+c*x-s*y,-26628+s*x+c*y)
                    walk=z-40*max(0,y-10)/149+(top-z)*min(1,max(0,-446-y)/190)
                    if y<=10:self.assertGreater(walk,g)
                    foot=max(g,walk) if y<=159 else g
                    if last is not None:self.assertLess(abs(foot-last),5)
                    self.assertLess(foot+180,4380)
                    last=foot
            for cy in (-37800,-25200):
                for tri in survey_section((-88200,cy),2):
                    u,v,w=zip(*[((a+83839)*c+(b+26628)*s,(b+26628)*c-(a+83839)*s,d) for a,b,d in tri])
                    if cy==-25200 and min(u)>=-1 and max(u)<4906 and min(v)>=-23 and max(v)<=1:continue
                    self.assertTrue(max(u)<mid-35 or min(u)>mid+35 or max(v)<end-35 or min(v)>345 or max(w)<4030 or min(w)>4340,tri)

    def test_cold_start_and_movement_budget(self):
        runner=(SRC/'SLRunner.cpp').read_text()
        grid=(SRC/'BernPreview.h').read_text()
        move=float(re.search(r'MaxSimulationTimeStep=([.0-9]+)f',runner).group(1))
        loops=int(re.search(r'MaxSimulationIterations=(\d+)',runner).group(1))
        self.assertLessEqual(move,.025)
        self.assertGreaterEqual(move*loops,.400)
        startup=runner.split('if(bStartup && Person){',1)[1].split('#endif',1)[0]
        self.assertIn('FMaterial::FinishCompilation(',startup)
        self.assertNotIn('FinishAllCompilation',startup)
        self.assertIn('Pending.AddUnique(Resource)',startup)
        self.assertIn('Grid->StreetWarmup=UAssetManager::GetStreamableManager().RequestAsyncLoad(',grid)
        self.assertIn('Before<NextDistantWorkAt',grid)
        self.assertIn('if(AllowTrim && Near>=FMath::Square(22600.)',grid)

    def test_resident_timers_never_block_on_crowd_packages(self):
        field = (SRC/'SLField.cpp').read_text()
        callback = field.split('FTimerDelegate Move=FTimerDelegate::CreateWeakLambda(A,',1)[1].split('SetTimer(Timer,Move,',1)[0]
        for forbidden in ('LoadObject<','TryLoad(', 'WaitUntilComplete(', 'LoadSynchronous('):
            self.assertNotIn(forbidden,callback)
        for clip in ('AS_Ta_Da','AS_Thumbs_Up'):
            self.assertEqual(field.count('/Animations/'+clip+'.'),1)
        self.assertIn('Handle->HasLoadCompleted()',field)
        self.assertIn('Signalling?Gesture:CrowdClips->Idle.Get()',callback)
        self.assertIn('Waiting?CrowdClips->Idle.Get():CrowdClips->Walk.Get()',callback)
        self.assertIn('CrowdClips->QueueGestures();',field)

    def test_travel_apron_and_facade_prefetch(self):
        grid = (SRC/'BernPreview.h').read_text()
        half = 6300.
        apron = float(re.search(r'Abs\(P.X-C.Centre.X\)>([\d.]+)',grid).group(1))
        trim = float(re.search(r'TrimDist=FMath::Square\(([\d.]+)\)',grid).group(1))
        cull = float(re.search(r'Trim->SetCullDistance\(([\d.]+)f\)',grid).group(1))
        self.assertGreater(trim, cull + math.hypot(half,half))
        for step in range(0,12601,50):
            for delta in (-2800,0,2800):
                cell = ((step+delta)//12600)*12600 + half
                self.assertLessEqual(abs(step-cell),apron)
        self.assertIn('C.Planted=C.Detailed=false',grid)
        self.assertIn('if(Buildings)DetailCell(Work,true); else if(Trees)PlantCell(Work,true); else Load(Work,true);',grid)
        self.assertIn('if(Next && Best<FMath::Square(15000.))Load(*Next);',grid)
        self.assertIn('!DecorTask.IsCompleted()',grid)
        self.assertNotIn('DecorTask.Wait',grid)
        self.assertIn('Grid->PumpDecor()',grid)

    def test_station_spawn_and_neighbouring_tile(self):
        # The wrong cached collision made the player sink roughly a metre.
        z, nz = self.floor(-88013, -17978)
        self.assertAlmostEqual(z, 4153.7, delta=1.)
        self.assertGreater(nz, .80)
        other, _ = self.floor(-88013 + 50400, -17978)
        self.assertGreater(abs(other-z), 24.)
        code = (SRC/'SLField.cpp').read_text()
        for place in ('Bahnhofplatz','Bahnhofhalle','Hauptunterführung','Perron 3/4'):
            self.assertRegex(code, r'TEXT\("' + place + r'"\),[0-9.]+,true\}')
        visit = code.split('if(Stop.bStationFloor)',1)[1].split('P->TeleportTo',1)[0]
        for check in ('IsWalkable(H)', 'Target.Z)<=24.', 'OverlapBlockingTestByChannel'):
            self.assertIn(check,visit)

    def test_bern_collision_sections_committed_before_registration(self):
        header = (SRC/'SLBernMesh.h').read_text()
        for key in ('GetMeshId','Vertex.Position','Vertex.UV0','ProcIndexBuffer.GetData()'):
            self.assertIn(key, header)
        for name, sections in [('BernPreview.h','0,1,2,6,7,24,25,31'),('SLBernStreet.h','Stone,Slate')]:
            part = (SRC/name).read_text().split('NewObject<USLBernMesh>',1)[1].split('Mesh->RegisterComponent()',1)[0]
            self.assertIn('FinishBernCollision({'+sections+'});',part)
            self.assertNotIn('bUseAsyncCooking=true',part.replace(' ',''))

    def test_fab_coating_and_hero_startup(self):
        street = (SRC/'SLBernStreet.h').read_text()
        self.assertIn('Tex->IsCompiling()',street)
        self.assertIn('CoatingReady(Source)',street)
        self.assertIn('SL_AVATAR_COLOURS',(SRC/'SLRunner.cpp').read_text())
        self.assertIn('OnWorldBeginPlay.AddWeakLambda',(SRC/'SLField.cpp').read_text())

    @classmethod
    def setUpClass(cls):
        cls.grid = terrain()

    def floor(self, x, y):
        for a, b, c in self.grid[x // 200, y // 200]:
            ux, uy, uz = (v - w for v, w in zip(b, a))
            vx, vy, vz = (v - w for v, w in zip(c, a))
            d = ux * vy - uy * vx
            if abs(d)<1.e-9:
                continue
            s = ((x - a[0]) * vy - (y - a[1]) * vx) / d
            t = (ux * (y - a[1]) - uy * (x - a[0])) / d
            if min(s, t, 1 - s - t) >= -1.e-7:
                slope = math.hypot(uz * vy - vz * uy, ux * vz - vx * uz) / abs(d)
                return a[2] + s * uz + t * vz, 1 / math.hypot(1, slope)
        self.fail(f'Missing ground at {(x, y)}')

    def test_postparc_approach_profiles(self):
        code=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('PadG(Id,1360,1900,5100,6100,Z)',code)
        self.assertIn('PadG(Id,1900,2210,5200,6100,Z)',code)
        self.assertIn('NW(1900,-6800,545),NE(2210,-6800,556)',code)
        length=math.hypot(964,268)
        def terrain(x,d):
            return self.floor(-115764+(964*x+268*d)/length,-21138+(964*d-268*x)/length)[0]
        def surface(x,d):
            return 4687.-(x-1360.)/108.-(d-5100.)*.059
        for left,right,begin in [(1360,1900,5100),(1900,2210,5200)]:
            for x in range(left,right+1,5):
                for d in range(begin,6101,5):
                    self.assertTrue(3.<surface(x,d)-terrain(x,d)<69.,(x,d))
        for x,z in [(1800,4624),(2210,4620)]:
            self.assertAlmostEqual(surface(x,6100),z,delta=.15)
        for x in range(1900,2211,5):
            for d in range(-6800,-6499,5):
                u,v=(x-1900)/310,(d+6800)/300
                z=5293+v+11*max(0,u-v)
                self.assertTrue(3.<z-terrain(x,d)<17.,(x,d,z))
                if d==-6800:self.assertLess(z-terrain(x,d),3.7)

    def test_hirsch_stop_profile(self):
        tr=points('BernPreview.h','TramRoute')
        deck=points('SLHirschStop.inl','HirschDeck')
        east,west=points('SLHirschStop.inl','HirschFlags')
        x,y,_=tr[12]
        length=math.dist(tr[12][:2],tr[15][:2])
        c,s=(tr[15][0]-x)/length,(tr[15][1]-y)/length
        def grade(u,d):
            return self.floor(x+c*u-s*d,y+s*u+c*d)[0]
        self.assertEqual(len(deck),24)
        for i,(front,back,toe) in enumerate(deck):
            u=2700+200*i
            self.assertAlmostEqual(toe,grade(u,750)-4,delta=.1)
            if 2<=i<=21:
                self.assertTrue(18<front-grade(u,343)<33)
                self.assertAlmostEqual(front-back,2,delta=.1)
        for k in range(0,4601,10):
            i=min(k//200,22)
            f=k/200-i
            a,b=deck[i:i+2]
            self.assertLess(a[2]+f*(b[2]-a[2]),grade(2700+k,750)-1.)
            self.assertLess(abs(a[0]-b[0])/200,.12)
        self.assertAlmostEqual(east[2],grade(*east[:2])+.98,delta=.1)
        k=(west[0]-2700)/200
        a,b=deck[int(k):int(k)+2]
        f,g=k-int(k),(west[1]-546)/204
        top=a[1]+(b[2]-a[1])*min(f,g)+(a[2]-a[1])*max(0,g-f)+(b[1]-a[1])*max(0,f-g)
        self.assertAlmostEqual(west[2],top,delta=.1)
        stop=(SRC/'SLHirschStop.inl').read_text()
        for u,d,z in points('SLHirschStop.inl','HirschRoof'):
            self.assertAlmostEqual(grade(u,d),z,delta=.1)
            self.assertGreater(4291-grade(u,d),220)
            self.assertGreater(abs(d)-336,200)
        doors=list(map(float,stop.split('Doors[]={')[1].split('}')[0].split(',')))
        self.assertEqual(len(doors),7)
        for door in doors:
            self.assertTrue(3100<door-63<door+63<6900)
            self.assertGreater(abs(door-west[0]),200)

    def test_baerenplatz_bench_access(self):
        seats=points('BernPreview.h','Seats')[27:35]
        bases=points('SLBaerenSeats.inl','BankBases')
        grid=(SRC/'BernPreview.h').read_text()
        angles=list(map(float,grid.split('TreeYaw[]={')[1].split('}')[0].split(',')))
        self.assertEqual((len(bases),len(seats),len(angles)),(3,8,8))
        cover=(REGION.parent/'crowns.bin').read_bytes()
        self.assertEqual(cover[:4],b'SLC1')
        crowns={((x-1000)*200,(y-250)*200) for x,y,h in struct.iter_unpack('<HHB',cover[2250008:])}
        for bx,by,bz in bases:
            self.assertIn((bx,by),crowns)
            for n in range(72):
                a=n*math.pi/36
                z=self.floor(bx+109*math.cos(a),by+109*math.sin(a))[0]
                self.assertTrue(-23<z-bz<37)
        for (x,y,z),angle in zip(seats,angles):
            c,s=math.cos(math.radians(angle)),math.sin(math.radians(angle))
            self.assertLess(min(math.dist((x-c*104,y-s*104,z),p) for p in bases),.02)
            gx,gy=x+c*67,y+s*67
            h,nz=self.floor(gx,gy)
            self.assertGreater(nz,.8)
            self.assertLess(abs(h-z),7.)
            self.assertGreater(min(math.dist((gx,gy),p[:2]) for p in bases),165.)

    def test_south_deck(self):
        src=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('SouthDeck();',src)
        sec=src.split('void SouthDeck()',1)[1].split('\n    void ',1)[0]
        self.assertIn('Face(Slate,P,Q,J,K',sec)
        def rows(name):
            body=src.split(name+'[][',1)[1].split(';',1)[0]
            return [tuple(map(float,t.split(','))) for t in re.findall(r'\{([-\d., ]+)\}',body)]
        def gap(x,d,z):
            l=math.hypot(964,268)
            h=self.floor(-115764+(964*x+268*d)/l,-21138+(964*d-268*x)/l)[0]
            self.assertTrue(2<z-h<15,(x,d,z,h))
        west=tuple(map(float,re.search(r'Link\(([\d., ]+)\)',sec)[1].split(',')))
        d,h=map(float,re.search(r'Link\(Rim[^;]+?,\s*(\d+),\s*(\d+),',sec).groups())
        rim=rows('Rim')
        self.assertEqual((west[:2],len(rim),rim[0][0],rim[-1][0]),((1360,1900),5,3600,4826))
        self.assertTrue(4560<=west[2]<=4587 and 4749<=west[3]<=4756)
        self.assertTrue(4020<=d<=4030 and abs(h-(5294-(d+6500)*629/11700+2))<6)
        for a,b,y,z,p,q in [west]+[(a,b,d,h,p,q) for (a,p),(b,q) in segments(rim)]:
            self.assertLess(max(abs(p-z),abs(q-z))/(5100-y),.15)
            self.assertLess(abs(q-p)/(b-a),.28)
            for i in range(31):
                gap(a+(b-a)*i/30,5100,p+(q-p)*i/30)
        kerb=rows('Kerb')
        self.assertEqual((kerb[0][0],kerb[-1][0]),(6100,9600))
        for (d,a,b),(e,p,q) in segments(kerb):
            self.assertLess(max(abs(a-p),abs(b-q))/(e-d),.15)
            for i in range(21):
                gap(2210,d+(e-d)*i/20,b+(q-b)*i/20)

        for name,l,r,i in [('WestLip',688,1900,2),('EastLip',3600,4072,1)]:
            lip=rows(name)
            d,a,b=lip[0]
            for j in range(81):
                gap(l+(r-l)*j/80,d,a+(b-a)*j/80)
            for p,q in segments(lip):
                self.assertLess(max(abs(q[k]-p[k]) for k in (1,2))/(q[0]-p[0]),.23)
                self.assertLess(abs(p[i]-5294+(p[0]+6500)*629/11700),14)
                self.assertLess(abs(q[i]-5294+(q[0]+6500)*629/11700),14)
        self.assertIn('Fence(-5580,2780)',src)
        self.assertIn('Fence(-5560,3070)',src)

    def test_bridge_concourse(self):
        code=(SRC/'SLBernStreet.h').read_text().split('void RoadBridge()',1)[1].split('void StationAssets',1)[0]
        def nums(t):
            return list(map(float,re.findall(r'-?\d+\.?\d*',t)))
        a,b,*_=nums(code.split('Lane(Slate,',1)[1].split(');')[0])
        l,r,d0,d1,z=nums(code.split('Lane(Slate,',2)[2].split(');')[0])
        self.assertTrue(l<=b<=r-320 and z<=3)
        p,y,m,q,t,n,u,v,h,x,j,k=nums(re.search(r'const V A\(([^;]*?C=Deck[^;]+)',code)[1])
        self.assertEqual((p,y,t,u),(q,j,v,x))
        self.assertTrue(p<a<x and min(t,d1)-max(y,d0)>=300)
        self.assertIn('Face(Slate,A,B,C,D',code)
        for D,H,B in ((v,h,n),(j,k,m)):
            rise=546-(D+6500)*629/11700+H-B
            self.assertLess(abs(rise)/(x-p),.20)
            self.assertLess(abs(rise)*(x-a)/(x-p),10)

    def test_altstadt_tore(self):
        def hits(poly,L,w,zlo,zhi):
            for axis,t,d in ((0,0,1),(0,L,-1),(1,-w,1),(1,w,-1),(2,zlo,1),(2,zhi,-1)):
                if not poly:return False
                old=poly;a=poly[-1];poly=[]
                for b in old:
                    m=d*(a[axis]-t);n=d*(b[axis]-t)
                    if (m<0)!=(n<0):poly.append(tuple(u+(v-u)*m/(m-n) for u,v in zip(a,b)))
                    if n>=0:poly.append(b)
                    a=b
            return bool(poly)
        for ox,routes in [(-63000,{'KaeTor':150,'KaeNord':150,'KaeFuss':110,'KaeHof':175,'KaeGasse':155}),(-37800,{'ZytTor':106,'ZytNord':145})]:
            walls=[t for y in ([-25200,-12600] if ox==-63000 else [-25200]) for j in (1,2) for t in survey_section((ox,y),j)]
            for name,w in routes.items():
                for a,b in segments(points('BernPreview.h',name)):
                    x,y=a[:2];L=math.dist(a[:2],b[:2]);u=(b[0]-x)/L;v=(b[1]-y)/L
                    h=[self.floor(X,Y)[0] for X,Y,_ in samples([a,b])]
                    for tri in walls:
                        if min(t[0] for t in tri)>max(x,b[0])+w or max(t[0] for t in tri)<min(x,b[0])-w:continue
                        p=[((i-x)*u+(j-y)*v,(j-y)*u-(i-x)*v,k) for i,j,k in tri]
                        self.assertFalse(hits(p,L,w,min(h)-5,max(h)+340),(name,a,tri))

        # Test the two clearance boxes in the same frame as the clock and arch.
        west=(SRC/'SLZytWest.inl').read_text()
        self.assertIn('ClockNumerals(H,302,16,35);',west)
        self.assertIn('Frame(V(-31046.5,-15320.5,0),V(-31042,-14614,0));',west)
        self.assertNotRegex(west,r'\b(?:Stone|Slate|Block)\b')
        length=math.hypot(4.5,706.5)
        ax,ay=4.5/length,706.5/length
        for j in (1,2):
            for tri in survey_section((-37800,-25200),j):
                local=[((x+31046.5)*ax+(y+15320.5)*ay,(y+15320.5)*ax-(x+31046.5)*ay,z) for x,y,z in tri]
                for w,y0,y1,z0,z1 in [(435,1,38,5121,6338),(179,1,23,4019,4621)]:
                    self.assertFalse(hits([(d-y0,u,z) for u,d,z in local],y1-y0,w,z0,z1),tri)

    def test_altstadt_peak(self):
        src=(SRC/'BernPreview.h').read_text()
        reg=r'East==(-5\d+)\. && South==(-17\d+)\. && P.Last\(\).Z==(\d+)\.\)\{P.Last\(\).Z=(\d+)\.'
        fix={(int(x),int(y),int(z)):int(h) for x,y,z,h in re.findall(reg,src)}
        self.assertEqual(len(fix),3)
        seen=set()
        for tri in survey_section((-63000,-25200),0):
            if not any(p in fix for p in tri):continue
            seen.update(set(tri)&fix.keys())
            a,b,c=[(x,y,fix.get((x,y,z),z)) for x,y,z in tri]
            dx,dy,dz=(q-p for p,q in zip(a,b))
            ex,ey,ez=(q-p for p,q in zip(a,c))
            self.assertLess(math.hypot(dz*ey-ez*dy,dx*ez-ex*dz),.04*abs(dx*ey-ex*dy),tri)
        self.assertEqual(seen,set(fix))
        for (x,y,_),z in fix.items():self.assertAlmostEqual(self.floor(x,y)[0],z)

    def test_thunplatz_terrain(self):
        for x,y,z in [(51964,68855,5283.56),(53900,69900,5260.8333),(54722,69398,5260.89),(53931,70863,5243.30)]:
            self.assertAlmostEqual(self.floor(x,y)[0],z,delta=.1)
        path=points('BernPreview.h','ThunAchse')
        self.assertIn((52450.,68070.,0.),path)

    def test_erlacherhof(self):
        # A 180 cm wide corridor from the Junkerngasse through the folded gate leaves.
        self.assertIn('Justice.Erlacherhof();',(SRC/'SLBernStreet.h').read_text())
        a,b=.97918976,.20294682
        for offset in (-90.,0.,90.):
            prev=None
            for d in range(-700,2201,20):
                u=872.15+offset
                x,y=13139+a*u+b*d,-11310-b*u+a*d
                z,nz=self.floor(x,y)
                self.assertGreater(nz,.93)
                if prev is not None:self.assertLess(abs(z-prev),2.5)
                if 0<d<400:self.assertGreater(3380-z,245)
                prev=z
        self.assertAlmostEqual(self.floor(13879,-12035)[0],3074,delta=.12)

    def test_depot_eiger(self):
        import itertools
        src=(SRC/'SLBernStreet.h').read_text().replace(' ','')
        for y,z,edges in [(50400,3069,[(-165650,54807),(-164418,51341)]),(37800,3120,[(-164429,51374),(-163057,51876),(-162278,49709)])]:
            walls=survey_section((-176400,y),2)
            self.assertTrue({(*p,z) for p in edges}<={p for tri in walls for p in tri})
            for a,b in segments(edges):
                self.assertIn(f'Frame(V({a[0]},{a[1]},0),V({b[0]},{b[1]},0))',src)
                self.assertTrue(any({a,b}<={p[:2] for p in t} for t in walls))
        hits=[]
        for row in re.findall(r'Park\(\w+Car,V\((-16[23][\d.]+),([\d.]+),([\d.]+)\),([-.\d]+),([-.\d]+),[-.\d]+,V\(([\d.]+),([\d.]+),',src):
            x,y,z,tilt,yaw,l,w=map(float,row)
            a=math.radians(yaw);dx,dy=math.cos(a),math.sin(a)
            for f,s in itertools.product((-130,130),(-72,72)):
                self.assertAlmostEqual(self.floor(x+dx*f-dy*s,y+dy*f+dx*s)[0],z+math.tan(math.radians(tilt))*f,delta=1.)
            hits.append(((x+163057)*.338289-(y-51876)*.941042,w))
            self.assertGreater((x+163057)*.941042+(y-51876)*.338289-l,230)
        (u,w),(v,b)=sorted(hits)
        self.assertGreater(v-u-w-b,125)

    def test_thunplatz_shelter(self):
        roof,walls=(survey_section((50400,63000),j) for j in (1,2))
        corners={(50817,66674),(50781,66862),(51481,66801),(51447,66989)}
        def skin(tri):
            return all((x,y) in corners and z in (4958,5461) for x,y,z in tri)
        self.assertEqual(len([t for t in walls if skin(t)]),8)
        cap={(50817,66674,5461),(50781,66862,5461),(51492,66803,5461),(51456,66991,5461)}
        roof_faces=[t for t in roof if set(t)<=cap]
        self.assertEqual(len(roof_faces),2)
        self.assertEqual(set().union(*roof_faces),cap)
        # Continuous footpath at the open front, clear height below the trim.
        size=math.hypot(666,127)
        for u in range(50,646,10):
            for d in (-41.,14.,66.):
                x,y=50781+(666*u-127*d)/size,66862+(127*u+666*d)/size
                h,n=self.floor(x,y)
                self.assertLess(h+197,5230+220)
                self.assertGreater(n,.95)
        self.assertLess(self.floor(51330,66865)[0],5240.)

    def test_new_street_stops(self):
        src=(SRC/'SLField.cpp').read_text().split('static const FStop Stops[]={')[1].split('};')[0]
        rows=re.findall(r'\{\{([-.\d]+),([-.\d]+),([-.\d]+)\},[-.\d]+,TEXT\("([^"]+)"\)',src)
        names={'Waisenhausplatz','Einsteinhaus','Simsonbrunnen','Kreuzgassbrunnen','Erlacherhof',
               'Bärenplatz Ost','Thunplatz','Depot Eigerplatz','Obergericht','Le Pavillon','Schauplatzgasse',
               'Altes Tramdepot','Hotel City','Marzilibahn',
               'Stadttheater','Kommunikation','Naturmuseum','Wöschhüsi','Felsenburg','Nationalbank',
               'Kantonalbank','WKS','Hochschule 6','Blumenmarkt','Talstation','Bollwerk','Bauschacht','Neuengasse','Schönausteg','Aarbergergasse','Schönauufer','Passerelle','Pumpwerk','UniS','Alpines Museum',
               'Weissenbühl','Bahnhofinsel','Südbahnhofstr.','Dampfzentrale','Haupteingang','Marziliufer','Kiesufer','Schulwarte','Maschinenhalle'}
        for x,y,z,name in rows:
            if name not in names:continue
            h,n=self.floor(float(x),float(y))
            self.assertGreater(n,.9,name)
            if name=='Schönausteg':
                ux,uy=float(x)+46493,float(y)-137840
                u=(4087*ux-3681*uy)/math.hypot(4087,3681)
                self.assertTrue(5950<u<6700)
                self.assertLess(abs(3681*ux+4087*uy)/math.hypot(4087,3681),125)
                self.assertAlmostEqual(float(z),500-(u-5950)*29/750,delta=.1)
                self.assertTrue(1<float(z)-h<10)
            else:self.assertAlmostEqual(float(z),h,delta=1.,msg=name)
            names.remove(name)
        self.assertFalse(names)

    def test_schauplatz(self):
        self.assertIn('Corridor(Alley3,98);',(SRC/'BernPreview.h').read_text())
        road=points('BernPreview.h','Alley3')
        self.assertAlmostEqual(sum(math.dist(a,b) for a,b in segments(road)),26493.,delta=1.)
        x,y,_=road[-1]
        self.assertLess(abs((x+61461)*330+(y+7255)*2683)/math.hypot(330,2683),2)
        angles=[math.atan2(b[1]-a[1],b[0]-a[0]) for a,b in segments(road)]
        for a,b in segments(angles):
            self.assertLess(535*abs(math.tan((b-a)/2)),490)
        for x,y,_ in samples(road,60):
            self.assertGreater(self.floor(x,y)[1],.95)
        l=math.hypot(921,13)
        for u in range(260,1141,44):
            for d in (94,201,302):
                x=-71139+(921*u-13*d)/l
                y=-9661+(13*u+921*d)/l
                a,b=next((a,b) for a,b in segments(road) if a[0]<=x<=b[0])
                self.assertLess(y+355,a[1]+(x-a[0])*(b[1]-a[1])/(b[0]-a[0]))
                self.assertTrue(2.<4238-self.floor(x,y)[0]<15.)

    def test_marzilibahn(self):
        src=(SRC/'SLBernStreet.h').read_text().split('void Marzilibahn(){')[1].split('\n    void ')[0]
        self.assertIn('Block(U,0,Rail(U,0,-21)',src)
        self.assertIn('for(double Sign:{-1.,1.})WellFragments(T,Both,',(SRC/'BernPreview.h').read_text())
        a,b,c,d=map(float,re.search(r'Frame\(V\(([-\d.]+),([-\d.]+),0\),V\(([-\d.]+),([-\d.]+),0\)',src).groups())
        length=math.hypot(c-a,d-b)
        self.assertAlmostEqual(length,9246.46,delta=.1)
        def head(u):return 3835-(u+360)*3220/9970
        self.assertEqual((head(-360)+95,head(9610)+95),(3930,710))
        for i,j,w in ((112,594,315),(5680,6530,262)):
            for u in range(i,j+1,40):
                for v in range(-w,w+1,40):
                    h,_=self.floor(a+((c-a)*u-(d-b)*v)/length,b+((d-b)*u+(c-a)*v)/length)
                    self.assertGreater(head(u)-63-h,240)
        def halves(t,side):
            result=[]
            for i,p in enumerate(t):
                q=t[i-1]
                f,g=side*(p[1]+169),side*(q[1]+169)
                if f*g<0:result.append(tuple(x+(y-x)*f/(f-g) for x,y in zip(p,q)))
                if f>=0:result.append(p)
            return [(result[0],result[k-1],result[k]) for k in range(2,len(result))]
        def area(p,q,r):
            return abs((q[0]-p[0])*(r[1]-p[1])-(q[1]-p[1])*(r[0]-p[0]))*.5
        cut=0
        count=changed=0
        original=final=0
        heights={}
        for tri in survey_section((-75600,12600),0):
            t=[(((x-a)*(c-a)+(y-b)*(d-b))/length,((y-b)*(c-a)-(x-a)*(d-b))/length,z) for x,y,z in tri]
            us,vs,_=zip(*t)
            if min(us)>9490 or max(us)<7480:continue
            spans=min(vs)<-169<max(vs)
            cut+=int(spans)
            parts=halves(t,1)+halves(t,-1) if spans else [t]
            touched=spans
            for piece in parts:
                for u,v,h in piece:
                    if 7550<u<9340 and -176<=v<=171 and h>head(u)-31:
                        h=head(u)-31
                        touched=True
                    key=(round(u,5),round(v,5))
                    self.assertAlmostEqual(heights.setdefault(key,h),h,places=5)
            if touched:
                count+=len(parts)
                changed+=1
                original+=area(*t)
                for p in parts:
                    self.assertGreater(area(*p),10.)
                    final+=area(*p)
        self.assertEqual((cut,changed,count),(30,54,114))
        self.assertAlmostEqual(final,original,places=4)
        self.assertAlmostEqual(final/10000,108.,places=4)

    def test_tramdepot_access(self):
        block=(SRC/'SLBernStreet.h').read_text().split('void AltesDepot(){')[1].split('\n    void ')[0]
        self.assertIn('965.-.30*Y+D',block)
        self.assertIn('Face(Stone,V(X,A.Y,A.Z),A,B,V(X,B.Y,B.Z),V::UpVector)',block)
        def h(u,v):
            return self.floor(60879+(-1135*u+307*v)/scale,-12444+(-307*u-1135*v)/scale)[0]
        scale=math.hypot(1135,307)
        for v in range(528,1709,10):
            a=965-.30*v
            self.assertLess(abs(2146-h(a-165,v)),25.)
            self.assertLess(abs(2018-h(a+304,v)),25.)
            for k in range(8):
                for b in (0,19,38):
                    self.assertGreater(2130-k*16-h(a+k*38+b,v),1.)
        outline=block.split('const V E[]={',1)[1].split('};')[0]
        pts=[tuple(map(float,p)) for p in re.findall(r'\{(\d+),(-?\d+),(-?\d+)\}',outline)]
        self.assertEqual(len(pts),8)
        for j,((x,y,z),(u,v,w)) in enumerate(zip(pts,pts[1:7])):
            self.assertLess(abs((w-z)/(v-y)),.045)
            for n in range(0,101):
                d=y+(v-y)*n/100
                outside=x+(u-x)*n/100
                base=1818 if not j else 912
                self.assertGreater(outside-(1220 if j else base),145)
                for f in (0,.25,.5,.75,1):
                    dz=2150+z+(w-z)*n/100-h(base+f*(outside-base),d)
                    self.assertTrue(1<dz<204,(d,dz))
        self.assertIn('Block(1575,280,46',block)
        # The front door opens onto two shallow steps to the right of the eight-step flight.
        for u in range(490,800,15):
            self.assertLess(abs(h(u,94)-2160),29)
            self.assertLess(abs(h(u,240)-2145),27)

    def test_entrance_steps(self):
        for x,y,dx,dy,centre,first,width,depth,rise,crown,n in (
                (-120703,-28709,1433,-435,749,64,145,34,16,5898,8),
                (-112723,-38962,3416,-940,0,160,100,37,15,6219,6),
                (48083.5,70257.5,-234.5,179.5,0,102,145,31,12.25,5412.75,8)):
            length=math.hypot(dx,dy)
            for u in range(-width,width+1,10):
                for i in range(n):
                    for v in [first+i*depth,first+(i+1)*depth]:
                        height,_=self.floor(x+(dx*(u+centre)-dy*v)/length,y+(dy*(u+centre)+dx*v)/length)
                        self.assertLess(height,crown-i*rise)
                self.assertLess(crown-(n-1)*rise-height,28)

    def test_city_hotel(self):
        src=(SRC/'SLBernStreet.h').read_text().split('void IbisCity(){')[1].split('\n    void ')[0]
        corners=[tuple(map(int,m)) for m in re.findall(r'\{(-\d+),(\d+),0\}',src)]
        self.assertEqual(len(corners),7)
        faces=survey_section((-176400,37800),2)
        wall={(x,y) for t in faces for x,y,z in t if z==2503}
        self.assertTrue(set(corners)<=wall)
        for i in range(5):
            u=710+330*i
            dx,dy=-569,-2681
            h,n=self.floor(-163129+(dx*u-dy*226)/math.hypot(dx,dy),46983+(dy*u+dx*226)/math.hypot(dx,dy))
            self.assertAlmostEqual(h,2485,delta=7.)
            self.assertGreater(n,.98)

    def test_stadttheater(self):
        self.assertIn('Korn.Stadttheater();',(SRC/'SLBernStreet.h').read_text())
        c,s=117/math.hypot(117,538),538/math.hypot(117,538)
        def site(u,v): return self.floor(-31855+u*c+v*s,-30447-u*s+v*c)
        self.assertAlmostEqual(self.floor(-31600,-29600)[0],3988.)
        for x in range(-728,729,14):
            for j in range(7):
                d=329+40*j
                self.assertLess(max(site(x,v)[0] for v in range(d-39,d+1,3)),4054-15.5*j-1)
            self.assertLessEqual(3930-site(x,649)[0],16)
        for x in (-550,0,550):
            self.assertGreater(min(site(x+dx,v)[1] for v in range(650,2101,20) for dx in (-50,0,50)),.99)

    def test_kornbruecke(self):
        src=(SRC/'SLBernStreet.h').read_text().split('void Kornbruecke()',1)[1].split('\n    void ',1)[0]
        nodes=list(map(float,src.split('Nodes[]={')[1].split('}')[0].split(',')))
        self.assertEqual(nodes[1:5],[350.,2019.,5950.,18748.5])
        self.assertIn('Block(EndX,0',src)
        x,y,_=points('BernPreview.h','KornTram')[0]
        self.assertEqual((x,y),(-29631,-31080))
        c,s=1335/math.hypot(1335,6000),6000/math.hypot(1335,6000)
        def p(u,d):return x+c*u+s*d,y-s*u+c*d
        def h(u):return 3973+.047*min(350,u)+.0286*max(0,u-350)
        for d in (-642,-410,-220,-120,0,120,220,410,642):
            self.assertAlmostEqual(self.floor(*p(0,d))[0],3971,delta=.02)
            self.assertGreater(p(nodes[-1],d)[1],-50200)
            for u in range(0,1401,20):
                self.assertGreater(h(u)-self.floor(*p(u,d))[0],605 if 900<=u<=1400 else 1.9)
        for u,w,z in zip(nodes[2:5],[227,367,367],[2420,-180,310]):
            for a in (-w,0,w):
                for d in (-631,0,631): self.assertGreater(self.floor(*p(u+a,d))[0],z)
        q=(SRC/'SLField.cpp').read_text().split('TEXT("Kornhausbrücke")')[0].split('{{')[-1]
        bx,by,bz=map(float,q.split('}')[0].split(','))
        self.assertAlmostEqual(bz,h((bx-x)*c-(by-y)*s),delta=.1)
        self.assertLess(abs((bx-x)*s+(by-y)*c),250.)

    def test_aare_clear_bed(self):
        main,upper,*_=water_sections()
        self.assertIn('P.Last().Z>58. && P.Last().Z<=63.',(SRC/'BernPreview.h').read_text())
        for name,rows,y0,y1,r in [('Upper',upper,8700,16000,4),('Upper',upper,16000,22800,3),('Main',main,-24000,-16000,3)]:
            path=points('BernPreview.h',name)
            span=[z for x,y,z in path if y0<=y<=y1]
            self.assertGreaterEqual(len(span),2)
            self.assertEqual(span,sorted(span),name)
            def vertex(row,i,j):
                a,b=path[j:j+2]
                t=math.dist(a[:2],row[8])/math.dist(a[:2],b[:2])
                x,y=row[i]
                wave=1.7*math.sin(y*.035+x*.009)+2*math.cos(x*.031+y*.043)
                return x,y,a[2]+t*(b[2]-a[2])+5+wave*(.34 if x<0 and 4500<y<18500 else 1)
            def reach(x,y,a,b):
                dx,dy=b[0]-a[0],b[1]-a[1]
                t=max(0,min(1,((x-a[0])*dx+(y-a[1])*dy)/(dx*dx+dy*dy)))
                return math.hypot(x-a[0]-t*dx,y-a[1]-t*dy),a[2]+t*(b[2]-a[2])+5
            count=0
            for (_,prev),(j,row) in segments(rows):
                if not y0<=path[j][1]<y1:continue
                for i in range(8-r,8+r):
                    a,b=vertex(prev,i,j),vertex(prev,i+1,j)
                    c,d=vertex(row,i+1,j),vertex(row,i,j)
                    for tri in ((a,b,c),(a,c,d)):
                        for group in (tri,tri[:2],tri[1:],tri[::2],tri[:1],tri[1:2],tri[2:]):
                            x,y,h=(sum(v)/len(v) for v in zip(*group))
                            g=self.floor(x,y)[0]
                            _,wet=min(reach(x,y,*pair) for pair in segments(path))
                            self.assertGreater(h-g,.5,(name,x,y,h,g))
                            self.assertTrue(wet-82<=g+2.15<=wet+1.5,(name,x,y,wet,g))
                            count+=1
            self.assertGreater(count,1000,name)

    def test_bank_landings(self):
        src=(SRC/'SLBernStreet.h').read_text().split('void Bundesbanken(){')[1].split('void Bundesplatz(){')[0]
        self.assertIn('Frame(V(-52877,-5650,0),V(-52873,-4427,0))',src)
        self.assertIn('Frame(V(-62200.5,-6401,0),V(-62415.5,-8723,0))',src)
        self.assertIn('4384-14*K',src)
        c,s=4/math.hypot(4,1223),1223/math.hypot(4,1223)
        for u in range(-225,226,15):
            def height(d):return self.floor(-52877+c*u-s*d,-5650+s*u+c*d)[0]
            for i in range(8):
                self.assertGreater(4384-14*i,max(height(d) for d in range(318+36*i,355+36*i,3)))
            self.assertLessEqual(4286-height(606),24)
        self.assertIn('Rod(Louvres',src)
        self.assertIn('Box(PaleStone',src)

    def test_museum_entrances(self):
        s=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Museum.MfK(); Museum.NaturBern();',s)
        self.assertIn('298-J*30,328-J*30,2730,2781+15*J',s)
        c,t=656/math.hypot(656,3651),3651/math.hypot(656,3651)
        for u in range(240,971,10):
            x,y=-23874+c*u-t*328,49500+t*u+c*328
            self.assertTrue(0<2781-self.floor(x,y)[0]<23)
        x,y,_=points('BernPreview.h','MfKHof')[-1]
        self.assertLess(math.dist((x,y),(-13604,51284)),1.)
        self.assertAlmostEqual(self.floor(x,y)[0],2970.,delta=1)
        self.assertGreater(math.dist((x,y),(-12563,50042)),1400.)

    def test_matte_shelter(self):
        s=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Mill.Woeschhuesi();',s)
        self.assertIn('T.Felsenburg();',s)
        self.assertAlmostEqual(self.floor(36770,-9272)[0],-67.19,delta=.25)
        self.assertAlmostEqual(self.floor(54749,-31317)[0],359.83,delta=1)
        c,t=382/math.hypot(382,508),508/math.hypot(382,508)
        for u in range(-142,-47,5):
            for d in range(154,668,6):
                self.assertGreater(-76-self.floor(36575+u*c-d*t,-8983+u*t+d*c)[0],4.)

    def test_exploration_arrival(self):
        src=(SRC/'SLField.cpp').read_text()
        self.assertIn('FinishBernTravel(this,Cast<APlayerController>(GetController()),Facing)',src)
        self.assertIn('FinishBernTravel(P,PC,Look)',src)
        self.assertIn('Look(Stop.Pitch,Stop.Yaw,0)',src)
        self.assertIn('Cap->GetScaledCapsuleHalfHeight()+Gap+Slope',src)
        for nz in (1.,.987,.82,.69):
            for hh in (60.,88.,96.):
                radius=35.
                z=hh+2.15+radius*(1/nz-1)
                self.assertAlmostEqual((z-hh+radius-2.15)*nz,radius)

    def test_neuengasse_portal(self):
        source=(SRC/'BernPreview.h').read_text()
        street=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('ExitSlot?9290.:5040.',source)
        self.assertIn('ExitSlot?10095.:5510.',source)
        self.assertIn('RailHall.NeuengassPassage();',street)
        self.assertEqual(street.count('for(int K=0;K<7;++K){\n            const double S=K<4?1.:-1.,Y=-1750.'),2)
        self.assertIn('Box(Slate,4904,Bottom,-5510,-4890,-45,0)',street)
        self.assertIn('Rise=376./24.,Run=(Finish-Bottom)/24.',street)
        def local(q):
            x,y,z=q
            u=.971014*(x+92110)-.239022*(y+21346)
            v=.239022*(x+92110)+.971014*(y+21346)
            if layer==0 and -84200<=x<=-83600 and -29000<=y<=-28400 and z<4010:z=4023+.008*(y+28700)
            return u,v,3505. if 1080<=u<=5260 and -6360<=v<=-735 and layer==0 else z
        def trim(poly,lo,hi):
            for i,(minimum,maximum) in enumerate(zip(lo,hi)):
                for edge,sign in ((minimum,1),(maximum,-1)):
                    if not poly:return []
                    out=[]
                    for p,q in zip(poly,poly[1:]+poly[:1]):
                        a,b=sign*(p[i]-edge),sign*(q[i]-edge)
                        if a>=0:out.append(p)
                        if a*b<0:out.append(tuple(x+(y-x)*a/(a-b) for x,y in zip(p,q)))
                    poly=out
            return poly
        hits=[0,0,0]
        cut_area=0
        for layer in range(3):
            for ox in (-100800,-88200,-75600):
                for raw in survey_section((ox,-37800),layer):
                    if max(q[0] for q in raw)<-89000 or min(q[0] for q in raw)>-82500:continue
                    tri=[local(q) for q in raw]
                    if layer==0 and ox in (-100800,-88200):
                        q=trim(tri,(9290,-5510),(10095,-4890))
                        if q:cut_area+=abs(sum(a[0]*b[1]-a[1]*b[0] for a,b in zip(q,q[1:]+q[:1])))*.5
                    hit=trim(tri,(4904,-5509,3654),(9289,-4891,3939))
                    if not hit:continue
                    hits[layer]+=1
                    if layer==0:
                        self.assertTrue(ox in (-100800,-88200) and all(5040<=p[0]<=5510 for p in hit),hit)
                    elif layer==2:
                        self.assertEqual(ox,-100800)
                        self.assertTrue(any(all(l<=p[0]<=r for p in tri) for l,r in ((4914,4931),(5809,5829))),tri)
                    else:self.fail(f'roof through passage {hit}')
        self.assertEqual(hits,[9,0,3])
        self.assertAlmostEqual(cut_area,805*620,delta=.01)
        # The top step meets both kerbs and the entire width of the passage.
        for d in range(-5500,-4899,10):
            x=-92110+(.971014*10095+.239022*d)
            y=-21346+(.971014*d-.239022*10095)
            self.assertAlmostEqual(self.floor(x,y)[0],4030,delta=12)
        self.assertLess(376/24,17.)
        self.assertGreater(805/24,31.)
        self.assertGreater(620-110-26,470)

    def test_morillon(self):
        for y,z in ((172800,4795),(173400,4812)):
            self.assertAlmostEqual(self.floor(-57600,y)[0],z)
            for dx in range(-540,541,90):
                for dy in range(-540,541,90):
                    self.assertGreater(self.floor(-57600+dx,y+dy)[1],.92)

    def test_schanze_barrier(self):
        section=(SRC/'SLBernStreet.h').read_text().split('void Baugrube(){')[1].split('void GrosseSchanze(){')[0]
        edges=re.findall(r'\{([0-9,]+)\}',section.split('GradeZ[4][13]=')[1].split(';')[0])
        self.assertEqual(len(edges),4)
        corners=[(-115600,-36800),(-112600,-36800),(-112600,-33800),(-115600,-33800)]
        for i,(a,b) in enumerate(zip(corners,corners[1:]+corners[:1])):
            levels=list(map(int,edges[i].split(',')))
            self.assertEqual(len(levels),13)
            c,t=(b[0]-a[0])/3000,(b[1]-a[1])/3000
            for j in range(12):
                top=max(levels[j:j+2])+260
                for u in range(j*250,(j+1)*250+1,5):
                    for d in (-15,0,15):
                        f=self.floor(a[0]+c*u-t*d,a[1]+t*u+c*d)[0]
                        self.assertGreater(top-f,240,(i,j,u,d))
        self.assertIn('Block(A+125,0,Z+164,125,9,90)',section)
        self.assertLess(self.floor(-113400,-36000)[0],3350)
        self.assertGreater(self.floor(-113400,-36200)[0],5900)
        self.assertGreater(abs(-37400+36800)-165,400)

    def test_schoenausteg(self):
        code=(SRC/'SLBernStreet.h').read_text().split('void Schoenausteg(){')[1].split('void Eichholz')[0]
        self.assertIn('Box(Slate,0,5500,-135,135,477,500)',code)
        self.assertIn('Ramp(-345,0,512,500)',code)
        self.assertIn('Ramp(5950,6700,500,471)',code)
        length=math.hypot(4087,3681)
        self.assertAlmostEqual(length,5500.,delta=1)
        c,t=4087/length,3681/length
        for u in range(-345,6701,10):
            z=500-12*min(u,0)/345-29*max(u-5950,0)/750
            for d in range(-135,136,15):
                floor=self.floor(-46493+c*u+t*d,137840-t*u+c*d)[0]
                self.assertGreater(z-floor,1.)
                if u in (-345,6700):self.assertLess(z-floor,10)
                if u==2755:self.assertGreater(466-floor,285)
        self.assertLess(29/750,.04)

    def test_neuengasse_camera(self):
        body=(SRC/'SLRunner.cpp').read_text().split('void ASLRunner::UpdateCameraRig')[1].split('#if')[0]
        self.assertIn('FMath::Min(212.,Rig.length)',body)
        self.assertIn('!bCloseView && !bInRiver',body)
        self.assertIn('HeightLimit=3835.+376.',body)
        def ramp(a,b,x):
            f=min(1.,max(0.,(x-a)/(b-a)))
            return f*f*(3.-2.*f)
        def arm(u,d,z,length):
            h=3835.+376.*min(1.,max(0.,(u-9290.)/805.))
            f=(1.-ramp(300.,396.,abs(d+5200.)))*ramp(4480.,5080.,u)*(1.-ramp(9670.,10480.,u))*(1.-ramp(h-65.,h,z))
            return length+f*(min(212.,length)-length)
        self.assertEqual(arm(8150,-5200,3654,358),212)
        self.assertEqual(arm(8150,-5200,4025,358),358)
        self.assertEqual(arm(8150,-4600,3654,358),358)
        self.assertEqual(arm(8150,-5200,3654,112),112)
        widths=[arm(9290.+33.54*i,-5200.,3654.+376.*min(i,24)/24.,358) for i in range(37)]
        self.assertTrue(all(0<=b-a<10. for a,b in zip(widths,widths[1:])))
        self.assertEqual(widths[-1],358)

    def test_bollwerk_terrace(self):
        code=(SRC/'SLBernStreet.h').read_text().split('void BollwerkSteg(){')[1].split('void Aarbergertor')[0]
        self.assertIn('Deck(-48,2220,160,4540)',code)
        self.assertIn('Deck(2220,2460,290,3836)',code)
        self.assertIn('H=352.*(I+1)/21.',code)
        self.assertLess(352./21.,17.)
        self.assertEqual(3836+352*2,4540)
        def point(u,d):
            return -86300+(2100*u-720*d)/2220,-38600+(720*u+2100*d)/2220
        # The station roof extends outside its storage tile into the adjoining street.
        roof=[t for t in survey_section((-100800,-37800),1)
              if max(abs(p[2]-4538) for p in t)<36 and max(p[0] for p in t)>-86600]
        for d in range(-160,161,4):
            x,y=point(-48,d)
            zs=[]
            for (a,b,h),(c,e,m),(f,g,n) in roof:
                den=(e-g)*(a-f)+(f-c)*(b-g)
                if abs(den)<1e-6:continue
                r=((e-g)*(x-f)+(f-c)*(y-g))/den
                s=((g-b)*(x-f)+(a-f)*(y-g))/den
                if min(r,s,1-r-s)>=-1e-6:zs.append(h*r+m*s+n*(1-r-s))
            self.assertTrue(zs,d)
            self.assertAlmostEqual(4540,max(zs),delta=3.)
        for d in range(-290,291,10):
            for u in range(2220,2461,10):
                z=self.floor(*point(u,d))[0]
                self.assertTrue(0<=3836-z<14,(u,d,z))
        for u in range(0,2220,30):
            self.assertGreater(4380-self.floor(*point(u,135))[0],510)

    def test_schoenau_fountain(self):
        self.assertIn('Schoenau.SchoenauBrunnen();',(SRC/'SLBernStreet.h').read_text())
        for dx in range(-125,126,5):
            for dy in range(-120,1,10):
                h=self.floor(-44994+dx,140795+dy)[0]
                self.assertTrue(490<h<574,h)
        for side in (-1,1):
            self.assertLess(math.hypot(side*(128-8-72)-side*66,-24-3-64+60),54.)
            self.assertEqual(656+9-90,575)

    def test_eichholz_bank(self):
        region=(SRC/'BernPreview.h').read_text()
        self.assertIn('for(double H:{248.,-178.,178.})',region)
        self.assertIn('502.+.0007*(E+44700.)+.015*Distances[J]',region)
        for x,y in ((-16100,153426),(-33600,148329)):
            left,centre,right=[self.floor(x,y+d)[0] for d in (-110,0,110)]
            self.assertAlmostEqual(right-left,3.3,delta=.11)
            self.assertAlmostEqual(centre,(left+right)*.5,delta=.1)
        edges=defaultdict(int)
        extra=0
        for ox in range(-50400,0,12600):
            for oy in (138600,151200):
                before=survey_section((ox,oy),0)
                after=eichholz_mesh(before)
                extra+=len(after)-len(before)
                def area(t):
                    a,b,c=t
                    return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
                self.assertAlmostEqual(sum(abs(area(t)) for t in after),2*12600**2,delta=.001)
                self.assertGreater(min(area(t)*area(before[0]) for t in after),0)
                for t in after:
                    for i,p in enumerate(t):
                        q=t[(i+1)%3]
                        if p[0]==q[0] and p[0] in (-50400,0):continue
                        if p[1]==q[1] and p[1] in (138600,163800):continue
                        edges[tuple(sorted(tuple(round(v,5) for v in u) for u in (p,q)))]+=1
                low={p for t in before for p in t if p[2]<=248}
                self.assertTrue(low.issubset({p for t in after for p in t}))
        self.assertEqual(extra,992)
        self.assertTrue(all(count==2 for count in edges.values()))
        for d in range(-125,126,25):
            x=43000+d
            z=self.floor(x,133210)[0]
            blend=((x-42000)*8000-(133210-131200)*600)/(8000**2+600**2)
            water=315+4*blend+10
            self.assertTrue(3<water-z<20,(d,z))
            self.assertGreater(self.floor(x,133410)[0],water+6.)

    def test_weissenbuehl_track_cut(self):
        src=(SRC/'SLBernStreet.h').read_text()
        rail=src.split('void WeissenGleis(){')[1].split('void UniS(){')[0]
        self.assertIn('First=-4300.,Last=3100.,Top=5055.,Bed=4973.,Head=5000.',rail)
        self.assertIn('const double Y=D+S*75.25;',rail)
        self.assertIn('Y-3.5,Y+3.5,4996,Head',rail)
        self.assertIn('Face(Platform?Slate:Stone',rail)
        self.assertIn('C0.Y:1935.-C0.Y',(SRC/'BernPreview.h').read_text())
        self.assertAlmostEqual((75.25-3.5)*2,143.5)
        c,s=1419/math.hypot(1419,1869),1869/math.hypot(1419,1869)
        def local(q):
            x,y,z=q
            return (x+166328)*c+(y-119057)*s,(y-119057)*c-(x+166328)*s,z
        def floor(u,d):
            return self.floor(-166328+c*u-s*d,119057+s*u+c*d)[0]
        def keep(t,k,limit,sign):
            row=[]
            for a,b in zip(t,t[1:]+t[:1]):
                da,db=(a[k]-limit)*sign,(b[k]-limit)*sign
                if da>=0:row.append(a)
                if da*db<0:row.append(tuple(i+(j-i)*da/(da-db) for i,j in zip(a,b)))
            return row
        def area(poly):
            return .5*abs(sum(a[0]*b[1]-a[1]*b[0] for a,b in zip(poly,poly[1:]+poly[:1])))
        removed=0.
        for layer in range(3):
            for t in survey_section((-176400,113400),layer):
                poly=list(map(local,t))
                for k,m,n in ((0,-4700,3500),(1,0 if layer==0 else 285,1935)):
                    poly=keep(keep(poly,k,m,1),k,n,-1)
                    if not poly:break
                if layer==0:removed+=area(poly)
                elif poly:self.assertGreater(min(z for _,_,z in poly),5270)
        self.assertAlmostEqual(removed,8200.*1935.,delta=.0001)
        # Compare both taper ends at 1 cm intervals, including each edge of the track bed.
        for end,tag in ((-4700,'NW'),(3500,'SE')):
            raw=rail.split(tag+'[][2]=')[1].split(';')[0]
            pts=[tuple(map(float,p)) for p in re.findall(r'\{([\d.]+),([\d.]+)\}',raw)]
            self.assertEqual([p[0] for p in pts if p[0] in (0,555,1355,1935)],[0,555,1355,1935])
            for (x,a),(y,b) in segments(pts):
                self.assertGreater(y,x)
                for j in range(math.ceil(x),math.floor(y)+1):
                    h=a+(b-a)*(j-x)/(y-x)
                    self.assertAlmostEqual(h,floor(end,j),delta=.012)
                    if y<=555 or x>=1355:self.assertLess(abs(h-5055)/400,.13)
                    else:self.assertLess(abs(h-5012)/150,.16)
        for side in (-285,2610):
            vals=[floor(side,-d) for d in range(0,1381,20)]
            self.assertLess(abs(vals[0]-5055),25)
            self.assertLess(max(abs(b-a)/20 for a,b in segments(vals)),.09)
        self.assertAlmostEqual(max(floor(-3000,d) for d in (659.75,810.25,1099.75,1250.25)),5062.8,delta=2.)

    def test_schanzeneck_cycles(self):
        src=(SRC/'SLBernStreet.h').read_text()
        part=src.split('void UniVelos(){')[1].split('void Hochschule6(){')[0]
        row=part.split('Row[][5]={')[1].split('};')[0]
        bikes=[tuple(map(float,b.split(','))) for b in re.findall(r'\{([^{}]+)\}',row)]
        self.assertEqual(len(bikes),12)
        c,s=-2260/math.hypot(2260,434),434/math.hypot(2260,434)
        for x,d,r,z,w in bikes:
            a=math.radians(r)
            for u,v,h in ((x,d,z),(x+108*math.sin(a),d+108*math.cos(a),w)):
                ground=self.floor(-122309+u*c-v*s,-41409+u*s+v*c)[0]
                self.assertAlmostEqual(ground,h,delta=.025)
                self.assertTrue(55<v<240)
        self.assertIn('Slot[4]-Slot[3]',part)
        self.assertIn('D.Paint.Append(Src.Paint.GetData()+J,4)',src)
        self.assertIn('K.Paint[J].R=',src)
        self.assertIn('B.Paint,B.T,false',src)
        self.assertRegex(src,r'FinishBernCollision\(\{\s*Stone,\s*Slate\s*\}\);\s*Mesh->RegisterComponent\(\);')

    def test_museum_landings(self):
        src=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Box(Stone,357,861,0,181,3108,3241)',src)
        self.assertIn('Box(Stone,3354,3764,0,201,2900,3010)',src)
        for x,y,dx,dy,left,right,z,run,depth in (
                (-23212,27169,-222,-1197,357,861,3241,181,349),
                (-29243,28967,3994,-745,3354,3764,3010,201,241),
                (-121210,-40734,-907,240,0,881,6277,894,1079)):
            c,s=dx/math.hypot(dx,dy),dy/math.hypot(dx,dy)
            for u in range(left,right,9):
                for d in range(0,run+1,9):
                    h=self.floor(x+c*u-s*d,y+s*u+c*d)[0]
                    self.assertGreater(z,h,(x,u,d,h))
                h=self.floor(x+c*u-s*depth,y+s*u+c*depth)[0]
                self.assertLess(abs((3177 if x==-23212 else 2999 if x==-29243 else 6187)-h),27,(x,u,h))

    def test_weissenplatz_island(self):
        ring=points('SLBernStreet.h','InselRand')
        src=(SRC/'SLBernStreet.h').read_text()
        hub=tuple(map(float,src.split('InselMitte=V(')[1].split(')')[0].split(',')))
        self.assertIn('HouseWB.WeissenInsel();',src)
        self.assertIn('Face(Slate,A,B,Mid,Hub,V::UpVector);',src)
        loop=points('BernPreview.h','Weissenplatz')
        self.assertEqual(loop[0],loop[-1])
        self.assertEqual(loop[0],points('BernPreview.h','Suedbahnhof')[0])
        self.assertIn(('Weissenplatz','41','215'),district_roads())
        q=math.hypot(1419,1869)
        def world(u,d,h):
            return -164909+(-1419*u+1869*d)/q,120926+(-1869*u-1419*d)/q,h
        # Foot of the line 28 timetable and pedestrian gap between case and building.
        self.assertIn('Block(2030,1410,5148,33,7,45);',src)
        x,y,_=world(2030,1410,0)
        self.assertAlmostEqual(self.floor(x,y)[0],5003,delta=1.)
        self.assertGreater(1410-7-(994+27),300)
        self.assertGreater(min(math.hypot(x-a,y-b) for a,b,_ in samples(loop,10))-215,90)
        for a,b in segments(ring+ring[:1]):
            u,d,h=(n-m for m,n in zip(hub,a))
            x,y,z=(n-m for m,n in zip(hub,b))
            self.assertLess(u*y-d*x,0)
            self.assertLess(math.hypot(h*y-d*z,u*z-h*x)/abs(u*y-d*x),.14)
        for p in samples(ring+ring[:1],10):
            x,y,z=world(*p)
            for a,b in segments(loop):
                dx,dy=b[0]-a[0],b[1]-a[1]
                t=min(1.,max(0.,((x-a[0])*dx+(y-a[1])*dy)/(dx*dx+dy*dy)))
                self.assertGreater(math.hypot(x-a[0]-t*dx,y-a[1]-t*dy)-215,160.)
            for i in range(21):
                a,b,c=world(*(t+(u-t)*i/20 for t,u in zip(p,hub)))
                self.assertTrue(3<c-self.floor(a,b)[0]<36)

    def test_perron_camera(self):
        src=(SRC/'SLField.cpp').read_text()
        x,y,z,yaw=map(float,re.search(r'\{\{([-\d.]+),([-\d.]+),([-\d.]+)\},([-\d.]+),TEXT\("Perron 2"\)',src).groups())
        self.assertEqual(z,5055)
        q=math.hypot(1419,1869)
        self.assertLess(self.floor(x,y)[0],z)
        for dist in range(0,361,5):
            a=x+166328-dist*math.cos(math.radians(yaw))
            b=y-119057-dist*math.sin(math.radians(yaw))
            u,d=(1419*a+1869*b)/q,(1419*b-1869*a)/q
            self.assertTrue(-4300<u<3100 and 1355+55<d<1935-55)
            for i in range(10):
                post=-2180+594*i
                self.assertGreater(math.hypot(u-post,d-(1742+.00747*post)),126)

    def test_bahnhofplatz_crossing_and_masts(self):
        street = (SRC/'SLBernStreet.h').read_text()
        field = (SRC/'SLField.cpp').read_text()
        travel = field.split('static void FinishBernTravel(',1)[1].split('void ASLRunner::ClientArrive',1)[0]
        self.assertLess(travel.index('RotationInput=FRotator::ZeroRotator'),travel.index('PC->SetControlRotation(Facing)'))
        self.assertIn('const double L=2580.+.08*GroupRail-Offset+Drift,D=690.+Dist;',field)
        self.assertIn('I==7?3320.',field)
        self.assertIn('for(double X:{2110.,3790.})',street)
        self.assertNotIn('At(V(C,120,512))',street)
        d = math.hypot(5659,1393)
        def surface(u,v):
            return self.floor(-92110+(5659*u+1393*v)/d,-21346+(5659*v-1393*u)/d)
        for u,south in ((2110,51.7),(3790,49.7)):
            for v,h in ((1300,18.5),(2210,34.),(3120,south)):
                self.assertAlmostEqual(surface(u,v)[0],4090+h,delta=4.)
        # The two extremes bound all per-session drift, both turn arcs and a 42 cm capsule.
        for u in (2580-.08*455-62,2580+.08*280+62,2916):
            self.assertGreater(min(u-2200,3700-u),42.)
            prev=None
            for v in range(690,4011,20):
                z,nz=surface(u,v)
                self.assertGreater(nz,.82)
                if prev is not None:
                    self.assertLess(abs(z-prev),12.)
                prev=z

    def test_terrace_table_feet_and_aisles(self):
        street=(SRC/'SLBernStreet.h').read_text()
        seats=street.split('FDZSeat DZGast[]={',1)[1].split('};',1)[0]
        rows=[tuple(map(float,s.split(','))) for s in re.findall(r'\{([-0-9.,]+)\}',seats)]
        self.assertEqual(len(rows),5)
        d=math.hypot(1709,275)
        for i,(u,v,z,rear,front) in enumerate(rows):
            for dy,base in ((0,z),(-60,rear),(60,front)):
                x=-58290+(1709*u-275*(v+dy))/d
                y=67334+(275*u+1709*(v+dy))/d
                self.assertAlmostEqual(self.floor(x,y)[0],base,delta=.15)
                for t in range(0,1900,20):
                    self.assertGreater(math.hypot(x+56520+.32557*t,y-70020+.94552*t),140.)
            for post in (-1040,-80,545,1170):
                self.assertTrue(abs(post-u)>95 or abs(520-v)>135)
            for other in rows[:i]:
                self.assertTrue(abs(other[0]-u)>160 or abs(other[1]-v)>245)

    def test_altstadt_plinths_and_cellar_closure(self):
        street=(SRC/'SLBernStreet.h').read_text()
        block=street.split('KramRows[]={',1)[1].split('};',1)[0]
        rows=[list(map(int,row.split(','))) for row in re.findall(r'\{([^{}]+)\}',block)]
        rise=street.split('double PlinthRise(',1)[1].split('}',1)[0]
        start,step=map(float,re.search(r'\? ([-\d.]+)\+([\d.]+)\*J',rise).groups())
        self.assertIn('const double Toe=PlinthRise(J,N)',street)
        self.assertIn('Y+6,-63.,34.+Toe',street)
        self.assertIn('33.7+PlinthRise(J,N)',(SRC/'SLKramDetails.inl').read_text())
        self.assertIn('Face(GraniteBase,D,C,V(C.X,C.Y,-16.),V(D.X,D.Y,-16.)',street)
        checked=0
        for x,y,u,w,z,eave,roof,style,bays in rows:
            length=math.hypot(u-x,w-y)
            c,s=(u-x)/length,(w-y)/length
            def surface(a,b):
                return self.floor(x+c*a-s*b,y+s*a+c*b)[0]-z
            for j in range(bays+1):
                mid=j*length/bays+(4 if not j else -4 if j==bays else 0)
                for a in [max(0,mid-23)-5,mid,min(length,mid+23)+5]:
                    for b in (163.,228.):
                        grade=surface(a,b)
                        self.assertGreater(grade,-51.,(x,y,j))
                        if (x,y)==(20325,-18924):
                            self.assertTrue(28.<34+start+step*j-grade<39.,(j,grade))
                        checked+=1
            if x==-13654:
                for a in (284,357,430):
                    self.assertTrue(-16.<surface(a,359)<4.)
        self.assertEqual(checked,2262)

    def test_promenade_profile_at_monuments(self):
        for x,y,z in [(-105600,-4200,4154),(-105600,-3600,4141),(-108600,6600,3854)]:
            height,normal=self.floor(x,y)
            self.assertAlmostEqual(height,z,delta=.05)
            self.assertGreater(normal,.99)

    def test_hirsch_rack_contacts(self):
        street=(SRC/'SLBernStreet.h').read_text()
        seats=points('BernPreview.h','Seats')[15:23]
        for x,y,z in seats:
            self.assertAlmostEqual(self.floor(x,y)[0],z,delta=1.)
        length=math.hypot(-2772,10645)
        u,v=-2772/length,10645/length
        def world(a,b):
            return -105700+u*a-v*b,-3800+v*a+u*b
        def local(x,y):
            return u*(x+105700)+v*(y+3800),u*(y+3800)-v*(x+105700)
        line=[local(x,y) for x,y,_ in points('BernPreview.h','TramRoute')]
        trees=[local(-105550+(4*x-y)/math.sqrt(17),-4400+(x+4*y)/math.sqrt(17))
               for x,y,_ in points('BernPreview.h','Allee')]
        cabinet,velo=points('SLBernStreet.h','PromenadeKit')
        for a,b,z in (cabinet,velo):
            self.assertAlmostEqual(self.floor(*world(a,b))[0],z,delta=.1)
            self.assertGreater(min(math.dist((a,b),p) for p in trees),177.)
        a,b,z=cabinet
        for da in (-67,67):
            for db in (-24,24):
                self.assertLess(abs(self.floor(*world(a+da,b+db))[0]-z),2.6)
        for side,sign in [('West',1),('East',-1)]:
            racks=points('SLBernStreet.h',side+'Racks')
            block=street.split(side+'Slope[]={',1)[1].split('};',1)[0]
            fit=re.findall(r'\{\s*([-\d.]+),\s*([-\d.]+)\}',block)
            self.assertEqual(len(racks),10 if sign==1 else 12)
            self.assertEqual(len(racks),len(fit))
            for (a,b,z),pair in zip(racks,fit):
                intercept,slope=map(float,pair)
                self.assertAlmostEqual(self.floor(*world(a,b))[0],z,delta=.1)
                for d in (-56.,56.):
                    x,y=world(a+sign*(d*.38+23),b+sign*(d*.925-9))
                    self.assertAlmostEqual(self.floor(x,y)[0],z+intercept+slope*d,delta=.15)
                # Test a conservative envelope around the angled bike, including tyre offsets.
                def dist(x,y):
                    return math.hypot(max(0,abs(a-x)-58),max(0,abs(b-y)-92))
                def edge(p,q):
                    x,y=p
                    dx,dy=q[0]-x,q[1]-y
                    ts=[0.,1.]
                    for i in (a-58-x,a+58-x):
                        for j in (b-92-y,b+92-y):
                            if dx:ts.append(i/dx)
                            if dy:ts.append(j/dy)
                            if dx or dy:ts.append((i*dx+j*dy)/(dx*dx+dy*dy))
                    return min(dist(x+s*dx,y+s*dy) for s in ts if 0<=s<=1)
                self.assertGreater(min(dist(*t) for t in trees)-40,115.)
                self.assertGreater(min(edge(p,q) for p,q in zip(line,line[1:]))-470,156.)

    def test_ticket_post_ground_clearance(self):
        facade=(SRC/'SLBahnhofFassade.inl').read_text()
        pins=re.findall(r'V\((\d+),(\d+),([\d.]+)\)',facade.split('for(const V& Post:',1)[1].split('){',1)[0])
        self.assertEqual(len(pins),2)
        d=math.hypot(5659,1393)
        for p in pins:
            u,v,z=map(float,p)
            ground=self.floor(-92110+(5659*u+1393*v)/d,-21346+(5659*v-1393*u)/d)[0]
            self.assertAlmostEqual(ground,4090.+z,delta=1.)
            self.assertGreater(abs(u-2600),90)
            column_y={3435:5520,3530:6600}[u]
            self.assertGreater(v-23-(column_y+28.5),3.)
            for a in (-33,33):
                for b in (-23,31):
                    xx=-92110+(5659*(u+a)+1393*(v+b))/d
                    yy=-21346+(5659*(v+b)-1393*(u+a))/d
                    self.assertAlmostEqual(self.floor(xx,yy)[0],4090+z,delta=1.)
        self.assertIn('Block(X,Y+7,Z+102.5,34,30,104.5)',facade)

    def test_station_column_matches_doorway(self):
        entry=(SRC/'SLBernStreet.h').read_text().split('void Station()',1)[1]
        visible=re.search(r'Box\(Lead,C-26,C\+26,([-.\d]+),([-.\d]+),-12,798\)',entry)
        collider=re.search(r'Block\(C,([-.\d]+),178,26,([-.\d]+),186\)',entry)
        y,extent=map(float,collider.groups())
        self.assertEqual(tuple(map(float,visible.groups())),(y-extent,y+extent))

    def test_station_cafe_on_final_grade(self):
        street=(SRC/'SLBernStreet.h').read_text()
        front=(SRC/'SLBahnhofFassade.inl').read_text()
        grid=(SRC/'BernPreview.h').read_text()
        self.assertIn('G=5.+.01*Y',street)
        self.assertIn('Block(X,Y,G+52.,110,43,54)',street)
        self.assertIn('Pane(ShopPane,L+3,R-3,64,17,251)',front)
        self.assertIn('4095.+FMath::Max(0.,L)*.010',grid)
        length=math.hypot(5659,1393)
        for j in range(3):
            u,v=length/2+1240+530*j,443+65*j
            self.assertGreater(u-110-(length/2+805),300)
            self.assertGreater(v-43-69,300)
            # The raw DEM is graded at each triangle vertex before collision.
            # Check that every supporting triangle is on the full-weight apron.
            for du in range(-110,111,10):
                for dv in (-43,-20,0,20,43):
                    x=-92110+(5659*(u+du)+1393*(v+dv))/length
                    y=-21346+(5659*(v+dv)-1393*(u+du))/length
                    faces=self.grid[x//200,y//200]
                    self.assertTrue(faces)
                    for tri in faces:
                        if not all(min(t[m] for t in tri)<=p<=max(t[m] for t in tri) for m,p in enumerate((x,y))):
                            continue
                        for east,south,z in tri:
                            a=.971014*(east+92110)-.239022*(south+21346)
                            b=.239022*(east+92110)+.971014*(south+21346)
                            self.assertTrue(360<=a<=5600 and 0<=b<=1030,(a,b))
                    local=.239022*(x+92110)+.971014*(y+21346)
                    self.assertAlmostEqual(.01*local,.01*(v+dv),delta=.001)

    def test_station_fixed_lights_and_portal(self):
        street=(SRC/'SLBernStreet.h').read_text()
        panes=street.split('void Station()',1)[1].split('for(double Q:{',1)[1].split('// Station threshold:',1)[0]
        self.assertIn('Block((JambL+JambR)*.5,-109.,158.5,(JambR-JambL)*.5,7.,151.5)',panes)
        a,b=map(float,panes.split('}',1)[0].split(','))
        self.assertGreater((b-5)-(a+5),400)
        self.assertIn('const double FrontY=S>0.?69.:78.',street)
        passage=street.split('void Christoffel(){',1)[1]
        data=passage.split('Passage[][4]=',1)[1].split(';',1)[0]
        rows=[tuple(map(float,t.split(','))) for t in re.findall(r'\{([^{}]+)\}',data)]
        self.assertIn('for(double Side:{-72.,72.})',passage)
        self.assertIn('Block(430,31,132,174,25,128)',passage)
        self.assertIn('Block(0,34,51,98,29,55)',passage)
        for j,(a,b) in enumerate(segments(rows),1):
            # At the tightest end of each linear section, allow a full 70 cm
            # player capsule on each side of the two tactile bands.
            margin=min(a[2]-a[1],b[2]-b[1])/2-83
            self.assertGreater(margin-(151 if j==3 else 0),70)
        y,l,r,z=rows[2]
        self.assertGreater((r-l)/2-182*2.5-31,80)
        y1,l1,r1,z1=rows[3]
        spacing=math.hypot(y1-y,r1-r)/6
        self.assertLess(98+4,spacing/2)
        self.assertGreater(256,spacing/2+4)
        self.assertLess(604,1.5*spacing-4)

    def test_riverside_terrace_and_awning(self):
        grid=(SRC/'BernPreview.h').read_text()
        garden=(SRC/'SLDampfGarten.inl').read_text()
        street=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('DZAareBelag(Paint,Len,L,R,Lo,Hi)',grid)
        self.assertIn('Draw(6,0.,Length,268.,304.)',garden)
        self.assertIn('57.,706.,Length-103.',garden)
        self.assertIn('57.,706.,Span-103.',street)
        self.assertIn('RailA(A.X,66.',street)
        route=points('BernPreview.h','MarziliUfer')
        def frame(u,d):
            length=math.hypot(517,3201)
            return -56581+(517*u+3201*d)/length,67609+(517*d-3201*u)/length
        def clearance(x,y):
            for (a,b,_),(c,e,_) in segments(route):
                dx,dy=c-a,e-b
                f=max(0.,min(1.,((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy)))
                self.assertGreater(math.hypot(x-a-dx*f,y-b-dy*f),155.)
        for u in range(0,3243,13):
            clearance(*frame(u,304))
        poles=points('SLBernStreet.h','DampfPoles')
        for (a,d,z),(b,e,h) in segments(poles):
            for k in range(11):
                t=k/10
                foot=self.floor(*frame(a+(b-a)*t,d+(e-d)*t))[0]
                lamp=18 if k in (2,7) else 0
                self.assertGreater(z+(h-z)*t+312-156*t*(1-t)-lamp-foot,245)

    def test_mill_service_counter_and_vines(self):
        mill=(SRC/'SLMillDetail.inl').read_text()
        street=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Box(PolishedSill,1210,1520,198,305,402,408)',mill)
        self.assertIn('Block(1365,251.5,347.5,155,53.5,60.5)',street)
        length=math.hypot(1709,275)
        def ground(u,v):
            return self.floor(-58290+(1709*u-275*v)/length,67334+(275*u+1709*v)/length)[0]
        for u in range(1210,1521,10):
            for v in (198,251.5,305):
                self.assertTrue(98<408-ground(u,v)<116,(u,v))
        self.assertAlmostEqual(ground(1470,400),293.6,delta=.2)
        roots=points('SLMillDetail.inl','RootsDZ')
        self.assertEqual(len(roots),6)
        for u,v,z in roots:
            self.assertAlmostEqual(ground(u,v),z,delta=.2)
        self.assertNotIn('LoadObject<',mill)
        for name in ('ground_05_01','ground_08_02'):
            path='/Game/PN_FoliageCollection/Meshes/groundPlantMesh/'+name
            self.assertIn('FoliageMesh(TEXT("'+path+'.'+name+'"))',street)
            self.assertIn('+Map='+path,(ROOT/'Config'/'DefaultEditor.ini').read_text())
            self.assertIn(path+'.'+name,(SRC/'BernPreview.h').read_text())

    def test_kreuzgasse_sill_heights(self):
        west=(SRC/'SLKramDetails.inl').read_text().split('void KreuzgasseWest(){',1)[1]
        self.assertIn('Frame(V(4267,-19124,0),V(4463,-17044,0));',west)
        levels=list(map(float,west.split('Levels[]={',1)[1].split('}',1)[0].split(',')))
        self.assertEqual(len(levels),7)
        d=math.hypot(196,2080)
        for k in range(1201):
            t=k/1200
            x,y=4267+196*t-2080*19/d,-19124+2080*t+196*19/d
            i=min(5,k//200)
            height=levels[i]+(levels[i+1]-levels[i])*(t*6-i)
            self.assertAlmostEqual(self.floor(x,y)[0],height,delta=4.)
        self.assertNotRegex(west,r'\b(?:Stone|Slate|Block)\b')

    def test_garden_entry_and_service_wing(self):
        src=(SRC/'SLBernStreet.h').read_text()
        mill=(SRC/'SLMillDetail.inl').read_text()
        grid=(SRC/'BernPreview.h').read_text()
        self.assertIn('MillEntrance();',src)
        self.assertIn('MillServiceWing();',src)
        self.assertIn('FVector(-59957.,65722.,0.)',grid)
        faces=survey_section((-63000,63000),2)
        edge={(-60041.,66247.,32.),(-59873.,65197.,32.)}
        self.assertTrue(any(edge.issubset(set(face)) and max(p[2] for p in face)==645 for face in faces))
        self.assertIn('Box(GreenCedar,Center-105,Center+105,12,23,300,Spring)',mill)
        d=math.hypot(1719,275)
        pots=points('SLMillDetail.inl','DZPots')
        for u,v,h in pots:
            x,y=-60009+(1719*u-275*v)/d,67054+(275*u+1719*v)/d
            self.assertAlmostEqual(self.floor(x,y)[0],h,delta=.12)
            self.assertGreater(abs(420-u)-25,100)
        for i,p in enumerate(pots):
            for other in pots[i+1:]:
                self.assertGreater(math.dist(p[:2],other[:2]),50)
        # At the western cultural entrance the connected path must include
        # the actual arrival coordinate with enough space for the capsule.
        a,b,c,d=map(float,re.search(r'Segment\(FVector\(([-\d.]+),([-\d.]+),0\),FVector\(([-\d.]+),([-\d.]+),0\),609\)',grid).groups())
        length=math.hypot(c-a,d-b)
        u,v=(c-a)/length,(d-b)/length
        field=(SRC/'SLField.cpp').read_text()
        x,y,z=map(float,re.search(r'\{\{([-\d.]+),([-\d.]+),([-\d.]+)\},[\d.]+,TEXT\("Haupteingang"\)',field).groups())
        self.assertAlmostEqual(self.floor(x,y)[0],z,delta=1.)
        self.assertTrue(532+35<(x-a)*u+(y-b)*v<length-35)
        self.assertTrue(-244+35<(y-b)*u-(x-a)*v<191-35)
        for w in (-137,0,100):
            heights=[self.floor(a+u*k-v*w,b+v*k+u*w)[0] for k in range(40,int(length),10)]
            self.assertLess(max(abs(p-q) for p,q in segments(heights)),1.1)

    def test_arcade_lanterns_and_flag_mesh(self):
        street=(SRC/'SLBernStreet.h').read_text()
        detail=(SRC/'SLKramDetails.inl').read_text()
        rows=[list(map(int,row.split(','))) for row in re.findall(r'\{([^{}]+)\}',street.split('KramRows[]={',1)[1].split('};',1)[0])]
        pairs=re.findall(r'\{(\d+),(\d+)\}',detail.split('Pairs[][2]=',1)[1].split(';',1)[0])
        self.assertEqual(len(pairs),5)
        for pair in pairs:
            eyes=[]
            for side,key in enumerate(pair):
                x,y,j,k,z,h,w,style,count=next(row for row in rows if row[0]==int(key))
                length=math.hypot(j-x,k-y)
                u=length-38 if side else 38
                h0=z+768+9*(style%3)
                self.assertLess(h0,h-35)
                eyes.append((x+((j-x)*u-(k-y)*262)/length,y+((k-y)*u+(j-x)*262)/length,h0))
            self.assertTrue(1200<math.dist(*eyes)<2000)
            x,y,z=[(u+v)/2 for u,v in zip(*eyes)]
            self.assertGreater(z-63-38-self.floor(x,y)[0],600)
        flag=street.split('void Banner(',1)[1].split('double PlinthRise(',1)[0]
        axes=[]
        for name in ('UCut','VCut'):
            seq=list(map(int,flag.split(name+'[]={',1)[1].split('}',1)[0].split(',')))
            self.assertEqual(sorted(set(seq)),seq)
            self.assertTrue({0,3,8,12,17,20}<=set(seq))
            axes.append(seq)
        self.assertLessEqual(4*(len(axes[0])-1)*(len(axes[1])-1),400)
        self.assertIn('Box(Paint,U-2.,U+2.,22.,42.,54.,210.)',street)
        self.assertIn('Panel(ShopPane,X-D,X+D,41.5,61,205)',street)

    def test_dampfzentrale_bar_and_foliage(self):
        street=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('BAR & TAKE AWAY',street)
        beds=street.split('Border(DampfGround,',1)[1].split('int32 Shared=0,Batches=0,Singles=0;',1)[0]
        places=re.findall(r'\{(-?[\d.]+),([\d.]+),([\d.]+)\}',beds)
        self.assertEqual(len(places),41)
        d=math.hypot(1709,275)
        def world(u,v):
            return -58290+(1709*u-275*v)/d,67334+(275*u+1709*v)/d
        path=points('BernPreview.h','MarziliUfer')
        for row in places:
            u,v,h=map(float,row)
            x,y=world(u,v)
            self.assertAlmostEqual(self.floor(x,y)[0]-h,1.3,delta=.15)
            for (a,b,_),(c,e,_) in segments(path):
                t=min(1.,max(0.,((x-a)*(c-a)+(y-b)*(e-b))/((c-a)**2+(e-b)**2)))
                self.assertGreater(math.hypot(x-a-t*(c-a),y-b-t*(e-b)),170.)
        for u in (390,800,1210):
            height=428-self.floor(*world(u,305))[0]
            self.assertTrue(90<height<130)

    def test_dampfzentrale_river_side(self):
        src=(SRC/'SLBernStreet.h').read_text().split('void Dampfzentrale(){')[1].split('void Marzilibad(){')[0]
        self.assertIn('Panel(FactoryGlass',src)
        self.assertIn('PlasterSkin(WornPlaster',src)
        self.assertEqual(src.count('Frame(V('),4)
        # Follow the whole approach past the projecting sills and corner drainpipes.
        route=points('BernPreview.h','MarziliUfer')
        self.assertTrue(39500<sum(math.dist(a,b) for a,b in segments(route))<40500)
        self.assertIn(('MarziliUfer','22','108'),district_roads())
        for x,y,_ in samples(route,15):
            if not 63000<y<69000:continue
            for row in re.findall(r'Frame\(V\(([-\d]+),([-\d]+),0\),V\(([-\d]+),([-\d]+),0\)\)',src):
                a,b,c,d=map(float,row)
                dx,dy=c-a,d-b
                t=min(1.,max(0.,((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy)))
                self.assertGreater(math.hypot(x-a-dx*t,y-b-dy*t),108+100)
        stops=(SRC/'SLField.cpp').read_text()
        x,y,z,yaw=map(float,re.search(r'\{\{([-\d.]+),([-\d.]+),([-\d.]+)\},([-\d.]+),TEXT\("Maschinenhalle"\)',stops).groups())
        self.assertAlmostEqual(self.floor(x,y)[0],z,delta=1.)
        distance=abs((-56000-x)*math.sin(math.radians(yaw))- (67600-y)*math.cos(math.radians(yaw)))
        self.assertGreater(distance,250.)

    def test_matte_exits(self):
        flights,_,world=matte()
        for x,y,z in (flights[0][0],flights[-1][1]):
            for d in (-60,0,60):
                a,b,_=world(x+d,y,z)
                ground,normal=self.floor(a,b)
                self.assertLess(abs(ground-z),20,(a,b))
                self.assertGreater(normal,math.cos(math.radians(47)),(a,b))
        for i,(start,end,_) in enumerate(flights[2:],2):
            for x,y,z in samples([start,end],12):
                for d in (-60,0,60):
                    a,b,_=world(x+d,y,z) if i==4 else world(x,y+d,z)
                    self.assertLess(self.floor(a,b)[0],z+6,(a,b,z))

    def test_matte_roofs(self):
        flights,_,world=matte()
        roofs=defaultdict(list)
        for a,b,c in survey_section((0,-12600),1):
            for ix in range(int(min(a[0],b[0],c[0])//200),int(max(a[0],b[0],c[0])//200)+1):
                roofs[ix].append((a,b,c))
        for start,end,_ in flights[1:4]:
            checked=0
            for u,v,z in samples([start,end],20):
                for offset in (-45,0,45):
                    x,y,_=world(u,v+offset,z)
                    for (ax,ay,az),(bx,by,bz),(cx,cy,cz) in roofs[int(x//200)]:
                        det=(bx-ax)*(cy-ay)-(cx-ax)*(by-ay)
                        if abs(det)<1.e-6:
                            continue
                        s=((x-ax)*(cy-ay)-(cx-ax)*(y-ay))/det
                        t=((bx-ax)*(y-ay)-(x-ax)*(by-ay))/det
                        if min(s,t,1-s-t)>=0:
                            gap=az+s*(bz-az)+t*(cz-az)-z
                            self.assertTrue(gap>230 or gap<0,(x,y,gap))
                            checked+=gap>230
            self.assertGreater(checked,120)

    def test_pavilion_and_museum_cuts(self):
        def door(p):
            x,y,z=p
            return z==3987 and 5561<=x+25200<=6548 and 232<=y-37800<=1358
        def curtain(p):
            x,y,z=p
            return 4047<=z<=5187 and math.hypot(x+88200-3227,y-12600-1614)<700
        self.assertEqual(sum(all(map(door,t)) for t in survey_section((-25200,37800),1)),2)
        self.assertEqual(sum(all(map(curtain,t)) for t in survey_section((-88200,12600),2)),96)

    def test_sitem(self):
        for x,y,z in ((-182620,-17670,4435.45),(-184314,-14108,4323.21),
                      (-185180,-13498,4329.16),(-182600,-13433,4351.79),(-185565,-12040,4348.65)):
            h,n=self.floor(x,y)
            self.assertAlmostEqual(z,h,delta=.5)
            self.assertGreater(n,.98)
        for u in range(75,8210,75):
            for d in (-280,-170,-60,65):
                x=-180087.+(-7542*u-3404*d)/8274.59848
                y=-14732.+(3404*u-7542*d)/8274.59848
                h,n=self.floor(x,y)
                self.assertGreater(n,.965)
                self.assertGreater(4834-h,430.)
        def former(p):
            x,y,z=p
            return z==4564 and 9666<=x+189000<=10944 and 10045<=y+25200<=10581
        self.assertEqual(sum(all(map(former,t)) for t in survey_section((-189000,-25200),1)),4)

    def test_bypass_crossfall(self):
        for name,width in (('Schwarzenburg',490),('InselZufahrt',565)):
            route=points('BernPreview.h',name)
            for a,b in zip(route,route[1:]):
                dist=math.dist(a,b)
                nx,ny=(a[1]-b[1])/dist,(b[0]-a[0])/dist
                for x,y,_ in samples([a,b],110.):
                    for q in (-width,0,width):
                        h,n=self.floor(x+nx*q,y+ny*q)
                        self.assertGreater(n,.96,(name,x,y,q))
        self.assertEqual(points('BernPreview.h','KornTram')[-1],points('BernPreview.h','CasinoTram')[0])

    def test_nydegghof(self):
        mod=(SRC/'SLBernStreet.h').read_text().split('void Nydegghof(){')[1].split('void Nydegg(')[0]
        x,y,z,X,Y,_=map(float,re.search(r'Frame\(V\(([^)]+)\),V\(([^)]+)\)',mod).expand(r'\1,\2').split(','))
        d=math.hypot(X-x,Y-y)
        c,s=(X-x)/d,(Y-y)/d
        a,b=map(float,re.search(r'return ([\d.]+)\+([\d.]+)\*U;',mod).groups())
        counts=map(int,re.search(r'Steps=S<0\?(\d+):(\d+)',mod).groups())
        self.assertEqual(re.findall(r'Flight\((\d+),',mod),['244','884'])
        self.assertIn('D>0.?1582.:2094.+.025*U',(SRC/'BernPreview.h').read_text())
        for sign,n in zip((-1,1),counts):
            height=a+b*1364*sign
            self.assertTrue(14<height/(2*n)<18 and 28<480/n<34)
            self.assertLess(math.degrees(math.atan(height/960)),35.)
            for u in range(1400,1610,20):
                U=sign*u
                top,nz=self.floor(x+c*U+s*330,y+s*U-c*330)
                self.assertLess(abs(z+a+b*U-top),20)
                self.assertGreater(nz,.8)
            start=(x+c*244*sign-s*850,y+s*244*sign+c*850)
            for i,j in samples([start,(37760,-24640),(37000,-25100),(36750,-25375)]):
                self.assertGreater(self.floor(i,j)[1],.90)

    def test_muenstergasse_terrace(self):
        def moved(q,layer):
            x,y,z=q
            if z!=3834 or not (3995<=x<=4258 and 5912<=y+12600<=6441):
                return q
            return (4093 if layer==1 and (x,y+12600)==(4037,6441) else x,y,3678.)
        def normal(a,b,c):
            u,v,w=[q-p for p,q in zip(a,b)]
            d,e,f=[q-p for p,q in zip(a,c)]
            return v*f-w*e,w*d-u*f,u*e-v*d
        for layer,expected in ((1,3),(2,12)):
            changed=0
            for before in survey_section((0,-12600),layer):
                after=tuple(moved(v,layer) for v in before)
                if after==before:
                    continue
                changed+=1
                self.assertGreater(sum(a*b for a,b in zip(normal(*after),normal(*before))),0.)
            self.assertEqual(changed,expected)
        for i in range(0,519,7):
            x=4033+(97*i-509*142)/math.hypot(97,509)
            y=-6675+(509*i+97*142)/math.hypot(97,509)
            self.assertLess(abs(3424-self.floor(x,y)[0]),12.)

    def test_kunsthalle_front_steps(self):
        yaw=math.atan2(581,104)
        for i in range(-8,8):
            for j in range(9):
                a=math.pi*i/32
                b=math.pi*(i+1)/32
                u=(math.sin(a)*(8-j)+math.sin(b)*j)/8
                v=(math.cos(a)*(8-j)+math.cos(b)*j)/8
                for k in range(8):
                    r=590+34*k
                    x=-18883+r*(math.cos(yaw)*u-math.sin(yaw)*v)
                    y=25751+r*(math.sin(yaw)*u+math.cos(yaw)*v)
                    h=3251-15.5*k
                    terrain_z=self.floor(x,y)[0]
                    # No step can be buried. The approach must be below one riser.
                    self.assertLess(terrain_z,h,(i,j,k,x,y))
                    if k==7:
                        self.assertLess(h-terrain_z,15.5)

    def test_bundesplatz(self):
        street = (SRC/'SLBernStreet.h').read_text()
        land = (SRC/'BernPreview.h').read_text()
        zone = street.split('void Bundesplatz()',1)[1].split('void Parliament()',1)[0]
        x0,y0,x1,y1 = map(int,re.search(r'Frame\(V\((-?\d+),(-?\d+),0\),V\((-?\d+),(-?\d+),0\)\)', zone).groups())
        self.assertEqual((x0,y0),(-61461,-7255))
        self.assertIn('P.Last().Z=FMath::Lerp(P.Last().Z,FederalDatum(U,D),Weight)',land)
        self.assertIn('SLRegion::FederalDatum(X,Y)+H',zone)
        self.assertIn('Slab(Id,X+.47,D+.42,X+99.53,D+59.58,.56)',zone)
        a,b=(x1-x0)/math.dist((x0,y0),(x1,y1)),(y0-y1)/math.dist((x0,y0),(x1,y1))
        seen=0
        for cells in self.grid.values():
            for tri in cells:
                uv=[((x-x0)*a-(y-y0)*b,(x-x0)*b+(y-y0)*a,z) for x,y,z in tri]
                us,vs,_=zip(*uv)
                if min(us)>6060 or max(us)<0 or min(vs)>3660 or max(vs)<0:
                    continue
                # Even partly covered edge triangles must have all vertices on the fitted plane.
                for u,v,z in uv:
                    self.assertTrue(4150<z<4320)
                    self.assertLessEqual(max(abs(u-3030)-3030,abs(v-1830)-1830),510-224)
                seen+=1
        self.assertGreater(seen,1100)
        centre,step=map(float,re.search(r'const V A=P\(([0-9.]+)\+I\*([0-9.]+),1875',zone).groups())
        jets=[(centre+i*step,1875+(j-(n-1)*.5)*1350/(n-1))
              for i in range(-2,3) for n in [5 if i else 6] for j in range(n)]
        self.assertEqual(len(set(jets)),26)
        for x,y in jets:
            self.assertTrue(46<x<6014 and 46<y<3614)
            self.assertGreater(min(abs(x-416*k) for k in range(1,6)),18.)

    def test_marzili_steps(self):
        code=(SRC/'SLBernStreet.h').read_text().split('void Marzili()',1)[1].split('void AareWalk()',1)[0]
        landings=re.findall(r'Access\(V\((-?\d+),(\d+),(\d+)\),(\d+)\)',code)
        self.assertEqual(len(landings),2)
        for access in landings:
            x,y,z,n=map(int,access)
            rise=(z-68)/n
            self.assertTrue(0<rise<=17.)
            for offset in (-75,0,75):
                ground,_=self.floor(x-(336 if n==11 else 248),y+offset)
                self.assertLess(abs(ground-z),29.)
                for i in range(1,n+1):
                    h,_=self.floor(x+(i-.5)*32,y+offset)
                    self.assertLessEqual(h,z-i*rise+1.)
                bed,_=self.floor(x+n*32+65,y+offset)
                self.assertLess(bed,63.)
                river=points('BernPreview.h','Upper')
                a,b=next((a,b) for a,b in segments(river) if a[1]<y<b[1])
                u=(y-a[1])/(b[1]-a[1])
                self.assertLess(abs(x+n*32+65-(a[0]+(b[0]-a[0])*u)),2920-82)

    def test_old_town_ground(self):
        code=(SRC/'SLField.cpp').read_text()
        for name in ('Kramgasse','Zytglogge','Bärenplatz'):
            x,y,z=map(float,re.search(r'\{\{(-?\d+),(-?\d+),([\d.]+)\},[-.\d]+,TEXT\("'+name+r'"\)',code).groups())
            floor,nz=self.floor(x,y)
            self.assertAlmostEqual(z,floor,delta=.5)
            self.assertGreater(nz,.85)
        for x,y,z,rad in [(-19500,-15300,3796,174),(-61700,-12548,4198,225)]:
            for i in range(16):
                t=i*math.pi/8
                h,_=self.floor(x+rad*math.cos(t),y+rad*math.sin(t))
                self.assertTrue(z-28<h<z+43,(x,y,i,h))

    def test_bear_pit_deck(self):
        rim=points('SLBernStreet.h','BearRim')
        self.assertEqual(len(rim),39)
        def normal(i):
            if i==0: return -.31,1
            if i==len(rim)-1: return -.34,1
            def tangent(p,q):
                d=math.dist(p[:2],q[:2])
                return (q[0]-p[0])/d,(q[1]-p[1])/d
            ax,ay=tangent(rim[i-1],rim[i])
            bx,by=tangent(rim[i],rim[i+1])
            scale=1+ax*bx+ay*by
            return (ay+by)/scale,(-ax-bx)/scale
        def sides(i):
            x,y,z=rim[i]
            a,b=normal(i)
            w=295 if i<20 else 270 if i<24 else 245 if i==24 else 205 if i<32 else 220
            return (x-4*a,y-4*b,z),(x+w*a,y+w*b,z-(45 if i==0 else 0))
        stop=re.search(r'\{\{(\d+),(-\d+),([\d.]+)\},([\d.]+),TEXT\("Bärengraben"\)',(SRC/'SLField.cpp').read_text())
        px,py,pz,yaw=map(float,stop.groups())
        a,l=sides(18)
        b,r=sides(19)
        def area(a,b,x,y):
            return (b[0]-a[0])*(y-a[1])-(b[1]-a[1])*(x-a[0])
        for p,q in ((a,b),(b,r),(r,l),(l,a)):
            self.assertGreater(abs(area(p,q,px,py))/math.dist(p[:2],q[:2]),35)
        for p,q,t in ((a,b,r),(a,r,l)):
            denom=area(p,q,*t[:2])
            weights=[area(i,j,px,py)/denom for i,j in ((q,t),(t,p),(p,q))]
            if min(weights)>=0:
                self.assertAlmostEqual(pz,sum(k*v[2] for k,v in zip(weights,(p,q,t))),delta=.1)
                break
        else:self.fail('Travel capsule outside the deck')
        for i in range(len(rim)-1):
            a,l=sides(i)
            b,r=sides(i+1)
            # The deck is triangulated through a-r, not bilinearly interpolated.
            for j in range(13):
                for k in range(13):
                    u,v=j/12,k/12
                    left,right,corner=max(u-v,0.),max(v-u,0.),min(u,v)
                    x,y,h=((1-max(u,v))*p+left*q+corner*t+right*w for p,q,t,w in zip(a,b,r,l))
                    offset=h-self.floor(x,y)[0]
                    self.assertGreater(offset,1.,(i,j,k))
                    if k==12:self.assertLess(offset,21.,(i,j))

    def test_water_entries(self):
        _,_,lip,widths=water_sections()
        # Two deep channels and the deck above the western edge of the weir.
        terrace=(SRC/'SLBernStreet.h').read_text().split('void Schwelle(){',1)[1]
        def deck(x,y):
            u,v=x+16525,y-11858
            L=math.hypot(3024,402)
            a,b=(3024*u-402*v)/L,(402*u+3024*v)/L
            self.assertIn('Face(Slate,V(-425,225,167),C,D,E,V::UpVector)',terrace)
            self.assertTrue(225<b<1400 and -425<a<3045+645*(b-225)/1175)
            return 167
        for x,y,expected in ((5100,9250,-65),(17750,6880,-83),(-13600,12750,None)):
            f=(y-lip(x))/lip(x,widths)
            k=max(0,min(1,(-x-11500)/1900))
            zs=[26,-36,-59,-80-30*k,-101-34*k,-189-12*k,-269]
            rows=[0,.16,.35,.56,.72,.86,1]
            i=next(t for t in range(1,len(rows)) if f<=rows[t])
            w=zs[i-1]+(zs[i]-zs[i-1])*(f-rows[i-1])/(rows[i]-rows[i-1])
            z=self.floor(x,y)[0]+2.15
            if expected is None:
                self.assertLess(z,w)
                self.assertGreater(deck(x,y),w+11.)
            else:
                self.assertAlmostEqual(w,expected,delta=3.)
                self.assertTrue(w-155<=z<=w+1.5)
        self.assertGreater(self.floor(16500,13400)[0],-300+11)
        for x in range(15000,23000,500):
            self.assertGreater(self.floor(x,7140-.2*x-60)[0],26+1.5,x)

    def test_tychsteg(self):
        street=(SRC/'SLBernStreet.h').read_text().split('void Tychsteg(){',1)[1]
        x,y,u,v=map(float,re.search(r'Frame\(V\((\d+),(\d+),0\),V\((\d+),(\d+),0\)',street).groups())
        length=math.hypot(u-x,v-y)
        a,b=(u-x)/length,(v-y)/length
        for s in (-65,0,65):
            for t,z in ((0,63),(length,78)):
                floor=self.floor(x+t*a-s*b,y+t*b+s*a)[0]
                self.assertLess(abs(z-floor),31.,(s,t,floor))
            for i in range(1,48):
                t=i*length/48
                self.assertLess(self.floor(x+t*a-s*b,y+t*b+s*a)[0],123.)
        self.assertIn('Box(Slate,L,R,-118,118,94,123)',street)
        self.assertIn('S:{-114.,114.}',street)

    def test_mattebach(self):
        length=math.hypot(2549,-1712)
        c,s=2549/length,-1712/length
        for u in range(-1500,1351,10):
            for d in (-52,0,52):
                v=-524-.085*u+d
                x,y=31655+c*u-s*v,-4510+s*u+c*v
                depth=-33-26-.006*u-self.floor(x,y)[0]
                self.assertGreater(depth,0.,(u,d))
                self.assertLess(depth,55.,(u,d))

    def test_kleine_seat(self):
        x,y,z=points('BernPreview.h','Seats')[25]
        a=math.radians(72.275)
        body=(SRC/'SLBernStreet.h').read_text().split('void KleineSchanze(){',1)[1].split('void GrosseSchanze()',1)[0]
        self.assertIn('Face(Slate,A,B,C,D,Up)',body)
        self.assertIn('Frame(V(-85000,14118,4580)',body)
        rim=body.split('const V Edges[]=',1)[1].split('};',1)[0]
        outline=[tuple(map(float,row)) for row in re.findall(r'\{(-?\d+),(\d+),0\}',rim)]
        self.assertEqual(len(outline),10)
        for d in (0,67,70,110,118):
            dx=x+d*math.cos(a)+85000
            dy=y+d*math.sin(a)-14118
            left=dx*math.sin(a)-dy*math.cos(a)
            forward=dx*math.cos(a)+dy*math.sin(a)
            self.assertTrue(110<forward<550 and abs(left)<370)
            for (u,v),(w,h) in zip(outline,outline[1:]+outline[:1]):
                gap=((left-u)*(h-v)-(forward-v)*(w-u))/math.hypot(w-u,h-v)
                self.assertGreater(gap,42.)
            self.assertLess(self.floor(x+d*math.cos(a),y+d*math.sin(a))[0],z)
            self.assertEqual(z,4580)

    def test_pool_bed(self):
        rows,x,y,c,s=baths()
        region=(SRC/'BernPreview.h').read_text()
        margin,bed=map(float,re.search(r'Aare::Bath\(FVector\(East,South,0\),([\d.]+)\)\)\{P.Last\(\).Z=([\d.]+)',region).groups())
        self.assertTrue(215<bed+2.15<260 and 0<274-bed<43)
        touched=[0]*len(rows)
        tris={tuple(t) for (i,j),batch in self.grid.items() if -305<=i<=-260 and 219<=j<=290 for t in batch}
        for t in tris:
            uv=[(c*(X-x)+s*(Y-y),c*(Y-y)-s*(X-x)) for X,Y,Z in t]
            us,vs=zip(*uv)
            for k,(a,b,d,e,*_) in enumerate(rows):
                if min(us)>b or max(us)<a or min(vs)>e or max(vs)<d: continue
                for (u,v),(X,Y,Z) in zip(uv,t):
                    self.assertTrue(-61000<=X<=-52000 and 43800<=Y<=58000)
                    self.assertLess(max(a-u,u-b,d-v,v-e),margin)
                touched[k]+=1
        self.assertGreater(min(touched),2)

    def test_east_choir_on_survey(self):
        h=(SRC/'SLBernStreet.h').read_text().split('void EastChoir()',1)[1].split('void Choir()',1)[0]
        walls=survey_section((-12600,-12600),2)
        edges={(a[:2],b[:2],a[2],c[2]) for t in walls for a,b,c in [t[i:]+t[:i] for i in range(3)] if a[2]==b[2]<c[2]}
        for key,n,low in [('Bays',3,3119),('Spurs',2,3112)]:
            block=h.split(key+'[][2]=',1)[1].split('};',1)[0]
            pts=[(int(x),int(y)) for x,y in re.findall(r'\{(\d+),(-\d+),0\}',block)]
            self.assertEqual(len(pts),2*n)
            for a,b in zip(pts[::2],pts[1::2]):
                self.assertIn((a,b,low,4676),edges)
                if key=='Bays': self.assertIn((a,b,4676,5599),edges)
                L=math.dist(a,b)
                dx,dy=(b[0]-a[0])/L,(b[1]-a[1])/L
                self.assertLess(dy,0)
                for u in range(4,int(L)-2,15):
                    z=self.floor(a[0]+u*dx-7*dy,a[1]+u*dy+7*dx)[0]
                    self.assertTrue(3350<z<3495,(a,b,u,z))

    def test_monbijou_stops(self):
        self.assertIn(('MonbijouTram','42','840'),district_roads())
        wire=points('SLBernStreet.h','MonbiWire')
        axis=points('BernPreview.h','MonbijouTram')
        self.assertEqual(len(wire),19)
        for i,(x,y,h) in enumerate(wire):
            self.assertAlmostEqual(self.floor(x,y)[0],h,delta=.6)
            pole=x+(-596 if i in (0,2,3,5,10,15,16,17) else 596)
            self.assertTrue(-32<self.floor(pole,y)[0]-h<40)
        for x,y,_ in samples(wire,55.):
            a,b=next((a,b) for a,b in segments(axis) if a[1]<=y<=b[1])
            self.assertAlmostEqual(x,a[0]+(b[0]-a[0])*(y-a[1])/(b[1]-a[1]),delta=.5)
        for cx,cy,h,m,g,u in ((-121620.9,67850,2056,.122,-.005,0),(-116227,109000,2996,.178,.046,1000)):
            for a in (*range(-425,426,25),587,645,703):
                for d in (-628,-610,-552,-440):
                    x=cx+((u+a)*m-d)/math.hypot(m,1)
                    y=cy+(u+a+d*m)/math.hypot(m,1)
                    self.assertAlmostEqual(self.floor(x,y)[0],h+g*(y-cy),delta=.2)

    def test_wander_facade_and_monbijou_tree_rings(self):
        cafe=(SRC/'SLCafeWander.inl').read_text()
        grid=(SRC/'BernPreview.h').read_text()
        start,end=(-115604,106518),(-114871,110655)
        wall=[tri for tri in survey_section((-113400,100800),2)
              if {p[:2] for p in tri}=={start,end}]
        self.assertEqual(len(wall),2)
        self.assertEqual({p[2] for tri in wall for p in tri},{2475,4230})
        self.assertIn('Frame(V(-115604,106518,0),V(-114871,110655,0))',cafe)
        span=math.dist(start,end)
        nx,ny=-(end[1]-start[1])/span,(end[0]-start[0])/span
        self.assertLess(nx,-.98)
        for i in range(81):
            for d in (0,13,106):
                x=start[0]+(end[0]-start[0])*i/80+d*nx
                y=start[1]+(end[1]-start[1])*i/80+d*ny
                self.assertAlmostEqual(self.floor(x,y)[0],2996+.046*(y-109000),delta=.2)
        rings=re.findall(r'Bed\((-\d+),(\d+),\d\)',cafe)
        self.assertEqual(len(set(rings)),6)
        for ex,sy in rings:
            self.assertIn(f'FVector({ex},{sy},',grid)
            east,south=int(ex),int(sy)
            wander=south>100000
            k=.178 if wander else .122
            for u in range(-64,65,16):
                for v in range(-64,65,16):
                    x=east+(k*u-v)/math.hypot(1,k)
                    y=south+(u+k*v)/math.hypot(1,k)
                    ref=2996+.046*(y-109000) if wander else 2056-.005*(y-67850)
                    if east==-121177:ref-=29.25*max(0,min(x+121200,66600-y))/600
                    self.assertAlmostEqual(self.floor(x,y)[0],ref,delta=.2)

    def test_tour_landings(self):
        code=(SRC/'SLField.cpp').read_text()
        rows=re.findall(r'\{\{([-.\d]+),([-.\d]+),([-.\d]+)\},[-.\d]+,TEXT\("([^"]+)"\)',code)
        viewpoints={name:(float(x),float(y),float(z)) for x,y,z,name in rows}
        for name in ('Hirschengraben','Sulgenau','Wander','Dampf · Garten','Münsterchor'):
            x,y,z=viewpoints[name]
            h,n=self.floor(x,y)
            self.assertAlmostEqual(z,h,delta=.25,msg=name)
            self.assertGreater(n,.96)
            for deg in range(0,360,30):
                a=math.radians(deg)
                self.assertLess(abs(self.floor(x+38*math.cos(a),y+38*math.sin(a))[0]-z),6.,name)
        x,y,z=viewpoints['Confiserie']
        u=(5659*(x+92110)-1393*(y+21346))/math.hypot(5659,1393)
        v=(1393*(x+92110)+5659*(y+21346))/math.hypot(5659,1393)
        self.assertAlmostEqual(v,300.,delta=.1)
        self.assertAlmostEqual(z,3664+(v+330)*32/2340,delta=.05)
        self.assertGreater(u-(3890-870*(v+330)/2340),170.)
        self.assertGreater(4388-148*(v+330)/2340-u-118,170.)

    def test_pergola_walkway(self):
        mill=(SRC/'SLMillDetail.inl').read_text()
        kit=(SRC/'SLBernStreet.h').read_text()
        length=math.hypot(1709,275)
        def ground(u,v):
            return self.floor(-58290+(1709*u-275*v)/length,67334+(275*u+1709*v)/length)[0]
        box=mill.split('Box(PowderSteel,-948,-940,',1)[1].split(')',1)[0]
        lo,hi,base,top=map(int,box.split(','))
        for y in range(lo,hi+1,5):
            self.assertGreater(base-ground(-944,y),226.)
            self.assertLess(top,632.-14.*(y-16.)/498.)
        # The longest inverted sprig at the low end stays clear of a walking capsule.
        for u in range(-1040,-79,96):
            for v in range(16,515,23):
                self.assertGreater(632.-14.*(v-16.)/498.-9.-79.-ground(u,v),199.)
        self.assertIn('Position=At(Branch)-Turn.RotateVector(Pivot*Scale)',kit)
        self.assertIn('Batch->SetWorldPositionOffsetDisableDistance(1850)',kit)
        self.assertIn('TableTags[Index]',kit)

    def test_confiserie_clearances(self):
        h=(SRC/'SLBernStreet.h').read_text()
        shop=h.split('void PassageConfiserie(V R,V Q){',1)[1].split('void Christoffel(){',1)[0]
        self.assertIn('113.-72.*FMath::Square(X/570.)',shop)
        self.assertIn('V::Dist2D(A,B)*.5+.5,17.,139.,B-A',shop)
        self.assertIn('if(J==2)PassageConfiserie(R,Q);',h)
        self.assertIn('Face(Index<4?HonedLimestone:ConcourseGranite',h)
        # Project all 12 tangent blocks onto the cross sections between the corner stations.
        for i in range(13):
            x=-570+95*i
            depth=113-72*(x/570)**2
            t=.5+x/math.hypot(2340,148)
            half_span=(498+722*t)/2
            self.assertGreater(half_span-depth-83-4,145.)
            self.assertGreater(312+32*(t-.5),284)
            self.assertLess(abs(32*(t-.5)),10.)
            self.assertGreater(depth,35.)
        self.assertLess(72*(47.5/570)**2,1.)

    def test_district_heights(self):
        probes=0
        for name,kind,width in district_roads():
            previous=None
            for x,y,_ in samples(points('BernPreview.h',name),45.):
                h,nz=self.floor(x,y)
                if previous:
                    a,b,z=previous
                    self.assertLess(abs(h-z)/math.hypot(x-a,y-b),.4,(name,x,y,h,z))
                self.assertGreater(nz,.75,(name,x,y))
                previous=x,y,h
                probes+=1
        self.assertEqual(probes,29054)  # Includes both bridge approaches and the four-arm junction.

    def test_belp_car_clearance(self):
        rail=points('SLBernStreet.h','Stops')
        self.assertEqual(len(rail),46)
        for x,y,z in samples(rail,10):
            h,n=self.floor(x,y)
            self.assertAlmostEqual(h,z,delta=8.,msg=(x,y,z))
            self.assertGreater(n,.85)
        self.assertEqual(points('BernPreview.h','Belp')[-1],points('BernPreview.h','EigerTram')[0])

    def test_rathaus_stairs(self):
        length=math.hypot(2161,-274)
        for sign,z in [(-1,3239),(1,3196)]:
            rise=(3790-z)/32
            self.assertLess(rise,20.)
            for v in (32.,160.,273.):
                x=4205+(sign*1325*2161+274*v)/length
                y=-22671+(-sign*1325*274+2161*v)/length
                h,_=self.floor(x,y)
                self.assertTrue(0<z+rise-h<35,(x,y,h))

    def test_bridge_approaches(self):
        for name,profile,_,_,x,y,c,s in valley_bridges():
            for u,w,z in (profile[0],profile[-1]):
                for i in range(-20,21):
                    v=w*i/20
                    ground,_=self.floor(x+c*u-s*v,y+s*u+c*v)
                    self.assertLess(abs(ground-z),18.,(name,u,v,z,ground))

    def test_eiger_supports(self):
        street=(SRC/'SLBernStreet.h').read_text().split('void Eigerplatz(){',1)[1]
        beams=points('SLBernStreet.h','Beams')
        heights=list(map(float,re.findall(r'\d+',street.split('Paving[3][5]=')[1].split(';')[0])))
        self.assertEqual(len(beams),6)
        self.assertEqual(len(heights),15)
        for i,(a,b) in enumerate(zip(beams[::2],beams[1::2])):
            for j in range(5):
                if i==2 and j%2:
                    continue
                x,y,h=(p+(q-p)*(.1+j*.2) for p,q in zip(a,b))
                z,_=self.floor(x,y)
                self.assertAlmostEqual(heights[i*5+j],z,delta=2.,msg=(i,j))
                self.assertGreater(h-z-21,300.)

    def test_interior_jobs_fit_their_aisles(self):
        jobs=(SRC/'SLTownLife.inl').read_text().splitlines()
        def route(name):
            job=next(row for row in jobs if 'TEXT("SL.'+name+'")' in row)
            spots=[tuple(map(float,p.split(','))) for p in re.findall(r'\{([-\d.,]+)\}',job)]
            self.assertEqual(len(spots),2)
            self.assertGreater(math.dist(*spots),160.)
            return samples(spots,7.)
        def frame(x,y,dx,dy):
            dist=math.hypot(dx,dy)
            return (x*dx+y*dy)/dist,(y*dx-x*dy)/dist
        # Include the projecting tops, not only the base of each counter.
        for name,left,right,back,front in [('ForumDesk',775,1374,-1347,-1138),
                                          ('Vinoteca',2381,3396,-1293,-1103)]:
            for x,y,z in route(name):
                u,d=frame(x+33792,y+21827,1259,-5797)
                self.assertGreater(min(u-left,right-u,d-back,front-d),72.)
                self.assertAlmostEqual(z,3924.,delta=.5)
                self.assertLess(self.floor(x,y)[0],3924.)
        for x,y,z in route('AarbergerService'):
            u,d=frame(x+70274.5,y+37538,247,80)
            self.assertGreater(min(u+636,-363-u,d+384,-20-d),80.)
            self.assertAlmostEqual(z,3999.,delta=1.1)
            self.assertLess(self.floor(x,y)[0],3999.)
        for x,y,z in route('MatteGrocer'):
            u,d=frame(x-40510,y+11332,-411,548)
            self.assertGreater(min(u-216,427-u,-266-d,d+691),59.)
            self.assertAlmostEqual(z,-24.,delta=1.3)
            self.assertLess(self.floor(x,y)[0],-24.)

    def test_pavement_jobs_and_bench_clearance(self):
        # These walks must fit within the actor's floor probe even before foot IK.
        code=(SRC/'SLTownLife.inl').read_text()
        # Select pavement jobs by name. Station jobs use the constructed
        # platform datum and must not be compared with the terrain below.
        names=('WabernReader','ChoirArrival','CampusReader','Scholar','OldTownView','SkateVisitor','SwimCoach')
        routes=re.findall(r'(?:Pair|Job)\((TEXT\("SL\.(?:'+'|'.join(names)+r')"\)[^;]*)\);',code)
        self.assertEqual(len(routes),7)
        roles=re.findall(r'TEXT\("SL\.(\w+)"\)',' '.join(routes))
        self.assertCountEqual(roles,(*names,'Tutor','SwimClub'))
        station=re.findall(r'TEXT\("SL\.Bern(34\w*|56\w*|78\w*)"\)',code)
        expected=['34Change','34Wait']+[pair+role for pair in ('56','78')
                                       for role in ('','Change','Board','Arrival','Guest')]
        self.assertCountEqual(station,expected)
        seat=points('BernPreview.h','Seats')[35]
        for job in routes:
            coords=[tuple(map(float,row.split(','))) for row in re.findall(r'\{([-\d.,]+)\}',job)]
            self.assertEqual(len(coords),2)
            for x,y,z in samples(coords,15):
                ground,nz=self.floor(x,y)
                self.assertGreater(nz,.87,job)
                self.assertLess(abs(ground-z),20,job)
                if 'OldTownView' in job:
                    along=(4*(y-seat[1])-(x-seat[0]))/math.sqrt(17.)
                    front=(-4*(x-seat[0])-(y-seat[1]))/math.sqrt(17.)
                    self.assertGreater(math.hypot(max(0,abs(along)-98),max(0,abs(front)-34)),48)

    def test_landolt_sidewalk(self):
        code=(SRC/'BernPreview.h').read_text()
        self.assertIn('Segment(RoadOrigin-600.*U,RoadOrigin+2760.*U,618);',code)
        e=math.hypot(692,1519)
        cells=set()
        for along in range(-600,2761,40):
            for side in (530,642,705,745,1018,1314,1498):
                x=-91077+(-692*along+1519*side)/e
                y=114416+(-1519*along-692*side)/e
                cells.add((int(x//12600)*12600,int(y//12600)*12600))
                h,nz=self.floor(x,y)
                self.assertGreater(nz,.88)
                if along==1040 and side==530:self.assertLess(abs(h-1921.),10.)
        self.assertEqual(cells,{(-100800,100800),(-100800,113400)})

    def test_garden_roots_and_florist_clearances(self):
        src=(SRC/'SLQuartiere.inl').read_text()
        cover=src.split('const double VergeBase[]={')[1].split('};')[0]
        herbs=list(map(float,cover.split(',')))
        self.assertEqual(len(herbs),6)
        spots=[(82+138*k,461-13*(k%3),z) for k,z in enumerate(herbs)]
        block=src.split('void Landolt24(){')[1].split('const double VergeBase')[0]
        wood=re.findall(r'SM_(?:CommonHazel|EuropeanHornbeam)_(?:Sapling|Seedling)_\d+"\),V\(([\d,-]+)\)',block)
        self.assertEqual(len(wood),3)
        spots.extend(tuple(map(float,item.split(','))) for item in wood)
        for u,d,z in spots:
            dist=math.hypot(692,1519)
            h,nz=self.floor(-91077+(-692*u+1519*d)/dist,114416+(-1519*u-692*d)/dist)
            self.assertTrue(0<=h-(1930+z)<7,(u,d,z,h))
            self.assertGreater(abs(u-1045),180)
        shelf=list(map(float,src.split('FloristHeight[]={')[1].split('};')[0].split(',')))
        self.assertEqual(len(shelf),4)
        for i in range(2):
            for j in range(4):
                self.assertLessEqual(19+shelf[(2*i+j)%3],70-6-5)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for tag in ('ground_10_01','flower_14_06','ground_05_03','flower_10_02',
                    'lowGrass_01_01_SM','lowGrass_04_01_SM','ground_05_04','SM_EuropeanHornbeam_Sapling_02',
                    'SM_CommonHazel_Seedling_01','SM_CommonHazel_Sapling_04'):
            path=re.search(r'TEXT\("(/Game/[^"]+/'+tag+r')\.'+tag+r'"\)',src).group(1)
            self.assertEqual(cfg.count('+Map='+path),1)
            self.assertTrue((ROOT/'Content'/(path[6:]+'.uasset')).is_file(),path)

    def test_wall_frame_preserves_course_width_and_glass_breaks(self):
        src=(SRC/'BernPreview.h').read_text()
        self.assertIn('FVector2D((Q|AlongWall)*.01,-Q.Z*.01)',src)
        self.assertIn('FVector::CrossProduct(-FVector::UpVector,Normals[Vertex])',src)
        self.assertNotIn('Style*31+F*13)%9',src)
        self.assertIn('!Shop && (Room%11u+uint32(I&1))%11u<4u',src)
        checked=formerly_stretched=0
        for cell in ((-126000,0),(-37800,75600),(75600,75600),(-151200,75600)):
            for a,b,c in survey_section(cell,2):
                ends=set(p[:2] for p in (a,b,c))
                if len(ends)!=2:continue
                (x,y),(u,v)=ends
                length=math.hypot(u-x,v-y)
                if length<60:continue
                nx,ny=-(v-y)/length,(u-x)/length
                new=((u*ny-v*nx)-(x*ny-y*nx))*.01
                self.assertAlmostEqual(new,length*.01,places=7)
                checked+=1
                if max(abs(u-x),abs(v-y))<length/1.1:formerly_stretched+=1
        self.assertGreater(checked,200)
        self.assertGreater(formerly_stretched,10)

    def entry_surface(self,x,y,place=None):
        """Use the physical landing, including decks above or below the survey."""
        h,n=self.floor(x,y)
        if place=='Jugendherberge · Terrasse':
            site=(SRC/'SLWeihergasse.inl').read_text()
            self.assertIn('Frame(V(-51200,9250,0),V(-49200,9250,0))',site)
            left,right,back,front,base,level=map(float,re.search(r'Box\(Slate,([-.\d,]+)\)',site)[1].split(','))
            self.assertTrue(left<x+51200<right and back<y-9250<front)
            self.assertTrue(base<h<level)
            return level,1.
        if place in ('Kornhaus · Stadtmodell','Kornhaus · Vinoteca'):
            self.assertIn('SolidKH(HonedLimestone,112,5816,-1400,40,3860,3924)',(SRC/'SLKornhausFoyer.inl').read_text())
            dx,dy=x+33792,y+21827
            u=(1259*dx-5797*dy)/math.hypot(1259,5797)
            d=(5797*dx+1259*dy)/math.hypot(1259,5797)
            self.assertLess(abs(u-(1706 if 'Stadtmodell' in place else 2968)),50)
            self.assertLess(abs(d+700),50)
            self.assertLess(h,3924)
            return 3924.,1.
        if place in ('Chocolaterie Walder','Spitalgasse · Backwaren'):
            walder=place=='Chocolaterie Walder'
            if walder:
                self.assertIn('Box(Stone,1000,1550,-438,12,4086,4141)',(SRC/'SLWerdt.inl').read_text())
                dx,dy,tx,ty=x+77444,y+20667,-669,-2772
                z=4141.
            else:
                self.assertIn('Box(Slate,-229,1043,-1548,-322,4110,4188)',(SRC/'SLSpital34.inl').read_text())
                dx,dy,tx,ty=x+75724,y+16144,1015,-239
                z=4188.
            u,d=(dx*tx+dy*ty)/math.hypot(tx,ty),(dy*tx-dx*ty)/math.hypot(tx,ty)
            self.assertTrue((1225<u<1415 and -215<d<12) if walder else (319<u<699 and -1413<d<-773))
            self.assertLess(h,z)
            return z,1.
        if place=='Hauptunterführung':
            src=(SRC/'SLBernStreet.h').read_text()
            self.assertIn('Origin.Z-=443.',src.split('void Concourse(){')[1].split('Atrium();')[0])
            self.assertIn('Box(Slate,2656,3544,-20748,-6065,-48,7)',src)
            dx,dy=x+92110,y+21346
            u=(5659*dx-1393*dy)/math.hypot(5659,1393)
            d=(1393*dx+5659*dy)/math.hypot(5659,1393)
            self.assertTrue(2670<u<3530 and -20700<d<-6065)
            self.assertGreater(h,4090-443+322)
            return 4090-443+7,1.
        if place in ('Perron 3/4','Perron 5/6','Perron 7/8','Perron 9/10','Perron 12/13'):
            src=(SRC/'SLBernStreet.h').read_text().split('void ThroughPerrons(){',1)[1]
            self.assertIn('Band(Slate,-A,A,-B,B,0.)',src)
            dx,dy=x+115764,y+21138
            u=(964*dx-268*dy)/math.hypot(964,268)
            d=(268*dx+964*dy)/math.hypot(964,268)
            platform={'Perron 3/4':1,'Perron 5/6':2,'Perron 7/8':3,'Perron 9/10':4,'Perron 12/13':5}[place]
            col=6-platform
            a,b=next((a,b) for a,b in segments(Station.through_rows()) if a[0]<=u<=b[0])
            # The camera-footing probe samples a 48 cm ring around the exact spawn.
            # Account for the oblique section when projecting the ring onto local D.
            slope=(b[col]-a[col])/(b[0]-a[0])
            gap=abs(d-a[col]-slope*(u-a[0]))
            self.assertLess(gap,290 if platform==1 else 48*math.hypot(1,slope)+.02)
            floor=points('BernPreview.h','PerronCuts')[platform][2]+3.5
            self.assertLess(h,floor)
            return floor,1.
        if -18100<x<-16700 and 198800<y<199800:
            dx,dy=x+16792,y-199818
            u=(-1542*dx-1030*dy)/math.hypot(1542,1030)
            d=(1030*dx-1542*dy)/math.hypot(1542,1030)
            if -475<u<1820 and -250<d<460:
                src=(SRC/'SLSuedOrtskern.inl').read_text()
                self.assertIn('Solid(GraniteBase,-475,1820,-250,460,5270,5430)',src)
                self.assertLess(h,5430)
                return 5430.,1.
        if -71400<x<-70400 and -37700<y<-35300:
            dx,dy=x+70274.5,y+37538
            u=(247*dx+80*dy)/math.hypot(247,80)
            d=(247*dy-80*dx)/math.hypot(247,80)
            if abs(u)<245 and 0<d<2180:
                src=(SRC/'SLPassageLokal.inl').read_text()
                self.assertIn('FloorBand(Stone,-245,245,0,2180,0)',src)
                self.assertIn('3999.+43.*FMath::Clamp(D/2180.,0.,1.)',src)
                z=3999.+43.*d/2180
                self.assertLess(h,z)
                return z,1/math.hypot(1.,43./2180)
        return h,n

    def test_neighbourhood_camera_footing(self):
        data=(SRC/'SLField.cpp').read_text().split('static const FStop Stops[]={')[1].split('};',1)[0]
        places=re.findall(r'\{\{([-\d.,]+)\},[-\d.]+,TEXT\("([^"]+)"\)',data)
        self.assertEqual(len(places),data.count('TEXT('))
        for row,name in places[115:]:
            x,y,z=map(float,row.split(','))
            for i in range(16):
                theta=i*math.pi/8
                h,nz=self.entry_surface(x+48*math.cos(theta),y+48*math.sin(theta),name)
                self.assertGreater(nz,.90,name)
                self.assertLess(abs(h-z),12,name)

    def test_wabern_bank_intercepts(self):
        """The four contours must follow actual terrain faces across cell seams."""
        source=(SRC/'SLWabernBLS.inl').read_text()
        self.assertIn('WellFragments(Tri,Keep',source)
        self.assertIn('#include "SLWabernBLS.inl"',(SRC/'BernPreview.h').read_text())
        a,b=-5667.,8152.
        dx,dy=a/math.hypot(a,b),b/math.hypot(a,b)
        def local(p):
            x,y,z=p
            x+=36300
            y-=197800
            d=y*dx-x*dy
            return x*dx+y*dy-.305*d,d,z
        faces=[tuple(map(local,t)) for x in (-50400,-37800) for y in (189000,201600)
               for t in survey_section((x,y),0)]
        checked=0
        for index,cut in enumerate((4230,6360,-2560,4140)):
            rows=source.split('Bank%d[]={'%index)[1].split('};')[0]
            edge=[tuple(map(float,p)) for p in re.findall(r'\{([-\d.]+),([-\d.]+)\}',rows)]
            self.assertEqual((edge[0][0],edge[-1][0]),(-2560,4140) if index<2 else (4230,6360))
            self.assertTrue(all(a[0]<b[0] for a,b in zip(edge,edge[1:])))
            k=index//2
            for t in faces:
                for j,p in enumerate(t):
                    q=t[j-1]
                    if (p[k]-cut)*(q[k]-cut)>0 or p[k]==q[k]:continue
                    f=(cut-p[k])/(q[k]-p[k])
                    u=p[1-k]+f*(q[1-k]-p[1-k])
                    if not edge[0][0]<u<edge[-1][0]:continue
                    v,z=min(edge,key=lambda pair:abs(pair[0]-u))
                    self.assertAlmostEqual(v,u,delta=.02)
                    self.assertAlmostEqual(z,p[2]+f*(q[2]-p[2]),delta=.35)
                    checked+=1
        self.assertGreater(checked,160)

    def test_wabern_bridge_and_platforms(self):
        source=(SRC/'SLWabernBLS.inl').read_text()
        grade=[tuple(map(float,s.split(','))) for s in re.findall(r'\{([0-9,.-]+)\}',
                source.split('FCross DeckProfile[]={')[1].split('};')[0])]
        self.assertEqual(len(grade),12)
        self.assertIn('Steps=Side?42:34,Run=Side?14:12',source)
        self.assertIn('Pitch=Side?36.:42.',source)
        self.assertIn('Band(Stone,L,R,Front,4140,6032)',source)
        self.assertIn('T+.305*D',source)
        a,b=-5667.,8152.
        dx,dy=a/math.hypot(a,b),b/math.hypot(a,b)
        for left,right in zip(grade,grade[1:]):
            for col in (2,3,4):
                self.assertLess(abs(left[col]-right[col])/(right[0]-left[0]),.16)
        for i in (0,-1):
            u,d,z,path,other=grade[i]
            for v,level in ((d-436,z+11),(d-230,z),(d+230,other),(0,path)):
                h,n=self.floor(-36300+dx*u-dy*v,197800+dy*u+dx*v)
                self.assertLessEqual(abs(level-h),24.)
                self.assertGreater(n,.94)
        gauge=71.75*math.hypot(1.,.305)
        self.assertAlmostEqual(2*gauge/math.hypot(1.,.305),143.5,places=6)
        for x,steps,interval,tread,end in ((4580,34,12,42,4930),(6140,42,14,36,5900)):
            p,q=next((p,q) for p,q in zip(grade,grade[1:]) if p[0]<=x<=q[0])
            top=p[3]+(x-p[0])*(q[3]-p[3])/(q[0]-p[0])
            rise=(top-6032.)/steps
            self.assertTrue(15.<rise<18.)
            self.assertGreater((abs(end-x)-125)/math.hypot(1.,.305),100.)
            d=120.
            for j in range(1,steps+1):
                level=top-rise*j
                d+=tread+(92 if j%interval==0 and j<steps else 0)
                roof=7121.-.328*(d+103) if x>5000 else 7028.-.332*(d-80)
                self.assertGreater(roof-level,280.)
            self.assertLess(d,2100.)
            self.assertAlmostEqual(level,6032.)
        # No ground-painted road connecting the two sides through the trench.
        start=points('BernPreview.h','WabDorf')[-1]
        finish=points('BernPreview.h','ManiMatter')[0]
        for p,u in ((start,3000),(finish,7060)):
            self.assertAlmostEqual((p[0]+36300)*dx+(p[1]-197800)*dy,u,delta=1.)

    def test_weissenstein_island_clearance(self):
        mesh=(SRC/'SLWeissenstein.inl').read_text()
        self.assertEqual(mesh.count('Mast('),8)
        self.assertEqual(mesh.count('Nose('),8)
        for frame in mesh.split('Frame(V(')[1:]:
            coords=re.match(r'([-\d]+),([-\d]+),0\),V\(([-\d]+),([-\d]+),0\)',frame)
            x,y,u,v=map(float,coords.groups())
            length=math.hypot(u-x,v-y)
            c,s=(u-x)/length,(v-y)/length
            items=re.findall(r'(?:Nose|Inlet|Mast)\(([-\d.]+),([-\d.]+),([-\d.]+),',frame)
            self.assertGreaterEqual(len(items),4)
            for a,b,z in items:
                a,b,z=map(float,(a,b,z))
                ground,n=self.floor(x+c*a-s*b,y+s*a+c*b)
                self.assertLess(abs(z-ground),5.,(x,y,a,b,z,ground))
                self.assertGreater(n,.90)
        roads=(SRC/'BernPreview.h').read_text()
        for stripe in ('2240.','700.','1565.','215.'):
            self.assertIn(stripe,roads.split('const double StartU=NE?')[1].split(';')[0])

    def test_park_fork_and_soil(self):
        main=points('BernPreview.h','KocherGabel')
        branch=points('BernPreview.h','KocherAst')
        self.assertIn(branch[0],main)
        for line in (main,branch):
            for x,y,_ in samples(line,30):
                _,nz=self.floor(x,y)
                self.assertGreater(nz,.94)
        for x in (-146400.,-145800.):
            for y in (1800.,2400.):
                self.assertTrue(2790.<=self.floor(x,y)[0]<=2804.)
        grid=(SRC/'BernPreview.h').read_text()
        self.assertIn('Track=Layer.Crossfall',grid)
        self.assertIn('Paint(11,25.,1940.,-620.,-518.,0.,0.,3)',grid)
        self.assertIn('Corridor(KocherGabel,680)',grid)

    def test_grand_palais_door(self):
        facade={(x,y,h) for x,y,top in ((-11924,32742,3504),(-10927,33280,3499)) for h in (top,2765)}
        section=survey_section((-12600,25200),2)
        face=[t for t in section if set(t).issubset(facade)]
        self.assertEqual(len(face),2)
        self.assertEqual(set.union(*(set(t) for t in face)),facade)
        source=(SRC/'SLGrandPalais.inl').read_text()
        self.assertIn('GalleryMatches==2',source)
        self.assertIn('Block(566,0,3436,84,13,69)',source)
        self.assertIn('for(double X:{489.,643.})Block(X,-49,3241,5,40,123)',source)
        n=math.hypot(997,538)
        for x in (535.,566.,597.):
            prev=None
            self.assertGreaterEqual(min(x-494,638-x),40)
            for d in range(310,-360,-2):
                z,nz=self.floor(-11924+(997*x-538*d)/n,32742+(538*x+997*d)/n)
                level=max(z,3118 if d<=60 else 3099 if d<=112 else z)
                if d<0:self.assertLessEqual(z,3118)
                if -80<=d<=30:self.assertGreaterEqual(3367-level,240)
                if d>112:self.assertGreater(nz,.94)
                if prev is not None:self.assertLess(abs(prev-level),22)
                prev=level

    def test_kocher_basin(self):
        source=(SRC/'SLKocherWeiher.inl').read_text()
        rim=[tuple(map(int,s.split(','))) for s in re.findall(r'\{([-0-9,]+)\}',
             source.split('FEdgePoint Rim[]={')[1].split('};')[0])]
        self.assertEqual(len(rim),23)
        for j,p in enumerate(rim):
            a,b,u,v=rim[j-1]
            self.assertGreater(u*p[3]-v*p[2],0)
            self.assertTrue(25<math.hypot(a-u,b-v)<65)
            for k in range(11):
                edge=k*.1
                x,y=a+(p[0]-a)*edge,b+(p[1]-b)*edge
                h,n=self.floor(-146039+x,2241+y)
                self.assertTrue(8<2814.8-h<32)
                for scale in (.25,.5,.75,1):
                    x,y=u+(p[2]-u)*edge,v+(p[3]-v)*edge
                    self.assertLess(self.floor(-146039+x*scale,2241+y*scale)[0],2803.8)

    def test_upper_stadtbach_stair(self):
        src=(SRC/'SLRasterhof.inl').read_text()
        self.assertIn('Z=5984.+(I+1)*265./16.',src)
        length=math.hypot(2374.,755.)
        for y in (1414,1470,1526):
            prev=None
            for x in range(-574,-1,4):
                h,n=self.floor(-155602+(2374*x+755*y)/length,-44386+(2374*y-755*x)/length)
                z=h if x<-489 else 5984+(1+int((x+489)/30.5))*265./16
                self.assertLessEqual(h,z+.5)
                if prev is not None:self.assertLess(abs(prev-z),27.)
                prev=z
            self.assertAlmostEqual(prev,6249.)

    def test_gurten_openings(self):
        header=(SRC/'BernPreview.h').read_text()
        self.assertEqual(header.count('#include "SLGurtenbahn.inl"'),2)
        entry=(SRC/'SLGurtenbahn.inl').read_text()
        self.assertIn('PortalFaces[0]==2 && PortalFaces[1]==2',entry)
        self.assertIn('W.Z-7343.:7602.-W.Z',entry)
        dx,dy=-.8768647077,-.4807372301
        def uv(x,y,z):
            x+=42157
            y-=208136
            return dx*x+dy*y,dx*y-dy*x,z
        def height(u,d):
            return self.floor(-42157+dx*u-dy*d,208136+dy*u+dx*d)[0]
        def signed_area(p):
            return sum(x*p[i-1][1]-z*p[i-1][0] for i,(x,z) in enumerate(p))*.5
        def clip(poly,ax,sign,edge):
            cut=[]
            for j,q in enumerate(poly):
                p=poly[j-1]
                a=sign*(p[ax]-edge)
                b=sign*(q[ax]-edge)
                if a*b<0:
                    cut.append(tuple(x+(y-x)*a/(a-b) for x,y in zip(p,q)))
                if b>=0:cut.append(q)
            return cut
        tris=[[uv(*p) for p in f] for f in survey_section((-50400,201600),2)]
        for left,right,depth,c in [(-2,263,0,130),(1494,1765,-307,1630)]:
            faces=[f for f in tris if all(left<u<right and abs(d-depth)<3 for u,d,z in f)]
            self.assertEqual(len(faces),2)
            area=0.
            for f in faces:
                poly=[(u,z) for u,d,z in f]
                for axis,s,edge in ((0,1,c-85),(0,-1,c+85),(1,1,7343),(1,-1,7602)):
                    poly=clip(poly,axis,s,edge)
                area+=abs(signed_area(poly))
            self.assertAlmostEqual(area,170*259,places=3)
        for x in range(-46,47,4):
            self.assertTrue(0<7232-height(130+x,379)<23)
            self.assertTrue(0<7167.2-height(1630+x,1034)<18)
            for d in range(-287,1034,8):
                self.assertGreater(7352-.14*(d+287),height(1630+x,d))
            for u in range(130,1630,12):
                self.assertLess(height(u,-413+x),7352)
        self.assertGreater(7599-7352,208)

    def test_ryfflihof_gradient(self):
        model=(SRC/'SLRyfflihof.inl').read_text()
        piers=[int(k) for k in re.findall(r'-?\d+',model.split('Pier[]={')[1].split('}')[0])]
        bases=[int(k) for k in re.findall(r'-?\d+',model.split('Toe[]={')[1].split('}')[0])]
        self.assertEqual(len(piers),8)
        self.assertGreater(min(b-a for a,b in zip(piers,piers[1:])),350)
        length=math.hypot(2964,909)
        def ground(x,d):
            return self.floor(-73594+(-2964*x+909*d)/length,-33833+(-909*x-2964*d)/length)[0]
        for x,h in zip(piers,bases):
            for a in (x-29,x,x+29):
                for b in (135,155,175):
                    self.assertLess(abs(ground(a,b)-h),29)
        for x in range(piers[0],piers[-1],6):
            for d in (38,79,122):
                self.assertGreater(4350-ground(x,d),218)
        self.assertGreater(135-(12+15),96)
        self.assertIn('Zone.Ryfflihof()', (SRC/'SLBernStreet.h').read_text())

    def test_sueder_dual_entrance(self):
        mesh=list(survey_section((-189000,88200),2))
        def wall(a,b):
            return [(x,y,z) for x,y,h in (a,b) for z in (h,4271)]
        first=wall((-179628,88938,5767),(-179055,89688,5769))
        second=wall((-179565,88839,5883),(-179212,88287,5880))
        hit=lambda tri:any(all(p in plane for p in tri) for plane in (first,second))
        self.assertEqual([sum(all(p in plane for p in tri) for tri in mesh) for plane in (first,second)],[2,2])
        self.assertIn("Replaced[1]==2 && Replaced[2]==2",(SRC/'BernPreview.h').read_text())
        model=(SRC/'SLSueder.inl').read_text()
        self.assertIn("Portals(false);Portals(true)",model)
        self.assertIn("Steps=Main?3:4,Pitch=Main?16:19",model)
        # Sample the clear path between the two doors against the surviving walls,
        # including hairline returns around each of the skew ends.
        walls=[]
        for tri in mesh:
            if hit(tri) or max(q[2] for q in tri)<4550 or min(q[2] for q in tri)>4830:continue
            if min(math.dist(p[:2],(-179223,88955)) for p in tri)>3200:continue
            for i in range(3):
                x,y,_=tri[i]
                u,v,_=tri[i-1]
                if x!=u or y!=v:walls.append((x,y,u-x,v-y))
        self.assertGreater(len(walls),0)
        path=[(-179550,89526),(-179315,89347),(-179049,89144),(-179124,88713),
              (-179380,88550),(-179641,88383)]
        for start,end in zip(path,path[1:]):
            for i in range(55):
                x,y=[a+(b-a)*i/54 for a,b in zip(start,end)]
                self.assertLess(self.floor(x,y)[0],4634.)
                for a,b,u,v in walls:
                    t=max(0,min(1,((x-a)*u+(y-b)*v)/(u*u+v*v)))
                    self.assertGreater(math.hypot(x-a-t*u,y-b-t*v),48)
        for a,b,c,r,z in [((-179628,88938),(-179055,89688),515,166,4602),
                          ((-179132,88162),(-179628,88938),460,200,4577)]:
            u,v=[(end-start)/math.dist(a,b) for start,end in zip(a,b)]
            for off in range(-48,49):
                d=math.sqrt(r*r-off*off)+1
                step=z-self.floor(a[0]+(c+off)*u-d*v,a[1]+(c+off)*v+d*u)[0]
                self.assertTrue(0<step<24,step)

    def test_asphalt_crossfall_and_weather(self):
        import ast
        body=(ROOT/'Content/Python/sl_art.py').read_text()
        extract=next(n for n in ast.parse(body).body if isinstance(n,ast.FunctionDef) and n.name=='shader')
        env={}
        exec(compile(ast.Module(body=[extract],type_ignores=[]),'road','exec'),env)
        paint=env['shader'](False,'stripe')
        self.assertIn('PaintMask = 1.-smoothstep(.49,.57,slPeel)*slNear*slWide;',paint)
        for tag in ('SwissYellow','EndGaps.x','StrokeSides.y-abs(StrokeSides.x)','slDamp'):
            self.assertIn(tag,paint)
        self.assertIn('P.MP_OPACITY_MASK',body)
        self.assertIn('Mapping,Layer.Crossfall,Layer.StrokeEnds,{},Dye,Frames,false',(SRC/'BernPreview.h').read_text())
        code=env['shader'](False,'carriage')
        self.assertEqual(code.count('{'),code.count('}'))
        for tag in ('RoadProfile.x','RoadProfile.y','RoadChips.rgb','RoadBump.xy','slTyre','slChannel',
                    'saturate(GradeMask)','slPool','StoneRough=','StoneAO=','StoneNormal='):
            self.assertIn(tag,code)
        header=(SRC/'BernPreview.h').read_text()
        self.assertIn('Layer.Crossfall.Num()==Layer.Points.Num()',header)
        self.assertIn('Mapping,Layer.Crossfall,{},{},Drain,Frames,false',header)
        self.assertIn('Batch.Crossfall.Emplace((Q.Y-.5*(Left+Right))*.01',header)
        self.assertIn('Coordinates',body)
        self.assertIn('B.Street.Get()',(SRC/'SLWeather.h').read_text())
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text()
        for key in ('Diffuse','Normal'):
            self.assertIn('/Textures/TX_Asphalt_Dry_'+key,cfg)
        self.assertIn('M_BernFahrbahn_V3',cfg)
        # UV1 is affine across a triangle, including the entry to a taper.
        for left,right,slope,tilt in [(-350,350,0,0),(-250,250,-.015,.03),(570,851,0,0)]:
            def uv(x,y):
                lo=left-x*slope
                hi=right-x*(slope+tilt)
                return (y-(lo+hi)*.5)*.01,(hi-lo)*.005
            for x in (0,800,1722):
                lo,hi=left-x*slope,right-x*(slope+tilt)
                a,b=uv(x,lo),uv(x,hi)
                self.assertAlmostEqual(a[0],-a[1])
                self.assertAlmostEqual(b[0],b[1])
                self.assertAlmostEqual(0,uv(x,(lo+hi)*.5)[0])
        # A dry surface and a steep bank must never acquire a standing pool.
        def smooth(a,b,x):
            u=max(0,min(1,(x-a)/(b-a)))
            return u*u*(3-2*u)
        def pond(rain,grade,basin):
            return (smooth(.9-.72*rain,.984-.72*rain,basin) *
                    (1-smooth(.018,.096,grade))*smooth(.17,.76,rain))
        self.assertEqual(pond(0,0,.7),0)
        self.assertEqual(pond(.93,.12,.52),0)
        self.assertGreater(pond(.93,.01,.38),.95)
        self.assertEqual(pond(.93,.01,.08),0)

    def test_marzili_opening_and_steps(self):
        def front(q):
            x,y,z=q
            return (-64910<=x<=-64364 and 42120<=y<=43071 and
                    abs(949*(x+64909)+544*(y-43070))<1500)
        def side(q):
            x,y,z=q
            return z in (-85,1261) and (x,y) in ((-65174,43472),(-64909,43070))
        mesh=list(survey_section((-75600,37800),2))
        self.assertEqual([sum(all(f(p) for p in tri) for tri in mesh) for f in (front,side)],[6,2])
        self.assertIn('MainCount==6 && ReturnCount==2',(SRC/'BernPreview.h').read_text())
        ice=(SRC/'SLGelateria.inl').read_text()
        self.assertIn('Block(-4,-249,389,385,50,62)',ice)
        self.assertIn('Box(Stone,-481,1094,-570,0,-85,327)',ice)
        self.assertIn('Ice.Gelateria(IcePaint)',(SRC/'SLBernStreet.h').read_text())
        length=math.hypot(544,949)
        def ground(u,v):
            return self.floor(-64909+(544*u+949*v)/length,43070+(-949*u+544*v)/length)[0]
        for x in range(-449,1069,16):
            for y in range(-548,0,16):
                self.assertLess(ground(x,y),327)
        for x in range(-248,-151,4):
            last=ground(x,525)
            for d in range(525,-56,-1):
                terrain=ground(x,d)
                z=(327 if d<=82 else 311 if d<=116 else 295 if d<=250 else 276 if d<=284
                   else 257 if d<=318 else 238 if d<=352 else terrain)
                self.assertLessEqual(terrain,z)
                self.assertLessEqual(abs(z-last),19.01)
                last=z
            self.assertGreater(min(x+388,-8-x,199-55),48)
            self.assertGreater(600-last,205)

    def test_surface_streams_and_gaskessel_marks(self):
        import ast
        src=SRC.parents[1]/'Content/Python/sl_import_city_props.py'
        script=src.read_text()
        method=next(n for n in ast.parse(script).body if isinstance(n,ast.FunctionDef) and n.name=='surface_pngs')
        env={}
        exec(compile(ast.Module(body=[method],type_ignores=[]),str(src),'exec'),env)
        self.assertEqual(env['surface_pngs'](src),{})
        archive=Path.home()/'Downloads'/'freesurfacedecals5pack.unitypackage'
        if archive.is_file() and not archive.is_symlink() and archive.stat().st_size==2074986:
            images=env['surface_pngs'](archive)
            self.assertEqual(set(images),{key+'_'+field+'.png' for key in
                ('ConcreteCrack','LeakStain','PaintSplatter') for field in ('Normal','Albedo','MaskMap')})
        self.assertIn('u.MaterialExpressionOneMinus',script)
        self.assertIn('sample, "A", inverse',script)
        gas=(SRC/'SLGaswerk.inl').read_text()
        self.assertIn('TEXT("Tap_LeakStain")',gas)
        length=math.hypot(2853,97)
        for tag,u,d,z,w,depth in [('ConcreteCrack',923,1445,288.44,69,6),('PaintSplatter',-509,1520,284.39,42,5)]:
            self.assertIn('TEXT("Tap_'+tag+'")',gas)
            for x in range(u-w,u+w+1,3):
                for y in range(d-w,d+w+1,3):
                    height=self.floor(-71572+(2853*x+97*y)/length,91601+(-97*x+2853*y)/length)[0]
                    self.assertLess(abs(height-z),depth)

    def test_gaswerk_bell_islands_and_ticket_recess(self):
        header=(SRC/'BernPreview.h').read_text()
        self.assertIn('Panels.Num()==412*3',header)
        self.assertIn('Mesh->SetMaterial(25,Enamel)',header)
        self.assertIn('EastBell?32.:0.',header)
        self.assertIn('M_BernGaskessel_V3',(ROOT/'Content/Python/sl_prepare_ground.py').read_text())
        bells=[0,0]
        cell=(-75600,88200)
        for tri in survey_section(cell,1):
            side=int(tri[0][0]>-71572)
            cx,cy=((-72999,91650),(-70146,91553))[side]
            levels=({403,504,760,934,1081,1169},{408,766,940,1087,1175})[side]
            if all(z in levels and math.hypot(x-cx,y-cy)<=1305 for x,y,z in tri):
                bells[side]+=1
                for x,y,z in tri:
                    self.assertEqual(side,int((x-cx)*.01+32*side>=16))
                # Horizontal projection of every roof triangle must have area.
                (x,y,_),(u,v,_),(a,b,_)=tri
                self.assertNotEqual((u-x)*(b-y),(v-y)*(a-x))
        self.assertEqual(bells,[210,202])
        ends={(-70613,92880),(-71828,92919)}
        aperture=[f for f in survey_section(cell,2)
                  if all(z in (23,605) and (x,y) in ends for x,y,z in f)]
        self.assertEqual(len(aperture),2)
        self.assertEqual(set().union(*aperture),{(x,y,z) for x,y in ends for z in (23,605)})
        m=(SRC/'SLGaswerk.inl').read_text()
        self.assertIn('Box(Slate,-285,109,1022,1044,250,605)',m)
        self.assertIn('Box(Slate,-299,139,1038,1315,573,604)',m)
        self.assertIn('Top=605.-17.*J',m)
        length=math.hypot(2853,97)
        def ground(u,d):
            return self.floor(-71572+(2853*u+97*d)/length,91601+(-97*u+2853*d)/length)
        for d in range(1080,2370,20):
            for u in (-144,-85,-26):
                z,nz=ground(u,d)
                self.assertGreater(nz,.96)
                self.assertGreater(573-z,230)
        for u in range(818,850,3):
            for d in range(1350,1501,10):
                # The bottom riser needs some embedment along its full width.
                self.assertTrue(281<ground(u,d)[0]<299)

    def test_skatepark_terrain_ring(self):
        src=(SRC/'SLGasSkate.inl').read_text()
        z=[int(i) for i in re.findall(r'\d+',src.split('TerrainZ[36]={')[1].split('};')[0])]
        self.assertEqual(len(z),36)
        raw={(x,y):h for f in survey_section((-75600,88200),0) for x,y,h in f}
        changed=0
        for j in range(6):
            for i in range(6):
                pt=(-73200+i*600,94200+j*600)
                self.assertAlmostEqual(self.floor(*pt)[0],z[j*6+i],places=3)
                if raw[pt]!=z[j*6+i]:
                    self.assertTrue(0<i<5 and 0<j<5)
                    self.assertGreater(raw[pt],342)
                    changed+=1
        self.assertEqual(changed,15)
        for side in range(4):
            for step in range(60):
                x,y=((-73200+side*3000,94200+step*50) if side<2
                     else (-73200+step*50,94200+(side-2)*3000))
                a,b=(x//600*600,y//600*600)
                frac=((x-a)+(y-b))/600.
                end=(a+600,b) if x!=a else (a,b+600)
                expect=raw[a,b] if frac==0 else raw[a,b]*(1-frac)+raw[end]*frac
                self.assertAlmostEqual(self.floor(x,y)[0],expect,places=4)

    def test_petrus_shelter_prism(self):
        for side,n in ((1,2),(2,10)):
            prism=[f for f in survey_section((75600,75600),side)
                   if all(85230<=x<=85515 and 83990<=y<=84685 and z in (5680,5160) for x,y,z in f)]
            self.assertEqual(len(prism),n)
        self.assertIn('Indices.Num()-Rest.Num()==(S==1?6:30)',(SRC/'BernPreview.h').read_text())

    def test_surface_projectors_follow_their_terrain_cells(self):
        code=(SRC/'BernPreview.h').read_text()
        block=code.split('static const FSurfaceMark Marks[]={')[1].split('};')[0]
        data=re.findall(r'\{([-\d.,]+)\}',block)
        self.assertEqual(len(data),70)
        seen=set()
        for row in data:
            x,y,z,yaw,kind=map(float,row.split(','))
            self.assertIn(kind,range(4))
            self.assertNotIn((x,y),seen)
            seen.add((x,y))
            self.assertGreater(min(x%12600,y%12600,12600-x%12600,12600-y%12600),90.)
            ground,nz=self.floor(x,y)
            self.assertAlmostEqual(ground,z,delta=.2,msg=row)
            self.assertGreater(nz,.98,row)
            a=self.floor(x+1,y)[0]-ground
            b=self.floor(x,y+1)[0]-ground
            for angle in range(0,360,15):
                u=56.*math.cos(math.radians(angle))
                v=56.*math.sin(math.radians(angle))
                self.assertLess(abs(self.floor(x+u,y+v)[0]-ground-u*a-v*b),2.3,row)
        self.assertIn('ApplyPatina(Host,Paints[Dot.Kind]',code)
        self.assertIn('Owner->IsActorBeingDestroyed()',code)

    def test_progr_courtyard_planter_cell_and_seating(self):
        source=(SRC/'SLProgr.inl').read_text()
        plants=points('BernPreview.h','Pots')
        def positions(section):
            return [tuple(map(float,v.split(','))) for v in re.findall(r'\{([-\d.,]+)\}',section)]
        courtyard=positions(source.split('V Pots[]={')[1].split('};')[0])
        benches=positions(source.split('V Benches[]={')[1].split('};')[0])
        self.assertEqual((len(courtyard),len(benches),len(plants)),(4,3,4))
        d=math.hypot(1389,1171)
        def project(a,b):
            return -62034+(a*1389-b*1171)/d, -42246+(a*1171+b*1389)/d
        for (u,v,z),(x,y,top) in zip(courtyard,plants):
            self.assertLess(math.dist(project(u,v),(x,y)),.2)
            self.assertEqual(top,z+57)
            self.assertLess(abs(self.floor(x,y)[0]-z),1.)
            self.assertIn(x//12600,(-6,-5))
            self.assertEqual(y//12600,-4)
        for u,v,z in benches:
            for i in (-72,72):
                for j in (-16,16):
                    h,_=self.floor(*project(u+i,v+j))
                    self.assertTrue(37.<z+47-h<56.)

    def test_bath_approach_and_materials(self):
        code=(SRC/'SLKaWeDe.inl').read_text()
        deck,rise=map(float,re.search(r'Deck=([\d.]+),StepRise=([\d.]+)',code).groups())
        self.assertIn('Deck-(7-J)*StepRise',code)
        self.assertIn('Box(Stone,X,X+34,4,416,1508.,TreadZ(J))',code)
        self.assertIn('Box(Stone,-1088,242,0,416,1350,Deck)',code)
        self.assertAlmostEqual(-1360+34*8,-1088)
        self.assertLess(rise,18.)
        c,s=-1783/math.hypot(1783,1563),1563/math.hypot(1783,1563)
        for d in range(120,361,20):
            prev=None
            for j in range(-1,9):
                u=-1360+34*(j+.5)
                ground,nz=self.floor(-34832+c*u-s*d,124427+s*u+c*d)
                z=ground if j<0 else deck-max(0,7-j)*rise
                self.assertGreaterEqual(z,ground)
                if prev is not None:self.assertTrue(0<=z-prev<40.)
                prev=z
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for path in re.findall(r'TEXT\("(/Game/[^."]+)\.',(SRC/'SLLanggasse.inl').read_text()):
            self.assertIn('+Map='+path,cfg)
            if (ROOT/'Content/PN_FoliageCollection').is_dir():
                self.assertTrue((ROOT/'Content'/(path[6:]+'.uasset')).is_file(),path)

    def test_quarter_viewpoints(self):
        code=(SRC/'SLField.cpp').read_text()
        for name in ('Grosse Schanze','Helvetiaplatz','Marzili','Mattenenge','Nydeggasse','Bärenpark',
                     'Eigerplatz','Dählhölzli','Eichholz','Rosengarten','Rathausplatz','Casinoplatz','Hasler',
                     'Gerechtigkeitsgasse','Kleine Schanze','Marzilibad','Mühlenplatz','Bärengraben',
                     'Inselplatz','Mattentreppe','Kornhausplatz','Eigerplatz Süd','Schwarzenburgstr.',
                     'Französische Kirche','Uni Länggasse','Muristalden','Ka-We-De',
                     'PROGR','Nydeggkirche','Monbijoustrasse 22','Lichtspiel','Brunnhof','BoulderBad','Schulhaus Kirchenfeld','Villa Stucki','Gaskessel','Petruskirche','Restaurant Dählhölzli','Gelateria Marzili','Wildhainweg 3','Ryfflihof','Restaurant Süder','Gurtenbahn','Restaurant Kirchenfeld','Altenbergsteg','Camping Eichholz','Wabern BLS','Kocherpark','Heitere Fahne','Wildhainweg 21','Grand Palais','Kocherbrunnen','Wildhainweg 7','Bahnhoefli','Kunstmuseum','Generationenhaus','Laeuferbrunnen','Eigerpärkli','Dreifaltigkeitskirche','Blumenkaffee Wanderer','Bellevue Palace','Kaffeehalle','Zum Zähringer','Bundesarchiv','Klösterli','Landolthof','Schifflaube','Kraftwerk Matte','Zahnklinik','Matteschulen','Spitalgasse 34','Falkenplatz','Mattesport','Brunngasse','Gymnasium','Kino Rex','Buchhandlung','Dampf Nord','Pêle-Mêle','Schanzentreppe','Schulhaus Sulgenbach','Waldbrunnen','Eigerstrasse','Von-Werdt-Passage','Kornhaus Foyer','Café Aarbergerhof','Matte-Lade','Kirchplatz Wabern','Tramremise Weissenbühl'):
            match=re.search(r'\{\{(-?\d+),(-?\d+),([-\d.]+)\},[-.\d]+,TEXT\("'+name+r'"\),([-.\d]+)\}',code)
            self.assertIsNotNone(match,name)
            x,y,z,pitch=map(float,match.groups())
            height,nz=self.entry_surface(x,y)
            if name=='Marzilibad':
                self.assertTrue(0<z-height<21,name)
                self.assertEqual(z,274)
                continue
            if name=='Bärengraben':
                # A real walkable ring sits above the terrain interpolation towards the pit.
                self.assertGreater(z,height)
                self.assertEqual(pitch,-16)
                continue
            if name=='Bärenpark':
                self.assertTrue(height<z and z==-8.)
                bank=points('SLBernStreet.h','BearBank')
                self.assertLess(min(math.hypot(a-x,b-y) for a,b,h in samples(bank)),80.)
            else:
                self.assertAlmostEqual(z,height,delta=.5,msg=name)
                self.assertGreater(nz,.8,name)
            self.assertLessEqual(abs(pitch),15.)

    def test_eichholz_standup(self):
        seats=points('BernPreview.h','Seats')
        self.assertEqual(len(seats),65)
        # Seat 25 sits on a purpose-built stage, whose floor is checked separately.
        for (x,y,z),angle in ((seats[23],-135),(seats[24],-80),(seats[26],-114.29152),(seats[35],-165.96375653),(seats[36],-87.28),
                             (seats[37],118.351),(seats[38],118.351),(seats[52],15.739),(seats[53],15.739),
                             (seats[54],-41.5),(seats[55],-41.5),(seats[56],-41.5),(seats[64],90.)):
            yaw=math.radians(angle)
            for radius in (0.,67.,110.):
                h,nz=self.floor(x+radius*math.cos(yaw),y+radius*math.sin(yaw))
                self.assertLess(abs(h-z),28.)
                self.assertGreater(nz,.8)
        self.assertIn('SLRegion::SeatFacing(Seat)',(SRC/'SLRunner.cpp').read_text())

    def test_west_stair(self):
        for offset in (-158,0,158):
            for i in range(18):
                z=5833+16*(i+1)
                for u in (0,16,33):
                    h,_=self.floor(-116810+i*33+u,-37400+offset)
                    self.assertGreater(z,h)
            h,_=self.floor(-115600,-37400+offset)
            self.assertLess(abs(h-6121),20.)

    def test_bear_walk_and_access(self):
        bank=points('SLBernStreet.h','BearBank')
        north=points('SLBernStreet.h','BearArch')
        self.assertEqual(bank[0],(53780,-16600,-8))
        self.assertEqual(north[0],(55750,-19626,910))
        for trail,half_width in ((bank,150),(north,145)):
            for a,b in segments(trail):
                dx,dy=b[0]-a[0],b[1]-a[1]
                length=math.hypot(dx,dy)
                for x,y,z in samples([a,b],25):
                    for offset in (-half_width,0,half_width):
                        floor,_=self.floor(x-offset*dy/length,y+offset*dx/length)
                        self.assertGreaterEqual(z,floor,(x,y,z,floor))
            x,y,z=trail[-1]
            self.assertLess(abs(self.floor(x,y)[0]-z),29)
        y=-16900
        for k in range(1,55):
            z=-8+k*17
            run=152 if k%9==0 and k<54 else 34
            for x in (54445,54580,54715):
                for v in (y,y-run*.5,y-run):
                    self.assertGreater(z,self.floor(x,v)[0])
            y-=run
        self.assertEqual((y,z),(-19326,910))

    def test_swimming_crossing(self):
        # Compare the two shortcuts and five lanes of the approach to the raw survey.
        field = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        stops = re.findall(r'\{\{(-?\d+),(-?\d+),([\d.]+)\},[-.\d]+,TEXT\("(?:Aaretreppe|Aareschwimmen)"\)', field)
        self.assertEqual(len(stops), 2)
        (bank_x, bank_y, bank_z), (swim_x, swim_y, swim_z) = [tuple(map(float, s)) for s in stops]
        self.assertEqual(bank_x, swim_x)
        for x, y, z in ((bank_x, bank_y, bank_z), (swim_x, swim_y, swim_z)):
            self.assertAlmostEqual(self.floor(x, y)[0], z, delta=1.)
        upper = points('BernPreview.h', 'Upper')
        a, b = next((a, b) for a, b in segments(upper) if b[0] <= bank_x <= a[0])
        self.assertEqual(a[2], b[2])
        surface = a[2] + 5.0
        self.assertLess(swim_z + 2.15, surface)
        self.assertGreater(bank_z, surface + 100.)
        for offset in range(-70, 71, 35):
            wet, changes = False, []
            for y in range(int(bank_y), 6199, -5):
                height, normal = self.floor(bank_x + offset, y)
                self.assertGreater(normal, math.cos(math.radians(47)), (offset, y))
                state = surface - 82. <= height + 2.15 <= surface + (11. if wet else 1.5)
                if state != wet:
                    changes.append(y)
                    wet = state
            self.assertEqual(len(changes), 2, offset)
            self.assertGreater(changes[0], swim_y)
            self.assertLess(changes[1], swim_y)
            self.assertAlmostEqual(changes[0] - changes[1], 3825., delta=35.)

    def test_path_surface(self):
        for path, half_width in ((MAIN, 150), (BRANCH, 112)):
            for x, y, z in samples(path):
                for lane in range(-4, 5):
                    floor, normal_z = self.floor(x, y + lane * half_width / 4)
                    self.assertGreater(normal_z, .78, (x, y))
                    self.assertLess(abs(floor - z), 50, (x, y))
                    self.assertGreater(floor, 80, (x, y))

    def test_stand_up(self):
        yaw = math.radians(-95.143)
        for x, y, z in SEATS:
            floor, normal_z = self.floor(x + 67 * math.cos(yaw), y + 67 * math.sin(yaw))
            self.assertLess(abs(floor - z), 28, (x, y))
            self.assertGreater(normal_z, .8, (x, y))


class BernDetails(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.street=(SRC/'SLBernStreet.h').read_text()
        cls.region=(SRC/'BernPreview.h').read_text()
        cls.field=(SRC/'SLField.cpp').read_text()

    def test_matte_flights(self):
        flights,landings,_=matte()
        self.assertEqual((len(flights),len(landings),sum(f[2] for f in flights)),(5,4,183))
        for a,b,n in flights:
            self.assertAlmostEqual((a[2]-b[2])/n,16.6,delta=.01)
            self.assertLess((a[2]-b[2])/math.dist(a[:2],b[:2]),math.tan(math.radians(31)))
        for i,(u,v,l,h,z,ceiling) in enumerate(landings):
            self.assertGreaterEqual(min(v-u,h-l),150)
            self.assertGreaterEqual(ceiling-18,222)
            for j,p in ((i,flights[i][1]),(i+1,flights[i+1][0])):
                x,y,foot=p
                self.assertEqual(foot,z)
                if j in (0,4):
                    self.assertIn(-y,(l,h))
                    self.assertGreaterEqual(min(x-u,v-x),92)
                else:
                    self.assertIn(x,(u,v))
                    self.assertGreaterEqual(min(-y-l,h+y),92)
        def number(word):
            a,_,b=word.partition('/')
            return float(a)/float(b or 1)
        slots=[tuple(map(number,r.split(','))) for r in re.findall(r'\bSlot\(([-+0-9., /]+)\);',self.region)]
        self.assertEqual(len(slots),4)
        a,b,_=flights[0]
        c,d,_=flights[1]
        first,second=landings[:2]
        self.assertEqual(slots[0],(first[0],first[1],-a[1],first[3],0))
        self.assertEqual(slots[1],(c[0],d[0],-c[1]-92,-c[1]+92,(c[1]-d[1])/(d[0]-c[0])))
        self.assertEqual(slots[2],(*second[:4],0))
        self.assertAlmostEqual(sum((v-u)*(h-l) for u,v,l,h,_ in slots[:3]),586696)
        u,v,l,h,_,_=landings[-1]
        self.assertEqual(slots[3],(v-74,v,l,l+106,0))
        self.assertEqual(-b[1],first[2])

    def test_lido(self):
        rows,x,y,c,s=baths()
        self.assertEqual(len(rows),4)
        self.assertEqual(rows[1][1]-rows[1][0],5000)
        self.assertEqual(rows[1][3]-rows[1][2],8*208)
        river=points('BernPreview.h','Upper')
        for a,b,d,e,l,r,p,q in rows:
            self.assertGreater(min(a-l,r-b,d-p,q-e),120)
            for u in (a,b):
                for v in (d,e):
                    X,Y=x+c*u-s*v,y+s*u+c*v
                    (i,j,_),(k,m,_)=next((t,w) for t,w in segments(river) if t[1]<=Y<=w[1])
                    distance=((Y-j)*(k-i)-(X-i)*(m-j))/math.hypot(k-i,m-j)
                    self.assertGreater(distance,3920)
        self.assertIn('Face(Ridge,V(L,A,268)',self.street)
        self.assertIn('const bool Solid=Id==Stone || Id==Slate;',self.street)
        self.assertIn('Bath(Foot,',self.region)
        self.assertIn('FBuilder Pool;',self.street)

    def test_aare_sheet(self):
        main,upper,lip,widths=water_sections()
        def area(a,b,c):
            return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
        # Both triangles have to face the same way, including at the Tych inlet.
        for path in (main,upper):
            for (_,prev),(j,row) in segments(path):
                for k in range(16):
                    a,b,c,d=prev[k],prev[k+1],row[k+1],row[k]
                    self.assertLess(max(area(a,b,c),area(a,c,d)),0,(j,k,a))
        crest=[row[0] for j,row in upper if j<3]
        toe=[row[-1] for j,row in main if j>=len(points('BernPreview.h','Main'))-4]
        cuts=sorted([-16500,20200]+[x for x,y in crest+toe if -16500<x<20200])
        self.assertEqual(len(cuts),222)
        last_x,last_y=toe[-1]
        def edge(line,x):
            (a,b),(c,d)=next((p,q) for p,q in segments(line) if p[0]>=x>=q[0])
            return b+(d-b)*(x-a)/(c-a)
        levels=list(map(float,self.region.split('WeirRow[]={',1)[1].split('}',1)[0].split(',')))
        self.assertEqual(levels,[0,.16,.35,.56,.72,.86,1])
        prev=[]
        triangles=0
        for x in cuts:
            y=edge(crest,x)
            end=lip(x)+lip(x,widths)
            row=[(x,y+r*(end-y)) for r in levels]
            row.append((x,last_y+.28*(last_x-x) if x<last_x else edge(toe,x)))
            if x<=last_x:
                row.append((-16500+8290.465117*(x+16500)/(last_x+16500),18143.023247))
            if prev:
                for k in range(len(row)-1):
                    a,b,c,d=prev[k],row[k],row[k+1],prev[k+1]
                    self.assertGreater(min(area(a,b,c),area(a,c,d)),0,(x,k))
                    triangles+=2
            prev=row
        self.assertEqual(triangles,3154)
        self.assertIn('Bend.Commit(Sandstone,Master,0.f,true)',self.street)
        self.assertIn('Src.I.Num()',self.street.split('void CommitRiver(',1)[1])

    def test_kram_frontage_details(self):
        detail=(SRC/'SLKramDetails.inl').read_text()
        anchors=[int(n) for n in re.findall(r'case (-?\d+):',detail)]
        block=self.street.split('KramRows[]={',1)[1].split('};',1)[0]
        rows=[list(map(int,row.split(','))) for row in re.findall(r'\{([^{}]+)\}',block)]
        self.assertEqual(sum(r[-1] for r in rows),260)
        self.assertEqual(len(set(anchors)),27)
        self.assertEqual(len(anchors),27)
        for anchor in anchors:
            self.assertEqual(sum(r[0]==anchor for r in rows),1,anchor)
        self.assertNotIn('Box(Stone',detail)
        self.assertNotIn('Block(',detail)
        self.assertIn('KramVaults(T.Bays,T.Style);',self.street)
        self.assertIn('KramStreetDress(T.X,T.Style,E);',self.street)

    def test_fab_street_finishes(self):
        editor=(ROOT/'Config'/'DefaultEditor.ini').read_text()
        grid=(SRC/'BernPreview.h').read_text()
        for finish,material in [
            ('Lamella','RestaurantScene/Materials/MI_WoodTrim'),
            ('GraniteBase','CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Grey'),
            ('WarmAshlar','CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Limestone_Beige'),
            ('Graphite','CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Black'),
            ('PowderSteel','SDG/Core/_SDG_Materials/Surfaces/Full/Metal/Steel_PowderCoated/MI_Surface_Full_Metal_Steel_PowderCoated_Black'),
            ('WalnutSeat','SDG/Core/_SDG_Materials/Surfaces/Full/Wood/Walnut/MI_Surface_Full_Wood_AmericanWalnut'),
            ('CutStone','Pack_Bonus/Materials/M_Pack_Bonus_Stone_2'),
            ('AgedLime','RestaurantScene/Materials/MI_WallPaint_2'),
            ('KilnRed','CitySampleBuildings/Material/MI/Brick/MI_Bldg_BrickOffset_Red'),
            ('OchreBrick','CitySampleBuildings/Material/MI/Brick/MI_Bldg_BrickOffset_YellowWorn'),
            ('PolishedSill','CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Black'),
            ('ConcourseGranite','CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Beige'),
            ('HonedLimestone','CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Limestone_Grey'),
            ('SageMetal','CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Green'),
        ]:
            self.assertIn('+Map=/Game/'+material,editor)
            self.assertIn('/Game/'+material+'.'+material.split('/')[-1],grid)
            self.assertIn(finish,self.street)
            self.assertIn(material,self.street)

    def test_kramlauben(self):
        block=self.street.split('KramRows[]={',1)[1].split('};',1)[0]
        rows=[list(map(int,row.split(','))) for row in re.findall(r'\{([^{}]+)\}',block)]
        self.assertEqual(len(rows),117)
        for side,count,bays in [([r for r in rows if r[0]<-17418],11,22),
                                ([r for r in rows if -17418<=r[0]<=-9374],25,45),
                                ([r for r in rows if r[0]>15659],13,30),
                                ([r for r in rows if 4184<=r[0]<=15659],34,75),
                                ([r for r in rows if -9374<r[0]<4184],34,88)]:
            self.assertEqual(len(side),count)
            self.assertEqual(sum(row[-1] for row in side),bays)
        for x,y,u,w,z,eave,roof,style,bays in rows:
            length=math.hypot(u-x,w-y)
            self.assertGreater(length/bays-2*23,140)
            # Three low eaves follow their own surveyed frontages.
            lower={-1866:(1183,4670,4851),-10742:(1188,4844,5011),-14781:(1176,4912,5093)}
            if x in lower:
                self.assertEqual((eave-z,eave,roof),lower[x])
            else:
                self.assertTrue(z+1190<eave<roof)
            # The open arcade faces the street. Check the clearance at the fountain.
            normal=(-(w-y)/length,(u-x)/length)
            if -17418<=x<=15659:
                mx=(x+u)*.5
                way=points('BernPreview.h','KramLine')
                (a,b,_),(c,d,_)=next((a,b) for a,b in segments(way) if a[0]<=mx<=b[0])
                vector=mx-x,b+(d-b)*(mx-a)/(c-a)-y
            else:
                vector=(17400-x,-18900-y) if x>0 else (-19500-x,-15300-y)
            self.assertGreater(sum(a*b for a,b in zip(normal,vector)),266+189+75)
        self.assertAlmostEqual(sum(math.hypot(a-c,b-d) for a,b,c,d,*_ in rows)/100,809.36,delta=.02)
        self.assertEqual([(r[0],r[2],r[-1]) for r in rows if r[-2]==16],[(-13654,-14139,1)])
        for x,y,u,w,*_ in rows:
            if min(x,u)<4000<max(x,u) or min(x,u)<-9710<max(x,u) and y<-15300:
                self.fail('Arcade crossing a street or passage')
        self.assertIn('if(KramParcel(Mid))continue;',self.street)

    def test_nydegg(self):
        bridge=self.street.split('void Nydegg(',1)[1].split('void Untertor(',1)[0]
        arcs=[tuple(map(int,row.split(','))) for row in re.findall(r'Vault\(([\d,]+)\)',bridge)]
        self.assertEqual([r*2 for x,r,*_ in arcs],[1650,4590,1650])
        for (a,b,*_),(c,d,*_) in segments(arcs):
            self.assertAlmostEqual((c-d)-(a+b),1405)
        # A 70 cm capsule must fit beside the curb, the projecting cap and the toll houses.
        self.assertIn('Y-195.+.004*X',bridge)
        lane,scale=map(float,re.search(r'D=-195\.\+\.004\*L\+\(I%2\?([.\d]+):-[.\d]+\)\+\(Offset\+Drift\)\*([.\d]+)',self.field).groups())
        self.assertGreater(lane-scale*(53+9)-35,373)
        self.assertLess(lane+scale*(53+9)+35,600-53)
        self.assertNotIn('if(Bridge)Pos.Z+=',self.field)

    def test_untertor_and_kirchenfeld(self):
        x,y,z=map(float,re.search(r'\{\{(\d+),(-?\d+),([\d.]+)\},[-.\d]+,TEXT\("Untertorbrücke"\)',self.field).groups())
        sx,sy,sz,ex,ey,ez=map(int,re.search(r'void Untertor\(.*?V A\((\d+),(-\d+),(\d+)\),B\((\d+),(-\d+),(\d+)\)',self.street,re.S).groups())
        length=math.hypot(ex-sx,ey-sy)
        side=((y-sy)*(ex-sx)-(x-sx)*(ey-sy))/length
        self.assertLess(abs(side)+35,347)
        self.assertEqual((z,sz,ez),(410,410,410))
        self.assertLess(28/1120,.04)
        bridge=self.street.split('void Kirchenfeld()',1)[1].split('void Zytglogge()',1)[0]
        self.assertIn('S*170-50,S*170+50',bridge)
        piers=list(map(float,re.search(r'for\(double X:\{([\d.,]+)\}\)\{\s+const double Z=Pt',bridge)[1].split(',')))
        self.assertEqual([b-a-400 for a,b in segments(piers)],[7800.,7800.])
        self.assertTrue(piers[0]+225<8345<11076<piers[1]-225)

    def test_bridge_destinations(self):
        for name,profile,kerb,rise,x,y,c,s in valley_bridges():
            hit=re.search(r'\{\{(-?\d+),(-?\d+),([\d.]+)\},[-.\d]+,TEXT\("'+name+r'"\)',self.field)
            self.assertIsNotNone(hit,name)
            px,py,pz=map(float,hit.groups())
            u,v=(px-x)*c+(py-y)*s,(py-y)*c-(px-x)*s
            for a,b in segments(profile):
                self.assertGreater(b[0],a[0])
                self.assertLess(abs(b[2]-a[2])/(b[0]-a[0]),.05)
            a,b=next((a,b) for a,b in segments(profile) if a[0]<=u<=b[0])
            h=a[2]+(b[2]-a[2])*(u-a[0])/(b[0]-a[0])
            self.assertAlmostEqual(h+rise,pz,delta=.3,msg=name)
            self.assertGreater(abs(v)-kerb,42,name)
            self.assertGreater(min(a[1],b[1])-abs(v),52,name)

    def test_roundabout(self):
        ring=points('BernPreview.h','MarziliKreis')
        self.assertEqual(ring[0],ring[-1])
        for x,y,z in ring:
            self.assertAlmostEqual(math.hypot(x+52200,y-20000),633.,delta=1.)
        for name,at in (('Brueckenstrasse',0),('Aarstrasse',-1),('DalmaziWest',0),('MarziliSued',0)):
            x,y,_=points('BernPreview.h',name)[at]
            self.assertAlmostEqual(math.hypot(x+52200,y-20000),800.,delta=2.)
        self.assertEqual(points('BernPreview.h','DalmaziWest')[-1],(-49000,21400,0))

    def test_marzili_swim_ribbon(self):
        path=points('BernPreview.h','Upper')
        source=self.region.split('inline double SectionWidth(',1)[1].split('}',1)[0]
        widths={int(y):int(w) for y,w in re.findall(r'Y==(\d+)\.\?(\d+)\.',source)}
        self.assertEqual(len(widths),5)
        self.assertIn('SectionWidth(Path[I].Y,Width)',self.region)
        self.assertIn('SectionWidth(Path[K].Y,Width)',self.street)
        rows=[]
        for i,(x,y,z) in enumerate(path):
            a,b=path[max(0,i-1)],path[min(i+1,len(path)-1)]
            dx,dy=b[0]-a[0],b[1]-a[1]
            r=widths.get(y,2920)/math.hypot(dx,dy)
            rows.append([(x-dy*r*t,y+dx*r*t) for t in (-1,1)])
        self.assertGreaterEqual(len(rows),7)
        for (a,b),(c,d) in segments(rows):
            # Looking along the channel the first edge goes from right to left.
            # Both possible diagonals must give the same clockwise winding.
            for p,q,r in ((a,b,c),(b,d,c),(a,b,d),(a,d,c)):
                self.assertLess((q[0]-p[0])*(r[1]-p[1])-(q[1]-p[1])*(r[0]-p[0]),0.)

    def test_district_geometry(self):
        table=self.region.split('static const FDistrictRoad Roads[]={',1)[1].split('};',1)[0]
        roads=re.findall(r'\{(\w+),(\d+),(\d+)\}',table)
        self.assertEqual(len(roads),52)
        length=0
        for name,mode,outer in roads:
            line=points('BernPreview.h',name)
            for a,b in segments(line):
                self.assertGreater(math.dist(a,b),100.)
                length+=math.dist(a,b)
            tangents=[math.atan2(b[1]-a[1],b[0]-a[0]) for a,b in segments(line)]
            # Width includes sidewalk. At each joint the clipper has 120 cm of extra coverage.
            mitres=[0]+[math.tan((b-a)*.5) for a,b in segments(tangents)]+[0]
            for i,(a,b) in enumerate(segments(line)):
                coverage=1040 if mode=='34' and a[0]<=-177700 else int(outer)
                self.assertLess(max(abs(mitres[i]),abs(mitres[i+1]))*coverage,120.,name)
                self.assertGreater(math.dist(a,b)-abs(mitres[i]+mitres[i+1])*coverage,0.,name)
        self.assertAlmostEqual(length/100,12917.69,delta=.05)
        self.assertEqual(points('BernPreview.h','Brunnmatt')[-1],points('BernPreview.h','Brunnhof')[0])
        self.assertEqual(points('BernPreview.h','KramLine')[-1][:2],points('BernPreview.h','NydeggGasse')[0][:2])
        self.assertEqual(points('BernPreview.h','TramRoute')[-1][:2],points('BernPreview.h','Effinger')[0][:2])
        self.assertIn(points('BernPreview.h','EichZugang')[0],points('BernPreview.h','EichUfer'))
        self.assertEqual(points('BernPreview.h','Effinger')[-1],points('BernPreview.h','EffingerWest')[0])
        self.assertIn(points('BernPreview.h','InselZufahrt')[0],points('BernPreview.h','EffingerWest'))
        self.assertIn(points('BernPreview.h','Laupen')[-1],points('BernPreview.h','InselZufahrt'))
        self.assertIn(points('BernPreview.h','Bundesgasse')[0],points('BernPreview.h','Effinger'))

    def test_click_travel_without_place_keys(self):
        field=(SRC/'SLField.cpp').read_text()
        runner=(SRC/'SLRunner.cpp').read_text()
        stops=field.split('static const FStop Stops[]={',1)[1].split('};',1)[0]
        self.assertEqual(stops.count('TEXT('),201)
        for legacy in ('FKey Keys[]={','int Tour[]={','DisplayCode(', 'ShortcutBank','PagingOwner',
                       'if(Visit(World,PC,Player,I))','U   Tour','1–9   Fahrt','Latched('):
            self.assertNotIn(legacy,field)
        self.assertNotIn('FKey Places[]',runner)
        self.assertIn('PC->WasInputKeyJustPressed(EKeys::LeftMouseButton)',runner)
        self.assertIn('ServerAction(100+I)',runner)
        self.assertIn('Click && Hovered!=INDEX_NONE',field)
        self.assertIn('Sender->Rules.cash<10',field)
        self.assertIn('Now-Sender->LastTravel<75.',field)
        for row in range(9):
            x,y=22+164*(row//5)+75,453+21*(row%5)+7
            self.assertEqual([i for i in range(9) if -3<=x-(22+164*(i//5))<156 and -3<=y-(453+21*(i%5))<16],[row])

    def test_running_second_jump_impulse(self):
        runner=(SRC/'SLRunner.cpp').read_text()
        self.assertIn('JumpCurrentCount==2',runner)
        self.assertIn('SprintHopTime=.45f',runner)
        self.assertIn('Motor->MaxWalkSpeed=828.f',runner)
        for speed in (680,750,825,828):
            self.assertAlmostEqual((min(speed+100./3.6,828+100./3.6)-speed)*.036,1.)
        self.assertIn('Motor->IsMovingOnGround() || bInRiver',runner)

    def test_cook_and_fallbacks(self):
        config=(ROOT/'Config'/'DefaultEditor.ini').read_text().splitlines()
        names=re.findall(r'TEXT\("(/Game/[^.\"]+)\.([^\"]+)"\)',self.street+self.region)
        markers=('Wall_A02_N1','Wall_C02_N1','ground_05_04','lowGrass_04_03_SM',
                 'Chiselled_Smooth_Damaged','MetallMat_Inst8','MetallMat_Inst4','Bldg_Concrete_Dirty','Asphalt_Raw','Fence_Post_A01_N1',
                 'Lamp_Wall_B01_N1','flower_01_04','flower_04_03',
                 'SM_BLDG_Prop_Lamp_Wall_A01_N1','flower_01_01','flower_02_01','flower_04_04',
                 'MI_Bldg_Wood_Cedar','MI_Bldg_Metal_CopperOx','MI_Bldg_PaintedStone_Yellow',
                 'SM_papers','MI_DirtStrip','MI_Stains',
                 'SM_Rock_16','SM_Rock_28','SM_Small_Rock_4','SM_Small_Rock_6',
                 'SM_Fence_ChainLink_A01_N1','SM_StandingSignAd_B01_N1','flower_02_04','flower_19_05',
                 'MI_Leaks_1','MI_Scratches','M_Glass_Dirty_01',
                 'SM_TableNumber_4','SM_TableNumber_5','SM_TableNumber_6','SM_TableNumber_7','SM_TableNumber_8','SM_TableNumber_9','SM_TableNumber_10',
                 'ground_05_02','ground_05_06','MI_Bldg_Block_Granite_Beige','MI_Bldg_Block_Limestone_Grey',
                 'flower_08_03','flower_10_03',
                 'MI_WallPaint','MI_PlasterWall','MI_EdgeNormalDecal',
                 'MI_Bldg_PaintedStone_White','MI_MetallMat_Inst1','MI_Bldg_PaintedMetal_Grey',
                 'SM_Fence_ChainLink_A03_N1','SM_StandingSignAd_A04_N1','MI_Bldg_PaintedMetal_Red',
                 'ground_05_05',
                 'M_Floor','M_Ground_Gravel_Inst','SM_AC_Pipes_3m','SM_AC_Exaust','SM_Cables_3m',
                 'MI_Bldg_glass_opaque')
        paths={(p,n) for p,n in names if n.endswith(markers)}
        self.assertEqual(len(paths),len(markers))
        for path,name in paths:
            self.assertEqual(path.rsplit('/',1)[-1],name)
            self.assertEqual(config.count('+Map='+path),1,path)
            if (ROOT/'Content'/'RestaurantScene').is_dir():
                self.assertTrue((ROOT/'Content'/(path[6:]+'.uasset')).is_file(),path)
        self.assertIn('if(!Usable(Mat))Mat=LoadObject<UMaterialInterface>',self.region)
        self.assertIn('IsGameThreadShaderMapComplete()',self.region)
        self.assertIn('SLRegion::Usable(Finish)',self.street)
        self.assertIn('const int Section=Only>=0?Mesh->GetNumSections():Id==7?28:',self.region)


class Station(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        code = (SRC / 'SLBernStreet.h').read_text(encoding='utf-8')
        cls.station = code.split('void Station()', 1)[1].split('void Parliament()', 1)[0]

    def test_promenade(self):
        seats = points('BernPreview.h', 'Seats')[15:23]
        trees = points('BernPreview.h', 'Allee')
        self.assertEqual((len(seats), len(trees)), (8, 25))
        # The two rows face the pedestrian corridor, with clear space to stand up.
        for i, (x, y, z) in enumerate(seats):
            side = 1 if i < 4 else -1
            distance = -((x+105700)*.967727 + (y+3800)*.252)*side
            self.assertAlmostEqual(distance, 352, delta=1.)
            self.assertTrue(3860 < z < 4130)
            # At 67 cm in front of the seat the capsule must be closer to the centreline.
            self.assertLess(abs(distance - 67), distance)
            for east, along, _ in trees:
                a = -105550 + (4*east-along)/math.sqrt(17)
                b = -4400 + (east+4*along)/math.sqrt(17)
                self.assertGreater(math.hypot(a-x, b-y), 130)
        for _, _, height in trees:
            self.assertTrue(500 < height < 1650)

    def test_rail_mitres(self):
        for route, edge in (('TramRoute', 470.), ('RoadRoute', 544.)):
            path = points('BernPreview.h', route)
            self.assertGreater(len(path), 7)
            def direction(a, b):
                d = math.dist(a[:2], b[:2])
                self.assertGreater(d, 300.)
                self.assertLess(abs(a[2]-b[2])/d, .09)
                return (b[0]-a[0])/d, (b[1]-a[1])/d
            for p, q, r in zip(path, path[1:], path[2:]):
                a, b = direction(p,q)
                c, d = direction(q,r)
                k = (a*d-b*c)/(1+a*c+b*d)
                self.assertLess(abs(k)*edge, 490.)
                for t in (-edge, -250., -150., 150., 250., edge):
                    incoming = (-t*(b+k*a), t*(a-k*b))
                    outgoing = (t*(k*c-d), t*(k*d+c))
                    self.assertLess(math.dist(incoming, outgoing), 1e-5)

    def test_baldachin_tracks(self):
        header=(SRC/'BernPreview.h').read_text().split('static void PlatzTracks(',1)[1]
        beams=self.station.split('Supports[][5]=',1)[1].split(';',1)[0]
        pairs=[list(map(float,row.split(','))) for row in re.findall(r'\{([\d,]+)\}',beams)]
        posts=[(p[i],p[i+1]) for p in pairs for i in (0,2)]
        signs=(SRC/'SLBernStreet.h').read_text().split('Kanten[]=',1)[1].split(';',1)[0]
        poles=[(float(x),float(w)-.0859652*float(x)) for x,w in re.findall(r'\{(\d+),(\d+),',signs)]
        self.assertEqual((len(posts),len(poles)),(12,4))
        r=math.hypot(5659,1393)
        def local(x,y):
            return ((x+92110)*5659/r-(y+21346)*1393/r,(x+92110)*1393/r+(y+21346)*5659/r)
        ends=[]
        for tag,line,s in [('West','TramRoute',-1),('East','SpitalLine',1)]:
            (x,y,_),(u,v,_)=points('BernPreview.h',line)[:2]
            n=math.hypot(u-x,v-y)
            expr=header.split('const FVector '+tag+'(',1)[1].split(');',1)[0]
            a,b,c,d=map(float,re.findall(r'-?[\d.]+',expr)[:4])
            for w in [-250,-150,150,250]:
                expect=local(x-s*w*(v-y)/n,y+s*w*(u-x)/n)
                self.assertLess(math.dist(expect,(a+b*w,c+d*w)),.01)
            ends.append((a,b,c,d))
        for sign,label in [(-1,'PlatzD'),(1,'PlatzA')]:
            main=[(a+b*200*sign,c+d*200*sign) for a,b,c,d in ends]
            fan=[(x,w-.0859652*x) for x,w,z in points('BernPreview.h',label)]
            for x,y in samples(fan,15):
                (a,b),(u,v)=main
                gap=sign*(y-b-(v-b)*(x-a)/(u-a))
                self.assertGreaterEqual(gap,-2)
                if 1700<=x<=4300:self.assertGreater(gap,770)
            for x,y in samples(main,15):
                self.assertLess(abs(y+.0859652*x-11058-sign*200),1.2)
            for curve in (main,fan):
                for x,y in samples(curve,15):
                    self.assertGreater(min(math.dist((x,y),p) for p in posts),300)
                    self.assertGreater(min(math.dist((x,y),p) for p in poles),340)

    def test_roof_and_tram_clearance(self):
        tiles = self.station.split('Tiles[]={', 1)[1].split('}', 1)[0]
        widths = list(map(int, tiles.split(',')))
        self.assertEqual((len(widths), sum(widths)), (66, 528))
        posts = self.station.split('Supports[][5]=', 1)[1].split(';', 1)[0]
        pairs = [list(map(float, row.split(','))) for row in re.findall(r'\{([\d,]+)\}', posts)]
        self.assertEqual(len(pairs), 6)
        route = self.station.split('void Tram()', 1)[1].split('Frame(A,B)', 1)[0]
        a, b = [(float(x), float(y)) for x, y in re.findall(r'At\(V\(([\d.]+),([\d.]+),0\)\)', route)]
        dx, dy = b[0] - a[0], b[1] - a[1]
        self.assertAlmostEqual(math.hypot(dx, dy), 3814, delta=1)
        for x1, y1, x2, y2, h in pairs:
            self.assertGreater(h, 500)
            for x, y in ((x1, y1), (x2, y2)):
                offset = abs((x - a[0]) * dy - (y - a[1]) * dx) / math.hypot(dx, dy)
                self.assertGreater(offset, 136 + 29 + 70, (x, y))  # mirror, column, pedestrian

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_station_survey(self):
        # Decode local survey triangles in the same frame as the hand-modelled roof.
        step = math.hypot(964, 268)
        def local(x, y, z):
            u, v = x + 115764, y + 21138
            return (u * 964 - v * 268) / step, (u * 268 + v * 964) / step, z
        triangles, lows = [], []
        with REGION.open('rb') as stream:
            magic, count = struct.unpack('<4sI', stream.read(8))
            self.assertEqual(magic, b'SL01')
            for _ in range(count):
                ox, oy = struct.unpack('<ii', stream.read(8))
                for section in range(3):
                    nv, ni = struct.unpack('<II', stream.read(8))
                    wave = section and -126000 <= ox <= -100800 and -37800 <= oy <= -12600
                    plaza = not section and -100800 <= ox <= -75600 and -25200 <= oy <= 0
                    if not wave and not plaza:
                        stream.seek(32 * nv + 4 * ni, 1)
                        continue
                    pts = [(x+ox, y+oy, z) for x, y, z, *_ in struct.iter_unpack('<8f', stream.read(32 * nv))]
                    if plaza:
                        stream.seek(ni * 4, 1)
                        for x, y, z in pts:
                            u = .971014*(x+92110) - .239022*(y+21346)
                            v = .239022*(x+92110) + .971014*(y+21346)
                            if 2440 < u < 4540 and 11920 < v < 13300 and z < 4215:
                                self.assertTrue(-92200 < x < -82500 and -17500 < y < -9000)
                                lows.append(z)
                        continue
                    pts = [local(*p) for p in pts]
                    for ids in struct.iter_unpack('<3I', stream.read(ni * 4)):
                        tri = [pts[j] for j in ids]
                        xx, yy, zz = zip(*tri)
                        if min(xx) < 2050 and max(xx) > -700 and max(zz) > 4745 and min(yy) < 4400 and max(yy) > -4500:
                            triangles.append(tri)
        self.assertTrue(lows)
        self.assertLess(min(lows), 4000)
        patch = (SRC / 'BernPreview.h').read_text(encoding='utf-8')
        self.assertIn('U>2440 && U<4540 && L>11920 && L<13300', patch)
        self.assertIn('P.Last().Z=4226.-(U-3200.)*.006', patch)
        def heights(x, y, faces=triangles):
            for a, b, c in faces:
                ux, uy, uz = (v - w for v, w in zip(b, a))
                vx, vy, vz = (v - w for v, w in zip(c, a))
                det = ux * vy - uy * vx
                if abs(det) < .00001:
                    continue
                s = ((x - a[0]) * vy - (y - a[1]) * vx) / det
                t = (ux * (y - a[1]) - uy * (x - a[0])) / det
                if min(s, t, 1-s-t) >= -1e-6:
                    yield a[2] + s * uz + t * vz
        field = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        spawn, = re.findall(r'[-{](-?\d+),(-?\d+),(\d+)\},[-.\d]+,TEXT\("Welle Bern"\)', field)
        u, v, level = local(*map(float, spawn))
        self.assertAlmostEqual(v, 3100, delta=2)
        self.assertIn('Lane(Slate,1900,3600,-6500,5200,0)', self.station)
        self.assertIn('Rail(660,-4400,2780); Rail(660,3420,4450)', self.station)
        for offset in (-35, 0, 35):
            path = [(u + offset, y) for y in range(-4190, 4101, 35)]
            path += [(x, v + offset) for x in range(-300, 1901, 20)]
            for x, y in path:
                hits = list(heights(x, y))
                self.assertTrue(any(abs(z-level) < 1 for z in hits), (x, y, hits))
                self.assertFalse(any(level+2 < z < level+205 for z in hits), (x, y, hits))


        # No cosmetic surface may bridge a stair opening, even at its corners.
        detail=(SRC/'SLWelleDetail.inl').read_text()
        decks=re.findall(r'Pave\(Concrete,\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),',detail)
        self.assertEqual(len(decks),6)
        flat=[tri for tri in triangles if all(z==4748 for x,y,z in tri)]
        def grid20(a,b):
            self.assertLess(a,b)
            return [*range(a,b,20),b]
        for row in decks:
            left,right,start,end=map(int,row)
            for x in grid20(left,right):
                for y in grid20(start,end):
                    self.assertTrue(any(heights(x,y,flat)),(x,y))
        fronts=re.findall(r'Kiosk\(V\(([^)]+)\),\s*V\(([^)]+)\)',detail)
        self.assertEqual(len(fronts),2)
        for p,q in fronts:
            a,b=[tuple(map(float,v.split(',')))[:2] for v in (p,q)]
            north_face=min(a[1],b[1]) < -2000
            base=4748 if north_face else 4643
            wall=[t for t in triangles if min(z for x,y,z in t)==base and max(z for x,y,z in t)==5062
                  and all(min(math.dist((x,y),k) for k in (a,b))<.02 for x,y,z in t)]
            self.assertEqual(len(wall),2,(p,q))
            self.assertEqual({z for t in wall for x,y,z in t},{base,5062})
            if north_face:
                self.assertLess(b[0],a[0])
                dx,dy=((j-i)/math.dist(a,b) for i,j in zip(a,b))
                for s in range(5,329,10):
                    for d in range(30,321,10):
                        self.assertTrue(any(heights(a[0]+dx*s-dy*d,a[1]+dy*s+dx*d,flat)))

        def table(text,name):
            body=text.split(name,1)[1].split(';',1)[0]
            return [tuple(map(float,r.split(','))) for r in re.findall(r'\{([^{}]+)\}',body)]
        lower=table(patch,'West49[][3]=')
        upper=table(self.station,'Walk49[][4]=')
        self.assertEqual(lower[0],(5000,-2260,286))
        cam=patch.split('auto Cover49=[](const FVector& Q)',1)[1].split('};',1)[0]
        caps=[local(float(x)-126000,float(y)-25200,0)[:2] for x,y in
              re.findall(r'Q.X==([\d.]+) && Q.Y==([\d.]+)',cam)]
        self.assertEqual(len(caps),2)
        covered=[t for t in triangles if all(any(math.dist(p[:2],c)<.1 for c in caps) for p in t)]
        self.assertEqual(len(covered),2)
        self.assertEqual({p[2] for t in covered for p in t},{4804,5084})
        x,a,b,h=upper[0]
        for v in (a+48,(a+b)/2,b-48):
            self.assertTrue(any(abs(z-h)<2 for z in heights(-x,v)))
        steps=set(map(int,re.findall(r'Walk49\[J\]\[0\]==(\d+)',self.station)))
        self.assertEqual(len(steps),2)
        for (x,l,r,z),(u,a,b,h) in segments(upper):
            self.assertLess(abs(h-z)/(u-x),.05)
            if x in steps:
                self.assertEqual(h-440,4090)
                self.assertGreaterEqual((u-x)/26,30)
                self.assertGreater((b-a)/2-140,180)
                _,y,w=next(row for row in lower if row[0]==u)
                self.assertGreater(w-abs(y-(a+b)/2)-140,165)

    @staticmethod
    def through_rows():
        body=(SRC/'BernPreview.h').read_text().split('ThroughRows[][6]=',1)[1].split(';',1)[0]
        return [tuple(map(float,r.split(','))) for r in re.findall(r'\{([^{}]+)\}',body)]

    def test_christoffel_link(self):
        body=self.station.split('void Christoffel(){',1)[1]
        data=body.split('Passage[][4]=',1)[1].split(';',1)[0]
        rows=[tuple(map(float,t.split(','))) for t in re.findall(r'\{([^{}]+)\}',data)]
        clip=(SRC/'BernPreview.h').read_text().split('const double CutLeft=Stair?',1)[1]
        first=clip.split('if(FMath::Min3',1)[0]
        x0,d0,x1,d1,y0,a,y1,b=map(float,re.findall(r'-?\d+\.',first))
        self.assertEqual(rows[0],(-1063,3890,4388,0))
        self.assertTrue(d0<3890<4388<d1 and -1063<a<b<0)
        for (u,l,r,z),(v,L,R,Z) in segments(rows):
            self.assertLess(abs(Z-z)/(v-u),.02)
            self.assertGreater(min(r-l,R-L),460)
        self.assertEqual(rows[-1],(y0,x0,x1,126))
        self.assertEqual(y0+30*35+150,y1)
        self.assertEqual(y0+15*35,7565)
        self.assertEqual(rows[-1][3]+15*14.4,342)
        self.assertAlmostEqual(3654+rows[-1][3]+30*14.4,4212)
        supports=self.station.split('Supports[][5]=',1)[1].split(';',1)[0]
        for row in re.findall(r'\{([\d,]+)\}',supports):
            l,v,r,w,_=map(float,row.split(','))
            for x,y in ((l,v),(r,w)):
                self.assertGreater(math.hypot(max(x0-x,0,x-x1),max(y0-y,0,y-y1)),120)

    def test_rail_gauge(self):
        # Nominal 1435 mm between inner faces, 14 mm below the running surface.
        src=(SRC/'SLBernStreet.h').read_text()
        patch=(SRC/'BernPreview.h').read_text()
        def table(key):
            body=patch.split(key,1)[1].split(';',1)[0]
            return [tuple(map(float,r.split(','))) for r in re.findall(r'\{([^{}]+)\}',body)]
        rows=self.through_rows()
        west=table('West49[][3]=')
        _,along,_,centre,half=self.east_geometry()
        width=list(map(float,src.split('void ThroughPerrons(){',1)[1].split('Width[]={',1)[1].split('}')[0].split(',')))
        rail=src.split('void FinishRails(){',1)[1].split('RailPaths.Reset();',1)[0]
        middle,radius=map(float,re.search(r'\bD=([\d.]+)\+T\*([\d.]+)',rail).groups())
        self.assertGreaterEqual(float(re.search(r'Strip\(Alloy,D,0,D,-([\d.]+)',rail)[1]),1.4)
        self.assertIn('(A+B)*(1./(1.+(A|B)))',rail)
        def axis(token):
            return list(map(float,src.split(token,1)[1].split('}',1)[0].split(',')))
        w=axis('double West[]={')
        m=axis('static double Island(int I){constexpr double Mid[]={')
        e=list(map(float,src.split('static double RailY(')[1].split('East[]={')[1].split('}')[0].split(',')))
        for i in range(6):
            for side in (-1,1):
                j=5-i
                p=[]
                if i==1:
                    p=[(-x,y+side*(w0+179)) for x,y,w0 in west[:0:-1]]
                p.extend([(-5000,w[i]+side*457),(0,m[i]+side*457)])
                if i<5:
                    for k,width0 in enumerate(width):
                        a,b=rows[k-1],rows[k+1]
                        scale=math.hypot(1,(b[i+1]-a[i+1])/(b[0]-a[0])) if k else 1.
                        p.append((rows[k][0],rows[k][i+1]+side*(width0+(173 if k else 171)*scale)))
                else:
                    p.append((6000,e[i]+side*457))
                east=[]
                for k in range(0 if j else 2+(side>0),len(centre[j])):
                    x=along[k]
                    y=centre[j][k]+side*(half[j][k]+173*self.station_scale(centre[j],along,k))
                    east.append((22845.41015+.99955593*x-.02979838*y,6135.32518+.02979838*x+.99955593*y))
                for path in ([p+east] if i<5 else [p,east]):
                    normals=[((a[1]-b[1])/math.dist(a,b),(b[0]-a[0])/math.dist(a,b)) for a,b in segments(path)]
                    for (a,b),(c,d) in segments(normals):
                        u,v=(a+c)/(1+a*c+b*d),(b+d)/(1+a*c+b*d)
                        for x,y in ((a,b),(c,d)):
                            self.assertAlmostEqual(20*(middle-radius)*(u*x+v*y),1435,places=6)

    def test_through_perrons(self):
        src=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Tracks.ThroughPerrons();',src)
        self.assertIn('J==12 && S<0.',src)
        rows=self.through_rows()
        method=src.split('void ThroughPerrons(){')[1].split('void Platforms(){')[0]
        def values(s,key):
            return list(map(float,s.split(key+'[]={',1)[1].split('}',1)[0].split(',')))
        west=values(src.split('static double RailY(')[1],'East')
        width=values(method,'Width')
        self.assertEqual(rows[0], (6000,*west[:5]))
        self.assertEqual(len(rows),len(width)+1)
        self.assertEqual(width[0],286)
        cuts,u,_,centres,halves=self.east_geometry()
        self.assertEqual(values(method,'Edge'),[r[0] for r in halves[:0:-1]])
        self.assertEqual(values(method,'Centre'),[r[0] for r in centres[:0:-1]])
        self.assertIn('PerronCuts[5-I].Elevation',method)
        constants=list(map(float,re.findall(r'\d*\.\d+',method.split('return V(')[1].split(';')[0])))
        a,b,c,d,e,f=constants
        length=0
        for i in range(5):
            j=5-i
            route=[(r[0],r[i+1]) for r in rows[:-1]]
            for v in (-halves[j][0],0,halves[j][0]):
                x,y=u[0],centres[j][0]+v
                U,V=a+b*x-c*y,d+e*x+f*y
                world=(-115764+.963460613*U+.267850046*V,-21138-.267850046*U+.963460613*V)
                axis=math.hypot(5659,1393)
                dest=(-92110+(5659*x+1393*y)/axis,-21346+(5659*y-1393*x)/axis)
                self.assertLess(math.dist(world,dest),.05)
                if not v: route.append((U,V))
            self.assertTrue(all(0<q[0]-p[0] and abs((q[1]-p[1])/(q[0]-p[0]))<.8 for p,q in segments(route)))
            length+=sum(math.dist(p,q) for p,q in segments(route))
            self.assertLess(abs(cuts[j][2]+3.5-4090)/(rows[2][0]-6000),.01)
        self.assertAlmostEqual(length,89185.85,delta=1.)

    @unittest.skipUnless(REGION.exists(),'local Bern region not installed')
    def test_through_wall(self):
        # A wall almost parallel to a station cross-section can evade point samples.
        src=(SRC/'BernPreview.h').read_text()
        centre,tol=map(float,re.search(r'Abs\(U-([\d.]+)\)<([\d.]+)\)Bits\|=128',src).groups())
        branch=src.split('if(Bits==128){',1)[1].split('}else{')[0]
        holes=[tuple(map(float,r)) for r in re.findall(r',(-[\d.]+),([\d.]+)\);',branch)]
        self.assertEqual(len(holes),3)
        lo,hi=map(float,re.search(r'Q.Z-([\d.]+):Edge==1\?([\d.]+)-Q.Z:Edge==2\?D\+Half',src).groups())
        self.assertLess(lo,4060)
        self.assertGreater(hi,4300)
        self.assertLess(hi,4586)
        rows=self.through_rows()
        a,b=next((a,b) for a,b in segments(rows) if a[0]<=centre<b[0])
        lanes=[p+(q-p)*(centre-a[0])/(b[0]-a[0]) for p,q in zip(a[1:],b[1:])]
        checked=set()
        with REGION.open('rb') as stream:
            _,count=struct.unpack('<4sI',stream.read(8))
            for _ in range(count):
                ox,oy=struct.unpack('<ii',stream.read(8))
                for s in range(3):
                    n,m=struct.unpack('<II',stream.read(8))
                    if (ox,oy,s)!=(-100800,-37800,2):
                        stream.seek(n*32+m*4,1)
                        continue
                    verts=[]
                    for x,y,z,*_ in struct.iter_unpack('<8f',stream.read(n*32)):
                        x+=ox+115764
                        y+=oy+21138
                        verts.append((.963460613*x-.267850046*y,.267850046*x+.963460613*y,z))
                    for ids in struct.iter_unpack('<3I',stream.read(m*4)):
                        tri=[verts[i] for i in ids]
                        if any(abs(u-centre)>=tol or v>166 for u,v,z in tri):continue
                        for h in (4086,4190,4270):
                            line=[v+(h-z)*(w-v)/(t-z) for (_,v,z),(_,w,t) in segments(tri+tri[:1]) if (z<h)!=(t<h)]
                            if not line:continue
                            for i,v in enumerate(lanes):
                                left,right=max(min(line),v-240),min(max(line),v+240)
                                if left>=right:continue
                                self.assertTrue(any(c-r<=left and c+r>=right for c,r in holes),(i,h,left,right))
                                checked.add((i,h))
        self.assertEqual(checked,{(i,h) for i in (2,3,4) for h in (4086,4190,4270)})

    def test_passage_and_stairs(self):
        # Read the same controls that determine the rails and platform edge on each end.
        span = self.station.split('static double Island(', 1)[1].split('void Concourse()', 1)[0]
        def values(label):
            decl = label + ('[][2]=' if label == 'Nodes' else '[]=')
            body = span.split(decl, 1)[1].split(';', 1)[0]
            return [float(x) for x in re.findall(r'-?\d+(?:\.\d+)?', body)]
        banks = [values(label) for label in ('West', 'Mid', 'East')]
        for bank in banks:
            self.assertEqual(len(bank), 6)
            for a, b in segments(bank):
                # Adjacent tracks are offset by 457 cm from the island centre.
                self.assertGreater(b-a-2*457, 360)
        centres = list(zip(values('Nodes')[::2], values('Nodes')[1::2]))
        self.assertEqual(centres[0], (6000, banks[2][-1]))
        self.assertTrue(all(x2>x1 for (x1,_),(x2,_) in segments(centres)))
        # Transform east end from Welle basis to the axis of the station hall.
        a,b = centres[-1]
        east = -115764 + .963460613*a + .267850046*b
        south = -21138 - .267850046*a + .963460613*b
        u = .971014*(east+92110) - .239022*(south+21346)
        v = .239022*(east+92110) + .971014*(south+21346)
        self.assertTrue(2450<u<3400 and -7300<v<-6070, (u,v))
        for centre, west in zip(banks[1], banks[0]):
            shift = abs(centre-west)*2078/5000
            # A 70 cm capsule must have a path past both stair edges.
            self.assertGreater(286-139-shift, 70)
        self.assertLess(658/38, 18)
        self.assertAlmostEqual(-710-38*36, -2078)

    def test_hall_assets_are_packaged(self):
        config = (ROOT / 'Config' / 'DefaultEditor.ini').read_text().splitlines()
        models = self.station.split('UStaticMesh* Decor[]={', 1)[1].split('};', 1)[0]
        paths = re.findall(r'Prop\(TEXT\("(/Game/[^."]+)\.', models)
        self.assertEqual(len(set(paths)), 15)
        for asset in paths:
            self.assertEqual(config.count('+Map=' + asset), 1, asset)
            if (ROOT / 'Content/RestaurantScene').is_dir():
                self.assertTrue((ROOT / 'Content' / (asset[6:] + '.uasset')).is_file(), asset)

    def test_gallery_opening(self):
        hall = self.station.split('void Atrium()', 1)[1].split('void Concourse()', 1)[0]
        centre, deck, top = map(float, re.search(r'C=([\d.]+),Deck=([\d.]+),Top=([\d.]+)', hall).groups())
        rail_l, rail_r = map(float, re.search(r'E=S<0\?([\d.]+):([\d.]+)', hall).groups())
        left, right = map(float, re.search(r'Box\(Lead,C-([\d.]+),C\+([\d.]+),Y-33', hall).groups())
        self.assertGreater(centre-left, rail_l + 12)
        self.assertLess(centre+right, rail_r - 12)
        east = hall.split('if(S>0. && Z==Top){')[1].split('}else Box(Slate', 1)[0]
        opening = re.findall(r'Box\(Slate,(?:E|\d+),(?:X|\d+),(-?\d+),(-?\d+),Z-38,Z\)', east)
        self.assertEqual(len(opening), 4)
        self.assertEqual(opening[2], opening[3])
        count, entry, run, divisor = map(float, re.search(
            r'J<(\d+);\+\+J\)\{\s+const double D=(-?[\d.]+)-([\d.]+)\*J,H=Deck\+\(Top-Deck\)\*\(J\+1\)/([\d.]+)', east).groups())
        self.assertEqual(count, divisor)
        self.assertEqual((entry-count*run, entry), tuple(map(float, opening[2])))
        self.assertEqual(opening[0][1], opening[2][0])
        self.assertEqual(opening[1][0], opening[2][1])
        self.assertLess((top-deck)/count, 18.)
        self.assertGreater(run, 29.)

    def test_atrium_access(self):
        hall = self.station.split('void Atrium()', 1)[1].split('void Concourse()', 1)[0]
        stairs = self.station.split('void CityStairs()', 1)[1].split('void ServiceHall()', 1)[0]
        field = (SRC / 'SLField.cpp').read_text()
        count, go, floor, rise, divisor = map(float, re.search(
            r'K<(\d+);\+\+K\)\{\s*const double Y=Start\+Dir\*([\d.]+)\*K,Z=([\d.]+)\+([\d.]+)\*\(K\+1\)/([\d.]+)', stairs).groups())
        self.assertEqual(count, divisor)
        self.assertLess(rise/count, 18.)
        self.assertGreater(go, 29.)
        self.assertAlmostEqual(floor+rise, float(re.search(r'Deck=([\d.]+)', hall)[1]))
        fixed = [tuple(map(float, r)) for r in re.findall(r'Flight\(([\d.]+),([\d.]+),(-[\d.]+),(-?[\d.]+),false\)', stairs)]
        self.assertEqual(len(fixed), 3)
        starts, width, foot = re.search(r'for\(double X:\{([\d.,]+)\}\)Flight\(X,X\+([\d.]+),(-[\d.]+),1.,true', stairs).groups()
        front = [(float(x), float(x)+float(width)) for x in starts.split(',')]
        self.assertEqual(len(front), 4)
        for left, right, start, direction in fixed:
            self.assertGreater(right-left, 160.)
            self.assertAlmostEqual(start+direction*go*count, -1550. if direction>0 else -4800.)
            if direction>0:
                self.assertEqual(start, float(foot))
                front.append((left, right))
        front.sort()
        for (_, end), (start, _) in segments(front):
            self.assertGreater(start, end)
        self.assertGreater(front[0][0], 2158.)
        self.assertLess(front[-1][1], 3674.)
        # North pair, above the underpass. The former left pair is now the information desk.
        treads, start, run, base, dz, n = map(float, re.search(
            r'for\(int K=0;K<(\d+);\+\+K\)\{\s+double Y=(-?[\d.]+)-([\d.]+)\*K,Z=([\d.]+)\+([\d.]+)\*\(K\+1\)/([\d.]+)', hall).groups())
        self.assertEqual(treads,n)
        self.assertAlmostEqual(start-treads*run, -4800.)
        self.assertEqual((base,dz),(floor,rise))
        self.assertLess(dz/treads, 18.)
        self.assertGreater(run, 29.)
        self.assertIn('if(Z==Deck)', hall)
        self.assertIn('Rear?-6066.:Y', hall)
        self.assertIn('Rear?Y:-1061.', hall)
        self.assertIn('Box(Slate,2099,3733,-1096,32,-58,7)', self.station)
        self.assertIn('Origin.Z-=443.', self.station.split('void Concourse()',1)[1].split('Atrium();',1)[0])
        # Project the approach heading to the door plane. The central pier, returns and handrails need capsule clearance.
        for name, z in [('Bahnhofplatz',4158.2), ('Bahnhofhalle',4090.+floor-rise)]:
            x,y,h,yaw=map(float,re.search(r'\{\{(-[\d.]+),(-[\d.]+),([\d.]+)\},(-[\d.]+),TEXT\("'+name+r'"\)',field).groups())
            self.assertEqual(h,z)
            u=.971014*(x+92110)-.239022*(y+21346)
            v=.239022*(x+92110)+.971014*(y+21346)
            if name=='Bahnhofplatz':
                self.assertGreater(v,3000.)
                landing=u+(v+1550.)*math.tan(math.radians(yaw+103.83))
                door=abs(u+(v+109.)*math.tan(math.radians(yaw+103.83))-math.hypot(5659,1393)/2)
                self.assertTrue(133+48 < door < 600-48,door)
                self.assertGreater(landing,front[3][0]+48.)
                self.assertLess(landing,front[3][1]-48.)
                assets=self.station.split('void StationAssets()',1)[1]
                signs=map(float,re.search(r'const double U=J\?([\d.]+):([\d.]+);',assets).groups())
                fixture=assets.split('Place(Decor[2],V(U,',1)[1].split('const V Datum=',1)[0]
                depth,half=map(float,re.search(r'Block\(U,(-\d+),\d+,(\d+),\d+,\d+\)',fixture).groups())
                lane=u+(v-depth)*math.tan(math.radians(yaw+103.83))
                for board in signs:
                    self.assertGreater(abs(lane-board),half+35+10)
            else:
                self.assertTrue(fixed[2][0]+48 < u < fixed[2][1]-48)
                self.assertTrue(-3750. < v < -2620.)

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_hall_terrain_clearance(self):
        # Include triangles crossing slab edges even when their centres are outside.
        preview = (SRC/'BernPreview.h').read_text().split('This recess is entirely',1)[1]
        u0,u1,v0,v1,recess = map(float, re.search(
            r'U>=([\d.]+) && U<=([\d.]+) && L>=(-[\d.]+) && L<=(-[\d.]+)\)\{\s*P.Last\(\).Z=([\d.]+)', preview).groups())
        hall = self.station.split('void Concourse()',1)[1]
        top,drop,left,right,back,front,bottom = map(float, re.search(
            r'Frame\(V\(-92110,-21346,(\d+)\).*?Origin.Z-=([\d.]+);\s*Box\(Slate,(\d+),(\d+),(-\d+),(-\d+),(-\d+),', hall, re.S).groups())
        self.assertLess(recess, top-drop+bottom)
        hits = 0
        with REGION.open('rb') as stream:
            _, count = struct.unpack('<4sI',stream.read(8))
            for _ in range(count):
                ox,oy = struct.unpack('<ii',stream.read(8))
                for section in range(3):
                    nv,ni = struct.unpack('<II',stream.read(8))
                    if section or not (-113400 <= ox <= -75600 and -50400 <= oy <= -12600):
                        stream.seek(32*nv+4*ni,1)
                        continue
                    verts=[]
                    for x,y,*_ in struct.iter_unpack('<8f',stream.read(32*nv)):
                        a,b=x+ox+92110,y+oy+21346
                        verts.append((.971014*a-.239022*b,.239022*a+.971014*b))
                    for i,j,k in struct.iter_unpack('<3I',stream.read(4*ni)):
                        tri=verts[i],verts[j],verts[k]
                        us,vs=zip(*tri)
                        if max(us)<left or min(us)>right or max(vs)<back or min(vs)>front:
                            continue
                        hits+=1
                        for u,v in tri:
                            self.assertTrue(u0<=u<=u1 and v0<=v<=v1, (u,v))
        self.assertGreater(hits, 800)

    def test_underground_routes(self):
        cuts = points('BernPreview.h', 'PerronCuts')
        self.assertEqual(len(cuts), 6)
        self.assertIn('PassengerTunnel();', self.station)
        self.assertIn('Box(Slate,2670,3530,Y-17,Y+17,287,412)', self.station)
        self.assertIn('Box(Slate,2656,3544,-20748,-6065,-48,7)', self.station)
        last = -6045
        for i, (lower, upper, level) in enumerate(cuts):
            n = 26 if i else 25
            length = math.hypot(730, upper-lower)
            self.assertGreater(last - upper, 500)
            self.assertGreater(lower - 150, -20700)
            self.assertGreater(300 * 730 / length, 185)
            self.assertGreater(length / n, 35)
            self.assertLess((level - 3654) / n, 17)
            last = lower

    def test_street_corridors(self):
        names = ['SpitalLine','MarktLine','KramLine'] + ['Alley'+str(i) for i in range(1,8)]
        code = (SRC / 'BernPreview.h').read_text()
        total = 0
        for name in names:
            self.assertIn('Corridor('+name+',', code)
            path = points('BernPreview.h', name)
            for a,b in segments(path):
                # Segment clipper must cover every participating cell.
                self.assertGreater(b[0],a[0])
                self.assertTrue(-113400 < a[0] < b[0] <= 37800)
                self.assertTrue(-37800 < min(a[1],b[1]) < 0)
                total += math.dist(a,b)
            for a,b,c in zip(path,path[1:],path[2:]):
                # Largest mitre must stay inside the 490 cm broad-phase margin.
                v,w = math.atan2(b[1]-a[1],b[0]-a[0]),math.atan2(c[1]-b[1],c[0]-b[0])
                self.assertLess(abs(math.tan((w-v)*.5))*800,490)
        self.assertTrue(220000 < total < 250000, total)

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_six_landings(self):
        # Sample both edges and centre in the actual DEM, including the next 2 m of each platform.
        probes = {(1820-d, upper+(upper-lower)*d/730+s, z): []
                  for lower,upper,z in points('BernPreview.h','PerronCuts')
                  for s in (-140,0,140) for d in (0,100,200)}
        self.probe_station(probes)
        # The final tread is level. Beyond it the measured platform falls towards the track.
        # Bound the local slope for each 1 m station-axis interval, not the accumulated fall.
        for lower,upper,z in points('BernPreview.h','PerronCuts'):
            for offset in (-140,0,140):
                previous=None
                for d in (0,100,200):
                    probe=(1820-d,upper+(upper-lower)*d/730+offset,z)
                    hits=probes[probe]
                    self.assertTrue(hits,probe)
                    self.assertLess(max(hits)-min(hits),.05)
                    if previous is None or offset==0:
                        self.assertAlmostEqual(hits[0],z,delta=1)
                    if previous is not None:
                        distance=math.dist(probe[:2],previous[:2])
                        self.assertLess(abs(hits[0]-previous[2])/distance,.05,probe)
                    previous=(*probe[:2],hits[0])

    @staticmethod
    def probe_station(probes):
        us, vs, _ = zip(*probes)
        u0, u1, v0, v1 = min(us), max(us), min(vs), max(vs)
        with REGION.open('rb') as stream:
            _, count = struct.unpack('<4sI', stream.read(8))
            for _ in range(count):
                ox,oy = struct.unpack('<ii',stream.read(8))
                for section in range(3):
                    nv,ni = struct.unpack('<II',stream.read(8))
                    if section or not (-100800 <= ox <= -88200 and -50400 <= oy <= -25200):
                        stream.seek(32*nv+4*ni,1)
                        continue
                    pts=[]
                    for x,y,z,*_ in struct.iter_unpack('<8f',stream.read(32*nv)):
                        a,b=x+ox+92110,y+oy+21346
                        pts.append((.971014*a-.239022*b,.239022*a+.971014*b,z))
                    for i,j,k in struct.iter_unpack('<3I',stream.read(4*ni)):
                        (a,b,h),(c,d,m),(e,f,n) = pts[i],pts[j],pts[k]
                        if max(a,c,e)<u0 or min(a,c,e)>u1 or max(b,d,f)<v0 or min(b,d,f)>v1:
                            continue
                        den=(d-f)*(a-e)+(e-c)*(b-f)
                        if abs(den)<1e-6:
                            continue
                        for (u,v,z),hits in probes.items():
                            s=((d-f)*(u-e)+(e-c)*(v-f))/den
                            t=((f-b)*(u-e)+(a-e)*(v-f))/den
                            if min(s,t,1-s-t)>=-1e-6:
                                hits.append(s*h+t*m+(1-s-t)*n)

    def east_geometry(self):
        cuts = points('BernPreview.h', 'PerronCuts')
        block = self.station.split('void EastPerrons()', 1)[1].split('void PassengerTunnel()', 1)[0]
        self.assertIn('Tracks.EastPerrons();', (SRC / 'SLBernStreet.h').read_text(encoding='utf-8'))
        def numbers(text):
            return list(map(float, re.findall(r'-?\d+(?:\.\d+)?', text)))
        def table(name):
            rows = block.split(name + '[][9]=', 1)[1].split(';', 1)[0]
            return [numbers(row) for row in re.findall(r'\{([^{}]+)\}', rows)]
        along = numbers(block.split(' U[]=', 1)[1].split(';', 1)[0])
        ends = numbers(block.split(' Ends[]=', 1)[1].split(';', 1)[0])
        centre, half = table('Mid'), table('Half')
        return cuts, along, ends, centre, half

    @staticmethod
    def station_scale(row, along, j):
        a, b = max(0, j-1), min(j+1, len(row)-1)
        return math.hypot(1, (row[b]-row[a])/(along[b]-along[a]))

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_track_bed_clearance(self):
        _, along, _, centre, half = self.east_geometry()
        probes = {}
        for i, row in enumerate(centre):
            for j in range(2 if i == 0 else 0, len(row)):
                offset = half[i][j] + 173 * self.station_scale(row, along, j)
                for side in (-1, 1):
                    probes[along[j], row[j] + side * offset, 4006] = []
        self.assertEqual(len(probes), 90)
        self.probe_station(probes)
        for position, heights in probes.items():
            self.assertTrue(heights, position)
            self.assertLessEqual(max(heights), position[2] + .5, position)

    def test_east_islands_match_stair_wells(self):
        cuts, along, ends, centre, half = self.east_geometry()
        self.assertEqual(along[3:5], [1820, 2550])
        self.assertTrue(all(b > a for a, b in zip(along, along[1:])))
        self.assertEqual([len(rows) for rows in (centre, half, ends, cuts)], [6]*4)
        for i, (lower, upper, elevation) in enumerate(cuts):
            self.assertEqual(centre[i][3:5], [upper, lower])
            self.assertEqual(len(centre[i]), ends[i] + 1)
            self.assertEqual(len(half[i]), len(centre[i]))
            self.assertLessEqual(len(centre[i]), len(along))
            self.assertGreater(min(half[i]), 150)
            self.assertGreater(elevation, 4006)
            if i:
                for j in range(min(len(centre[i-1]), len(centre[i]))):
                    gap = centre[i-1][j] - half[i-1][j] - centre[i][j] - half[i][j]
                    # In the station frame, offsets along the normal expand on bends.
                    scale = sum(self.station_scale(centre[k], along, j) for k in (i-1, i)) / 2
                    distance = gap / scale - 2 * 173
                    self.assertGreater(distance, 300, (i, j, distance))

    def test_fab_station_models(self):
        block=self.station.split('UStaticMesh* More[]={',1)[1].split('};',1)[0]
        names=re.findall(r'Prop\(TEXT\("(/Game/[^."]+)\.([^"]+)"',block)
        self.assertEqual(len(set(names)),24)
        config=(ROOT/'Config'/'DefaultEditor.ini').read_text().splitlines()
        for package,asset in names:
            self.assertEqual(package.rsplit('/',1)[1],asset)
            self.assertEqual(config.count('+Map='+package),1)
            if (ROOT/'Content/RestaurantScene').exists():
                self.assertTrue((ROOT/'Content'/(package[6:]+'.uasset')).is_file(),package)
        for index in re.findall(r'Furnish\((\d+),',self.station):
            self.assertLess(int(index),len(names))

    def test_metal_safe_station_props(self):
        h=(SRC/'SLBernStreet.h').read_text()
        cfg=(ROOT/'Config'/'DefaultEditor.ini').read_text()
        for folder in ('Traffic_Cone','Metal_Bollard'):
            self.assertNotIn('/Game/UnrealDrive_CitySample/Meshes/'+folder+'/',h+cfg)
        self.assertIn('Block(X,783,492,9,9,36);',h)
        self.assertIn('const V Foot(239.+I*67.,759,455.6);',h)
        for pattern,count,height in ((r'TrafficSection\(\w+,\w+,([\d.]+),([\d.]+),',6,45.),
                                     (r'Collar\(\w+,([\d.]+),([\d.]+),',6,71.8)):
            pieces=[(float(a),float(b)) for a,b in re.findall(pattern,h)]
            self.assertEqual(len(pieces),count)
            self.assertEqual(pieces[0][0],0.)
            self.assertEqual(pieces[-1][1],height)
            self.assertTrue(all(lo<hi for lo,hi in pieces))
            for a,b in zip(pieces,pieces[1:]):
                self.assertEqual(a[1],b[0])

    def test_platform_labels(self):
        self.assertIn('(S>0?11:12)-2*I+(I==0?1:0)',self.station)
        self.assertIn('const int N=I==0?12:11-2*I;',self.station)
        self.assertIn('TEXT("Gleis   %d   |   %d"),N,N+1',self.station)
        self.assertEqual([(k,k+1) for k in (12 if i==0 else 11-2*i for i in range(6))],
                         [(12,13),(9,10),(7,8),(5,6),(3,4),(1,2)])
        self.assertIn('TrackNo+(TrackNo>10)', self.station)
        self.assertNotIn('1 - 12',self.station)
        tracks=[start-2*i+(i==0) for i in range(5,-1,-1) for start in (11,12)]
        self.assertEqual(tracks,list(range(1,11))+[12,13])

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_station_roof_cut(self):
        # The roof and the Baldachin share a survey section. Only two old faces are replaced.
        region = (SRC / 'BernPreview.h').read_text().split('auto OldCeiling=', 1)[1].split('return true;', 1)[0]
        height, eps, left, right, back, front = map(float, re.search(
            r'Q.Z-([\d.]+)\)>([\d.]+).*?U<([\d.]+).*?U>([\d.]+).*?D< *(-[\d.]+).*?D> *(-[\d.]+)', region).groups())
        hits = []
        with REGION.open('rb') as stream:
            magic, count = struct.unpack('<4sI', stream.read(8))
            self.assertEqual(magic, b'SL01')
            for _ in range(count):
                ox, oy = struct.unpack('<ii', stream.read(8))
                for section in range(3):
                    nv, ni = struct.unpack('<II', stream.read(8))
                    if section != 1 or not (-113400 <= ox <= -63000 and -50400 <= oy <= 0):
                        stream.seek(nv*32 + ni*4, 1)
                        continue
                    inside = []
                    for x, y, z, *_ in struct.iter_unpack('<8f', stream.read(nv*32)):
                        x, y = x + ox + 92110, y + oy + 21346
                        u, v = .971014*x - .239022*y, .239022*x + .971014*y
                        inside.append(abs(z-height)<=eps and left<=u<=right and back<=v<=front)
                    for a,b,c in struct.iter_unpack('<III', stream.read(ni*4)):
                        if inside[a] and inside[b] and inside[c]:
                            hits.append((ox,oy))
        self.assertEqual(hits, [(-100800, -37800)] * 2)

    def test_vehicle_spawn_and_lanes(self):
        source = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        x,y,z = map(int, re.search(r'\{\{(-?\d+),(-?\d+),(\d+)\},[-.\d]+,TEXT\("Schanzenbrücke"\)', source).groups())
        u = .963460613*(x+115764) - .267850046*(y+21138)
        v = .267850046*(x+115764) + .963460613*(y+21138)
        self.assertTrue(3290+35<u<3588-35, (u,v))
        self.assertLess(abs(5294-(v+6500)*629/11700-z), 6)
        outside = source.split('auto Outside=[&](const V& Point)',1)[1].split('};',1)[0]
        gate = float(re.search(r'DistSquared2D\(Point,Local->GetActorLocation\(\)\)>FMath::Square\(([0-9.]+)',outside).group(1))
        self.assertIn('Camera->GetCameraRotation().Vector()', outside)
        hide = float(re.search(r'DistSquared2D\(P,Local->GetActorLocation\(\)\)<FMath::Square\(([0-9.]+)',source).group(1))
        self.assertLess(hide, gate)
        for end in (-17400,13400):
            for lane in (2299,2571,2929,3201):
                self.assertGreater(math.hypot(lane-u,end-v)-40,gate)
        profile = source.split('Profile[][2]=', 1)[1].split(';',1)[0]
        pairs = [tuple(map(int, row)) for row in re.findall(r'(-?\d+),(\d+)',profile)]
        self.assertIn((-6500,5294), pairs)
        self.assertIn((5200,4665), pairs)
        for (a,h),(b,k) in segments(pairs):
            self.assertGreater(b,a)
            self.assertLess(abs(k-h)/(b-a), .085)

    def test_articulated_route(self):
        survey = points('BernPreview.h', 'TramRoute')
        def direction(a,b):
            length = math.dist(a[:2], b[:2])
            return ((b[0]-a[0])/length, (b[1]-a[1])/length)
        legs = [direction(a,b) for a,b in segments(survey)]
        pos = [(-86663.30,-11770.21)]
        for i,(x,y,_) in enumerate(survey[:16]):
            a,b = legs[max(0,i-1)]
            c,d = legs[i]
            factor = 200/(1+a*c+b*d)
            pos.append((x-(b+d)*factor,y+(a+c)*factor))
        route = sum(math.dist(a,b) for a,b in segments(pos[:-1]))
        self.assertAlmostEqual(route,28185,delta=9)
        self.assertGreater(math.dist(*pos[-2:]), 3*538+269)
        for p,q,r in zip(pos,pos[1:],pos[2:]):
            a,b=direction(p,q)
            c,d=direction(q,r)
            # Opposite corners cannot intersect and the extended bellows cover the gap.
            gap=114*math.hypot(c-a,d-b)
            self.assertLess(gap,29)
            self.assertLess(30+gap,59)


class Reitschule(unittest.TestCase):
    """Check the real authored coordinates before starting the engine."""
    @classmethod
    def setUpClass(cls):
        cls.model=(SRC/'SLReitschule.inl').read_text()
        cls.game=(SRC/'SLField.cpp').read_text()
        cls.edge=list(map(int,re.search(r'EdgeZ\[\]=\{([^}]+)',cls.model).group(1).split(',')))
        cls.west,cls.east,cls.north=map(int,re.search(
            r'ReitWest=(-?\d+), ReitEast=(-?\d+), ReitNorth=(-?\d+)',cls.model).groups())
        cls.hall=tuple(map(float,re.search(r'HallOrigin\(\)\{return V\(([-\d]+),([-\d]+),',cls.model).groups()))
        cls.deg=math.atan2(-682,731)
        cls.street=points('SLReitschule.inl','Neubrueck')

    def local(self,x,y):
        u=x-self.hall[0]
        v=y-self.hall[1]
        c,s=math.cos(self.deg),math.sin(self.deg)
        return u*c+v*s,-u*s+v*c

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_all_north_vertices_match(self):
        heights=defaultdict(set)
        for cell in range(self.west//12600,1+self.east//12600):
            for tri in survey_section((cell*12600,-50400),0):
                for x,y,z in tri:
                    if abs(y+50400)<.01 and self.west<=x<=self.east:
                        heights[round(x)].add(z)
        self.assertEqual(len(self.edge),1+(self.east-self.west)//200)
        for i,z in enumerate(self.edge):
            x=self.west+200*i
            self.assertEqual(heights[x],{z},x)
        self.assertGreater(len(heights),100)

    def test_approach(self):
        a,b=points('BernPreview.h','Bollwerk')[-2:]
        self.assertEqual(b,self.street[-1])
        self.assertEqual(b[1],-50400)
        last=self.street[-2]
        self.assertLess(abs(math.atan2(b[0]-a[0],a[1]-b[1])-math.atan2(last[0]-b[0],b[1]-last[1])),.24)
        heights=list(map(float,re.search(r'LaneZ\[\]=\{([^}]+)',self.model).group(1).split(',')))
        self.assertEqual(len(heights),len(self.street))
        for i,(a,b) in enumerate(segments(self.street[:11])):
            self.assertLess(abs(heights[i+1]-heights[i])/math.dist(a,b),.06)
        # Both paths must have terrain on either side, even at a sharp bend.
        for name in ('Neubrueck','Schuetzenmatt','BollwerkNord'):
            for x,y,z in points('SLReitschule.inl',name):
                self.assertTrue(self.west+600<x<self.east-600 and self.north+600<y<=-50400,(name,x,y))
        for pos in ('Pos','At','Position'):
            self.assertIn(f'{pos}.Y<SLBernStreet::FBuilder::NorthLimit({pos}.X)',self.game)
        self.assertIn('Lane(NorthGrid::Neubrueck)',self.game)

    def test_gate_sightline_and_clearance(self):
        spawn=re.search(r'\{\{([-.\d]+),([-.\d]+),([-.\d]+)\},([-.\d]+),TEXT\("Reitschule"\)',self.game)
        x,y,z,yaw=map(float,spawn.groups())
        self.assertEqual(z,float(re.search(r'ReitGround=([\d.]+)',self.model).group(1)))
        u,v=self.local(x,y)
        gate,radius=map(float,re.search(r'Centre=([-\d.]+),Radius=([\d.]+)',self.model).groups())
        self.assertGreater(v,3300)
        self.assertLess(abs(u-gate),5)
        self.assertLess(abs(math.degrees(self.deg)-90-yaw),1)
        self.assertGreater(radius,150)
        self.assertIn('Arch(Centre,2110,350,Radius',self.model)
        # Centreline continues through the closed rear court to the theatre entrance.
        for x0,y0,_ in points('SLReitschule.inl','ReitTrees'):
            a,b=self.local(x0,y0)
            if -3400<b<v+100:
                self.assertGreater(abs(a-u),120)
        for a,b,c,d,e,f in re.findall(r'Box\((?:Stone|Slate),([-\d.]+),([-\d.]+),([-\d.]+),([-\d.]+),([-\d.]+),([-\d.]+)\)',self.model.split('void ReitCourt()')[1]):
            a,b,c,d,e,f=map(float,(a,b,c,d,e,f))
            self.assertFalse(a-55<u<b+55 and c<v and d>-3400 and e<200 and f>0)
        self.assertNotIn('TEXT("Z+F1")',self.game)

    def test_hall_and_railway(self):
        w,h,r=map(float,re.search(r'Half=([\d.]+),End=([\d.]+),Door=([\d.]+)',self.model).groups())
        self.assertEqual((2*w,2*h),(2850,5000))
        self.assertGreater(2*r,270)
        self.assertIn('V(0,2580,1800)',self.model)
        self.assertIn('Arch(0,2538,494,Door,162,38,730)',self.model)
        # The near girder must fall beyond both projecting tower caps.
        a,b=map(float,re.search(r'Base\(([-\d]+),([-\d]+),ReitGround\)',self.model).groups())
        c,s=math.cos(self.deg),math.sin(self.deg)
        for u in (-1509.,1509.):
            dx=self.hall[0]+c*u-s*2630-a
            dy=self.hall[1]+s*u+c*2630-b
            self.assertLess((916*dx+402*dy)/math.hypot(916,402),-985)
        self.assertIn('Box(Slate,L,R,-980,980,476,612)',self.model)
        self.assertIn('A-235,A+235,-895,895',self.model)
        bridge=self.model.split('void SchuetzenViadukt()')[1]
        piers=list(map(float,re.search(r'for\(double A:\{([^}]+)',bridge).group(1).split(',')))
        # Test the oriented pier rectangles, not just their centres.
        for road,half in (('Schuetzenmatt',355),('Neubrueck',390),('BollwerkNord',392)):
            for x,y,_ in samples(points('SLReitschule.inl',road),35):
                along=(402*(x-a)-916*(y-b))/math.hypot(402,916)
                side=(916*(x-a)+402*(y-b))/math.hypot(402,916)
                distance=min(math.hypot(max(0.,abs(along-p)-235),max(0.,abs(side)-895)) for p in piers)
                self.assertGreater(distance,half+25,(road,x,y,distance))
        x,y=map(float,re.search(r'Bowl\(([-\d]+),([-\d]+),0',self.model).groups())
        dx=self.hall[0]+c*x-s*y-a
        dy=self.hall[1]+s*x+c*y-b
        along=(402*dx-916*dy)/math.hypot(402,916)
        self.assertGreater(min(abs(along-p)-235 for p in piers),717*1.092)

    def test_town_life(self):
        c=(SRC/'SLTownLife.inl').read_text()
        self.assertIn('Capacity=12',c)
        for job in ['SL.BoxOffice','SL.GigGuest']:
            self.assertIn('TEXT("'+job+'")',c)
        self.assertIn('GetNetMode()==NM_Standalone',c)
        self.assertIn('LineTraceTestByChannel',c)
        self.assertNotIn('LoadObject<',c)
        entries=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        outfits=set(re.findall(r'MHI_g\w+',c))
        self.assertEqual(len(outfits),3)
        for name in outfits:
            self.assertIn('+Map=/MetaHumanCrowdContent/Instances/'+name,entries)
        route=next(s for s in c.splitlines() if 'SL.TableService' in s)
        ends=[tuple(map(float,p)) for p in re.findall(r'Hall\((-?\d+)\+Court,(-?\d+)\)',route)]
        self.assertEqual(len(ends),2)
        for x,y in samples(ends,5):
            self.assertGreater(x-38-(-2343),35)
            self.assertGreater(-1688-x-38,35)
        self.assertGreater(math.dist(ends[0],ends[1]),1400)

    def test_residents_recover_from_streaming_delays(self):
        town=(SRC/'SLTownLife.inl').read_text()
        city=(SRC/'SLField.cpp').read_text()
        self.assertIn('OutfitDeadline=W->GetTimeSeconds()+4.',town)
        self.assertIn('Now<OutfitDeadline',town)
        self.assertIn('Now<S.RetryAt',town)
        self.assertIn('S.Attempts=0; S.RetryAt=Now+15.',town)
        self.assertIn('S.Body=Mesh; S.Attempts=0;',town)
        self.assertIn('if(LoadAge<ProbeAt) return;',city)
        self.assertIn('const double LoadAge=W->GetTimeSeconds()-Start;',city)
        self.assertIn('W->GetTimeSeconds()-Epoch-WalkClock.Paused',city)
        queue=city.split('struct FStreetQueue',1)[1].split('CrowdClips->QueueGestures();',1)[0]
        self.assertIn('Batch->Next>=49',queue)
        self.assertIn('SetTimer(Batch->Handle,FTimerDelegate::CreateWeakLambda(Field,',queue)
        self.assertIn('FTimerHandle Finished=Batch->Handle',queue)
        self.assertIn('ClearTimer(Finished)',queue)
        self.assertIn('FTimerManagerTimerParameters{true,true,.12f}',queue)
        self.assertIn('Batch->Kind.Get()',queue)
        self.assertIn('Batch->Looks[Style].Get()',queue)
        self.assertNotIn('if (Age>15.) Holder->Destroy();',city)
        release=town.split('const FLayer& Layer=Layers[I];',1)[1].split('Layers.RemoveAtSwap(I);',1)[0]
        self.assertIn('Layer.Mesh.IsValid()',release)
        self.assertLess(release.index('Layer.Subject.Get()'),release.index('Layer.Mesh.Get()'))
        self.assertIn('Tags.Remove(FTownClock::Tag())',release)

    def test_bays_clear_of_test_walk(self):
        ride=(SRC/'SLRide.inl').read_text()
        bays=ride.split('const FBay Bays[]={')[1].split('};')[0]
        cells=[tuple(map(float,v)) for v in re.findall(r'\{\{(-?\d+),(-?\d+),\d+\}',bays)]
        self.assertEqual(len(cells),4)
        crew=(SRC/'SLTownLife.inl').read_text()
        keepers=set(re.findall(r'TEXT\("(SL\.\w+)"\)',bays))
        self.assertEqual(len(keepers),4)
        for job in keepers:
            self.assertIn('TEXT("'+job+'")',crew)
        for x,y in cells[:3]:
            u,v=self.local(x,y)
            self.assertGreater(math.hypot(u+3748,v-5853),1060)
        path=[p[:2] for p in points('SLWalkGuide.inl','ReitPath')]
        self.assertGreater(len(path),15)
        for spot in cells:
            self.assertGreater(min(math.dist(spot,p) for p in samples(path,10)),320)
        self.assertIn('SweepSingleByChannel',ride)
        self.assertIn('SLRegion::Aare::Surface',ride)
        self.assertIn('P->EnableInput(PC)',ride)
        self.assertIn('P->SetActorEnableCollision(true)',ride)
        self.assertIn('S.Active!=INDEX_NONE',ride)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for path in re.findall(r'TEXT\("(/Game/[^.]+)\.',bays):
            self.assertIn('+Map='+path,cfg)

    def test_expanded_surfaces_and_placements(self):
        import ast
        art=(ROOT/'Content/Python/sl_art.py').read_text()
        shader=next(n for n in ast.parse(art).body if isinstance(n,ast.FunctionDef) and n.name=='shader')
        env={}
        exec(compile(ast.Module(body=[shader],type_ignores=[]),'sl_art.py','exec'),env)
        cfg=(ROOT/'Config/DefaultEditor.ini').read_text().splitlines()
        for name,family in [('Gaskessel','gasbell'),('Aare','aare'),('Vorplatz','forecourt'),('Hallenboden','hallfloor')]:
            suffix='_V5' if family=='aare' else '_V3' if family=='gasbell' else '_V4'
            self.assertEqual(cfg.count('+Map=/Game/Seekerland/Materials/M_Bern'+name+suffix),1)
            text=env['shader'](False,family)
            self.assertEqual(text.count('{'),text.count('}'))
            for value in ('StoneNormal','StoneRough','StoneAO','return '):
                self.assertIn(value,text)
            if family=='forecourt':
                for term in ['slRepair','slTar','slPond','slFines','slRandom']:
                    self.assertIn(term,text)
            if family=='aare':
                self.assertIn('FlowTime',text)
                self.assertIn('slBank',text)
                self.assertIn('slEddy',text)
                self.assertIn('slCrossing',text)
                self.assertIn('RiverPosition.xy',text)
                self.assertIn('slTail',text)
            if family=='hallfloor':
                self.assertIn('slSkirt',text)
        self.assertNotIn('Box(GraniteBase,X-34,X+34,-3460',self.model)
        self.assertIn('Lens->PostProcessSettings=Player->View->PostProcessSettings',
                      (SRC/'SLReitRoute.inl').read_text())
        for filename in ('SLQuartiere.inl','SLReitProps.inl'):
            code=(SRC/filename).read_text()
            for path in re.findall(r'TEXT\("(/Game/[^".]+)',code):
                if not path.startswith('/Game/Seekerland/CityProps/'):
                    self.assertIn('+Map='+path,cfg)
        self.assertIn('ReitSoundcheck();',self.model)
        self.assertIn('ReitFrontDetails();',self.model)
        details=self.model.split('void ReitFrontDetails()',1)[1].split('void ReitHall()',1)[0]
        self.assertNotIn('Block(',details)
        self.assertNotIn('Box(Stone,',details)
        self.assertNotIn('Box(Slate,',details)
        self.assertIn('ReitMarquee();',self.model)

    def test_local_art_and_cook(self):
        config=(ROOT/'Config'/'DefaultEditor.ini').read_text().splitlines()
        paths=re.findall(r'TEXT\("(/Game/[^."]+)\.([^"]+)"\)',self.model)
        self.assertEqual(len(set(paths)),29)
        for path,name in paths:
            self.assertEqual(path.rsplit('/',1)[1],name)
            self.assertEqual(config.count('+Map='+path),1,path)
            if (ROOT/'Content'/path.split('/')[2]).is_dir():
                self.assertTrue((ROOT/'Content'/(path[6:]+'.uasset')).is_file(),path)
        for name in ('ReitHall','ReitRanges','ReitCourt','ReitGrove','Schuetzenmatte','SchuetzenViadukt'):
            self.assertEqual((SRC/'SLBernStreet.h').read_text().count('.'+name+'();'),1)
        self.assertNotIn('LoadObject<UStaticMesh>',self.model)
        self.assertIn('RequestAsyncLoad(Path',self.model)


class BernInteriorFinish(unittest.TestCase):
    def test_fab_props_fall_back_before_creating_instance_batch(self):
        code=(SRC/'SLReitProps.inl').read_text().split('auto Attach=',1)[1].split('if(Path.ResolveObject())',1)[0]
        self.assertLess(code.index('GetUsageByFlag(MATUSAGE_InstancedStaticMeshes)'),
                        code.index('CanBatch?NewObject<UInstancedStaticMeshComponent>'))
        self.assertIn('!Slot.MaterialInterface',code)
        self.assertIn('CanBatch=false;',code)
        self.assertIn('Batch->AddInstance(Relative)',code)
        self.assertIn('Part->SetRelativeTransform(Relative)',code)
        self.assertIn('Part->SetCullDistance(7900.f)',code)
        self.assertIn('Part->SetCollisionEnabled(ECollisionEnabled::NoCollision)',code)
        self.assertNotIn('CheckMaterialUsage(',code)

    def test_reception_finish_keeps_the_entrance_clear(self):
        hotel=(SRC/'SLQuartiere.inl').read_text().split('void SchweizerhofLounge()',1)[1]
        floor=hotel.split('Box(HonedLimestone,1731',1)[1].split('for(double X:{2250.,2654.})',1)[0]
        for primitive in ('Box(Stone,','Box(Slate,','Block(','NewObject<'):
            self.assertNotIn(primitive,floor)
        dims=re.search(r'Box\(Recess,(\d+),(\d+),(-\d+),(-\d+),4103.9,4104.04\)',floor)
        x0,x1,y0,y1=map(int,dims.groups())
        self.assertEqual((x1-x0,y1-y0),(12*56,12*56))
        self.assertGreaterEqual(y0,-1149)
        self.assertLessEqual(y1,-446)
        self.assertIn('Box(Stone,2140,2764,-1270,-1160,4103,4205)',hotel)
        self.assertIn('Box(Stone,2296,2608,-455,-432,4414,4520)',hotel)


class ReitDevelopmentWalk(unittest.TestCase):

    def test_bakery_and_skate_clearance(self):
        facade=(SRC/'SLBernStreet.h').read_text().split('void Concourse(){')[1]
        retail=facade.split('if(K==6){')[1].split('if(K==3 || K==4)')[0]
        geometry=re.findall(r'Block\(([\dX.,]+)\);',retail)
        self.assertEqual(len(geometry),2)
        boxes=[]
        for spec in geometry:
            places=(-356,356) if spec.startswith('X') else (0,)
            for u in places:
                boxes.append(tuple(map(float,spec.replace('X',str(u)).split(','))))
        for point in samples([(0,520),(0,236),(390,236),(-390,236)],5):
            for x,y,z,w,d,h in boxes:
                dist=math.hypot(max(0,abs(x-point[0])-w),max(0,abs(y-point[1])-d))
                self.assertGreater(dist,45)
        code=(SRC/'SLReitschule.inl').read_text()
        x,y,_,half,depth,_=map(float,re.search(r'Block\((-3648,[-\d.,]+)\)',code).group(1).split(','))
        self.assertLess(y+depth+2*44,5853-643*1.092)
        self.assertGreater(y-depth-2*44,3226)
        self.assertLess(x+half+2*44,-2380)
        # Mixer must not obstruct the centre lane or the two active jobs.
        u,d,_,a,b,_=map(float,re.search(r'Block\((-320,[-\d.,]+)\)',code).group(1).split(','))
        self.assertLess(u+a+40,-145)
        self.assertGreater(u-a-44,-550)
        self.assertGreater(308-d-b,33)

    def test_stopped_traffic_and_vehicle_access(self):
        field=(SRC/'SLField.cpp').read_text()
        facade=(SRC/'SLBernStreet.h').read_text()
        ride=(SRC/'SLRide.inl').read_text()
        self.assertNotIn('Block(X,0,Z+159,255,114,147)',facade)
        self.assertIn('ParkedAhead(W,Nose',facade)
        self.assertIn('ParkedAhead(W,P,',field)
        self.assertIn('Ride::ModelPath(Number-Moving)',field)
        self.assertIn('Driven.Half+FVector(3.)',ride)
        nearest=ride.split('int Nearest(')[1].split('const FVector Local=')[0]
        self.assertLess(nearest.index('!Clear(W,Car,Point'),nearest.index('Q.AddIgnoredActor(P)'))
        self.assertLess(nearest.index('Driven.Half.Size2D()'),nearest.index('Car.Ready=true'))
        for job in ('SL.Bakery','SL.PitLookout','SL.MenuReader','SL.FoyerGuest','SL.MixEngineer'):
            self.assertIn(job,(SRC/'SLTownLife.inl').read_text())

    def test_fab_sources_and_opacity(self):
        import ast,hashlib,zipfile
        src=SRC.parents[1]/'Content/Python/sl_import_city_props.py'
        script=src.read_text()
        env={}
        func=next(n for n in ast.parse(script).body if isinstance(n,ast.FunctionDef) and n.name=='extra_packs')
        exec(compile(ast.Module(body=[func],type_ignores=[]),str(src),'exec'),env)
        packs=list(env['extra_packs']())
        self.assertEqual(len(packs),4)
        props=(SRC/'SLReitProps.inl').read_text()
        sources=set()
        for filename,key,models in packs:
            archive=Path.home()/'Downloads'/filename
            local=archive.is_file() and not archive.is_symlink() and hashlib.sha256(archive.read_bytes()).hexdigest()==key
            for model,entries in models.items():
                if model.startswith('Paint_Site_'):
                    targets=''.join((SRC/n).read_text() for n in ('SLProgr.inl','SLWallAge.inl','BernPreview.h'))
                    self.assertIn('TEXT("'+model[11:]+'")',targets)
                elif model.startswith('Paint_'):
                    self.assertIn('TEXT("'+model[6:]+'")',props)
                else:
                    self.assertIn('/CityProps/SM_'+model+'"',props)
                for name,item,channel in entries:
                    self.assertRegex(name,r'^[A-Za-z0-9_]+$')
                    self.assertNotIn(name,sources)
                    sources.add(name)
            if local:
                with zipfile.ZipFile(archive) as z:
                    for model,entries in models.items():
                        for name,item,channel in entries:
                            self.assertGreater(z.getinfo(item).file_size,20)
                            if model.startswith("Paint_") and channel=="BASE_COLOR":
                                self.assertEqual(z.read(item)[25],6)  # RGBA
        self.assertEqual(len(sources),80)
        self.assertIn('flip_green_channel=True',script)
        self.assertIn('u.MaterialProperty.MP_OPACITY',script)

    def test_viewfinder_clear_of_nearby_spawn(self):
        field=(SRC/'SLField.cpp').read_text()
        code=(SRC/'SLReitRoute.inl').read_text()
        stops=field.split('static const FStop Stops[]={')[1].split('};',1)[0]
        starts=re.findall(r'\{\{([-\d.,]+)\}',stops)
        views=code.split('FFrame Views[]={')[1].split('};',1)[0]
        positions=re.findall(r'TEXT\("(\w+)"\),\{([-\d.,]+)\},\{[-\d.,]+\},\d+.f,(\d+)',views)
        seen=set()
        for label,eye,stop in positions:
            if label not in {'KaWeDe','UniWest','Muristalden','FranzoesischeKirche','Cafe','Blumen','Backstube',
                             'Thunstrasse5','Ryfflihof','SuederGiebel','GurtenbahnRampe'}:continue
            pos=[float(n) for n in starts[int(stop)].split(',')]
            camera=[float(n) for n in eye.split(',')]
            self.assertGreater(math.dist(pos[:2],camera[:2]),95,label)
            seen.add(label)
        self.assertEqual(len(seen),11)


    def test_real_walk_and_photo_catalogue(self):
        code=(SRC/'SLReitRoute.inl').read_text()
        walk=code.split('void Drive(',1)[1].split('bool Tick(',1)[0]
        self.assertIn('const auto& Route=ReitPath;',walk)
        self.assertIn('FVector2D(Route[Waypoint])-Here',walk)
        points2d=[p[:2] for p in points('SLWalkGuide.inl','ReitPath')]
        self.assertEqual(len(points2d),22)
        self.assertTrue(any(abs(x+85800)<300 and abs(y+27000)<300 for x,y in points2d))
        self.assertTrue(any(y==-50400 for _,y in points2d))
        field=(SRC/'SLField.cpp').read_text()
        stops=field.split('static const FStop Stops[]={')[1].split('};',1)[0]
        entries=re.findall(r'\{\{([-\d.]+),([-\d.]+),[-\d.]+\},[-\d.]+,TEXT\("([^"]+)"\)',stops)
        station=next((float(x),float(y)) for x,y,name in entries if name=='Bahnhofplatz')
        forecourt=next((float(x),float(y)) for x,y,name in entries if name=='Reitschule')
        self.assertEqual(points2d[-1],forecourt)
        length=sum(math.dist(a,b) for a,b in segments([station]+points2d))
        self.assertGreater(length,51000)
        self.assertLess(length,58000)
        self.assertIn('P->AddMovementInput(',walk)
        for forbidden in ('Visit(', 'TeleportTo(', 'SetActorLocation', 'SetCollisionEnabled(', 'MOVE_Flying'):
            self.assertNotIn(forbidden,walk)
        self.assertIn('unexpected-position',walk)
        self.assertIn('World->GetNetMode()==NM_Standalone',field)
        self.assertIn('FScreenshotRequest::RequestScreenshot(Shot,false,false,false,FIntRect(),true)',code)
        self.assertIn('FileSize(*Shot)>0',code)
        views=code.split('FFrame Views[]={')[1].split('};',1)[0]
        self.assertEqual(re.findall(r'TEXT\("(\w+)"\)',views),['Vorplatz','Innenhof','GrosseHalle','Skatepark',
                         'Schweizerhof','Hotelhalle','Landoltstrasse24','Sulgenau','Baerengraben','Baerenlift','Aare',
                         'Dampfzentrale','Welle','KanteD','FranzoesischeKirche','UniWest','Muristalden','KaWeDe','Cafe','Blumen','Backstube',
                         'ProgrHof','Nydeggkirche','Monbijou22','Lichtspiel','Brunnhof','BoulderBad','Hallenfenster','SchulhausKirchenfeld','VillaStucki','VillaGarten','Gaskessel','GasKasse','GasSkate',
                         'Petruskirche','Brunnadern',
                         'Tierparkhaus',
                         'GelateriaAussen','GelateriaTheke','Wildhain',
                         'Ryfflihof',
                         'SuederGiebel','SuederGaststube',
                         'GurtenbahnRampe','GurtenbahnVorhalle',
                         'Thunstrasse5',
                         'Altenbergsteg','EichholzEmpfang','EichholzBistro','WabernGiebel',
                         'WabernTreppe','WabernPerron','KocherparkLaube','HeitereFahne',
                         'WildhainNord',
                         'GrandPalais','GrandPalaisInnen','Kocherbrunnen','KocherGabel',
                         'WildhainBogen','WildhainHof',
                         'Bahnhoefli','Gaststube',
                         'Kunstmuseum','Ostrampe','Museumskasse',
                         'Generationenhaus','Spitalhof',
                         'Laeuferbrunnen','CasaNovo',
                         'Eigerpark','PostEigerplatz',
                         'Turnhalle','Wintergarten',
                         'Dreifaltigkeit','Rosette','Seitengang',
                         'Blumenkaffee','WandererInnen','WandererZeile',
                         'Bellevue','Empfang','Lichtdecke',
                         'Kaffeehalle',
                         'Zaehringer',
                         'Bundesarchiv','Archivportal',
                         'Kloesterli','Weincafe',
                         'Landolthof','Garagen',
                         'Schifflaube','Tychufer',
                         'KraftwerkMatte','Winden','Turbinenraum','Zahnklinik','Westtreppe',
                         'Matteschulen','MatteKlein',
                         'Spitalgasse34','LadenSpitalgasse',
                         'Falkenplatz','Falkenburg','UniKiosk','UniBus',
                         'Mattesport','HalleMatte','Brunngasse','Brunnlaube',
                         'Gymnasium',
                         'KinoRex','RexVorhalle','RexEmpore',
                         'Buchhandlung','Lesetisch',
                         'DampfNord','MarziliUfer','Werkhalle','PeleMele','LandhausBar',
                         'Schanzentreppe','Obergericht',
                         'Sulgenbach','Pausenplatz',
                         'Waldbrunnen','Eigerstrasse','Titanic',
                         'Werdt','WerdtPortal','Kornplatz','Kornforum','Vinoteca','AarbergerLaube',
                         'Aarbergerhof','Matteladen','Gerberngasse','Kirchplatz','Kirchlaube','TramMuseum','TramRemise',
                         'SulgenauFront','SulgenauAusgang','SulgenauEinstieg','WildhainGiebel',
                         'MatteOben','MattePodest','MatteUnten','KramWest','KramOst','KramVitrine',
                         'GerechtigkeitWest','GerechtigkeitOst','GerechtigkeitVitrine',
                         'WelleOben34','WelleTreppe34','WellePerron34','ReitStart','ReitBollwerk',
                         'HallenAbzweig','TunnelPortal','TunnelMitte','TunnelTreppe34','PerronMitte34',
                         'WelleKehre34','SulgenauBlumentuer','WanderBuskante','WandererEingang','WandererTheke',
                         'Neuengang','NeuengasseStufen','WerdtNord','Glashof',
                         'WalderRampe','WalderTheke','WerdtUhren','Panetteria','Stadtmodell',
                         'Jugendherberge','Weihergasse','Florabrunnen','FloraTor',
                         'Parkbrunnen','Grillplatz','Nationalbibliothek','Velodach',
                         'Perron910','Perron1213','Perron56','Perron78','Seilerbrunnen','Schuetzenbrunnen'])
        for label,idx in re.findall(r'TEXT\("(\w+)"\).*?\.f,(\d+)\}',views):
            shown={'Hotelhalle':'Schweizerhof','Landoltstrasse24':'Landoltstrasse 24',
                'Aare':'Bärenpark','Baerenlift':'Bärenpark','Baerengraben':'Bärengraben',
                'Welle':'Welle Bern','KanteD':'Tramperron','FranzoesischeKirche':'Französische Kirche',
                'KaWeDe':'Ka-We-De','UniWest':'Uni Länggasse','Cafe':'Sulgenau',
                'Blumen':'Sulgenau','Backstube':'Bahnhofhalle',
                'ProgrHof':'PROGR','Monbijou22':'Monbijoustrasse 22','Hallenfenster':'BoulderBad','SchulhausKirchenfeld':'Schulhaus Kirchenfeld','VillaStucki':'Villa Stucki','VillaGarten':'Villa Stucki','GasKasse':'Gaskessel','GasSkate':'Gaskessel',
                'Brunnadern':'Petruskirche',
                'Tierparkhaus':'Restaurant Dählhölzli',
                'GelateriaAussen':'Gelateria Marzili','GelateriaTheke':'Gelateria Marzili','Wildhain':'Wildhainweg 3',
                'SuederGiebel':'Restaurant Süder','SuederGaststube':'Restaurant Süder',
                'GurtenbahnRampe':'Gurtenbahn','GurtenbahnVorhalle':'Gurtenbahn',
                'Thunstrasse5':'Restaurant Kirchenfeld',
                'EichholzEmpfang':'Camping Eichholz','EichholzBistro':'Camping Eichholz','WabernGiebel':'Wabern BLS',
                'WabernTreppe':'Wabern BLS','WabernPerron':'Wabern BLS','KocherparkLaube':'Kocherpark','HeitereFahne':'Heitere Fahne',
                'WildhainNord':'Wildhainweg 21',
                'GrandPalais':'Grand Palais','GrandPalaisInnen':'Grand Palais','KocherGabel':'Kocherbrunnen',
                'WildhainBogen':'Wildhainweg 7','WildhainHof':'Wildhainweg 7',
                'Gaststube':'Bahnhoefli',
                'Ostrampe':'Kunstmuseum','Museumskasse':'Kunstmuseum',
                'Spitalhof':'Generationenhaus',
                'CasaNovo':'Laeuferbrunnen',
                'Eigerpark':'Eigerpärkli','PostEigerplatz':'Eigerpärkli',
                'Turnhalle':'PROGR','Wintergarten':'PROGR',
                'Dreifaltigkeit':'Dreifaltigkeitskirche','Rosette':'Dreifaltigkeitskirche','Seitengang':'Dreifaltigkeitskirche',
                'Blumenkaffee':'Blumenkaffee Wanderer','WandererInnen':'Blumenkaffee Wanderer','WandererZeile':'Blumenkaffee Wanderer',
                'Bellevue':'Bellevue Palace','Empfang':'Bellevue Palace','Lichtdecke':'Bellevue Palace',
                'Zaehringer':'Zum Zähringer',
                'Archivportal':'Bundesarchiv',
                'Kloesterli':'Klösterli','Weincafe':'Klösterli',
                'Garagen':'Landolthof',
                'Tychufer':'Schifflaube',
                'KraftwerkMatte':'Kraftwerk Matte','Winden':'Kraftwerk Matte','Turbinenraum':'Kraftwerk Matte','Westtreppe':'Zahnklinik',
                'MatteKlein':'Matteschulen',
                'Spitalgasse34':'Spitalgasse 34','LadenSpitalgasse':'Spitalgasse 34',
                'Falkenburg':'Falkenplatz','UniKiosk':'Falkenplatz','UniBus':'Falkenplatz',
                'HalleMatte':'Mattesport','Brunnlaube':'Brunngasse',
                'KinoRex':'Kino Rex','RexVorhalle':'Kino Rex','RexEmpore':'Kino Rex',
                'Lesetisch':'Buchhandlung',
                'DampfNord':'Dampf Nord','MarziliUfer':'Dampf Nord','Werkhalle':'Dampf Nord','PeleMele':'Pêle-Mêle','LandhausBar':'Pêle-Mêle',
                'Obergericht':'Schanzentreppe',
                'Sulgenbach':'Schulhaus Sulgenbach','Pausenplatz':'Schulhaus Sulgenbach',
                'Titanic':'Eigerstrasse',
                'Werdt':'Von-Werdt-Passage','WerdtPortal':'Von-Werdt-Passage',
                'Kornplatz':'Kornhaus Foyer','Kornforum':'Kornhaus Foyer','Vinoteca':'Kornhaus Foyer',
                'AarbergerLaube':'Café Aarbergerhof','Aarbergerhof':'Café Aarbergerhof',
                'Matteladen':'Matte-Lade','Gerberngasse':'Matte-Lade',
                'Kirchplatz':'Kirchplatz Wabern','Kirchlaube':'Kirchplatz Wabern',
                'TramMuseum':'Tramremise Weissenbühl','TramRemise':'Tramremise Weissenbühl',
                'SulgenauFront':'Sulgenau','SulgenauAusgang':'Sulgenau','SulgenauEinstieg':'Sulgenau',
                'WildhainGiebel':'Wildhainweg 3','ReitStart':'Bahnhofplatz','ReitBollwerk':'Reitschule',
                'HallenAbzweig':'Bahnhofhalle','PerronMitte34':'Perron 3/4','WelleKehre34':'Welle Bern',
                'SulgenauBlumentuer':'Sulgenau','WanderBuskante':'Wander',
                **dict.fromkeys(('TunnelPortal','TunnelMitte','TunnelTreppe34'),'Hauptunterführung'),
                **dict.fromkeys(('WandererEingang','WandererTheke'),'Blumenkaffee Wanderer'),
                **dict.fromkeys(('Neuengang','NeuengasseStufen'),'Bahnhofhalle'),
                **dict.fromkeys(('WerdtNord','Glashof'),'Von-Werdt-Passage'),
                **dict.fromkeys(('WalderRampe','WalderTheke'),'Chocolaterie Walder'),
                **dict.fromkeys(('WerdtUhren','Panetteria'),'Spitalgasse · Backwaren'),
                'Stadtmodell':'Kornhaus · Stadtmodell','Perron56':'Perron 5/6','Perron78':'Perron 7/8',
                'Jugendherberge':'Jugendherberge · Terrasse','Weihergasse':'Weihergasse · Hof',
                'Florabrunnen':'Florapark · Florabrunnen','FloraTor':'Florapark · Gittertor',
                'Parkbrunnen':'Monbijoupark · Brunnen','Grillplatz':'Monbijoupark · Grillplatz',
                'Velodach':'Velodach Hallwyl',
                'Perron910':'Perron 9/10','Perron1213':'Perron 12/13',
                'Seilerbrunnen':'Anna-Seiler-Brunnen','Schuetzenbrunnen':'Schützenbrunnen',
                **dict.fromkeys(('MatteOben','MattePodest','MatteUnten'),'Mattentreppe'),
                **dict.fromkeys(('KramWest','KramOst','KramVitrine'),'Kramgasse'),
                **dict.fromkeys(('GerechtigkeitWest','GerechtigkeitOst','GerechtigkeitVitrine'),'Gerechtigkeitsgasse'),
                **dict.fromkeys(('WelleOben34','WelleTreppe34','WellePerron34'),'Welle Bern')}.get(label,label)
            self.assertEqual(entries[int(idx)][2],shown)
        self.assertIn('FPlatformTime::Seconds()',walk)
        self.assertIn('SL_WALK_TIME',code)
        resume=code.split('if(Step==EStep::Done){',1)[1].split('return true;',1)[0]
        for token in ['EKeys::Z','EKeys::BackSpace','SLMounted','SLReitTest','*this=FReitWalk()']:
            self.assertIn(token,resume)
        self.assertIn('PC->SetViewTarget(P)',code)


if __name__ == '__main__':
    unittest.main(verbosity=2)
