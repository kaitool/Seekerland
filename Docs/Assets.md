# Asset register

## Inputs used for validation

| Source | Vintage | Content and use | Publication status |
| --- | --- | --- | --- |
| [swissALTI3D west](https://data.geo.admin.ch/ch.swisstopo.swissalti3d/swissalti3d_2025_2600-1199/swissalti3d_2025_2600-1199_2_2056_5728.xyz.zip) | 2025 | 2 m terrain, LV95 and LN02 | © swisstopo. Generated locally |
| [swissALTI3D east](https://data.geo.admin.ch/ch.swisstopo.swissalti3d/swissalti3d_2025_2601-1199/swissalti3d_2025_2601-1199_2_2056_5728.xyz.zip) | 2025 | 2 m terrain, LV95 and LN02 | © swisstopo. Generated locally |
| [swissBUILDINGS3D 3.0](https://data.geo.admin.ch/ch.swisstopo.swissbuildings3d_3_0/swissbuildings3d_3_0_2021_1166-42/swissbuildings3d_3_0_2021_1166-42_2056_5728.citygml.zip) | 2021 | Triangular roof and wall faces, visibility map | © swisstopo. Generated locally |
| Original Seekerland prototype | 2026 | Terms for 40 contracts, regional test rules and survey alignment | No old renderer, app bundles or raw data in Git |
| Seekerland material and map generator | 2026 | Original procedural material graphs and derived phone relief | Graph source only. Retain terrain and building credits for the map |
| Synthetic timetable fixture | 2026 | Direct journey, time zone and exception tests | Deliberately fictitious service. No official schedule bundled |

Input digests are pinned in [survey_inputs.py](../Tools/survey_inputs.py). Keep the credit **Terrain and buildings © swisstopo** in the map and distribution credits. Review the source terms again before shipping. All generated assets require technical and visual review.

## Not acquired or distributed

No Epic engine binaries, MetaHumans, commercial photogrammetry, proprietary source packages, music, recorded dialogue, third-party character rigs or real transit feed are part of this public checkout. Audit each new item by source, creator, asset ID, acquisition date, terms and version, permitted platforms, redistribution rights, credits, checksum, LODs and approval owner. Use the private import locations described in [Avatar](Avatar.md) and [Audio](Audio.md). Exclude unapproved vendor data from public commits.

## Visual acceptance

Validate metre scale from survey control points. A facade needs relief, openings, roof edges and material variation at arm's length. Check texture density and simple collision against street geometry. Character acceptance includes idle motion and weight transfer under gameplay lighting. Recorded sound must retain perspective with no hard looping or visible source mismatch. A road, roof or building group does not count as playable area until verified in a native build.
