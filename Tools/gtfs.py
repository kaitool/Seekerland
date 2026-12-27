"""Offline Swiss GTFS Schedule importer for fixed, direct journeys."""
import argparse
import csv
from datetime import date, datetime, time
import hashlib
import io
import json
from pathlib import Path
import re
import sys
from zipfile import BadZipFile, ZipFile
from zoneinfo import ZoneInfo

DAYS = "monday tuesday wednesday thursday friday saturday sunday".split()


def seconds(value):
    if not re.fullmatch(r"[0-9]{1,2}:[0-5][0-9]:[0-5][0-9]", value):
        raise ValueError(f"Missing or invalid scheduled time {value!r}")
    h, m, s = map(int, value.split(":"))
    return h * 3600 + m * 60 + s


def epoch(day, zone):
    # Subtract elapsed seconds from local noon, including across DST changes.
    return int(datetime.combine(day, time(12), ZoneInfo(zone)).timestamp()) - 43200


def rows(feed, name, optional=False):
    member = name + ".txt"
    if optional and member not in feed.namelist():
        return
    with feed.open(member) as raw, io.TextIOWrapper(raw, "utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream, strict=True)
        if not reader.fieldnames or len(set(reader.fieldnames)) != len(reader.fieldnames):
            raise ValueError(f"Missing or duplicate columns in {member}")
        for row in reader:
            if None in row or None in row.values():
                raise ValueError(f"Malformed {member} row {reader.line_num}")
            yield row


def services(feed, day):
    if not {"calendar.txt", "calendar_dates.txt"}.intersection(feed.namelist()):
        raise ValueError("No service calendar")
    active, seen = set(), set()
    key = day.strftime("%Y%m%d")
    for row in rows(feed, "calendar", True):
        if row["start_date"] <= key <= row["end_date"] and row[DAYS[day.weekday()]] == "1":
            active.add(row["service_id"])
    for row in rows(feed, "calendar_dates", True):
        if row["date"] != key:
            continue
        sid, action = row["service_id"], row["exception_type"]
        if sid in seen or action not in ("1", "2"):
            raise ValueError(f"Invalid calendar exception for {sid}")
        seen.add(sid)
        (active.add if action == "1" else active.discard)(sid)
    return active


def calls(events, stations, zero):
    result = []
    previous, last = -1, -1
    for row in sorted(events, key=lambda r: int(r["stop_sequence"])):
        seq = int(row["stop_sequence"])
        arr, dep = seconds(row["arrival_time"]), seconds(row["departure_time"])
        if seq <= previous or arr < last or dep < arr:
            raise ValueError(f"Invalid stop order or dwell in {row['trip_id']}")
        previous, last = seq, dep
        stop = stations[row["stop_id"]]
        lat, lon = float(stop["stop_lat"]), float(stop["stop_lon"])
        if not (-90 <= lat <= 90 and -180 <= lon <= 180):
            raise ValueError(f"Invalid WGS84 location {row['stop_id']}")
        result.append(dict(
            sequence=seq, stop_id=row["stop_id"], name=stop["stop_name"],
            parent=stop.get("parent_station", ""), platform=stop.get("platform_code", ""),
            lat=lat, lon=lon, arrival_s=arr, departure_s=dep, dwell_s=dep-arr,
            arrival_unix=zero+arr, departure_unix=zero+dep,
            pickup=row.get("pickup_type") or "0", dropoff=row.get("drop_off_type") or "0",
            timepoint=row.get("timepoint") or "1"))
    return result


def journeys(feed, day, origin, destination, ready=0, deadline=359999, limit=10, by_name=False):
    if not origin or not destination or origin == destination or not 0 <= ready <= deadline:
        raise ValueError("Choose distinct stops and an ordered time window")
    if not 1 <= limit <= 500:
        raise ValueError("Limit must be 1 to 500")
    names = feed.namelist()
    if len(names) != len(set(names)):
        raise ValueError("Duplicate archive members")
    active = services(feed, day)
    stations = {r["stop_id"]: r for r in rows(feed, "stops")}

    def platforms(identifier):
        if by_name:
            ids = {s.get("parent_station") or k for k, s in stations.items()
                   if s["stop_name"].casefold() == identifier.casefold()}
            if len(ids) != 1:
                raise ValueError(f"Expected one station for {identifier}, got {sorted(ids)}")
            identifier = ids.pop()
        if identifier not in stations:
            raise ValueError(f"Unknown stop ID {identifier}")
        return {identifier} | {k for k, s in stations.items() if s.get("parent_station") == identifier}

    start, end = platforms(origin), platforms(destination)
    if start & end:
        raise ValueError("Boarding and alighting station overlap")
    zones = {r.get("agency_id", ""): r["agency_timezone"] for r in rows(feed, "agency")}
    routes = {r["route_id"]: r for r in rows(feed, "routes")}
    frequencies = {r["trip_id"] for r in rows(feed, "frequencies", True)}
    # A first streaming pass limits memory and handles unsorted national feeds.
    candidates = set()
    for row in rows(feed, "stop_times"):
        if row["stop_id"] in start and row["trip_id"] not in frequencies:
            if (row.get("pickup_type") or "0") == "0" and ready <= seconds(row["departure_time"]) <= deadline:
                candidates.add(row["trip_id"])
    trips = {r["trip_id"]: r for r in rows(feed, "trips")
             if r["trip_id"] in candidates and r["service_id"] in active}
    events = {tid: [] for tid in trips}
    if trips:
        for row in rows(feed, "stop_times"):
            if row["trip_id"] in events:
                events[row["trip_id"]].append(row)

    options = []
    for tid, trip in trips.items():
        route = routes[trip["route_id"]]
        agency = route.get("agency_id", "")
        if not agency and len(zones) == 1:
            agency = next(iter(zones))
        zone = zones[agency]
        stops = calls(events[tid], stations, epoch(day, zone))
        for i, first in enumerate(stops):
            depart = first["departure_s"]
            if first["stop_id"] not in start or first["pickup"] != "0" or depart < ready:
                continue
            for j in range(i+1, len(stops)):
                final = stops[j]
                arrive = final["arrival_s"]
                if arrive > deadline:
                    break
                if final["stop_id"] not in end or final["dropoff"] != "0" or arrive <= depart:
                    continue
                options.append(dict(
                    trip_id=tid, service_id=trip["service_id"], route_id=trip["route_id"],
                    route_type=route["route_type"], line=route.get("route_short_name", ""),
                    agency_id=agency, timezone=zone, headsign=trip.get("trip_headsign", ""),
                    wait_s=depart-ready, duration_s=arrive-depart,
                    departure_unix=first["departure_unix"], arrival_unix=final["arrival_unix"],
                    stops=stops[i:j+1]))
                break
    options.sort(key=lambda q: (q["arrival_unix"], q["departure_unix"], q["trip_id"]))
    return dict(schema=1, service_date=day.isoformat(), origin=origin, destination=destination,
                ready_s=ready, deadline_s=deadline, scope="fixed_direct", matches=len(options),
                journeys=options[:limit])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("feed", type=Path)
    parser.add_argument("day", type=date.fromisoformat)
    parser.add_argument("origin")
    parser.add_argument("destination")
    parser.add_argument("--names", action="store_true", help="Resolve exact station names")
    parser.add_argument("--ready", type=seconds, default="00:00:00")
    parser.add_argument("--deadline", type=seconds, default="99:59:59")
    parser.add_argument("--limit", type=int, default=10)
    args = parser.parse_args()
    try:
        digest = hashlib.sha256()
        with args.feed.open("rb") as file:
            for chunk in iter(lambda: file.read(1024*1024), b""):
                digest.update(chunk)
            with ZipFile(file) as feed:
                report = journeys(feed, args.day, args.origin, args.destination,
                                  args.ready, args.deadline, args.limit, args.names)
        report["source_sha256"] = digest.hexdigest()
        print(json.dumps(report, indent=2, sort_keys=True, allow_nan=False))
    except (OSError, BadZipFile, KeyError, ValueError, csv.Error, RuntimeError) as exc:
        parser.error(str(exc))
    return 0 if report["matches"] else 1


if __name__ == "__main__":
    sys.exit(main())
