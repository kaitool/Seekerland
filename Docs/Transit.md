# Swiss timetable import

Run at the project root with Python 3.9+ and an IANA time zone database. If Python cannot resolve Europe/Zurich on Windows, install the optional `tzdata` package in your environment. The importer has no network step.

Choose a ZIP covering the intended **service date** from the [official Swiss timetable for 2027](https://data.opentransportdata.swiss/en/dataset/timetable-2027-gtfs2020) published by SKI. Preserve the download name, release date, source URL and terms in your asset register. Keep feeds and generated schedules outside Git. The example assumes the unmodified archive is available at `../swiss.zip`. Its output is a query, with no guaranteed match.

```sh
python3 -B -m unittest discover -s Tests -p gtfs_test.py -v
python3 -B Tools/gtfs.py ../swiss.zip 2027-01-04 Bern Thun --names --ready 08:15:00 --deadline 11:15:00 --limit 8 > ../bern-thun.json
```

Without `--names`, pass exact stop IDs from stops.txt. A station accepts its child platforms. A platform ID selects that platform. Exact case-insensitive names must resolve to one station. Use the previous service day with e.g. `--ready 24:15:00` to check an overnight departure. Query both service days when searching around midnight. Exit codes are 0 for matches, 1 for none and 2 for input errors.

## Server handoff

The JSON identifies the input ZIP by SHA-256 and returns fixed direct trips ordered by arrival. Every stop records WGS84 location, platform when provided, pickup/drop-off restrictions, timepoint and dwell. Service seconds use the agency time zone and the GTFS noon anchor. UTC Unix timestamps let the server compare departures to a match clock across midnight and daylight saving changes. Use the actual platform and departure time when validating a boarding request. Keep fictional CHF prices in separate game data.

Two streaming passes over stop_times.txt limit retained events to candidate trips. The importer requires timed stops, accepts regular boarding and alighting only, and excludes all frequency templates. It does not route transfers, model paths, ingest live delays or run inside Unreal. The tests use an invented in-memory ZIP. A full Swiss archive has yet to be validated.

See the [Swiss feed profile](https://opentransportdata.swiss/en/cookbook/timetable-cookbook/gtfs/) and [GTFS Schedule reference](https://gtfs.org/documentation/schedule/reference/).
