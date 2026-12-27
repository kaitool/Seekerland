# Seekerland

**Unreal Engine 5.7.4 · Bern, Switzerland · native C++ · development source**

This checkout contains the first Unreal implementation and offline survey tools. No packaged game, imported character, cooked level or verified gameplay footage is included. The editor script builds the level locally. A licensed human rig and matching Animation Blueprint are required for a duel. The standalone path allows a survey inspection without a visible character.

[Project dashboard](Dashboard/index.html) · [Verification](Docs/Verification.md) · [Asset register](Docs/Assets.md) · [Portable CI](https://github.com/kaitool/Seekerland/actions/workflows/portable.yml)

Open `Dashboard/index.html` from a local checkout for the interactive German dashboard. The dashboard is a dated snapshot. GitHub shows HTML source.

## Build a local field test

Use a fresh writable checkout on an internal disk. Keep the earlier game in a different directory. Install the Epic Games Launcher distribution of **5.7.4**, including C++ support, and Python 3.9 or later. Set `UE_ROOT` to the folder containing `Engine` if the launcher paths differ.

- **Mac** — use native arm64 Python and a complete compatible Xcode, including the Metal toolchain. The shipped Apple SDK table in 5.7.4 declares 15.2–26.9. On macOS Tahoe 26.6 use [Xcode 26.6 from Apple](https://developer.apple.com/download/all/?q=Xcode%2026.6). Open Xcode once, complete its setup and install the Metal compiler under Components. If necessary set `DEVELOPER_DIR` for this shell only. No system-wide developer path change is required.
- **Windows 11 x64** — use the VS 2022 17.14 x64 Native Tools command prompt with Game development with C++, MSVC 14.44 and Windows SDK 10.0.22621 or newer. Use `py -3` in place of `python3`. Run `py -3 -m pip install tzdata` if system IANA time zones are unavailable.
- See [Epic Mac requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/macos-development-requirements-for-unreal-engine?application_version=5.7), [Epic Windows requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.7) and the local engine's platform SDK configuration.

Run the following in the directory containing `Seekerland.uproject`.

```sh
python3 Tools/studio.py doctor
python3 Tools/studio.py setup
python3 Tools/studio.py smoke
python3 Tools/studio.py solo
```

The setup command runs portable tests, obtains three pinned, attributed survey archives from swisstopo, verifies their hashes, regenerates terrain and building inputs, checks survey continuity, creates preview geometry and the phone map, builds SeekerlandEditor and runs the editor Python script. A new map must produce a success marker. Close the editor before setup. If you already have the old project, use the following **instead of** the plain setup command.

```sh
python3 Tools/studio.py setup --legacy "/path/to/legacy-project"
```

The legacy directory must contain `geodata` and `UnrealImport`. No legacy executable or script is run. Use `stage` instead of `setup` to generate data without an engine. Append `--full` for the entire padded Bern export. Run `test` for just the portable checks or `compile` for just the editor build. The generated level is `/Game/Seekerland/Generated/Bern`. The editor starts on Entry, so open Bern explicitly for editing. Survey cells are constructed when play starts. Keep generated content private and back it up before editing. A build failure leaves its logs in `Saved/Logs`.

## Two-player test

1. Complete [avatar preflight](Docs/Avatar.md) on both machines. For cues add the [recorded footsteps](Docs/Audio.md). Define physical surfaces in the editor.
2. Run `python3 Tools/studio.py duel` to launch a listen host and a separate local client on port 7777. The second process waits for a listening event. The launcher leaves the host open. Use two machines if memory pressure prevents two editors. Test only on trusted development networks.
3. In solo mode verify both capsule starts and the phone survey first. In multiplayer both characters wait for each other to load. After the 20-second grace period aim at the opponent with a clear eye-level trace and press F. A direct tag ends the duel. Standing outside the test circle costs one heart per consecutive 20 seconds. The match clock stops at three hours. A sole survivor wins. Zero survivors or several survivors at timeout draw. A lost connection forfeits this test duel. There is no reconnection grace yet.
4. From the phone, share a selfie, canton or live position. The listen server captures a 240 × 160 JPEG, checks camera obstruction, flat frames and encoded size, then sends it to the other participant. A headless dedicated server rejects photos. Live updates use an expiring marker in the map. Feed history, long-range relevancy hardening and production anti-cheat are open.
5. Use `python3 Tools/studio.py package` separately on each native host after setup. Inspect the Development archive under `Builds`. The server target requires a suitable source-built engine. This release has no validated dedicated build.

| Function | Keyboard and mouse | Controller |
| --- | --- | --- |
| Move and look | WASD, mouse | Sticks |
| Camera distance | Wheel or = / - | D-pad right / left |
| Shoulder, FOV | Q, V | Right, left bumper |
| Crouch | Left Ctrl | East face button |
| Phone, map | Tab, M | Menu, north face button |
| Select and share | Up / Down, Enter | D-pad up / down, south face button |
| Identify | F | West face button |

## Implementation boundaries

- [World](Docs/World.md) covers the LV95 survey, elevation encoding, coverage index and validation. The default 504 m square uses 16 synchronously loaded procedural cells. The raw surfaces lack dressed streets, water, interiors, foliage and authored facades. World Partition, HLODs and regional streaming remain open.
- The two-person regional test uses a shrinking 140 m to 12 m circle. It does not claim national route reachability. The 40 original contract terms are preserved in `SeekerRules.h`. Only the first three have a server evidence path. Credits, travel, public matchmaking and AI opponents are pending. [Transit](Docs/Transit.md) documents the separate timetable importer.
- Attach `USLWitness` to a dedicated replicated gameplay actor with collision on Visibility, never a shared level container. Assign one role and set actor eye position, forward direction, light visibility and reliability. Both participants in an incident must be visible to its witness. Police may track only a directly observed suspect while sight is unbroken. Authored NPC meshes, behaviour and patrol routes are required. No civilians are generated by the map script.
- The material generator produces four procedural candidates with a wetness parameter. Ground, wall and roof are provisional universal assignments. Setts require confirmed paved areas. Test the shaded arcades and wet street in motion before approving any art. UE render settings are unprofiled starting points. Runtime procedural geometry does not supply the same distance-field or Nanite data as baked static meshes.
