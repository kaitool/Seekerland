# Seekerland

**Unreal Engine 5.9.0 · Bern, Switzerland · native C++ · development source**

The editor module compiled on Apple Silicon. In a local UE 5.9.0 session the Bern survey spawned a controlled player and rendered the LV95 phone map. A second build improved the heading, ground and highlights. A 25 m walk, hint menu and a wall contact were checked in play. Visual production approval remains open. No packaged game, imported character, cooked level or verified gameplay footage is included. The editor script builds the level locally. Unreal may add local Android connection settings to DefaultEngine.ini. Review tracked changes before committing and keep machine-generated keys and local connection settings private. A licensed human rig and matching Animation Blueprint are required for a duel. The standalone path allows a survey inspection without a visible character.

[Project dashboard](Dashboard/index.html) · [Mac playtest gallery](Dashboard/Bern.html) · [Verification](Docs/Verification.md) · [Asset register](Docs/Assets.md) · [Portable CI](https://github.com/kaitool/Seekerland/actions/workflows/portable.yml)

Open `Dashboard/index.html` from a local checkout for the interactive German dashboard. The dashboard is a dated snapshot. GitHub shows HTML source.

## Build a local field test

Use a fresh writable checkout on an internal disk. Keep the earlier game in a different directory. Install the Epic Games Launcher distribution of **5.9.0**, including C++ support, and Python 3.9 or later. Set `UE_ROOT` to the folder containing `Engine` if the launcher paths differ.

- **Mac** — use native arm64 Python and a complete compatible Xcode, including the Metal toolchain. The 5.9.0 Apple SDK table accepts Xcode 15.2.0 through 27.9.0. Open Xcode once, finish setup and install the Metal Toolchain in Settings → Components. The build helper honors an explicit `DEVELOPER_DIR` and otherwise uses /Applications/Xcode.app. It tests a Metal kernel via xcrun. A path to a Metal stub is insufficient.
- **Windows 11 x64** — use the VS 2022 17.14 x64 Native Tools command prompt with Game development with C++, MSVC 14.44.35211 or later in the 14.44 series and Windows SDK 10.0.26100.0. Use `py -3` in place of `python3`. Run `py -3 -m pip install tzdata` if system IANA time zones are unavailable.
- See [Epic Mac requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/macos-development-requirements-for-unreal-engine?application_version=5.9), [Epic Windows requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.9) and the local engine's platform SDK configuration.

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

## Offline setup inside Unreal Editor

For a fresh source download with the original, checked Bern inputs available locally, open `Seekerland.uproject` with UE 5.9.0 and rebuild the project module when prompted. Stop Play and save any unsaved work. Copy just `Bern_1009x505.r16` and `build.json` into the project's `Saved/BernInputs` folder. Keep this data local.

In the editor use **Tools → Execute Python Script** and select `Content/Python/build_bern.py` from this checkout. This is an explicit alternative to the CLI setup for the inner survey. It checks input hashes, verifies the reconstructed geometry and phone map coverage, refuses conflicting data and existing levels, then creates the materials, lighting, two player starts and map receipt. It does not run CI or the automation test. Wait for the save marker in the Output Log and shaders to finish, then press Play. The unpopulated editor viewport does not contain the runtime survey. Run `smoke` separately.

### Optional one-shot inspection in UE 5.9

To request a local standalone session, with the editor closed, create an **empty** directory named `Saved/PlayBern` in this checkout. Open the project normally on Entry with the two source files staged as above, or with a previously saved Bern map and matching receipt. The project editor startup hook checks for a clean session, records the request in that directory, builds or opens Bern, requests one local player and takes a game viewport screenshot after 100 play ticks. Look for `SL_BERN_VIEW` in the editor log and check the screenshot under Saved/Screenshots. The log line reports measurements before assertions. Inspect subsequent errors too. The first BernSurvey capture in a local checkout can be viewed from the dashboard. Twenty extra warmup ticks precede a 120-interval wall-clock sample in Saved/PlayBern/ticks.json. Load that file from the dashboard to inspect the editor cadence, including stalls and throttling. It cannot substitute for game GPU timing or a packaged FPS benchmark. No screenshot is uploaded. A nonempty or absent request directory disables this workflow. To repeat it, rename the previous directory and create a fresh empty one. This inspection is separate from the automation test.

## Two-player test

1. Complete [avatar preflight](Docs/Avatar.md) on both machines. For cues add the [recorded footsteps](Docs/Audio.md). Define physical surfaces in the editor.
2. Run `python3 Tools/studio.py duel` to launch a listen host and a separate local client on port 7777. The second process waits for a listening event. The launcher leaves the host open. Use two machines if memory pressure prevents two editors. Test only on trusted development networks.
3. In solo mode verify both capsule starts and the phone survey first. In multiplayer both characters wait for each other to load. After the 20-second grace period aim at the opponent with a clear eye-level trace and press F. A direct tag ends the duel. Standing outside the test circle costs one heart per consecutive 20 seconds. The match clock stops at three hours. A sole survivor wins. Zero survivors or several survivors at timeout draw. A lost connection forfeits this test duel. There is no reconnection grace yet.
4. From the phone, share a selfie, canton or live position. The listen server captures a 240 × 160 JPEG, checks camera obstruction, flat frames and encoded size, then sends it to the other participant. A headless dedicated server rejects photos. Live updates use a marker with a server deadline and a client timeout. Read the eight most recent messages in the phone. Each photo stays attached to its own message. The short beacon, 20-metre LV95 grid, compass and radius clues supplement the original three. Long-range relevancy hardening and production anti-cheat remain open.
5. Use `python3 Tools/studio.py package` separately on each native host after setup. Inspect the Development archive under `Builds`. The server target requires a suitable source-built engine. This release has no validated dedicated build.

| Function | Keyboard and mouse | Controller |
| --- | --- | --- |
| Move and look | WASD, mouse | Sticks |
| Camera distance | Wheel or = / - | D-pad right / left |
| Shoulder, FOV | Q, V | Right, left bumper |
| Crouch | Left Ctrl | East face button |
| Phone, map | Tab, M | Menu, north face button |
| Select and share | Up / Down, Enter | D-pad up / down, south face button |
| Read older / newer clues | Left / right | D-pad left / right with phone open |
| Focus while held | Right mouse | Left trigger |
| Toggle camera inertia | B | Right stick click |
| Identify | F | West face button |

## Implementation boundaries

- [World](Docs/World.md) covers the LV95 survey, elevation encoding, coverage index and validation. The default 504 m square uses 16 synchronously loaded procedural cells. The raw surfaces lack dressed streets, water, interiors, foliage and authored facades. World Partition, HLODs and regional streaming remain open.
- The two-person regional test uses a shrinking 140 m to 12 m circle. It does not claim national route reachability. The 40 original contract terms are preserved in `SeekerRules.h`. Seven have a server evidence path (original zero-based IDs 0, 1, 2, 5, 28, 34 and 39). Credits, travel, public matchmaking and AI opponents are pending. [Transit](Docs/Transit.md) documents the separate timetable importer.
- Attach `USLWitness` to a dedicated replicated gameplay actor with collision on Visibility, never a shared level container. Assign one role and set actor eye position, forward direction, light visibility and reliability. Both participants in an incident must be visible to its witness. Police may track only a directly observed suspect while sight is unbroken. Authored NPC meshes, behaviour and patrol routes are required. No civilians are generated by the map script.
- The camera uses the spring arm sweep, eases back along the current clear path after contact, shortens under low ceilings, and moves between shoulders. The focus dot projects the interaction ray independently of its target. Room transitions, obstruction, close-up mesh hiding and controller feel still need runtime validation.
- The second material pass adds the suffix `_V2` and preserves older packages. Run the one-shot inspection to generate those assets for a previously generated map. The material generator produces four procedural candidates with a wetness parameter. A seven-minute repeating study modulates sun, sky and three shared surface instances. Roofs, stone and soil dry at different rates. There is no simulated precipitation, rain sound or real weather input yet. Ground, wall and roof are provisional universal assignments. Setts require confirmed paved areas. Test the shaded arcades and wet street in motion before approving any art. UE render settings are unprofiled starting points. Runtime procedural geometry does not supply the same distance-field or Nanite data as baked static meshes.
