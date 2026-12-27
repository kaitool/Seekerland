# Resident avatar preflight

The field test loads a single skeletal mesh and an Animation Blueprint from the paths in `Config/DefaultGame.ini`. The repository does not supply a human model, rig, animation clips, hair, face or licensed wardrobe. Keep recordings and third-party assets outside public version control until redistribution terms have been checked. Record source ID, creator, license, permitted platforms, attribution, acquisition date and the exact source version in the project asset register.

## Prepare the local assets

1. Import the licensed resident as `/Game/Seekerland/People/SK_Resident`. Use centimetres, Z up, feet at the local origin and an upright reference pose. The runner uses one skeletal mesh component with a -90 degree yaw offset and -90 cm Z offset. Verify forward orientation in play. A modular character with a separate face, clothing or groom needs those components integrated before a visual review.
2. Create `/Game/Seekerland/People/ABP_Resident` targeting the **same** skeleton. Retarget other rigs in the editor first. Drive a locomotion graph from the owning character's velocity, direction, movement mode and crouch state. Set up idle, turn, walk, run, crouch and slope contact. Use in-place locomotion to let CharacterMovement handle replicated displacement. Compile and save, then check the generated class path ends in `.ABP_Resident_C`.
3. In the full Unreal Editor with Python enabled, wait until the Asset Registry has finished scanning. Save the mesh, Blueprint and referenced animations. Run `import sl_avatar; result = sl_avatar.check()` in the Python console. The Output Log line starting with `SL_AVATAR_REPORT` lists issues. To obtain the same dictionary without raising on reported errors use `sl_avatar.validate()`. The script does not modify or save assets.

## What the checks mean

The structural checks require matching object types and paths, a generated AnimInstance class, the same skeleton asset, filled material slots and 17 distinct joint roles. Additional twist and spine bones are allowed. The default names follow the Unreal humanoid convention. An alternate naming convention can be supplied by role, for example `sl_avatar.check({"foot_l": "LeftFoot", "foot_r": "RightFoot"})`. Extend this mapping for the other roles listed in `sl_avatar.CHAINS`. This mapping only changes the check. It does not rename bones, retarget animation or remap the footstep notifies.

The current adult test profile accepts 145–210 cm imported vertical bounds and a sole offset up to 10 cm. These are project screening thresholds for the current capsule. Hats, hair, accessories and the import pose affect the bounds. Inspect actual body height and clearance separately. The optional editor LOD check requires SkeletalMeshEditorSubsystem.

The animation scan follows up to 128 packages along saved hard game references to sequences, composites, montages and blend spaces. It flags empty clips, alternate skeletons, unbound footstep banks and missing sockets. Dynamic asset selection, linked animation layers or motion databases may need manual inspection. Absence of bound footsteps produces a warning, including when the optional AnimationLibrary is unavailable. Loading a generated class cannot prove a clean compilation, a live state transition, suitable skin weights or anatomical realism.

## In-engine acceptance still required

- Test two independent clients with the same cooked avatar. Confirm the resident moves in both views, has a live AnimInstance, and cannot enter a competitive match without the required assets. Inspect remote pose updates while briefly occluded.
- Inspect the capsule at doors, stairs and slopes. Look for floating soles, inverse knees, hand clipping and animation drift at 540 cm/s and 155 cm/s crouched. Adjust authored gait, stride warping and IK as needed.
- Add SL Footstep notifies at left and right contacts using the actual foot bone or socket names. Follow [Audio.md](Audio.md) for recording provenance and bank assignment. Listen to both clients for duplicate triggers during blends.
- Check both shoulders and the full camera zoom range in a narrow arcade. Test the selfie in standing and crouching poses at the actual 240 by 160 capture size. The camera currently targets fixed capsule-relative heights. Verify that the face and a readable part of the setting appear in the opponent's received image. For varied proportions, validate an authored head socket before replacing the fixed aim.
- Inspect eyes, fingers, clothing seams, neck joins and hair under daylight, shadow and rain. Capture actual gameplay and profile skinning, animation and material costs on both target platforms before accepting the asset.
