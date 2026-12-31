"""Build in a new UE 5.9 editor level. UV0 units are metres. Caller saves the map."""
import unreal as u

ROOT = "/Game/Seekerland/Materials"
M = u.MaterialEditingLibrary
A = u.EditorAssetLibrary
T = u.CustomMaterialOutputType
P = u.MaterialProperty


def shader(paving, family="stone"):
    if family in ("tram", "tramcoat"):
        # Local, metre-scaled UVs on the vehicle. The clear outer layer is
        # dielectric, not red chrome. Light direction and Fresnel come from UE.
        finish = """
float trWet = saturate(RainAmount);
float trPx = max(length(ddx(StoneUV)),length(ddy(StoneUV)));
float trDetail = 1.-smoothstep(.0018,.012,trPx);
float2 trCell = float2(dot(StoneUV,float2(287.,173.)),dot(StoneUV,float2(-163.,311.)));
float2 trPeel = sin(trCell + .57*sin(trCell.yx*.71));
float trBreakup = trPeel.x*trPeel.y*trDetail;
float trHaze = saturate(.38+.19*trBreakup-.23*trWet);
StoneNormal = normalize(float3(.006*trPeel*trDetail,1.));
StoneAO = 1.;
"""
        if family == "tramcoat":
            finish += """
StoneRough = .343+.058*trHaze;
Lacquer = .915-.082*trHaze;
LacquerRough = .132+.092*trHaze-.032*trWet+.036*(1.-trDetail);
"""
        else:
            finish += """
StoneRough = .207+.097*trHaze-.031*trWet+.042*(1.-trDetail);
"""
        return finish + """
return float3(.564,.013,.019)*(.993+.012*trBreakup-.018*trWet);
"""
    if family == "basin":
        # Calm, shallow water in small stone basins; no river transport.
        # Each drop lives inside its cell and dies before crossing a boundary.
        return """
float2 q = StoneUV;
float footprint = max(length(ddx(q)), length(ddy(q)));
float timeSec = FlowTime;
float wet = saturate(RainAmount);
float2 waveA = float2(.8,.6);
float2 waveB = float2(-.471,.882);
float a = dot(q,waveA)*6.4 + .88*timeSec + .48*sin(q.y*3.3+.4*timeSec);
float b = dot(q,waveB)*11.1 - 1.33*timeSec + .3*cos(q.x*4.2);
float2 n = .025*waveA*cos(a) + .019*waveB*sin(b);
float rippleDetail = 1.-smoothstep(.016,.061,footprint);
// Short wind waves cross the reflection of the canopy even between showers.
float2 crossWind = float2(-.64,.768);
float breeze = dot(q,crossWind)*31. + 2.81*timeSec + .82*sin(b);
n += rippleDetail*(.031*crossWind*sin(breeze)+.018*waveA*cos(3.9*a+.61*b));
float glint = 0.;
[unroll]
for(int j=0;j<2;++j){
    float2 st = q*(j==0?1.45:2.17)+float2(83.63,35.11)*j;
    float2 ix = floor(st);
    float3 id = frac(float3(ix.xyx)*float3(.1031,.1030,.0973));
    id += dot(id,id.yzx+33.33);
    float3 seed = frac((id.xxy+id.yzz)*id.zyx);
    float age = frac(timeSec*(.87+.47*seed.x)+seed.z);
    float2 localHit = frac(st)-.5-(seed.xy-.5)*.27;
    float d = length(localHit);
    float w = d-.32*age;
    float life = smoothstep(.0,.085,age)*(1.-smoothstep(.36,.99,age));
    float amp = (1.-smoothstep(.019,.068,abs(w)))*life*rippleDetail*wet;
    amp *= (1.-smoothstep(.32,.36,d))*smoothstep(seed.z-.22,seed.z+.22,wet);
    n += .092*amp*sin(121.*w)*localHit/max(.001,d);
    glint += amp*(1.-smoothstep(.0,.023,abs(w)));
}
float3 normalW = normalize(float3(n,1.));
float rim = 1.-saturate(Gaze.z);
float fresnel = .024+.72*rim*rim*rim*rim;
float silt = .5+.25*sin(dot(q,float2(1.03,1.4))+.35*sin(2.1*q.x))+.25*cos(q.y*3.7-.5*q.x);
float caustic = pow(saturate(.50+.25*cos(a+b*.45)+.25*sin(b-a*.71)),7.);
float3 bed = lerp(float3(.019,.041,.042),float3(.057,.091,.078),silt);
bed *= .94+.17*caustic*rippleDetail;
StoneNormal = normalW;
StoneAO = .954;
StoneRough = clamp(.112 + .074*wet + .055*glint + .03*silt,.09,.32);
return lerp(bed,float3(.093,.156,.184),fresnel)+.022*glint;
"""
    if family == "interior":
        # One draw section per existing glazing family. Project each surveyed
        # opening into a shallow shop or a deeper room without tracing the world.
        return """
float2 pn = saturate(PaneUV);
float scalePx = max(length(ddx(StoneUV)),length(ddy(StoneUV)));
float nearDetail = 1.-smoothstep(.016,.078,scalePx);
float litOpening = smoothstep(.17,.43,min(PaneSize.x,PaneSize.y));
float seed = PaneColour.r;
float retail = step(.5,PaneColour.g);
float shade = step(.5,PaneColour.b);
float rain = saturate(RainAmount);
float dusk = saturate(Evening);
float2 frameAxis = PaneAxis * rsqrt(max(.001,dot(PaneAxis,PaneAxis)));
float2 outAxis = float2(-frameAxis.y,frameAxis.x);
float incidence = saturate(abs(dot(Gaze.xy,outAxis)));
float2 view = -float2(dot(Gaze.xy,frameAxis),Gaze.z)/max(.095,incidence);
float2 sizeM = clamp(PaneSize,float2(.28,.32),float2(6.5,3.9));
float2 atGlass = (pn-.5)*sizeM;
float2 roomRadius = sizeM*.5 + lerp(float2(.52,.44),float2(.14,.13),retail);
float roomDepth = lerp(2.45+1.1*seed,.76+.38*seed,retail);
float2 dWalls = (roomRadius-sign(view)*atGlass)/max(abs(view),float2(.001,.001));
float hit = min(roomDepth,min(dWalls.x,dWalls.y));
float2 atWall = (atGlass+hit*view)/(2.*roomRadius)+.5;
float rearWall = step(roomDepth-.002,hit);
float wallSide = step(dWalls.x,dWalls.y)*(1.-rearWall);
float timber = .58+.33*frac(5.21*seed);
float2 interiorUV = float2(lerp(atWall.x,hit/roomDepth,wallSide),atWall.y);
float3 paint = lerp(float3(.27,.261,.22),float3(.32,.233,.169),frac(2.41*seed));
float3 room = paint*(.58+rearWall*.29-.32*(1.-wallSide-rearWall));
float2 shelf = interiorUV*float2(6.,lerp(3.,5.,retail));
float product = frac(dot(floor(shelf),float2(.391,.688))+seed);
float board = 1.-smoothstep(.045,.091,frac(shelf.y));
float bookSpine = smoothstep(.09,.14,frac(shelf.x))*(1.-smoothstep(.79,.83,frac(shelf.x)));
float books = bookSpine*(1.-smoothstep(.28+.54*product,.38+.54*product,frac(shelf.y)));
float furniture = saturate(retail+step(.56,seed))*rearWall*nearDetail;
float3 goods = lerp(float3(.071,.11,.104),float3(.32,.099,.065),product);
room = lerp(room,goods,books*furniture*.88);
room = lerp(room,float3(.11,.059,.027)*timber,furniture*board);
// A near display shelf or sill moves against the rear wall on oblique
// approaches. Stop the ray at the sides so the shelf cannot leak through.
float ledgeDepth = lerp(.36,.235,retail);
float2 atLedge = (atGlass+ledgeDepth*view)/sizeM+.5;
float ledgeDist = abs(atLedge.y-(.238+.19*retail))*sizeM.y;
float ledge = (1.-smoothstep(.016,.026+scalePx,ledgeDist))
             * step(ledgeDepth,hit)*nearDetail*saturate(retail+shade);
room = lerp(room,float3(.072,.054,.043),ledge*.88);
float2 curtain = (atGlass+.105*view)/sizeM+.5;
float fold = .5+.5*sin(42.*curtain.x*sizeM.x+6.*seed+curtain.y*.3);
float drape = smoothstep(.28-.18*seed,.33-.18*seed,abs(curtain.x-.5));
float blind = smoothstep(.49+.44*seed,.51+.44*seed,curtain.y);
float covering = (1.-retail)*saturate(blind*shade+.86*drape);
room = lerp(room,lerp(float3(.23,.213,.176),float3(.46,.389,.256),fold),covering);
float lightOn = lerp(step(.56,frac(seed*5.17)),step(.13,seed),retail);
float3 glow = lerp(float3(1.,.612,.289),float3(.77,.87,1.),step(.85,seed));
float lamp = 1.-smoothstep(.015,.059,length((atWall-float2(.5,.82))*float2(.58,1.5)));
float2 margin = min(pn,1.-pn)*sizeM;
float gasket = 1.-smoothstep(.008,.046+scalePx,min(margin.x,margin.y));
float dirt = saturate(GrimeTex.r*.87+gasket*.13);
float wetDrops = smoothstep(.24,.71,DropTex.r)*rain*nearDetail;
// Wind-blown dust sticks below the bottom gasket. Runoff cleans narrow
// tracks in this band. Leave the centre of shop windows comparatively clear.
float sill = 1.-smoothstep(.018,.142+scalePx,pn.y*sizeM.y);
float track = abs(frac((StoneUV.x+.011*GrimeTex.r)*8.17+seed)-.5);
float wash = (1.-smoothstep(.021,.114,track))*nearDetail*rain;
float deposit = sill*saturate(.24+GrimeTex.r*.91)*(1.-.69*wash);
float stain = saturate(dirt*(.27+gasket*.56+.15*retail)+.42*deposit);
float2 warp = .004*float2(sin(StoneUV.x*3.11),cos(StoneUV.y*2.54));
// Transform screen derivatives back to the pane's metric tangents. A camera
// orbit must not make the highlights rotate with the display axes.
float2 paneDx = ddx(StoneUV), paneDy = ddy(StoneUV);
float determinantUV = paneDx.x*paneDy.y-paneDx.y*paneDy.x;
float2 dh = float2(ddx(wetDrops),ddy(wetDrops));
float2 paneGrad = float2(dh.x*paneDy.y-dh.y*paneDx.y,paneDx.x*dh.y-paneDy.x*dh.x);
paneGrad *= sign(determinantUV)/max(abs(determinantUV),1.e-8);
float2 rim = clamp(-.00038*paneGrad,-.071,.071)*nearDetail;
StoneNormal=normalize(float3(warp+rim,1.));
StoneAO=1.-.36*gasket-.076*deposit;
StoneRough=clamp(.099+.238*stain+.1*gasket-.026*rain+.041*wetDrops,.071,.49);
float transmission = litOpening*(.32+.68*incidence)*(1.-.79*gasket)*(1.-.45*stain);
float edgeSky = (1.-incidence)*(1.-incidence);
float3 opaque = lerp(room*.34,float3(.027,.044,.059),.22+.26*shade);
opaque += edgeSky*float3(.016,.029,.043)*(1.-dusk);
float3 haze = float3(.081,.091,.092)*(.24+.76*stain);
Radiance=glow*(.03+.97*dusk)*lightOn*transmission*(room*1.52+lamp*1.3*rearWall*(1.-covering));
return lerp(haze,opaque,transmission)*(.96-.38*dusk);
"""
    # UV0 is measured in metres. Rotate each octave independently. Hash integer
    # lattice corners before interpolation so opposite signs share no pattern.
    field = """
float slPx = max(length(ddx(StoneUV)),length(ddy(StoneUV)));
float slRain = saturate(RainAmount);
float2 slRelief = float2(0.,0.);
"""
    layers = [
        ("slMacro", .39, .8, .6, 0.),
        ("slPatch", 2.63, -.384615, .923077, .018),
        ("slChip", 10.17, .958,.2868,.046),
        ("slGrit", 38.71, .352,.936,.108),
        ("slSand", 137.9, -.6897,.7241,.074),
    ]
    if family == 'aare':
        # River() packs the overflow as (256 + .31 * x_metres, -height_metres).
        # Height is constant across the pool at the toe. Give it real XY flow
        # coordinates so the noise and derivatives stay two-dimensional there.
        field = """
float slFall = step(140.,StoneUV.x);
float2 slWorld = .01*RiverPosition.xy;
float2 slQ = lerp(StoneUV,slWorld,slFall);
float slPx = max(length(ddx(slQ)),length(ddy(slQ)));
float slTravel = FlowTime * (1. + 1.07*slFall);
float2 slRelief = float2(0.,0.);
"""
        layers = [
            ("slMacro", .163, .8, .6, 0.),
            ("slPatch", .86, -.384615, .923077, .019),
            ("slChip", 3.83, .958, .2868, .052),
        ]
    for i, (key, freq, c, s, bump) in enumerate(layers):
        lattice_uv = "StoneUV"
        if family == 'aare':
            lattice_uv = ("slWorld", "slQ-float2(0.,1.13*slTravel)",
                          "slQ-float2(0.,1.47*slTravel)")[i]
        field += f"""
float {key};
{{
    float2 slAxis = float2({c},{s});
    float2 slCross = float2(-slAxis.y,slAxis.x);
    float2 slT = float2(dot({lattice_uv},slAxis),dot({lattice_uv},slCross))*{freq};
    int2 slBase = int2(floor(slT));
    uint4 slX = uint(slBase.x) + 104729u + uint4(0u,1u,0u,1u);
    uint4 slY = uint(slBase.y) + 65537u + uint4(0u,0u,1u,1u);
    uint4 slH = (slX * 0x8da6b343u) ^ (slY * 0xd8163841u) ^ {17513+i*133337}u;
    slH = (slH ^ (slH >> 16u)) * 0x7feb352du;
    slH = (slH ^ (slH >> 15u)) * 0x846ca68bu;
    slH ^= slH >> 16u;
    float4 slV = float4(slH >> 8u) * (1./16777216.) - .5;
    float2 slF = frac(slT);
    float2 slU = slF*slF*(3.-2.*slF);
    float slBand = 1.-smoothstep(.28,.94,slPx*{freq});
    float2 slRows = lerp(slV.xz,slV.yw,slU.x);
    {key} = lerp(slRows.x,slRows.y,slU.y)*slBand;
    float2 slGrad = float2(lerp(slV.y-slV.x,slV.w-slV.z,slU.y),slRows.y-slRows.x)
                  * (6.*slF*(1.-slF));
    slRelief -= (slAxis*slGrad.x + slCross*slGrad.y)*({bump}*slBand);
}}
"""
    if family == 'stripe':
        return field + """
// Real holes reveal the substrate. Keep narrow tactile ribs and distant
// dashes legible by turning cutouts into diffuse wear at distance.
float slSide = StrokeSides.y-abs(StrokeSides.x);
float slEnd = min(EndGaps.x,EndGaps.y);
float slTrim = 1.-smoothstep(.0015,.021,max(0.,min(slSide,slEnd))+.009*slChip);
float slWide = smoothstep(.016,.085,StrokeSides.y);
float slSalt = .64*slGrit+.39*slSand+.28*slChip;
float slWash = saturate(.39+.66*slMacro+.44*slPatch);
float slPeel = slSalt+.33*slTrim*slWide+.23*slWash;
float slNear = 1.-smoothstep(.013,.061,slPx);
PaintMask = 1.-smoothstep(.49,.57,slPeel)*slNear*slWide;
float3 slPigment = lerp(float3(.659,.632,.548),float3(.837,.493,.044),saturate(SwissYellow));
// Thin blue lines get the same abrasion and exposed stone as the white paint.
slPigment = lerp(slPigment,float3(.027,.216,.582),saturate(ZoneBlue));
float slDull = saturate(.095+.21*slWash+.14*slTrim+.47*slSalt);
float slDamp = slRain*saturate(.53+.36*slMacro+.27*slPatch);
StoneNormal=normalize(float3(.66*slRelief*(1.-.52*slDamp),1.));
StoneRough=clamp(.633+.132*slGrit+.184*slDull-.477*slDamp,.19,.94);
StoneAO=saturate(.984-.084*slTrim+.051*slChip);
return lerp(slPigment,float3(.079,.073,.056),.81*slDull)*(1.-.157*slDamp);
"""
    if family == 'gasse':
        # Staggered, gently fanned courses. All coordinates are in world metres.
        # The relief normal comes from the local stone texture, independent of the joints.
        return field + """
float2 bcP = StoneUV + .0033*float2(slGrit,slChip) + .0018*float2(slChip,slSand);
float bcWidth = max(.001,abs(GasseProfile.y));
float bcFan = GasseProfile.y<0. ? 1. : 0.;
float bcMargin = max(0.,bcWidth-abs(GasseProfile.x));
float bcGully = 1.-smoothstep(.024,.34+slPx,bcMargin+.073*slPatch+.047*slChip);
float bcDirt = saturate(bcGully*(.59+.37*slMacro+.25*slPatch)+.41*slChip+.16*slSand);
float bcNear = 1.-smoothstep(.018,.094,slPx);
float bcRow = bcP.y/.117+.31*sin(1.09*bcP.x+.45*slMacro)+.066*slPatch;
// Segmentbogenpflaster. Each arc spans 1.72 m with 16 stones along its
// crown. Neighbouring arcs meet on a radial joint, including at negative x.
// Rotate the fan rows with the approach to the Obergericht terrace.
float bcBand,bcStep,bcX;
float2 bcAcross=float2(0.,1.),bcTangent=float2(1.,0.);
float bcHeightScale=1.;
[branch] if(bcFan>.5){
    float2 bcRun = float2(.96243,-.27153);
    float2 bcLeft = float2(-bcRun.y,bcRun.x);
    float2 bcSite = float2(dot(bcP,bcRun),dot(bcP,bcLeft));
    float bcArc = floor(bcSite.x/1.72+.5);
    float bcDx = bcSite.x-bcArc*1.72;
    float bcRadius = 1.19;
    float bcLeg = sqrt(max(.01,bcRadius*bcRadius-bcDx*bcDx));
    bcAcross = (bcDx*bcRun+bcLeg*bcLeft)/bcRadius;
    bcTangent = float2(bcAcross.y,-bcAcross.x);
    bcRow = (bcSite.y+bcRadius-bcLeg)/.112;
    bcBand = floor(bcRow);
    float bcSkew = frac(sin(bcBand*17.37)*173.1)-.5;
    float bcAngle = asin(clamp(bcDx/bcRadius,-.99,.99))/asin(.86/1.19);
    float bcOffset = frac(bcBand*.5)+.12*bcSkew;
    // Fade the stagger at arc ends so every pair meets at a common seam.
    bcX = bcArc*16.+8.*bcAngle+bcOffset*saturate(3.8*(1.-abs(bcAngle)));
    bcStep = .1198;
    bcHeightScale = .112/.117*bcLeg/bcRadius;
}else{
    bcBand = floor(bcRow);
    float bcSkew = frac(sin(bcBand*17.37)*173.1)-.5;
    bcStep = .185+.052*bcSkew;
    bcX = bcP.x/bcStep + frac(bcBand*.5)+.29*bcSkew+.028*slChip;
}
int2 bcBlock = int2(floor(bcX),bcBand);
uint bcHash = ((uint(bcBlock.x)+104729u)*0x8da6b343u) ^ ((uint(bcBlock.y)+65537u)*0xd8163841u);
bcHash = (bcHash ^ (bcHash >> 16u))*0x7feb352du;
bcHash = (bcHash ^ (bcHash >> 15u))*0x846ca68bu;
bcHash ^= bcHash >> 16u;
float bcFade = 1.-smoothstep(.038,.132,slPx);
float bcGrain = (float(bcHash >> 8u)*(1./16777216.)-.5)*bcFade;
float bcOxide = smoothstep(.48,.87,float(bcHash & 255u)*(1./255.))*bcFade;
float2 bcQ=frac(float2(bcX,bcRow))-.5;
float2 bcMetric=(.5-abs(bcQ))*float2(bcStep,.117)*1000.;
bcMetric.y*=bcHeightScale;
float bcChip=smoothstep(.11,.36,slGrit+.48*slChip+.31*slSand);
float bcCut=length(max(float2(0.,0.),float2(14.,14.)-bcMetric));
float bcEdge=min(bcMetric.x,bcMetric.y)-max(0.,bcCut-11.)-bcChip*5.2;
float bcSoft=max(.66,slPx*462.);
float bcJoint=bcNear*(1.-smoothstep(2.-bcSoft,6.1+bcSoft,bcEdge));
float2 bcNormal=sign(bcQ)*(1.-smoothstep(2.,13.,bcMetric-4.*bcChip))*bcNear;
float bcScuff=(1.-bcGully)*smoothstep(-.15,.29,.38*slMacro-.64*slPatch+.17*slChip);
float bcPorous=saturate(.64+.28*slPatch+.32*bcJoint+.21*bcDirt-.24*bcScuff);
float bcWet=slRain*bcPorous;
float bcPool=saturate(GradeMask)*smoothstep(.33,.96,slRain)*
    smoothstep(.15,.45,-.79*slMacro+.23*slPatch-.22*bcGrain+.17*bcGully+.09*bcJoint);
bcNormal=lerp(bcNormal,bcTangent*bcNormal.x+bcAcross*bcNormal.y,bcFan);
float2 bcSlope=.27*bcNormal+bcNear*(bcQ*.13+float2(bcGrain*.21,.06*slChip))
    +(.83-.42*bcScuff)*slRelief+.26*ChiselNormal.xy;
float3 bcBody=lerp(float3(.163,.159,.154),float3(.228,.183,.128),.55*bcOxide);
bcBody=lerp(bcBody,float3(.275,.245,.191)+.07*bcOxide,bcFan*.77);
bcBody*=clamp(1.+.59*bcGrain+.24*slPatch+.19*slChip+.25*slGrit+.15*slSand-.15*bcChip,.49,1.66);
float3 bcStone=lerp(bcBody,float3(.068,.059,.047),.49*bcDirt+.42*bcJoint);
// Lichen takes hold in sheltered, dirt-filled joints. Central crowns are
// burnished first. Stable per-block variation reuses the existing stone hash.
float bcCrown = smoothstep(4.,25.,bcEdge)*bcNear;
float bcWear = bcCrown*bcScuff*(.39+.56*float((bcHash>>8u)&255u)*(1./255.));
float bcVegetation = bcGully*bcJoint*smoothstep(.07,.38,slMacro+.54*slPatch-.25*slChip);
float bcSalt = bcNear*(1.-bcJoint)*smoothstep(.21,.48,.72*slGrit-.29*slPatch+.43*slChip);
bcStone = lerp(bcStone,float3(.043,.057,.026),.67*bcVegetation);
bcStone = lerp(bcStone,float3(.33,.313,.27),.18*bcSalt*(1.-bcWet));
bcSlope *= 1.-.31*bcWear;
StoneNormal=normalize(float3(bcSlope*(1.-.93*bcPool),1.));
StoneRough=lerp(clamp(.76-.32*bcWet-.072*bcScuff-.17*bcWear+.13*bcJoint+.12*slSand,.225,.94),.109,bcPool);
StoneAO=saturate(.984-.43*bcJoint-.084*bcDirt+.043*slGrit-.052*bcVegetation);
return bcStone*(1.-.42*bcWet-.12*bcPool);
"""
    if family == 'footway':
        return field + """
// UV0 stays in world metres. UV1.x is signed across this strip and
// UV1.y is half its local width, including mitres at non-square corners.
float swHalf = max(WalkProfile.y,.01);
float swD = max(0.,swHalf-abs(WalkProfile.x));
float swEdge = 1.-smoothstep(.026,.23+slPx,swD+.059*slPatch+.019*slGrit);
float swBand = smoothstep(.12,.73,swHalf) * (1.-smoothstep(.17,.54+slPx,
               abs(WalkProfile.x+.102*slMacro+.05*slPatch)));
float swTraffic = swBand * saturate(.64+.52*slMacro-.18*slChip);
float swDust = saturate(.63*swEdge + .43*slChip+.22*slPatch-.28*swTraffic);
float swStone = saturate(dot(TileColour.rgb,float3(.259,.624,.117)));
float swChange = smoothstep(.058,.37,slPatch+.47*slMacro);
float3 swOld = lerp(float3(.153,.155,.153),float3(.206,.193,.163),.35*swChange+.6*swDust);
float swSpark = smoothstep(.19,.46,.73*slGrit+.32*slSand-.21*slChip);
float swCoverage=1.-smoothstep(.035,.22,slPx);
float swPorous = .28+.41*swStone+.16*slGrit+.18*slChip;
float swPit = .74*slMacro-.31*slPatch+.076*slChip;
float swSilt = swDust * (.72+.21*slGrit+.19*slPatch);
float swDamp = slRain * saturate(.66+.42*swPit+.25*swPorous+.22*swEdge);
float swPool = smoothstep(.85-.53*slRain,.94-.53*slRain,swPit+.17*swEdge-.13*swTraffic);
swPool *= saturate(GradeMask) * smoothstep(.38,.92,slRain);
// Concrete spalls on exposed margins and along sparse stress seams.
// The cut width grows with the pixel footprint, the contrast fades out.
float swVein = abs(.52*slMacro+.31*slPatch+.027*slChip);
float swCrack = swCoverage*(1.-smoothstep(.001,.005+.31*slPx,swVein));
swCrack *= smoothstep(.13,.37,slPatch-.37*slChip)*(.32+.68*swEdge);
float swFlake = swCoverage*smoothstep(.165,.397,.52*slChip-.76*slGrit+.25*slSand);
float swExposed = saturate(swFlake*(.15+.74*swEdge+.66*swCrack)+swCrack);
float swWick = swExposed*slRain;
float2 swN = (.56*TileRelief.xy+.61*slRelief)*(.93-.39*swTraffic+.34*swExposed);
StoneNormal=normalize(float3(swN*(1.-.84*swPool),1.));
StoneRough=clamp(lerp(.805+.08*slPatch-.125*swTraffic-.33*swDamp+.065*swSilt+.09*swExposed-.18*swWick,
                 .161+.029*slChip,swPool),.115,.96);
StoneAO=saturate(.914+.076*swStone-.092*swEdge-.046*swSilt+.046*slChip-.25*swExposed);
swOld *= clamp(.87+.49*swStone+.119*slMacro+.11*slPatch+.072*slChip
         +swCoverage*(.12*swSpark+.125*slGrit+.101*slSand),.47,1.66);
swOld=lerp(swOld,float3(.092,.069,.044),.46*swSilt);
swOld=lerp(swOld,float3(.068,.061,.052),.46*swExposed+.29*swWick);
return swOld * (1.-.25*swDamp-.133*swPool+.043*swTraffic);
"""
    if family == 'carriage':
        return field + """
// UV0 stays continuous across cells. UV1 follows the clipped carriageway,
// even on tapering approaches. R encodes water retention on this grade.
float slHalf = max(.001,RoadProfile.y);
float slAxisD = abs(RoadProfile.x);
float slEdgeD = max(0.,slHalf-slAxisD);
float slTravelD = lerp(0.,.5*slHalf,smoothstep(1.85,2.55,slHalf));
float slTyreD = abs(abs(slAxisD-slTravelD)-.756+.048*slMacro+.023*slPatch);
float slTyre = (1.-smoothstep(.046,.237+slPx,slTyreD)) * smoothstep(.18,.41,slEdgeD);
slTyre *= (1.-smoothstep(.07,.39,slPx)) * saturate(.68+.53*slMacro+.32*slPatch);
float slKerb = 1.-smoothstep(.032,.26+slPx,slEdgeD+.063*slPatch+.049*slChip);
float slChannel = 1.-smoothstep(.05,.41,abs(slEdgeD-.255+.084*slMacro));
float slPit = .56*slMacro+.275*slPatch+.058*slChip+.021*slGrit;
float slFilm = slRain * saturate(.57 + slPit + .24*slChannel - .22*slTyre);
float slBasin = smoothstep(.9-.72*slRain,.984-.72*slRain,slPit+.13*slChannel-.096*slTyre);
float slPool = slBasin * saturate(GradeMask) * smoothstep(.17,.76,slRain);
float slSpeck = smoothstep(.16,.45,slGrit+.31*slSand-.27*slChip);
float slFines = slKerb * saturate(.62+.56*slPatch+.83*slGrit);
// Oxidised binder, darker repairs and pale aggregate have different wear.
// The relief uses the same filtered lattice as the colour, including on bridges.
float slNear = 1.-smoothstep(.021,.14,slPx);
float slMottle = smoothstep(-.24,.33,slMacro+.29*slPatch-.18*slChip);
float slRepair = smoothstep(.22,.34,.84*slMacro-.52*slPatch-.07*slChip);
float slStone = slNear*saturate(.51+slGrit+.56*slSand+.17*slChip);
float slStress = abs(.73*slMacro-.19*slPatch+.067*slChip+.019*slGrit);
float slCrack = slNear*(1.-smoothstep(.0008,.0038+.26*slPx,slStress))
              * smoothstep(.04,.24,slPatch+.09*slChip+.17*slChannel);
float3 slRoad = lerp(float3(.094,.104,.121),float3(.159,.165,.174),slMottle);
float3 slChipMap = clamp(RoadChips.rgb,float3(.054,.057,.061),float3(.30,.31,.32));
slRoad = lerp(slRoad,slChipMap,.32) * (.88+.27*slStone+.33*slSpeck-.16*slTyre);
slRoad *= 1.-.165*slRepair-.53*slCrack;
slRoad = lerp(slRoad,float3(.179,.154,.12),slFines*.64);
slRoad *= 1.-.216*slFilm-.092*slPool;
float2 slRidges = (.87*RoadBump.xy+.94*slRelief)*(.91+.51*slStone-.26*slTyre+.39*slCrack);
StoneNormal=normalize(float3(slRidges*(1.-.28*slFilm-.63*slPool),1.));
float slMatte = .762+.127*slChip+.109*slStone-.093*slTyre+.068*slFines-.087*slRepair-.31*slFilm;
StoneRough=clamp(lerp(slMatte,.191+.043*slPatch,slPool),.16,.968);
StoneAO=saturate(.967-.123*slKerb+.062*slGrit-.057*slFines-.29*slCrack);
return slRoad;
"""
    if family == 'gasbell':
        return field + """
// Two measured centres in metres, with the east dome on the second UV island.
// Sector pitch contracts at the crown. Filter each rib by the screen footprint.
float bellEast=step(16.,StoneUV.x);
float2 bellP=StoneUV-float2(32.*bellEast,0.);
float bellR=max(.001,length(bellP));
float2 bellAxis=bellP/bellR;
float2 bellTan=float2(-bellAxis.y,bellAxis.x);
float bellPhi=atan2(bellP.y,bellP.x+.00001)*(.5/3.14159265)+.5;
float bellS=bellPhi*40.;
float bellSeg=floor(bellS);
float bellRib=(frac(bellS+.5)-.5)*bellR*.15707963;
float bellRing=frac(bellR*.73+.15)-.5;
float aa=max(.004,slPx*.88);
float bellDetail=1.-smoothstep(.055,.43,slPx);
float seam=(1.-smoothstep(.014,.034+aa,abs(bellRib)))*bellDetail;
float crossJoint=(1.-smoothstep(.002,.012+aa,abs(bellRing)))*bellDetail;
float panel=frac((bellSeg*.61803399+floor(bellR*.73+.15)*.41237+bellEast*.317)*5.63);
float streak=sin(54.*bellS+slPatch*3.)*.38+sin(16.*bellS)*.22;
streak*=1.-smoothstep(.008,.058,slPx);
float rust=smoothstep(.09,.42,slMacro*.72+slChip*.3+slPatch*.5+.16*seam+.08*streak);
float3 steel=lerp(float3(.052,.069,.078),float3(.226,.23,.21),.21+.38*panel+.24*slPatch);
steel=lerp(steel,float3(.178,.061,.026),rust);
// Large faded painted centres, old repairs and broken fields of spray paint on the skirts.
float3 crown=lerp(float3(.66,.094,.264),float3(.85,.414,.063),bellEast);
float3 skirt=lerp(float3(.043,.31,.324),float3(.097,.17,.46),bellEast);
float bellBreak=saturate(.5+.8*slMacro+.85*slPatch+.9*slChip+.48*slGrit);
float loss=smoothstep(.53,.82,bellBreak+.16*rust+.15*crossJoint);
float core=1.-smoothstep(4.15,4.41,bellR+.18*slMacro);
float band=1.-smoothstep(6.41,6.65,bellR+.12*slPatch);
float3 paint=lerp(skirt,crown,band);
float3 chalk=float3(.61,.59,.53);
paint=lerp(paint,chalk,step(.71,panel)*(.7-.48*core));
float2 mural=float2(bellS*.69, (bellR-9.)*.77)+.22*float2(slMacro,slChip);
mural.y+=.27*sin(2.*mural.x);
float2 pen=frac(mural)-.5;
float contour=length(pen*float2(1.32,.93))-.435;
float outline=1.-smoothstep(.023,.06+aa,abs(contour));
float skirtArea=smoothstep(7.,7.46,bellR)*(1.-smoothstep(10.9,11.4,bellR));
float3 enamel=lerp(skirt,lerp(crown, chalk, step(.35,panel)),smoothstep(-.25,.32,slMacro));
enamel=lerp(enamel,float3(.014,.017,.019),outline*.92);
paint=lerp(paint,enamel,skirtArea);
float cover=saturate(.20+.65*core+.32*band+.68*skirtArea+.17*slMacro-.25*step(.93,panel))*(1.-loss);
float3 base=lerp(steel,paint,cover);
float ridge=saturate(seam+.62*crossJoint);
float wet=slRain*saturate(.13+.34*slPatch+.12*streak+.39*ridge);
base*=1.+slPatch*.25+slChip*.34+slGrit*.28+.04*streak-wet*.22;
StoneRough=clamp(.54+.14*cover+.19*rust+.16*slPatch+.10*slGrit-.24*wet,.24,.94);
StoneAO=saturate(.99-.25*ridge-.05*rust-.07*loss);
BellMetal=saturate(.82*(1.-cover)*(1.-rust));
float2 crease=bellTan*sign(bellRib)*seam*.42+bellAxis*sign(bellRing)*crossJoint*.21;
StoneNormal=normalize(float3(crease+.43*slRelief,1.));
return saturate(base*(1.-.17*ridge));
"""
    if family == 'forecourt':
        return field + """
// Metres in the hall frame. Repaired asphalt, exposed aggregate and runoff.
// Let the low patches catch rain rather than turning the full yard glossy.
float2 slRoad = StoneUV + .09*float2(slPatch,slMacro)+.026*slChip;
float slScar = abs(frac(slRoad.x*.104 + slRoad.y*.043+.019*slMacro)-.5);
float slSeam = (1.-smoothstep(.0006,.0035+slPx*.12,slScar))*(1.-smoothstep(.025,.16,slPx));
// Vary the direction and aspect of old utility cuts per cell. Local UV
// coordinates are metres, both in the courtyard and on the outer apron.
float2 slCutUV=float2(.934*slRoad.x+.357*slRoad.y,.934*slRoad.y-.357*slRoad.x);
float2 slCell=slCutUV/float2(6.4,4.8);
float3 slID=frac(floor(slCell).xyx*float3(.1031,.1030,.0973));
slID+=dot(slID,slID.yzx+33.33);
float2 slRandom=frac((slID.xx+slID.yz)*slID.zy);
float2 slLocal=(frac(slCell)-.5+.28*(slRandom-.5))*float2(6.4,4.8);
float2 slEdge=abs(slLocal)-float2(.53+1.52*slRandom.x,.22+.44*slRandom.y);
float slBoundary=max(slEdge.x,slEdge.y)+.033*slChip+.018*slGrit;
float slRepair=(1.-smoothstep(-.03-slPx,.03+slPx,slBoundary))*smoothstep(.23,.45,slRandom.x);
float slTar=(1.-smoothstep(.005,.028+slPx,abs(slBoundary)))*smoothstep(.23,.45,slRandom.x);
slSeam=max(slSeam,slTar*(1.-smoothstep(.022,.16,slPx)));
float slFines=smoothstep(.07,.43,slSand+.74*slGrit+.17*slChip);
float slLow=.39+.77*slMacro-.34*slPatch-.17*slChip+.24*slSeam-.09*slRepair;
float slPond = smoothstep(.65,.81,slLow*slRain);
float slDamp = saturate((slLow+.21)*slRain);
float3 slMix=lerp(float3(.133,.132,.127),float3(.086,.088,.091),slRepair);
slMix *= max(.32,1.+.14*slMacro+.13*slPatch+.22*slChip+.52*slGrit+.48*slSand-.46*slSeam);
slMix += float3(.036,.033,.028)*slFines*(1.-.52*slRepair);
StoneNormal=normalize(float3(slRelief*(1.39-1.23*slPond),1.));
StoneRough=clamp(lerp(.835-.26*slDamp+.096*slChip-.16*slSeam-.076*slRepair,.208+.04*slPatch,slPond),.16,.96);
StoneAO=saturate(.96-.23*slSeam+.11*slGrit);
return slMix*(1.-.24*slDamp);
"""
    if family == 'hallfloor':
        return field + """
// Slab joints, scuffs, mineral dust and dark margins by the two walls.
float2 slSlab = frac((StoneUV+slGrit*.004)/float2(4.75,5.)+.5);
float2 slCut = abs(slSlab-.5)*float2(4.75,5.);
float slJoint = (1.-smoothstep(.003,.011+slPx,min(slCut.x,slCut.y)))*(1.-smoothstep(.012,.12,slPx));
float slEdge = smoothstep(11.95,14.35,abs(StoneUV.x)+.73*slMacro);
float slTraffic = smoothstep(.04,.28,slMacro+.39*slPatch+.071*slChip);
float slHeel = smoothstep(.2,.4,slGrit+.26*slChip)*slTraffic;
float3 slBed=lerp(float3(.067,.052,.040),float3(.039,.033,.028),slTraffic);
float2 slDeckGap=max(float2(abs(StoneUV.x)-8.87,StoneUV.y+17.),0.);
float slSkirt=1.-smoothstep(.03,.95,length(slDeckGap));
float slShade=max(slSkirt,slEdge);
StoneAO=saturate(.91-.36*slJoint-.22*slShade);
StoneRough=clamp(.84-.12*slTraffic+.067*slPatch+.11*slHeel,.63,.93);
StoneNormal=normalize(float3(slRelief*.67,1.));
return slBed*max(.22,1.-.45*slJoint-.37*slShade+.34*slPatch+.23*slSand+.23*slChip-.26*slHeel);
"""
    if family == 'aare':
        return field + """
// Both reaches have a signed cross-section in [-32,32] independent of
// the surveyed width. Positive Y runs downstream, also at Matteschwelle.
float slBank = (1.-slFall)*smoothstep(22.4,31.9,abs(slQ.x)+2.1*slMacro);
float slFine = 1.-smoothstep(.039,.23,slPx);
float slMid = 1.-smoothstep(.17,.78,slPx);
float slT = fmod(slTravel,628.31853);
float slEddy = sin(.29*slQ.x-.18*slQ.y+.19*slT+4.8*slMacro);
float slCrossing = sin(-.53*slQ.x+.44*slQ.y-.46*slT+2.6*slPatch);
float2 slBend = slQ+float2(.39*slEddy+.35*slPatch,.46*slCrossing+.56*slMacro);
float slA = sin(dot(slBend,float2(1.67,2.42))-3.08*slT+1.35*slPatch);
float slB = sin(dot(slBend,float2(-3.28,4.67))-5.87*slT+1.31*slA+1.1*slChip);
float slC = sin(dot(slBend,float2(8.14,9.33))-11.62*slT+1.61*slB+1.93*slChip);

// Match WeirLow(X) in BernPreview.h. A thin seam breaks at the lip,
// then the second, steeper drop feeds a turbulent aerated roller.
float slX = (StoneUV.x-256.)/.31;
float slTail = 2.72-.03*saturate((-slX-83.)/27.)+.28*saturate((slX-38.03)/117.45)
             +.21*saturate((slX-155.48)/74.78);
float slDrop = saturate((StoneUV.y+.26)/(slTail+.26));
// Fade to the same world-space shallows at the adjoining sheet edges.
slBank = max(slBank,slFall*(1.-smoothstep(.005,.103,slDrop)+.76*smoothstep(.92,1.,slDrop)));
float slLip = 1.-smoothstep(.015,.12,abs(slDrop-.16+.048*slPatch));
float slRoll = smoothstep(.32,.71,slDrop+.13*slMacro)*(1.-smoothstep(.8,1.,slDrop));
float slWhite = slFall*(.34*slLip+.76*slRoll+.023*smoothstep(.27,.77,slDrop));
float slPeak = .38*slA*slMid+(.32*slB+.24*slC)*slFine+.67*slPatch+.43*slChip;
float slCrest = smoothstep(.49,.99,slPeak);
float slFoam = saturate(slWhite*(.79+.53*slPatch+.48*slChip+.19*slB*slFine)
              +slCrest*(.103+.53*slFall)*(1.-.81*slBank));

float slForce = (1.-.74*slBank)*(1.+1.26*slWhite+.31*slFall);
float2 slSlope = float2(.027*slEddy+.021*slA,.036*slA-.017*slCrossing)*slMid;
slSlope += slFine*float2(.029*slB+.013*slC,.024*slB-.019*slC);
StoneNormal = normalize(float3(slForce*(slSlope+slRelief*(.19+.68*slFoam)),1.));
StoneAO = 1.;
StoneRough = clamp(.139+.024*slB*slFine+.049*slBank+.32*slFoam,.095,.59);

// Cross-section tint is a depth cue, not a bathymetric measurement.
float slDeep = (1.-slFall)*(1.-smoothstep(5.,32.,abs(slQ.x)+3.*slMacro));
slDeep = saturate(.22+.64*slDeep+.51*slMacro+.055*slPatch);
float3 slRiver = lerp(float3(.018,.183,.153),float3(.004,.056,.073),slDeep);
slRiver = lerp(slRiver,float3(.071,.153,.111)*(1.+.29*slMacro),slBank*.79);
return lerp(slRiver,float3(.53,.68,.655),slFoam);
"""
    if family == 'river':
        return field + """
float2 q = StoneUV;
float t = fmod(FlowTime, 628.3185);
float a = sin(dot(q,float2(2.9,5.1)) + t*2.1 + slMacro*2.4);
float b = sin(dot(q,float2(-7.8,4.6)) - t*3.7 + a*1.8);
float c = sin(dot(q,float2(14.2,7.1)) + t*3.1 + b*1.4);
float hf = 1.-smoothstep(.018,.14,slPx);
float2 wave = float2(.036*a+.024*b,.041*b+.029*c)*hf + .015*slRelief;
StoneNormal = normalize(float3(wave,1.));
StoneAO = 1.;
StoneRough = .145 + .042*b*hf + .024*slMacro;
float stream = .48+.24*sin(q.y*.47+q.x*.16+slMacro*.32+t*.6)+.19*slMacro+.08*a;
return lerp(float3(.006,.082,.091),float3(.021,.244,.192),stream)+.019*pow(saturate(.51+.24*b+.28*c),11.)*hf;
"""
    if family in ('shop', 'pane','pane2'):
        # Supplemental shop and casement meshes lack the surveyed PaneAxis.
        # Reconstruct their axis from metre UVs and position, including mirrored bays.
        return field + """
float2 slDu = ddx(StoneUV), slDv = ddy(StoneUV);
float3 slWx = ddx(GlassPosition), slWy = ddy(GlassPosition);
float slSign = sign(slDu.x*slDv.y-slDu.y*slDv.x);
float3 slAlong = (slWx*slDv.y-slWy*slDu.y)*slSign;
slAlong *= rsqrt(max(1.e-12,dot(slAlong,slAlong)));
float3 slOut = cross(float3(0.,0.,1.),slAlong);
float slFace = saturate(abs(dot(slOut,Gaze)));
float slFade = (1.-smoothstep(.026,.11,slPx))*smoothstep(.12,.52,slFace);
float2 slRay = clamp(float2(-dot(Gaze,slAlong),Gaze.z)/max(.19,slFace),-2.,2.);
float2 slVeil = StoneUV + .11*slRay;
float2 slBack = StoneUV + """ + (".69" if family == "shop" else "1.42") + """*slRay;
float slShelf = abs(frac(slBack.y*1.92)-.5);
float slLedge = 1.-smoothstep(.021,.041+slPx,slShelf);
float slBook = frac(floor(slBack.x*7.)*.618+floor(slBack.y*1.92)*.243);
float slBay = smoothstep(.07,.13,frac(slBack.x*7.))*(1.-smoothstep(.8,.93,frac(slBack.x*7.)));
float slStock = slBay*(1.-smoothstep(.18+.54*slBook,.28+.54*slBook,frac(slBack.y*1.92+.5)));
float slFold = .5+.5*sin(slVeil.x*35.+slPatch*.46);
float slCurtain = smoothstep(.15,.38,slMacro+.13*slPatch);
float slSmear = smoothstep(.15,.51,slChip*.29+slPatch*.22+slMacro*.58+.17*slGrit);
float2 slRoll = float2(sin(StoneUV.x*6.7),cos(StoneUV.y*4.4))*.007;
StoneNormal=normalize(float3(slRoll+slRelief*.015,1.));
StoneRough=clamp(.125+.093*slSmear+.024*slGrit-.026*slRain,.086,.245);
StoneAO=.94;
float3 slRoom = lerp(float3(.025,.031,.036),float3(.082,.063,.044),.5+slPatch);
slRoom *= 1.-slFade*(.52*slLedge+.32*slStock);
slRoom = lerp(slRoom,float3(.136,.106,.067)*(.54+.46*slFold),slCurtain*slFade*.66);
float slRim = (1.-slFace)*(1.-slFace);
float3 slSky = lerp(float3(.022,.036,.046),float3(.104,.154,.187),smoothstep(-.4,.25,-Gaze.z));
return lerp(slRoom,slSky,.24+.69*slRim)*""" + (".76;" if family == "pane2" else "1.18;")
    if family == 'commons':
        return field + """
float2 xy=StoneUV;
float2 plaza=xy-float2(-575.,-67.);
float2 uvp=float2(.9926*plaza.x-.1218*plaza.y,.1218*plaza.x+.9926*plaza.y);
float edge=max(abs(uvp.x)-31.,abs(uvp.y)-41.);
float cover=1.-smoothstep(-.12,.12,edge);
float2 grille=uvp/float2(1.65,.885);
grille.x+=.5*frac(floor(grille.y)*.5)*2.;
float2 mm=(.5-abs(frac(grille)-.5))*float2(1650.,885.);
float d=min(mm.x,mm.y);
float f=max(1.,430.*slPx);
float joint=(1.-smoothstep(2.-f,5.+f,d))*(1.-smoothstep(.015,.15,slPx));
float fleck = dot(floor(grille),float2(12.9898,78.233));
float stone = frac(sin(fleck)*155.3)-.5;
float rim = smoothstep(-2.,-.9,edge);
float wet = slRain*smoothstep(.12,.4,.22+.57*slMacro+.23*slPatch+.04*slGrit);
float3 grey = lerp(float3(.157,.172,.181),float3(.103,.108,.107),rim);
grey *= (1.+stone*.26+.12*slPatch+.09*slChip+.42*slGrit-.43*joint);
// UV1.x is the vegetation mask, UV1.y is local crown density.
// A negative value is reserved for surveyed gravel paths.
float track = 1.-step(-.5,Canopy.y);
float canopyShade = saturate(Canopy.y);
float leaf = smoothstep(.14,.65,Canopy.x+.19*slMacro+.075*slPatch+.05*slGrit)*(1.-track);
float chips = .42*slGrit+.33*slChip+.36*slPatch+.27*slMacro;
float cobble = smoothstep(.11,.39,slGrit + .43*slChip);
float darkStone = smoothstep(.1,.41,-slGrit+.31*slChip);
float hollow = saturate(.42-.74*slMacro-.53*slPatch-.12*slChip);
float3 gravel = lerp(float3(.158,.149,.130),float3(.137,.118,.094),track)
              *max(.24,1.+chips*.63+.32*slSand+.49*cobble-.39*darkStone);
float3 fines = float3(.095,.074,.048)*(1.+.71*slGrit+.25*slChip);
gravel = lerp(gravel,fines,track*.53*smoothstep(.24,.8,hollow));
float pat = saturate(.54+.61*slMacro+.49*slPatch+.36*slChip-.24*canopyShade);
float3 lawn = lerp(float3(.016,.047,.012),float3(.091,.172,.032),pat);
float wear = smoothstep(.19,.51,.61*slPatch+.54*slMacro+.36*slChip+.14*canopyShade);
float3 dry = float3(.148,.145,.053)*(1.+.35*slPatch);
float3 turf = lerp(lawn,dry,.43*wear);
// Fine blade tips turn into a diffuse hue variation in the middle distance.
float blade = smoothstep(.12,.41,slGrit+.31*slChip+.24*slSand);
turf *= .91+.31*blade+.17*slPatch;
float litter = canopyShade*smoothstep(.19,.47,slGrit+.32*slChip);
turf = lerp(turf,float3(.124,.066,.021),.65*litter)
     * max(.32,1.+.72*slGrit+.58*slSand+.33*slChip);
wet = lerp(wet,slRain*smoothstep(.34,.91,hollow),track)*(1.-leaf*.92);
StoneNormal=normalize(float3(slRelief*lerp(.96+.87*leaf,.26,cover)*(1.-wet*.74),1.));
StoneRough=saturate(lerp(.76-.46*wet+.13*slChip,.87-.055*wear,leaf));
StoneAO=saturate(.98-.21*joint*cover-.10*leaf-.09*canopyShade+.05*slGrit-.08*darkStone);
return lerp(lerp(gravel,turf,leaf),grey,cover)*(1.-.32*wet);
"""
    if family == "lamp":
        return field + """
StoneNormal = normalize(float3(.025*slRelief,1.));
StoneRough = .23;
StoneAO = 1.;
Radiance = float3(1.,.52,.19)*RainAmount*(1.+.05*slGrit);
return float3(.87,.51,.17);
"""
    if family in ("ash", "oak", "iron", "plaster", "plaster2"):
        if family == "iron":
            return field + """
float slRust=smoothstep(.15,.46,slMacro*.58+slPatch*.33+slChip*.45+slGrit*.3);
StoneNormal=normalize(float3(slRelief*(.24+slRust*.44),1.));
StoneRough=clamp(.33+.24*slRust+.16*slGrit,.21,.77);
StoneAO=1.-.25*slRust;
return lerp(float3(.047,.049,.042),float3(.131,.052,.021),slRust);
"""
        if family in ("plaster", "plaster2"):
            base = ".38,.343,.265" if family == "plaster" else ".24,.244,.215"
            return field + f"""
float slWeather=smoothstep(.08,.35,slMacro*.49+slPatch*.40+slChip*.24+.2*slGrit);
float slSeep=smoothstep(.29,.48,slMacro+.15*slGrit+.09*slPatch);
StoneNormal=normalize(float3(slRelief*.6,1.));
StoneAO=1.-.13*slWeather;
StoneRough=saturate(.8+.2*slGrit-.19*slSeep);
return float3({base})*(1.+.15*slPatch+.13*slChip+.25*slGrit-.18*slWeather-.13*slSeep);
"""
        base = ".117,.047,.018" if family == "oak" else ".033,.099,.072"
        return field + f"""
float slRing=sin(StoneUV.x*287.+slPatch*8.3+slChip*2.1+.24*sin(StoneUV.y*4.));
float slGrain=slRing*(1.-smoothstep(.002,.016,slPx));
float slDust=smoothstep(.10,.41,slPatch*.7+slChip*.6+slGrit*.35);
StoneNormal=normalize(float3(.026*slGrain,0.,1.)+float3(slRelief*.26,0.));
StoneRough=saturate(.43+.09*slGrain+.19*slDust+.12*slSand);
StoneAO=.96;
return float3({base})*(1.+.29*slGrain+.28*slMacro+.31*slDust+.2*slSand);
"""
    if family == "ground":
        # Fine gravel with a silty matrix, scattered dark chips and lighter fines.
        return field + """
float slBed = .39*slMacro + .36*slPatch + .25*slChip;
float slStone = slGrit + .41*slChip + .27*slSand;
float slMineral = smoothstep(.055,.35,slStone);
float slFines = smoothstep(-.05,.32,-slStone);
float slHollow = saturate(.57 - .95*slBed - .33*slPatch - .12*slGrit);
float slDamp = slRain*(.5+.5*slHollow);
float slSheet = smoothstep(.72,.94,slRain*slHollow);
float3 slBaseRGB = lerp(float3(.096,.086,.073),float3(.117,.116,.113),
                       saturate(.52 + slMacro*.73 + slChip*.64));
float slLevel = 1.+.27*slBed+.22*slChip+.59*slMineral-.39*slFines+.53*slSand;
StoneNormal = normalize(float3(slRelief*(1.48-1.33*slSheet),1.));
StoneRough = lerp(clamp(.83-.36*slDamp+.12*slFines-.11*slMineral+.16*slSand,
                         .31,.96),.145,slSheet);
StoneAO = saturate(.965-.18*slFines-.045*slHollow+.06*slSand);
return slBaseRGB*max(.31,slLevel)*(1.-.46*slDamp);
"""

    if family not in ("roof", "stone", "facade"):
        raise ValueError(family)
    roof = family == "roof"
    width = ".177,.157" if roof else (".152,.123" if paving else ".765,.317")
    field += f"""
float2 slSize = float2({width});
float2 slGrid = (StoneUV + float2(slChip,slPatch)*.0035
                  + float2(slSand,slGrit)*.0025) / slSize;
float slPaving = {1 if paving else 0}.0;
slGrid.y += slPaving*(.21*sin(StoneUV.x*1.46+slMacro*1.3)+.09*slPatch+.04*slChip);
float slRow = floor(slGrid.y);
float slSkew = frac(sin(slRow*23.116)*351.21)-.5;
slGrid.x *= 1.+slPaving*.21*slSkew;
slGrid.x += frac(slRow*.5)+slSkew*(.17+.39*slPaving)+.055*slPaving*slChip;
int2 slBlock = int2(floor(slGrid));
uint slHash = ((uint(slBlock.x)+104729u)*0x8da6b343u) ^ ((uint(slBlock.y)+65537u)*0xd8163841u) ^ 66107u;
slHash = (slHash ^ (slHash >> 16u))*0x7feb352du;
slHash = (slHash ^ (slHash >> 15u))*0x846ca68bu;
slHash ^= slHash >> 16u;
float slTile = (float(slHash >> 8u)*(1./16777216.)-.5)
             * (1.-smoothstep(.37,1.,slPx/slSize.y));
float2 slQ = frac(slGrid)-.5;
float2 slMM = (.5-abs(slQ))*slSize*1000.;
float slFilter = max(.7,slPx*500.);
float slDetail = 1.-smoothstep(.017,.09,slPx);
"""
    if roof:
        return field + """
float slLip = max(0.,slMM.y - 6.*abs(slQ.x)*abs(slQ.x));
float2 slD = float2(slMM.x,slLip);
float2 slSeams = 1.-smoothstep(1.7-slFilter,4.5+slFilter,slD);
float slJoin = max(slSeams.x,.94*slSeams.y)*slDetail;
float slCurve = slQ.x*(.47-.9*slQ.x*slQ.x);
float2 slRim = float2(.19,.39)*sign(slQ)*(1.-smoothstep(1.,14.,slD));
float2 slSlope = .62*slRelief+(slRim+float2(slCurve,-.076))*slDetail;
float slPatina = smoothstep(.03,.37,.46*slMacro+.56*slPatch+.48*slChip+.13*slGrit);
float slWet = slRain*saturate(.76+.35*slPatch+.19*slJoin);
float3 slClay = lerp(float3(.103,.031,.018),float3(.277,.087,.047),.5+slTile);
slClay = lerp(slClay,float3(.067,.052,.039),.58*slPatina);
StoneNormal = normalize(float3(slSlope,1.));
StoneRough = clamp(.72-.41*slWet+.11*slPatina+.17*slJoin+.12*slGrit,.23,.95);
StoneAO = 1.-.44*slJoin;
return slClay*(1.-.38*slWet)*(1.-.47*slJoin)*(1.+.28*slChip+.21*slGrit+.19*slSand);
"""

    if family == "facade":
        # Berner sandstone and lime render. Texture relief comes from the installed
        # masonry library. Blocks, mortar, capillary moisture and salt are local.
        return field + """
float heightM = max(0.,WallBand.x);
float eaveM = max(0.,WallBand.y);
float dye = saturate(WallAspect.x);
float wind = saturate(WallAspect.y);
float plinthEdge = .55 + .43*frac(7.31*dye);
float plinth = 1.-smoothstep(plinthEdge-.02-slPx,plinthEdge+.02+slPx,heightM);
float renderCoat = smoothstep(.39,.66,dye)*(1.-plinth);
float stoneLuma = dot(SurfaceTone.rgb,float3(.21,.72,.07));
float pores = clamp(stoneLuma-.35,-.25,.37);
float carved = smoothstep(.11,.45,.44*slChip+.68*slGrit+.52*pores+.31*slSand);
float2 arris = slMM - carved*6.8 + slPatch*1.65;
float nearEdge = min(arris.x,arris.y);
float2 bevel = sign(slQ)*(1.-smoothstep(1.,14.,arris))*slDetail;
float chips = (1.-smoothstep(4.,31.,nearEdge))*carved*slDetail;
float baseMask = 1.-smoothstep(.05,.72,heightM);
float roofShade = 1.-smoothstep(.02,.87,eaveM);
float splash = 1.-smoothstep(.09,.84,heightM-.36*slMacro-.22*slPatch-.13*slChip);
float drip = saturate(Runoff.r*.88+.25*slMacro+.13*slChip);
float washed = smoothstep(-.24,.42,slMacro*.67+slChip*.31+slPatch*.42+.25*pores);
float seam = (1.-smoothstep(1.9-slFilter,5.4+slFilter,nearEdge))*slDetail;
float leach = smoothstep(.20,.49,splash)*(1.-smoothstep(.54,.87,splash))*washed;
float spall = smoothstep(.24,.50,.42*slPatch+.34*slChip+.22*slGrit+.25*drip+.16*splash);
float bare = 1.-renderCoat*(1.-spall);
float joint = seam*bare;
float waterLoad = slRain*saturate(.13+.54*wind+.39*splash+.34*drip+.26*joint)*(1.-.72*roofShade);
float dirt = saturate(.19*washed+.5*splash*washed+.39*drip+.24*baseMask+.23*chips);
float3 molasse = lerp(float3(.183,.171,.133),float3(.256,.222,.166),frac(2.77*dye));
float3 renderHue = lerp(float3(.292,.271,.234),float3(.39,.292,.195),smoothstep(.67,.92,dye));
renderHue = lerp(renderHue,float3(.256,.254,.212),smoothstep(.91,.99,dye));
float3 wall = lerp(renderHue,molasse,bare);
wall *= 1. + .23*pores + .18*slPatch + .115*slChip + .136*slSand + .218*slTile*bare;
wall = lerp(wall,float3(.107,.118,.096),.74*dirt);
wall += float3(.052,.049,.042)*leach*(1.-waterLoad);
float2 relief = slRelief*.53 + StonePits.xy*(.17+.25*bare) + bevel*(.21+.22*chips)*bare;
StoneNormal = normalize(float3(relief,1.));
StoneRough = clamp(.786+.084*joint+.09*slGrit+.094*spall-.372*waterLoad-.062*plinth,.32,.975);
StoneAO = saturate(.994-.36*joint-.21*baseMask-.162*roofShade-.089*chips);
return max(float3(.018,.016,.013),wall)*(1.-.31*joint-.15*plinth-.085*chips)*(1.-.37*waterLoad);
"""

    base = ".123,.118,.109" if paving else ".201,.162,.108"
    return field + f"""
float slChipped = smoothstep(.12,.39,slGrit+.43*slChip+.24*slSand);
float slRound=length(max(0.,float2(12.,12.)-slMM));
float slLoss = slChipped*7.4+slChip*2.1+slPaving*(max(0.,slRound-9.)+1.4*slPatch);
float slEdge = min(slMM.x,slMM.y)-slLoss;
float slJoint = (1.-smoothstep(1.9-slFilter,5.8+slFilter,slEdge))*slDetail;
float2 slBevel = sign(slQ)*(1.-smoothstep(2.,13.,slMM-slLoss))*slDetail;
float slWear = slChipped*(1.-smoothstep(5.,20.,slEdge))*slDetail;
float slBedding = sin((StoneUV.y+.011*slPatch+.007*slChip)*183.+slTile*7.)
                  * (1.-smoothstep(.006,.029,slPx));
float slStain = smoothstep(-.04,.34,slMacro*.73+slPatch*.54+slChip*.23+.11*slGrit);
float slWet = slRain*saturate(.75+.26*slPatch+.24*slJoint+.19*slStain);
float slSheet = {1 if paving else 0}.0*smoothstep(.535,.784,
    slRain*(.51-.82*slMacro+.29*slPatch+.14*slChip+.12*slJoint));
float2 slSlope = slBevel*(.21+.19*slWear)+slRelief*(.74+.47*slWear);
slSlope.y += slBedding*.019;
slSlope += slPaving*slDetail*(slQ*.17+float2(.21*slTile,.06*slMacro));
float3 slRock = float3({base})*lerp(float3(.943,.962,1.),float3(1.05,1.,.94),slTile+.5);
float slTone = 1.+(.255+.5*slPaving)*slTile+.21*slPatch+.22*slChip+.24*slGrit+.29*slSand
              +.045*slBedding-.25*slStain-.39*slJoint-.16*slWear;
StoneNormal = normalize(float3(slSlope*(1.-slSheet*.976),1.));
StoneRough = lerp(clamp(.79-.37*slWet+.13*slWear+.09*slJoint+.12*slGrit,.245,.95),.072,slSheet);
StoneAO = saturate(.99-.42*slJoint-.13*slWear+.04*slGrit);
return slRock*max(.24,slTone)*(1.-.34*slWet)*(1.-.29*slSheet);
"""


