"""Opt-in local Bern inspection. An ordinary editor launch does no generation."""
from pathlib import Path
import sys


def requested(root, command_line):
    request = root / "Saved/PlayBern"
    if any(flag in command_line.lower() for flag in
           ("-run=", "-game", "-server", "-unattended", "-executepythonscript", "-nullrhi", "-execcmds")):
        return False
    return (request.is_dir() and request.resolve() == request and not any(p.name not in (".DS_Store", "with_play") for p in request.iterdir())
            and (root / "Seekerland.uproject").is_file())


def timing(intervals):
    """Wall clock between editor ticker calls. Includes editor scheduling and background stalls."""
    if len(intervals) != 120 or min(intervals) <= 0:
        raise ValueError("Expected 120 positive editor tick intervals")
    values = sorted(intervals)
    return {"intervals": len(values), "elapsed_s": round(sum(values), 3),
            "ticks_s": round(len(values)/sum(values), 2),
            "median_ms": round(500*(values[59]+values[60]), 2),
            "p95_ms": round(1000*values[113], 2),
            "p99_ms": round(1000*values[118], 2),
            "max_ms": round(1000*values[119], 2)}



def check_duel(u, root):
    # Explicit empty directory enables a single local two-world PIE integration test.
    request = root / 'Saved/TestBernDuel'
    cmd = u.SystemLibrary.get_command_line().lower()
    if not (u.is_editor() and request.is_dir() and request.resolve()==request
            and not any(p.name!='.DS_Store' for p in request.iterdir())
            and (root/'Seekerland.uproject').is_file()):
        return False
    if any(flag in cmd for flag in ('-game','-server','-run=','-unattended','-nullrhi','-execcmds','-executepythonscript')):
        return False
    from time import monotonic
    import traceback
    levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
    editor=u.get_editor_subsystem(u.UnrealEditorSubsystem)
    saves=u.EditorLoadingAndSavingUtils
    report=request/'result.txt'
    deadline=monotonic()+180.
    start=None
    todo=[(2.,1),(4.,1),(6.,2),(10.,0),(23.,-3),(26.,107),(29.,106)]
    def note(s):
        u.log('SL_PIE '+s)
        with report.open('a',encoding='utf8') as f:
            f.write(s+'\n')
    def play(dt):
        nonlocal start
        try:
            if monotonic()>deadline: raise TimeoutError('PIE timeout')
            if not levels.is_in_play_in_editor(): return True
            worlds=u.EditorLevelLibrary.get_pie_worlds(False)
            if len(worlds)!=2: return True
            pawns=[u.GameplayStatics.get_player_pawn(w,0) for w in worlds]
            if not all(p and p.get_class().get_name()=='SLRunner' for p in pawns): return True
            players=[p for p in pawns if not p.has_authority()]
            if len(players)!=1: return True
            guest=players[0]
            def snapshot():
                for p in pawns:
                    pos=p.get_actor_location()
                    note('authority=%s x=%.1f y=%.1f z=%.1f' % (p.has_authority(),pos.x,pos.y,pos.z))
            if start is None:
                if (pawns[0].get_actor_location()-pawns[1].get_actor_location()).length()<15000: return True
                start=monotonic(); note('Both pawns in play'); snapshot()
            age=monotonic()-start
            if todo and age>=todo[0][0]:
                _,contract=todo.pop(0)
                note('Guest input %d at %.1fs' % (contract,age))
                guest.call_method('ServerAction',(contract,))
            if age<33.: return True
            snapshot(); note('Review SL_DUEL, SL_CONTRACT, SL_BEARING and SL_TRIP in the game log')
            levels.editor_request_end_play()
        except Exception:
            note(traceback.format_exc())
        return False
    def boot(dt):
        try:
            if monotonic()>deadline: raise TimeoutError('editor timeout')
            if u.AssetRegistryHelpers.get_asset_registry().is_loading_assets(): return True
            if levels.is_in_play_in_editor() or saves.get_dirty_map_packages() or saves.get_dirty_content_packages(): return False
            if editor.get_editor_world().get_path_name()!='/Engine/Maps/Entry.Entry': return False
            with report.open('x') as f: f.write('Local PIE duel\n')
            if not levels.load_level('/Game/Seekerland/Generated/Bern'): raise ValueError('Bern map missing')
            config=levels.get_play_settings()
            config.set_editor_property('play_net_mode',u.PlayNetMode.PIE_LISTEN_SERVER)
            config.set_editor_property('launch_separate_server',False)
            config.set_editor_property('play_number_of_clients',2)
            config.set_editor_property('run_under_one_process',True)
            levels.editor_request_begin_play_with_settings(config)
            note('Requested local listen-server and one client')
            u.register_ticker_callback(play,.35)
        except Exception:
            note(traceback.format_exc())
        return False
    u.register_ticker_callback(boot,2.)
    return True

