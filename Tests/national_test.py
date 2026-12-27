"""Run against the original two swisstopo 2025 Bern XYZ archives, without writes."""
import argparse
from io import BytesIO
from pathlib import Path
import sys
from zipfile import ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Tools"))
import national as survey


def rejects(function, *args):
    try:
        function(*args)
    except ValueError:
        return
    raise AssertionError(f"{function.__name__} should reject invalid input")


def run(root):
    if not __debug__:
        raise RuntimeError("Tests require assertions")
    west, east = [root / f"swissalti3d_2025_{x}-1199_2_2056_5728.xyz.zip" for x in (2600,2601)]
    box = [2600,1199,2602,1200]
    result = survey.audit([east,west], [box])
    assert result["samples"] == 500000
    assert result["tile_footprint_km2"] == 2
    assert result["observed_bounds_km"] == box and not result["absent_tile_ids"]
    a,b = result["tiles"]
    assert a["northwest_sample_ue_xy_cm"] == [-100000,-50000]
    assert b["northwest_sample_ue_xy_cm"] == [0,-50000]
    assert a["ln02_range_m"] == [495.56,561.43]
    assert b["ln02_range_m"] == [495.69,585.39]
    assert a["stage"] == b["stage"] == "survey_verified"
    seam, = result["seams"]
    assert seam["pairs"] == 500 and seam["max_step_m"] == 13.62
    assert seam["first_review_indices"] == [256,257] and seam["above_limit"] == 2
    assert seam["axis"] == "east" and not seam["mixed_year"]
    incomplete = survey.audit([west], [box])
    assert incomplete["absent_tile_ids"] == ["2601-1199"] and not incomplete["seams"]
    rejects(survey.audit, [west,west])
    rejects(survey.audit, [])
    rejects(survey.audit, [east], [], float("nan"))
    rejects(survey.identify, Path(west.name.replace("_2056_", "_4326_")))
    rejects(survey.rectangle, [2602,1199,2600,1200])
    with ZipFile(west) as archive:
        with archive.open(archive.namelist()[0]) as lines:
            header, p, q = lines.readline(), lines.readline(), lines.readline()
    rejects(survey.inspect_stream, BytesIO(header+p+p), 2600,1199)
    rejects(survey.inspect_stream, BytesIO(header+q), 2600,1199)
    rejects(survey.inspect_stream, BytesIO(header+p+q), 2600,1199)
    rejects(survey.inspect_stream, BytesIO(header+p.replace(b"554.18",b"nan")), 2600,1199)
    rejects(survey.compare, (a,[528.0]), (b,[520.49]), "east",5)
    print("Bern survey validation passed:", result["samples"], "samples,", seam["pairs"], "boundary pairs")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("geodata",type=Path)
    run(parser.parse_args().geodata)