def prop(obj, **settings):
    for key, value in settings.items():
        obj.set_editor_property(key, value)
    return obj


def material(name, paving=False, family="stone", revision=None):
    name += ("_V5" if family in ("aare","gasse") else "_V4" if family in
             ("forecourt","hallfloor","stripe","tram","interior","footway") else "_V3")
    path = ROOT + "/" + name
    if A.does_asset_exist(path):
        asset = A.load_asset(path)
        if not isinstance(asset, u.Material):
            raise RuntimeError("Unexpected existing asset " + path)
        if not revision or A.get_metadata_tag(asset, "SL.SurfaceRevision") == revision:
            return asset
        # Keep the package and all references. Only the registered generated
        # graphs opt into migration. The caller saves nothing if a node fails.
        mat = asset
        M.delete_all_material_expressions(mat)
    else:
        tools = u.AssetToolsHelpers.get_asset_tools()
        mat = tools.create_asset(name, ROOT, u.Material, u.MaterialFactoryNew())
        if not mat:
            raise RuntimeError(path)

    def node(cls, x, y):
        return M.create_material_expression(mat, cls, x, y)

    uv = node(u.MaterialExpressionTextureCoordinate, -960, -180)
    rain = prop(node(u.MaterialExpressionScalarParameter, -960, 120),
                parameter_name="Wetness", default_value=.08 if family == "tram" else .84)
    inputs = [("StoneUV", uv), ("RainAmount", rain)]
    if family in ('river', 'aare', 'basin'):
        inputs.append(('FlowTime', node(u.MaterialExpressionTime, -960, 380)))
    if family == 'aare':
        inputs.append(('RiverPosition', node(u.MaterialExpressionWorldPosition, -960, 580)))
    if family == 'commons':
        inputs.append(('Canopy', prop(node(u.MaterialExpressionTextureCoordinate, -960, 380), coordinate_index=1)))
    if family in ('shop', 'pane', 'pane2'):
        inputs.append(('GlassPosition', node(u.MaterialExpressionWorldPosition, -960, 570)))
    if family in ('shop', 'pane', 'pane2', 'interior', 'basin'):
        inputs.append(('Gaze', node(u.MaterialExpressionCameraVectorWS, -960, 380)))
    if family == 'facade':
        for idx, label in enumerate(('WallBand', 'WallAspect'), start=1):
            inputs.append((label, prop(node(u.MaterialExpressionTextureCoordinate, -960, 130+idx*142),
                                      coordinate_index=idx)))
        textures = (('SurfaceTone', '/Game/MeshRift_CW_MaterialPackSample/Textures/ChiseledTexturePack/Chiselled_Smooth_Damaged/T_Chiselled_Smooth_Damaged_BC', .35, 'COLOR'),
                    ('StonePits', '/Game/MeshRift_CW_MaterialPackSample/Textures/ChiseledTexturePack/Chiselled_Smooth_Damaged/T_Chiselled_Smooth_Damaged_N', .35, 'NORMAL'),
                    ('Runoff', '/Game/CitySampleBuildings/Textures/SurfaceFeature/T_GrimeDrip_Breakup_Mask', .139, 'ALPHA'))
        for idx, (label, stem, freq, fmt) in enumerate(textures):
            texture = A.load_asset(stem)
            if not isinstance(texture, u.Texture2D):
                raise RuntimeError("Missing masonry input " + stem)
            if fmt == 'COLOR' and not texture.get_editor_property('srgb'):
                fmt = 'LINEAR_COLOR'
            if texture.get_editor_property('virtual_texture_streaming'):
                raise RuntimeError("Use non-virtual masonry textures with this project: " + stem)
            y = 676+270*idx
            repeat = prop(node(u.MaterialExpressionConstant, -1590, y), r=freq)
            local = node(u.MaterialExpressionMultiply, -1340, y)
            sample = prop(node(u.MaterialExpressionTextureSample, -1060, y),
                          texture=texture, sampler_type=getattr(u.MaterialSamplerType, 'SAMPLERTYPE_'+fmt))
            if not (M.connect_material_expressions(uv, "", local, "A") and
                    M.connect_material_expressions(repeat, "", local, "B") and
                    M.connect_material_expressions(local, "", sample, "Coordinates")):
                raise RuntimeError("Cannot connect stone sample " + label)
            inputs.append((label, sample))
    if family == 'interior':
        inputs.append(('Evening', prop(node(u.MaterialExpressionScalarParameter, -960, 240),
                                       parameter_name="Twilight", default_value=0.)))
        for i, channel in enumerate(("PaneUV", "PaneAxis", "PaneSize"), start=1):
            inputs.append((channel, prop(node(u.MaterialExpressionTextureCoordinate, -960, 400+i*126),
                                         coordinate_index=i)))
        inputs.append(('PaneColour', node(u.MaterialExpressionVertexColor, -960, 940)))
        base = "/Game/AdvancedGlassPack/Textures/"
        for key, stem, repeat, row in (("GrimeTex", "DirtMask/T_DirtMask_03", .51, 1120),
                                        ("DropTex", "RainMask/T_RainDroplets_M", 1.27, 1380)):
            asset = A.load_asset(base + stem)
            if not isinstance(asset, u.Texture2D):
                raise RuntimeError("Missing glazing mask " + stem)
            scale = prop(node(u.MaterialExpressionConstant, -1560, row), r=repeat)
            tiled = node(u.MaterialExpressionMultiply, -1370, row)
            mode = u.MaterialSamplerType
            source = mode.SAMPLERTYPE_COLOR if asset.get_editor_property("srgb") else mode.SAMPLERTYPE_LINEAR_COLOR
            tex = prop(node(u.MaterialExpressionTextureSample, -1120, row), texture=asset, sampler_type=source)
            if not (M.connect_material_expressions(uv, "", tiled, "A") and
                    M.connect_material_expressions(scale, "", tiled, "B") and
                    M.connect_material_expressions(tiled, "", tex, "Coordinates")):
                raise RuntimeError("Cannot connect mask " + stem)
            inputs.append((key, tex))
    if family == 'stripe':
        prop(mat, blend_mode=u.BlendMode.BLEND_MASKED, opacity_mask_clip_value=.5)
        inputs.append(('StrokeSides', prop(node(u.MaterialExpressionTextureCoordinate, -961, 350), coordinate_index=1)))
        inputs.append(('EndGaps', prop(node(u.MaterialExpressionTextureCoordinate, -961, 539), coordinate_index=2)))
        pigment = node(u.MaterialExpressionVertexColor, -951, 710)
        inputs.extend([('SwissYellow',pigment),('ZoneBlue',pigment)])
    if family in ('carriage', 'footway', 'gasse'):
        foot = family == 'footway'
        setts = family == 'gasse'
        profile = 'GasseProfile' if setts else 'WalkProfile' if foot else 'RoadProfile'
        inputs.append((profile, prop(node(u.MaterialExpressionTextureCoordinate, -960, 355), coordinate_index=1)))
        inputs.append(('GradeMask', node(u.MaterialExpressionVertexColor, -960, 485)))
        repeat = prop(node(u.MaterialExpressionConstant, -1630, 702), r=.74 if setts else .3125 if foot else .225)
        metres = node(u.MaterialExpressionMultiply, -1310, 690)
        if not (M.connect_material_expressions(uv, "", metres, "A") and
                M.connect_material_expressions(repeat, "", metres, "B")):
            raise RuntimeError("Road texture scaling unavailable")
        if setts:
            base = "/Game/A_Surface_Footstep/Environment_Assets/Textures/T_Rock_Slate_"
            maps = (("ChiselNormal", "N", 680),)
        elif foot:
            base = "/Game/A_Surface_Footstep/Environment_Assets/Textures/T_Concrete_Tiles_"
            maps = (("TileColour", "D", 680), ("TileRelief", "N", 959))
        else:
            base = "/Game/VehicleVarietyPack/Textures/TX_Asphalt_Dry_"
            maps = (("RoadChips", "Diffuse", 680), ("RoadBump", "Normal", 959))
        for key, suffix, row in maps:
            asset = A.load_asset(base + suffix)
            if not isinstance(asset, u.Texture2D):
                raise RuntimeError("Missing street texture " + base + suffix)
            mode = u.MaterialSamplerType
            source = mode.SAMPLERTYPE_NORMAL if suffix in ("Normal", "N") else (
                mode.SAMPLERTYPE_COLOR if asset.get_editor_property("srgb") else mode.SAMPLERTYPE_LINEAR_COLOR)
            sample = prop(node(u.MaterialExpressionTextureSample, -1000, row), texture=asset, sampler_type=source)
            if not M.connect_material_expressions(metres, "", sample, "Coordinates"):
                raise RuntimeError("Missing road coordinates")
            inputs.append((key, sample))
    outputs = [("StoneNormal", T.CMOT_FLOAT3, P.MP_NORMAL),
               ("StoneRough", T.CMOT_FLOAT1, P.MP_ROUGHNESS),
               ("StoneAO", T.CMOT_FLOAT1, P.MP_AMBIENT_OCCLUSION)]
    # MP_CustomData0/1 are the two clear-coat inputs on UE 5.9. Older
    # editor Python bindings may hide them or split the numeric suffix.
    if family == "tram":
        models = getattr(u, "MaterialShadingModel", None)
        coat = getattr(models, "MSM_CLEAR_COAT", None)
        base_lit = getattr(models, "MSM_DEFAULT_LIT", None)
        pins = [getattr(P, f"MP_CUSTOM_DATA{i}", getattr(P, f"MP_CUSTOM_DATA_{i}", None)) for i in (0, 1)]
        if coat is not None and base_lit is not None and all(pin is not None for pin in pins):
            try:
                prop(mat, shading_model=coat)
                family = "tramcoat"
            except (AttributeError, TypeError, RuntimeError):
                u.log_warning("SL_TRAM_DEFAULT_LIT: coat model unavailable")
        if family == "tramcoat":
            outputs.extend([("Lacquer", T.CMOT_FLOAT1, pins[0]),
                            ("LacquerRough", T.CMOT_FLOAT1, pins[1])])
    if family == "stripe":
        outputs.append(("PaintMask", T.CMOT_FLOAT1, P.MP_OPACITY_MASK))
    if family == "gasbell":
        outputs.append(("BellMetal", T.CMOT_FLOAT1, P.MP_METALLIC))
    if family in ("lamp","interior"):
        outputs.append(("Radiance", T.CMOT_FLOAT3, P.MP_EMISSIVE_COLOR))
    graph = prop(node(u.MaterialExpressionCustom, -480, -90),
                 description=name, code=shader(paving, family), output_type=T.CMOT_FLOAT3,
                 inputs=[prop(u.CustomInput(), input_name=k) for k, _ in inputs],
                 additional_outputs=[prop(u.CustomOutput(), output_name=k, output_type=t)
                                     for k, t, _ in outputs])
    for key, src in inputs:
        output = "XYZ" if key in ("RiverPosition", "GlassPosition") else "B" if key == "ZoneBlue" else "R" if key in ("GradeMask", "SwissYellow") else ""
        if not M.connect_material_expressions(src, output, graph, key):
            raise RuntimeError("Cannot connect " + key)
    for key, _, target in [("", None, P.MP_BASE_COLOR)] + outputs:
        if family == "tramcoat" and key in ("Lacquer", "LacquerRough"):
            try:
                linked = M.connect_material_property(graph, key, target)
            except (AttributeError, TypeError, RuntimeError):
                linked = False
            if not linked:
                prop(mat, shading_model=base_lit)
                u.log_warning("SL_TRAM_DEFAULT_LIT: clear-coat pins unavailable")
                break
        elif not M.connect_material_property(graph, key, target):
            raise RuntimeError("Cannot bind " + str(target))
    if family in ("pane", "pane2", "shop", "iron"):
        metal = prop(node(u.MaterialExpressionConstant, -345, 560), r=.71 if family == "iron" else .09)
        M.connect_material_property(metal, "", P.MP_METALLIC)
    M.recompile_material(mat)
    if revision:
        A.set_metadata_tag(mat, "SL.SurfaceRevision", revision)
    if not A.save_loaded_asset(mat, False):
        raise RuntimeError("Cannot save " + path)
    return mat