def import_platz(u, root):
    """Opt in by staging the two licensed GLBs locally. Never replace existing assets."""
    folder = root / 'Saved/MuensterFab'
    sources = {'Pigeon': 'gascogne_pigeon_bird_lowpoly_free.glb',
               'Slab': 'historic_medieval_churchruin_floor_stone_slab_12_xjvkbet_mid.glb'}
    if not u.is_editor() or any(flag in u.SystemLibrary.get_command_line().lower() for flag in
        ('-run=', '-game', '-server', '-unattended', '-executepythonscript', '-nullrhi', '-execcmds')):
        return
    if not all((folder / name).is_file() and (folder / name).resolve() == folder / name
               for name in sources.values()) or (folder / 'imported.txt').exists():
        return

    def run(dt):
        import traceback
        try:
            meshes = []
            lib = u.EditorAssetLibrary
            for key, filename in sources.items():
                destination = '/Game/Seekerland/Platz/' + key
                if not lib.does_directory_exist(destination) or not lib.list_assets(destination):
                    task = u.AssetImportTask()
                    for prop, value in [('filename', str(folder / filename)), ('destination_path', destination),
                                        ('automated', True), ('save', True), ('replace_existing', False)]:
                        task.set_editor_property(prop, value)
                    u.log('SL_PLATZ_IMPORT ' + key)
                    u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
                for path in lib.list_assets(destination):
                    obj = u.load_asset(path)
                    if isinstance(obj, u.StaticMesh):
                        meshes.append(obj.get_path_name())
                        u.log('SL_PLATZ_MESH ' + meshes[-1] + ' ' + str(obj.get_bounding_box()))
                    elif isinstance(obj, u.Texture2D) and obj.get_editor_property('max_texture_size') == 0:
                        obj.set_editor_property('max_texture_size', 1024 if key == 'Pigeon' else 2048)
                        lib.save_loaded_asset(obj)
            if all(any('/Platz/' + k + '/' in m for m in meshes) for k in sources):
                with (folder / 'imported.txt').open('x') as report:
                    report.write('\n'.join(meshes))
        except Exception:
            u.log_error(traceback.format_exc())
        return False

    u.register_ticker_callback(run, 2.0)


