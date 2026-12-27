# Recorded footsteps

The source includes an Unreal 5.7 animation notify, a reusable actor component and a local recording importer. This repository contains no audio recordings or imported audio assets. Real recordings, skeletal meshes, animation clips, surface assignments and listening tests are outstanding. The system stays silent until those inputs are available.

## Local source register

Prepare a private directory outside the repository with mono, 48 kHz, 16-bit PCM WAV recordings trimmed from 30 ms to 2 s each. Use one to 64 unique takes per bank, ideally multiple takes on every surface. Keep original masters and evidence of permission separately. Use source identifiers suitable for asset metadata. Avoid personal information and private URLs.

Create a UTF-8 JSON manifest next to the WAVs. Replace all example values with the actual credit, source identifier, license terms or evidence reference and lowercase SHA-256 of each full file. Set `rights_confirmed` to true only after confirming the required use rights. Validation checks the statement and hashes. A person reviews the license and records any required credits for the release.

```json
{
  "bank": "DA_Steps_Street_v1",
  "takes": [
    {
      "file": "SW_Shoe_Stone_01.wav",
      "surface": 1,
      "creator": "<credited creator>",
      "source": "<recording or source ID>",
      "license": "<license and evidence reference>",
      "credit": "<release credit>",
      "rights_confirmed": false,
      "sha256": "<64 lowercase hex digits>"
    }
  ]
}
```

Use `shasum -a 256 SW_Shoe_Stone_01.wav` on macOS or `(Get-FileHash SW_Shoe_Stone_01.wav -Algorithm SHA256).Hash.ToLowerInvariant()` in PowerShell. Validate without opening Unreal using `python3 Content/Python/sl_audio.py /path/to/manifest.json`. Listen to the takes separately to reject clipping, hum, unrelated speech and inappropriate room tails.

## Import and connect

1. Build SeekerlandEditor and enable Python Editor Script Plugin and Editor Scripting Utilities. In the editor Python console run `import sl_audio; bank = sl_audio.import_bank("/path/to/manifest.json")`. The function validates the complete manifest before import and returns the saved bank. It records provenance under the editor metadata key `SeekerlandSource` on individual waves and the bank below `/Game/Seekerland/Audio/Steps`. Retain the manifest for release credits. Metadata may be stripped from cooked packages.
2. Use a new bank name for revisions. The importer refuses to replace a bank. An interrupted import may leave individual clips behind. A retry only reuses clips with matching metadata and looping disabled. Check public redistribution rights before tracking any generated assets.
3. Configure physical surface slots in Project Settings > Physics. Assign the corresponding physical materials to walkable collision. Set each manifest surface to the project's slot index, from 1 to 62. Zero is an optional fallback. Ground needs simple collision blocking Visibility. Missing physical materials resolve to zero.
4. Include `SLFootstepComponent.h` and call `CreateDefaultSubobject<USLFootstepComponent>(TEXT("Footsteps"))` once in the character constructor, or add the component in a character Blueprint. Place an **SL Footstep** notify on each heel strike in the locomotion animations. Assign the bank, the matching skeleton socket or bone and a gain between zero and one. Use `foot_l` and `foot_r` only on compatible skeletons. Choose an optional Sound Concurrency asset on the bank for crowd limits.
5. Test on two native clients with movement replication. The notify executes locally for each animated pawn. Check that nearby simulated proxies still tick the relevant animation and refresh bones when occluded. Culled animation can suppress footsteps. Do not use this client audio path as authoritative hearing evidence for AI or match rules.

## Acceptance checks still required

- Check left and right contact timing, blended walks and runs, stairs, abrupt transitions and jumping. Verify the 75 ms blend duplicate guard does not suppress deliberate impacts.
- Compare at least two physical surfaces. Test with and without fallback recordings. Check for distracting repeated takes and intensity differences.
- Confirm panning on headphones, fade from 1.35 to 22 m, and muffling behind a solid wall. Occlusion uses simple Visibility collision with a 1650 Hz low-pass target, a 0.36 volume multiplier and a 75 ms transition. These are initial mix settings.
- In Audio Insights compare voice counts, costs and audibility at crowd density on Mac and Windows. Verify no step RPC or playback on a dedicated server. Verify cooks include the bank through its notify references.

The component skips inaudible listeners before a surface trace, keeps the sound at the impact point and lazily reuses attenuation settings. The bank holds direct wave references, so keep banks small and profile memory before scaling population density.