def daylight():
    editor = u.get_editor_subsystem(u.EditorActorSubsystem)
    existing = editor.get_all_level_actors()
    for cls, label in [(u.SkyAtmosphere, "Sky"), (u.DirectionalLight, "Sun"),
                       (u.SkyLight, "Bounce")]:
        if any(isinstance(a, cls) for a in existing):
            continue
        actor = editor.spawn_actor_from_class(
            cls, u.Vector(0, 0, 8000), u.Rotator(pitch=-33, yaw=-48, roll=0))
        if not actor:
            raise RuntimeError("Cannot spawn " + label)
        actor.set_actor_label("SL " + label)
        if cls == u.DirectionalLight:
            light = actor.get_component_by_class(u.DirectionalLightComponent)
            light.set_mobility(u.ComponentMobility.MOVABLE)
            prop(light, atmosphere_sun_light=True, intensity=28000.)
        elif cls == u.SkyLight:
            sky = actor.get_component_by_class(u.SkyLightComponent)
            sky.set_mobility(u.ComponentMobility.MOVABLE)
            sky.recapture_sky()


def refresh_surfaces(group=None):
    """Migrate only owned graphs. Preserve stable paths used by the cooker."""
    import hashlib
    groups = {
        "roads": (("Fahrbahn", "carriage"), ("Vorplatz", "forecourt")),
        "parks": (("Ufer", "commons"), ("Becken", "basin")),
        "windows": (("Fenstertiefe", "interior"), ("Shop", "shop"),
                    ("DeepGlass", "pane2"), ("Glass", "pane")),
    }
    for key in groups if group is None else (group,):
        for name, family in groups[key]:
            # Increment the graph schema when expression inputs or pins change.
            source = shader(False, family).encode("utf-8")
            revision = "2-" + hashlib.sha256(source).hexdigest()[:16]
            material("M_Bern" + name, family=family, revision=revision)