def arm():
    import unreal as u
    root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
    if check_duel(u,root): return
    import_platz(u, root)
    if not u.is_editor() or not requested(root, u.SystemLibrary.get_command_line()):
        return

    from time import monotonic
    import traceback
    deadline = monotonic() + 120
    levels = u.get_editor_subsystem(u.LevelEditorSubsystem)
    editor = u.get_editor_subsystem(u.UnrealEditorSubsystem)
    saves = u.EditorLoadingAndSavingUtils
    report = root / "Saved/PlayBern/inspection.txt"

    def check_view(dt):
        try:
            world = editor.get_game_world()
            if not world or not levels.is_in_play_in_editor():
                return False
            pawn = u.GameplayStatics.get_player_pawn(world, 0)
            if not pawn or pawn.get_class().get_name() != "SLRunner":
                raise RuntimeError("No possessed Seekerland runner")
            u.SystemLibrary.execute_console_command(world, "Shot filename=BernSurvey")
            actors = u.GameplayStatics.get_all_actors_of_class(world, u.Actor)
            cells = [a.get_component_by_class(u.ProceduralMeshComponent) for a in actors]
            cells = [c for c in cells if c]
            starts = [a for a in actors if isinstance(a, u.PlayerStart)]
            pos = pawn.get_actor_location()
            yaw = u.GameplayStatics.get_player_controller(world, 0).get_control_rotation().yaw
            status = (f"cells={len(cells)} starts={len(starts)} pawn={pawn.get_class().get_name()} "
                      f"x={pos.x:.1f} y={pos.y:.1f} z={pos.z:.1f} yaw={yaw:.1f}")
            with report.open("a", encoding="utf8") as out:
                out.write(status + "\n")
            u.log("SL_BERN_VIEW " + status)
            if not 16 <= len(cells) <= 576 or len(starts) != 2 or not 3450 < pos.z < 3490:
                raise RuntimeError("Unexpected Bern geometry or spawn height")
            if not all(c.get_material(0) and c.get_num_sections() for c in cells):
                raise RuntimeError("Unassigned terrain")
            u.log("SL_BERN_INSPECTION_OK")
            samples = []
            last = None
            warmup = 20

            def profile(delta):
                nonlocal last, warmup
                if not levels.is_in_play_in_editor():
                    return False
                now = monotonic()
                if warmup > 0:
                    warmup -= 1
                    last = now
                    return True
                samples.append(now - last)
                last = now
                if len(samples) < 120:
                    return True
                import json
                result = json.dumps(timing(samples), sort_keys=True)
                with report.with_name("ticks.json").open("x", encoding="ascii") as out:
                    out.write(result + "\n")
                u.log("SL_BERN_EDITOR_TICKS " + result)
                return False

            u.register_ticker_callback(profile)
        except Exception:
            u.log_error(traceback.format_exc())
        return False

    def setup(dt):
        try:
            if monotonic() > deadline:
                raise RuntimeError("Timed out waiting for the asset registry")
            if u.AssetRegistryHelpers.get_asset_registry().is_loading_assets():
                return True
            if not requested(root, u.SystemLibrary.get_command_line()):
                return False
            if levels.is_in_play_in_editor() or saves.get_dirty_map_packages() or saves.get_dirty_content_packages():
                raise RuntimeError("Save your changes and stop play before inspecting Bern.")
            if editor.get_editor_world().get_path_name() != "/Engine/Maps/Entry.Entry":
                raise RuntimeError("Expected an untouched Entry level")
            with report.open("x", encoding="utf8") as out:
                out.write("Requested Bern in-editor inspection\n")
            target = root / "Content/Seekerland/Generated/Bern.umap"
            if target.is_file() and target.with_suffix(".receipt").read_bytes().strip() == b"SL_BERN_MAP_SAVED":
                # Use new package names, preserving any earlier materials and authored map.
                import build_bern
                if build_bern.ROOT != root:
                    raise RuntimeError('Unexpected project root')
                if (root/'Saved/BernInputs/swissbuildings3d_3_0_2021_1166-42_2056_5728.citygml.zip').is_file():
                    build_bern.install_region()
                import sl_art
                sl_art.material("M_BernSandstone")
                sl_art.material("M_BernSetts", True)
                sl_art.surfaces()
                if (root / "Content/Geo/Bern/crowns.bin").is_file() and not (root / "Saved/PlayBern/with_play").exists():
                    u.log("SL_CROWN_MATERIALS_READY")
                    return False
                if not levels.load_level("/Game/Seekerland/Generated/Bern"):
                    raise RuntimeError("Failed to open Bern")
            else:
                import build_bern
                if build_bern.ROOT != root:
                    raise RuntimeError("Unexpected import path")
                build_bern.run()
            if editor.get_editor_world().get_path_name() != "/Game/Seekerland/Generated/Bern.Bern":
                raise RuntimeError("No saved Bern level to inspect")
            settings = levels.get_play_settings()
            settings.set_editor_property("play_net_mode", u.PlayNetMode.PIE_STANDALONE)
            settings.set_editor_property("launch_separate_server", False)
            settings.set_editor_property("play_number_of_clients", 1)
            settings.set_editor_property("run_under_one_process", True)
            levels.editor_request_begin_play_with_settings(settings)
            # Wait in game frames. Import time can count towards an engine ticker delay.
            frames = 0

            def settle(delta):
                nonlocal frames
                if monotonic() > deadline + 90:
                    u.log_error("Timed out waiting for a stable Bern view")
                    return False
                if not levels.is_in_play_in_editor():
                    return frames == 0
                frames += 1
                return True if frames < 100 else check_view(delta)

            u.register_ticker_callback(settle)
            u.log("SL_BERN_PLAY_REQUESTED")
        except Exception:
            u.log_error(traceback.format_exc())
        return False

    u.log("SL_BERN_INSPECTION_REQUESTED")
    u.register_ticker_callback(setup, 2.0)


if "unreal" in sys.modules:
    arm()
