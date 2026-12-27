"""Build in a new UE 5.9 editor level. UV0 units are metres. Caller saves the map."""
import unreal as u

ROOT = "/Game/Seekerland/Materials"
M = u.MaterialEditingLibrary
A = u.EditorAssetLibrary
T = u.CustomMaterialOutputType
P = u.MaterialProperty


def shader(paving, family="stone"):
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
    for i, (key, freq, c, s, bump) in enumerate(layers):
        field += f"""
float {key};
{{
    float2 slAxis = float2({c},{s});
    float2 slCross = float2(-slAxis.y,slAxis.x);
    float2 slT = float2(dot(StoneUV,slAxis),dot(StoneUV,slCross))*{freq};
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

    if family not in ("roof", "stone"):
        raise ValueError(family)
    roof = family == "roof"
    width = ".177,.157" if roof else (".17,.115" if paving else ".765,.317")
    field += f"""
float2 slSize = float2({width});
float2 slGrid = (StoneUV + float2(slChip,slPatch)*.0035
                  + float2(slSand,slGrit)*.0025) / slSize;
float slRow = floor(slGrid.y);
slGrid.x += frac(slRow*.5);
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

    base = ".123,.118,.109" if paving else ".201,.162,.108"
    return field + f"""
float slChipped = smoothstep(.12,.39,slGrit+.43*slChip+.24*slSand);
float slLoss = slChipped*6.4+slChip*1.7;
float slEdge = min(slMM.x,slMM.y)-slLoss;
float slJoint = (1.-smoothstep(1.9-slFilter,5.8+slFilter,slEdge))*slDetail;
float2 slBevel = sign(slQ)*(1.-smoothstep(2.,13.,slMM-slLoss))*slDetail;
float slWear = slChipped*(1.-smoothstep(5.,20.,slEdge))*slDetail;
float slBedding = sin((StoneUV.y+.011*slPatch+.007*slChip)*183.+slTile*7.)
                  * (1.-smoothstep(.006,.029,slPx));
float slStain = smoothstep(-.04,.34,slMacro*.73+slPatch*.54+slChip*.23+.11*slGrit);
float slWet = slRain*saturate(.75+.26*slPatch+.24*slJoint+.19*slStain);
float slSheet = {1 if paving else 0}.0*smoothstep(.63,.98,
    slRain*(.59-.85*slMacro+.27*slPatch+.16*slChip));
float2 slSlope = slBevel*(.21+.19*slWear)+slRelief*(.74+.47*slWear);
slSlope.y += slBedding*.019;
float3 slRock = float3({base})*lerp(float3(.943,.962,1.),float3(1.05,1.,.94),slTile+.5);
float slTone = 1.+.33*slTile+.15*slPatch+.16*slChip+.19*slGrit+.23*slSand
              +.045*slBedding-.33*slStain-.27*slJoint-.16*slWear;
StoneNormal = normalize(float3(slSlope*(1.-slSheet*.94),1.));
StoneRough = lerp(clamp(.79-.37*slWet+.13*slWear+.09*slJoint+.12*slGrit,.27,.95),.13,slSheet);
StoneAO = saturate(.99-.42*slJoint-.13*slWear+.04*slGrit);
return slRock*max(.29,slTone)*(1.-.33*slWet);
"""


def prop(obj, **settings):
    for key, value in settings.items():
        obj.set_editor_property(key, value)
    return obj


def material(name, paving=False, family="stone"):
    name += "_V2"
    path = ROOT + "/" + name
    if A.does_asset_exist(path):
        asset = A.load_asset(path)
        if not isinstance(asset, u.Material):
            raise RuntimeError("Unexpected existing asset " + path)
        return asset
    tools = u.AssetToolsHelpers.get_asset_tools()
    mat = tools.create_asset(name, ROOT, u.Material, u.MaterialFactoryNew())
    if not mat:
        raise RuntimeError(path)

    def node(cls, x, y):
        return M.create_material_expression(mat, cls, x, y)

    uv = node(u.MaterialExpressionTextureCoordinate, -960, -180)
    rain = prop(node(u.MaterialExpressionScalarParameter, -960, 120),
                parameter_name="Wetness", default_value=.84)
    inputs = [("StoneUV", uv), ("RainAmount", rain)]
    outputs = [("StoneNormal", T.CMOT_FLOAT3, P.MP_NORMAL),
               ("StoneRough", T.CMOT_FLOAT1, P.MP_ROUGHNESS),
               ("StoneAO", T.CMOT_FLOAT1, P.MP_AMBIENT_OCCLUSION)]
    graph = prop(node(u.MaterialExpressionCustom, -480, -90),
                 description=name, code=shader(paving, family), output_type=T.CMOT_FLOAT3,
                 inputs=[prop(u.CustomInput(), input_name=k) for k, _ in inputs],
                 additional_outputs=[prop(u.CustomOutput(), output_name=k, output_type=t)
                                     for k, t, _ in outputs])
    for key, src in inputs:
        if not M.connect_material_expressions(src, "", graph, key):
            raise RuntimeError("Cannot connect " + key)
    for key, _, target in [("", None, P.MP_BASE_COLOR)] + outputs:
        if not M.connect_material_property(graph, key, target):
            raise RuntimeError("Cannot bind " + str(target))
    M.recompile_material(mat)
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


def surfaces():
    roof = material("M_BernClayRoof", family="roof")
    ground = material("M_BernSoil", family="ground")
    return roof, ground


def build():
    wall = material("M_BernSandstone", False)
    paving = material("M_BernSetts", True)
    daylight()
    return wall, paving


if __name__ == "__main__":
    build()