def surfaces():
    refresh_surfaces()
    for suffix, kind in [("Honey", "lamp"), ("Oak", "oak"), ("Pine", "ash"), ("Bronze", "iron"),
                         ("Glass", "pane"), ("DeepGlass", "pane2"), ("Lime", "plaster"), ("Grey", "plaster2")]:
        material("M_Bern" + suffix, family=kind)
    roof = material("M_BernClayRoof", family="roof")
    ground = material("M_BernSoil", family="ground")
    material('M_BernCommons', family='commons')
    material('M_BernUfer', family='commons')
    material('M_BernFlow', family='river')
    material('M_BernAare', family='aare')
    material('M_BernGaskessel', family='gasbell')
    material('M_BernFahrbahn', family='carriage')
    material('M_BernTrottoir', family='footway')
    material('M_BernTramlack', family='tram')
    material('M_BernGassen', family='gasse')
    material('M_BernMarkierung', family='stripe')
    material('M_BernFenstertiefe', family='interior')
    material('M_BernHaustein', family='facade')
    material('M_BernBecken', family='basin')
    material('M_BernVorplatz', family='forecourt')
    material('M_BernHallenboden', family='hallfloor')
    material('M_BernShop', family='shop')
    return roof, ground


def build():
    wall = material("M_BernSandstone", False)
    paving = material("M_BernSetts", True)
    daylight()
    return wall, paving


if __name__ == "__main__":
    build()
