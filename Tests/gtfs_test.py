"""Synthetic GTFS fixtures only. No downloads, external data or local feed needed."""
from contextlib import redirect_stdout
from datetime import date, datetime, timezone
import io
import json
import sys
import unittest
from unittest.mock import patch
from zipfile import ZipFile

from Tools import gtfs

DAY = date(2027, 1, 4)  # Monday
TABLES = {
    "agency": "agency_id,agency_timezone\noperator,Europe/Zurich\n",
    "routes": "route_id,agency_id,route_type,route_short_name\nr,operator,2,T1\n",
    "trips": "trip_id,service_id,route_id,trip_headsign\nt,w,r,Synthetic\n",
    "calendar": ("service_id,monday,tuesday,wednesday,thursday,friday,saturday,sunday,"
                 "start_date,end_date\nw,1,0,0,0,0,0,0,20270104,20270118\n"),
    "calendar_dates": "service_id,date,exception_type\nw,20270105,1\nw,20270111,2\n",
    "stops": ("stop_id,stop_name,stop_lat,stop_lon,parent_station,platform_code\n"
              "P,Test West,47,8,,\nP:3,Test West,47,8,P,3A\n"
              'B,"Test, Mitte",47.1,8.1,,\nC,Test Ost,47.2,8.2,,4\n'),
    "stop_times": ("trip_id,arrival_time,departure_time,stop_id,stop_sequence,pickup_type,drop_off_type\n"
                   "t,24:08:00,24:10:00,B,30,1,1\n"
                   "t,23:48:00,23:50:00,P:3,10,0,1\n"
                   "t,24:20:00,24:20:00,C,40,1,0\n"),
}


def fixture(**changes):
    stream = io.BytesIO()
    with ZipFile(stream, "w") as archive:
        for name, data in {**TABLES, **changes}.items():
            if data is not None:
                archive.writestr(name + ".txt", data.encode("utf-8-sig"))
    stream.seek(0)
    return stream


def query(day=DAY, origin="P", destination="C", changed=None, **kwargs):
    with ZipFile(fixture(**(changed or {}))) as z:
        return gtfs.journeys(z, day, origin, destination, **kwargs)["journeys"]


class Timetable(unittest.TestCase):
    def test_overnight(self):
        trip, = query(ready=gtfs.seconds("23:45:00"), deadline=gtfs.seconds("24:20:00"))
        self.assertEqual((trip["wait_s"], trip["duration_s"]), (300, 1800))
        self.assertEqual(trip["arrival_unix"] - trip["departure_unix"], 1800)
        self.assertEqual(datetime.fromtimestamp(trip["arrival_unix"], timezone.utc).isoformat(),
                         "2027-01-04T23:20:00+00:00")
        self.assertEqual([s["sequence"] for s in trip["stops"]], [10, 30, 40])
        self.assertEqual(trip["stops"][1]["dwell_s"], 120)
        self.assertEqual(trip["stops"][1]["name"], "Test, Mitte")
        self.assertEqual(trip["stops"][0]["platform"], "3A")
        self.assertNotIn("fare", trip)

    def test_service_days(self):
        for day, expected in [(3, 0), (4, 1), (5, 1), (6, 0), (11, 0), (18, 1), (25, 0)]:
            self.assertEqual(len(query(date(2027, 1, day))), expected)
        self.assertTrue(query(date(2027, 1, 5), changed={"calendar": None}))
        self.assertFalse(query(changed={"calendar": None}))

    def test_station_and_platform(self):
        self.assertEqual(query(), query(origin="P:3"))
        self.assertEqual(query(), query(origin="test west", destination="Test Ost", by_name=True))
        with self.assertRaises(ValueError):
            query(origin="Missing")

    def test_ineligible(self):
        self.assertFalse(query(ready=gtfs.seconds("23:50:01")))
        self.assertFalse(query(deadline=gtfs.seconds("24:19:59")))
        self.assertFalse(query(destination="B"))
        self.assertFalse(query(origin="B"))
        self.assertFalse(query(origin="C", destination="P"))
        self.assertFalse(query(changed={"frequencies": "trip_id,headway_secs\nt,300\n"}))

    def test_malformed(self):
        for old, new in [("24:10:00", "24:07:00"), ("24:08:00", "23:40:00"),
                         ("24:08:00", "24:60:00"), (",30,", ",10,")]:
            with self.assertRaises(ValueError):
                query(changed={"stop_times": TABLES["stop_times"].replace(old, new)})
        with self.assertRaises(ValueError):
            query(changed={"calendar": None, "calendar_dates": None})

    def test_dst_noon_anchor(self):
        for month, day, hour in [(3, 28, 22), (10, 31, 23)]:
            zero = gtfs.epoch(date(2027, month, day), "Europe/Zurich")
            solar = datetime.fromtimestamp(zero, timezone.utc)
            self.assertEqual((solar.day, solar.hour), (day - 1, hour))

    def test_cli(self):
        # Scope the synthetic file to the CLI argument. tzdata also uses pathlib on Windows.
        class FixturePath:
            def __init__(self, name):
                self.name = name

            def open(self, mode):
                if self.name != "synthetic.zip" or mode != "rb":
                    raise ValueError("Unexpected fixture read")
                return fixture()

        for start, status in [("23:47:00", 0), ("24:00:00", 1)]:
            args = ["gtfs", "synthetic.zip", "2027-01-04", "P", "C", "--ready", start]
            out = io.StringIO()
            with patch.object(gtfs, "Path", FixturePath), patch.object(sys, "argv", args):
                with redirect_stdout(out):
                    self.assertEqual(gtfs.main(), status)
            self.assertEqual(len(json.loads(out.getvalue())["source_sha256"]), 64)


if __name__ == "__main__":
    unittest.main()
