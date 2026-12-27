"""Build in a new UE 5.9 editor level. UV0 units are metres. Caller saves the map."""
import unreal as u

ROOT = "/Game/Seekerland/Materials"
M = u.MaterialEditingLibrary
A = u.EditorAssetLibrary
T = u.CustomMaterialOutputType
P = u.MaterialProperty


def shader(paving, family="stone"):
    # Small blocks for setts, larger courses for the pale sandstone.
    size = ".17,.115" if paving else ".78,.33"
    base = ".155,.154,.148" if paving else ".32,.302,.232"
    noise = ""
    for name, scales in [("basin", ".74,.83" if paving else "2.9,.39"),
                         ("grain", "14.9,19.4"), ("pore", "165.,153.")]:
        noise += f"""
float {name};
{{
    float2 t = StoneUV * float2({scales});
    float2 b = floor(t);
    float2 a = frac(t);
    a = a*a*(3.0-2.0*a);
    float4 x = b.x + float4(0,1,0,1);
    float4 y = b.y + float4(0,0,1,1);
    float4 h = frac(x*.1031 + y*.11369);
    h = frac((h+19.19)*h*37.45);
    {name} = lerp(lerp(h.x,h.y,a.x),lerp(h.z,h.w,a.x),a.y);
}}
"""
    field = noise + """
float pixelM = max(length(fwidth(StoneUV)), .00001);
float fine = 1.0-smoothstep(.001,.008,pixelM);
float detail = 1.0-smoothstep(.014,.085,pixelM);
float humidity = saturate(RainAmount);
float micro = (pore-.5)*fine;
float fleck = (grain-.5)*detail;
"""
    if family == "ground":
        # Soil and moss meet at damp shaded seams, without a paving grid.
        return field + """
float hollows = smoothstep(.28,.81,basin + fleck*.33);
float moss = smoothstep(.32,.79,basin + fleck*.49 + micro*.16);
float3 earth = lerp(float3(.17,.097,.056),float3(.080,.105,.035),moss);
float soak = humidity*(.46+.54*hollows);
float film = smoothstep(.78,.95,soak+.09*fleck)*(1.-.75*moss);
float2 slope = float2(fleck*.32+micro*.16,micro*.20-fleck*.18);
StoneNormal = normalize(float3(slope*(1.-film*.93),1.));
StoneRough = lerp(clamp(.89-.32*soak+.14*micro,.35,.97),.17,film);
StoneAO = saturate(.94-.12*hollows+.09*fleck);
return earth*(1.-.42*soak)*(1.+.37*micro+.28*fleck);
"""
    if family == "roof":
        # Clay plain tiles. UV V increases down the pitch on dressed roofs.
        return field + """
float2 grid = StoneUV / float2(.175,.155);
grid.x += .5*floor(grid.y);
float2 cell = floor(grid);
float2 q = frac(grid)-.5;
float seed = frac(dot(cell,float2(.1031,.11369)));
seed = frac((seed+19.19)*seed*37.45);
float2 lip = smoothstep(.414,.50,abs(q))*detail;
float seam = max(lip.x,lip.y);
float wet = humidity*(.61+.32*basin+.07*seam);
float2 slope = sign(q)*lip*float2(.16,.31)+float2(q.x*.16*detail+.08*micro, .07*fleck);
StoneNormal = normalize(float3(slope,1.));
StoneRough = clamp(.76-.40*wet+.09*fleck+.12*seam,.26,.94);
StoneAO = 1.-.39*seam;
float3 clay = lerp(float3(.165,.050,.030),float3(.337,.115,.057),
                   lerp(.5,seed,detail));
return clay*(1.-.32*wet)*(1.-.29*seam)*(.90+.19*basin+.15*micro+.08*fleck);
"""
    if family != "stone":
        raise ValueError(family)
    return field + f"""
float2 sizeM = float2({size});
float2 grid = (StoneUV + (grain-.5)*.005) / sizeM;
grid.x += .5 * floor(grid.y);
float2 cell = floor(grid);
float2 q = frac(grid) - .5;
float2 mm = (.5-abs(q))*sizeM*1000.;
float seed = frac(dot(cell,float2(.1031,.11369)));
seed = frac((seed+19.19)*seed*37.45);
float joint = (1.-smoothstep(1.,6.,min(mm.x,mm.y)))*detail;
float wet = saturate(humidity*(.45 + .78*basin + .3*joint + .11*grain));
float film = {1 if paving else 0}.0 * smoothstep(.57,.76,
    humidity*(basin + .15*grain + .06*seed)) * (1.-.6*joint);
float albedo = 1.+.23*(seed-.5)*detail+.12*fleck+.115*micro+.13*(basin-.5);
float2 bevel = sign(q)*(1.-smoothstep(2.,11.,mm))*detail;
float2 slope = .25*bevel + float2(micro* .19, fleck* .15 - micro* .06);
StoneNormal = normalize(float3(slope*(1.-film*.94),1.));
StoneRough = lerp(clamp(.81-.38*wet+.11*fleck+.08*micro,.31,.95),.105,film);
StoneAO = 1.-.36*joint;
return float3({base})*albedo*(1.-.34*wet)*(1.-.29*joint);
"""


def prop(obj, **settings):
    for key, value in settings.items():
        obj.set_editor_property(key, value)
    return obj


def material(name, paving=False, family="stone"):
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
