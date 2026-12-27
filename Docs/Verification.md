# Verification record · 2026-12-27

## Executed

| Scope | Evidence | Result |
| --- | --- | --- |
| Original Bern import | Read-only legacy verification against XYZ, R16, PNG, mesh data and GLB | Passed |
| Independent reconstruction | Rebuilt the height raster (1,019,090 bytes) and building JSON (13,161,328 bytes) in memory from the three local source archives | Both SHA-256 digests match the originals |
| LV95 and LN02 | 500,000 observed heights, 500 seam pairs, malformed input and missing-tile checks | Passed with two sharp height changes flagged for inspection |
| Default export | 16 cells, 416 building groups, 64,009 distinct grid vertices, 9,963,636 bytes | Decoded all cells and verified heights, indices, normals, shared edges and group 484 |
| Full export | 128 cells, 1,599 building groups, 509,545 distinct grid vertices, 49,200,328 bytes | Same checks passed, including 9,545 padded samples |
| Phone relief map | Decoded the 504 × 504 RGB scanlines in memory for each export | 80,999 roof pixels for the inner export, 90,526 for full data with additional boundary buildings |
| Bern spawn geometry | Both player capsules, eight camera sweeps and line between settled pivots in exported triangles | 24.95 and 20.99 cm drops to support. Slopes 2.92° and 1.43°. Smallest camera clearance 127.95 cm to terrain and 264.50 cm to buildings at −100° yaw. Shoulder line clear over 447.43 cm. Offline default poses only |
| C++20 portable checks | Apple Clang 21 syntax check with warnings as errors | Rules, seven field contracts, camera, atmosphere (841 time samples) and evidence assertions passed |
| Native Unreal build | UE 5.9.0 CL 61469031, Xcode 27.3, Metal toolchain, Apple M5 with 16 GB, [40422da](https://github.com/kaitool/Seekerland/commit/40422dab63a4fcbc6b18bfc8402980036a8844d3) | Fixed a replication macro parameter error on the first build. UnrealHeaderTool, Clang, link, Mach-O ARM64 verification and editor module loading passed |
| Bern map | [e472d76](https://github.com/kaitool/Seekerland/commit/e472d76df4f369d085d957e450a0a4832df14627), genuine UE editor on Mac | Saved Bern.umap and four material packages. Verified map receipt and the runtime survey |
| First solo play | 16 cells, two starts, possessed SLRunner at (3400, −8000, 3471.2) cm | Observed a 2027 × 1090 viewport capture. M opened the relief map at LV95 E 2,601,035 N 1,199,579. Second image captured via F9. Exploration only |
| First visual review | Live camera and HUD, shaded and sunlit stone, clay roof, ground and open horizon | **Rejected for production**. Initial camera faced a wall, ground had stripes, facade highlights were washed out, horizon exposed the map boundary. No human avatar. Visual changes need a separate test |
| Native module revision on CI | [Both hosted jobs](https://github.com/kaitool/Seekerland/actions/runs/52166062053) | All four portable C++ executables, seven timetable tests and five editor helper tests passed. No UE runtime on hosted machines |
| Earlier UE 5.9 import revision | [Both hosted jobs](https://github.com/kaitool/Seekerland/actions/runs/52162879451) | Apple Silicon macOS 15 and Windows Server 2025 passed 7 timetable tests, 5 editor helper tests and the two original C++ executables. No engine was installed on the runners |
| GTFS | Seven synthetic Python unittest cases | Passed. No validation against an entire live feed |
| Hosted Windows | [Windows Server 2025 job](https://github.com/kaitool/Seekerland/actions/runs/52160713351/job/161292734085) | Passed timetable tests and executed both portable C++ programs after isolating the in-memory feed fixture from Windows time zone reads |
| Hosted Apple Silicon | [macOS 26 ARM64 job](https://github.com/kaitool/Seekerland/actions/runs/52160506767/job/161292074057) | Earlier rule executable and timetable tests passed. See CI for the latest revision |
| Editor helper scripts | Syntax checks, selected mocked material, WAV and avatar validation paths | The separate in-editor run covered Bern generation only |

The UE 5.9 offline editor import was also checked in memory using the original raster and building JSON as flat inputs. The default SHA matched. The phone map counted 80,999 covered roof pixels. A damaged raster was refused. The isolated helper tests cover publishing, conflicts and dirty-session guards. The project inspection is independent of the Seekerland.Bern.Survey automation test. That test remains pending.

The original data was never overwritten. A generated binary is a structural preview of surveyed surfaces. The local screenshots document the state of the survey. The art review is still open. Neither screenshot is a release asset.

The Epic launcher marked the UE 5.7 download complete. The installed release metadata identifies UE 5.7.4, changelist 51494982. Its editor binary includes arm64, and all 44 non-generated engine include paths in this project resolved under the installation. After this source-path check the native build used 5.9.0.

## Second Mac session · [72e90e8](https://github.com/kaitool/Seekerland/commit/72e90e81e5fdb9efd038bb52bf8c6977f8ba0bb2)

All 56 checkout files matched the revision archive before launch. Only the two verified local Bern inputs were staged. The new Development Editor module built and loaded on macOS 26.6, ARM64, UE 5.9.0 CL 61469031. The editor saved the map and four versioned material packages. The new [portable checks](https://github.com/kaitool/Seekerland/actions/runs/52167659023) passed on macOS 15 and Windows Server 2025 with seven timetable and seven editor helper tests plus four C++ programs on each host.

The solo inspection logged `SL_BERN_INSPECTION_OK`. It observed 16 procedural cells with terrain sections and assigned materials, two starts and the controlled SLRunner in the Bern game world. The recorded location in centimetres was (3200, −8400, 3457.2). Yaw −100° corresponds to the displayed 350° bearing. This test does not replace the separate automation test.

| Local capture | Observed result |
| --- | --- |
| BernSurvey00000.png | Game-only capture, 2027 × 1090. No broad green stripes visible. Mortar detail persists in the sunlit wall. The generic walls, roof edges, dark ground and missing street dressing still fail the requested production standard |
| ScreenShot00000.png | M opened the north-up map at E 2,601,033 N 1,199,583 |
| ScreenShot00001.png | After W input the map moved to E 2,601,032 N 1,199,591 |
| ScreenShot00002.png | Seven hints available. First three prices visible. Sharing disabled in solo mode |
| ScreenShot00003.png and ScreenShot00004.png | At the wall, both images read E 2,601,028 N 1,199,608 despite further forward input. Displacement from start about 25.5 m at metre resolution. This single approach showed no traversal through the facade |

The first session used another start and camera direction. Its captures were no longer present at the original location. This is a qualitative review across two sessions, without a matched before/after image pair. The six second-session captures were kept local. Use Dashboard/Bern.html in the tested checkout or next to the six PNGs.

At rest, after the initial capture and 20 further warm-up ticks, the editor recorded 120 wall-clock intervals in 3.788 s. Mean cadence was 31.68 ticks/s. Median 32.26 ms, p95 33.50 ms, p99 36.70 ms, maximum 37.42 ms. This includes editor scheduling. It is neither GPU timing nor a packaged-game FPS benchmark. Fourteen anonymous startup condition errors were logged before this test. No material compilation errors were reported during the observed session.

## Blockers and known defects

- The command environment is read-only. GitHub is the durable source workspace. UE 5.7.4 caps Xcode at 26.9.0. The new 5.9.0 target uses Epic's version 8 build settings and 5.9 include order. Its Apple SDK range includes the installed Xcode 27.3 (27C47). No SDK overrides were used. A standalone Metal test kernel compiled to AIR intermediate code with the mounted Apple compiler 32023.928 and module caching disabled. The isolated command environment's xcrun shim still failed to locate the component. UE 5.9 launched and rendered via the Epic launcher. The native launch log also contained unnamed engine startup test failures before the map loaded and an audio sample-rate warning. These require investigation.
- The terrain steps at the LV95 easting boundary 2,601,000 near northings 1,199,487 and 1,199,485 are 7.51 and 13.62 m across two metres. Compare them to the original elevation surface before changing collision. Never smooth genuine cliff faces just to pass a test.
- A fresh checkout requires local content generation. The Bern map is a runtime survey import with generic surface assignments. The actual distribution of vegetation, sandstone, roads, water and other materials needs authoring. There are no finished meshes for people or animals, no recordings, no authored NPC routes and no licence-cleared character set.
- Camera probe behaviour, movement prediction, network join timing, actor relevancy, photographic evidence, in-game hints and RPC image size limits require live verification. Rotation and aim use the server view. Gameplay timing uses real elapsed seconds on the server. The test wall has no transit-aware reachability check.
- A synthetic GTFS fixture cannot prove real service coverage. There is no transit runtime or HTTP service. No packaged performance test, production art approval or game package exists.

## Next field test

1. From a clean clone run the README commands. Require successful UnrealBuildTool, header generation, shader compilation, map marker and in-engine survey test. Save logs with engine changelist, platform and commit.
2. Inspect both starts, the tower and the seam. Test occlusion, stairs, walls, roof collision, escape paths and the camera from both shoulders. Check the minimap position and both rings against LV95 coordinates.
3. Install approved human rigs and animations. Record foot contact, eye direction, idle behaviour, sleeves, hair, hands, face and shoulder clearance while walking, crouching and turning. Compare to a nearby civilian at identical lighting and range.
4. Use separate client processes. Try direct tags before the grace period, through a wall, at 5.50 and 5.51 m, with a vertical separation over 3 m, during a draw and after elimination. Confirm that a successful direct tag leaves the five environmental hearts independent. Check repeated zone crossings. Exercise disconnection and simultaneous arrivals.
5. Record sender and receiver for each contract. Test insufficient render data, blocked camera, lost sight, short network stalls, a repeated request during cooldown and a failed capture with no payment. Check CHF 10, CHF 30 and CHF 55 on the authoritative player. Verify the last map sample expires after the ten-minute live window. Check that only an authorised opponent receives clues.
6. Stage an observed civilian mistake, repeat behind solid occlusion and test interruption of police visual tracking. Use only real attached witness actors. Validate sound attenuation and occlusion at the same positions.
7. For visual approval shoot actual in-engine street-level arcades after summer rain, walking into daylight, passing a pedestrian and cyclist, roof runoff, distant bells, a real selfie and an uninterrupted pursuit. Repeat the material, ground, close-up and architecture views in daylight, rain and at night. Reject clipped cameras, sliding feet, displaced geometry, stretched textures, conspicuously repeated details or implausible reflections.
8. Produce a native Development package per platform and profile identical routes with Unreal Insights. Record device, build, resolution, upscaler, quality, mean and 1% low FPS, p95/p99 frame time, worst spikes, peak memory and thermal conditions. Cross-play, network stress, accessibility, save validation and asset redistribution review remain release gates.
