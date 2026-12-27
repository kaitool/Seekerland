# Survey coverage and the Bern preview

## Validate an input region

Use Python 3.9 or later with the standard library. Keep the input archives and generated reports outside version control. Run from the project root with `LEGACY` set to the original prototype directory.

```sh
python3 Tools/national.py "$LEGACY/geodata" --expect 2600 1199 2602 1200
python3 Tests/national_test.py "$LEGACY/geodata"
python3 Tests/geo_test.py "$LEGACY"
python3 Tests/geo_test.py "$LEGACY" --full
```

The indexer reads local [swissALTI3D](https://www.swisstopo.admin.ch/en/height-model-swissalti3d) 2 m XYZ ZIPs. Supply one or more archives or directories. Directory discovery is recursive and selects filenames matching `swissalti3d_YYYY_EEEE-NNNN_2_2056_5728.xyz.zip`. Explicitly supplied files with another naming scheme fail validation. Each archive must have one XYZ member with an X Y Z header, 500 rows of 500 cell centres, increasing easting within each row and decreasing northing across rows. The horizontal reference is LV95 (EPSG 2056). Elevations are in LN02 (EPSG 5728).

Supply `--expect W S E N` in integer LV95 kilometres. West and south are inclusive. East and north are exclusive. Multiple rectangles form a union, so a sparse corridor need not include intervening map sheets. All inputs are scanned even if they fall outside the requested area. With no expectation, gaps refer only to the observed bounding rectangle. A country's boundary, lakes and cantons cannot be inferred from that rectangle. The tile footprint counts whole 1 km² squares.

The output is JSON on stdout. Use `--out` to create a new file. An expected tile missing from the report produces exit code 1 after writing the report. Invalid data, duplicate editions, invalid bounds or failure to open the output file produce exit code 2. An informational gap inside an inferred envelope produces no error. Archive hashes identify the bytes processed. Catalogue URLs are constructed from the name and remain unverified unless checked separately. No downloads or elevation corrections occur.

## Interpret seam checks

Each tile is read independently and checked for missing, duplicated or shifted coordinates, unexpected records and elevations outside the supported open interval of 0 to 5000 m. Only cells from the current tile and adjacent boundary strips are needed for height comparisons. Index records, seam summaries and expected tile IDs remain in memory. Use tiled batches for very large inventories and include a one-tile overlap to cover the shared boundaries.

Adjacent samples across tile borders are **2 m apart**. Demanding identical heights would erase legitimate slopes. The report compares 500 pairs on each shared edge, tags mixed editions and reports the largest vertical step, the number exceeding `--review-step` (default 5 m) and up to ten example indices. Indices start at zero from north on eastward joins and west on northward joins. A flagged step calls for comparison with source imagery, surveyed retaining walls and in-engine collision. It does not establish a mesh crack.

## Bern evidence

The local 2025 [west](https://data.geo.admin.ch/ch.swisstopo.swissalti3d/swissalti3d_2025_2600-1199/swissalti3d_2025_2600-1199_2_2056_5728.xyz.zip) and [east](https://data.geo.admin.ch/ch.swisstopo.swissalti3d/swissalti3d_2025_2601-1199/swissalti3d_2025_2601-1199_2_2056_5728.xyz.zip) archives passed the lattice checks. Their combined 500,000 samples range from 495.56 m to 585.39 m. The two requested tiles were present. Of 500 eastward boundary pairs, two steps exceeded 5 m. Inspect the 7.51 m and 13.62 m differences at N 1199487 and N 1199485 respectively, from E 2600999 to E 2601001. The tests also withhold a tile and feed malformed sample sequences to the reader to verify rejection paths. No other region has been verified here.

## Connect to Unreal

```sh
python3 Tools/prepare_world.py "$LEGACY" --out Content/Geo/Bern
```

The preview adapter independently pins the prototype's R16 heightmap and extracted building triangles by SHA-256. The survey index does not produce these inputs. Both paths share a geographic origin at E 2601001, N 1199499, H 500 m. Convert metres to Unreal centimetres using X east, Y south and Z up.

```text
X = 100 * (E - 2601001)
Y = 100 * (1199499 - N)
Z = 100 * (H - 500)
```

The default preview contains 16 cells of 126 m per side and 416 building groups. Independent adjacent mesh vertices agree exactly in position and normal along their shared edges. This test checks mesh continuity separately from survey slope changes. The optional `--full` preparation produces 128 cells, 1,599 groups and 9,545 copied edge samples. The copied samples add no measured area. Buildings crossing the prepared extent are excluded. Source geometry comes from [swissBUILDINGS3D 3.0, 2021](https://data.geo.admin.ch/ch.swisstopo.swissbuildings3d_3_0/swissbuildings3d_3_0_2021_1166-42/swissbuildings3d_3_0_2021_1166-42_2056_5728.citygml.zip). Terrain and buildings © swisstopo.

The runtime loader builds local procedural geometry synchronously. The indexer can audit other regions. Preparing them for play still requires new input adapters, matching building and transport data, appropriate elevation encoding, partitioned UE assets and streaming tests. Use 64-bit coordinates for regional anchors and cell-local positions for render data. Do not apply Bern's vertical R16 scale across the Alps.

## Evidence required for promotion

Only `survey_verified` can be emitted by the indexer. This denotes a structurally verified terrain archive. Record generated geometry separately with the source hashes, bounds and conversion tests. Mark a region playable only after testing spawn points, collision, routes and actual gameplay on a specified build. A visual review requires captured gameplay at street level and a recorded decision. Production acceptance also requires asset provenance, resolved defects, performance measurements and platform checks. No automatic promotion or nationwide completion percentage is inferred.
