"""Validate individual WebGPU shader modules against an offline G0 baseline."""

import argparse
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from tools.analyze import sdp
from tools.image.source import open_source


def summarize(corpus, report):
    rows = report["rows"]
    if [r["hash"] for r in rows] != list(corpus["shaders"]):
        raise ValueError("browser results do not match offline hashes")
    failures = {r["hash"]: r["errors"] for r in rows if r["errors"]}
    for package in corpus["packages"]:
        for entry in package["records"]:
            if entry["sha256"] in failures:
                print(package["path"], entry, failures[entry["sha256"]], file=sys.stderr)
    for error in report["uncaptured"]:
        print(error, file=sys.stderr)
    return dict(chrome=report["product"], fallbackAdapter=report["fallback"],
                outputsSha256=corpus["summary"]["outputsSha256"],
                attempted=len(rows), passed=len(rows) - len(failures),
                warnings=sum(r["warnings"] for r in rows), uncapturedErrors=len(report["uncaptured"]),
                linkedPipelines=None, draws=None)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group(required=True)
    inputs.add_argument("--image", type=Path)
    inputs.add_argument("--game-dir", type=Path)
    parser.add_argument("--pipeline", type=Path, required=True)
    parser.add_argument("--offline", type=Path, required=True)
    parser.add_argument("--chrome", default="/Applications/Google Chrome.app/Contents/MacOS/Google Chrome")
    parser.add_argument("--naga", default="naga")
    args = parser.parse_args()
    with TemporaryDirectory() as temp:
        directory = Path(temp)
        with open_source(args.image or args.game_dir, image=args.image is not None) as source:
            summary = sdp.run(source, directory, args.pipeline, args.naga)
        if summary != json.loads(args.offline.read_text()) or summary["uniqueShaders"] != summary["nagaPassed"]:
            parser.error("offline baseline mismatch")
        process = subprocess.run(
            ["node", Path(__file__).with_suffix(".mjs"), args.chrome, directory],
            stdout=subprocess.PIPE, text=True, check=True,
        )
        report = json.loads(process.stdout)
        if "unavailable" in report:
            parser.error(report["product"] + " " + report["unavailable"])
        result = summarize(json.loads((directory / "shader-corpus.json").read_text()), report)
        print(json.dumps(result, indent=2, sort_keys=True))
        if result["passed"] != result["attempted"] or result["uncapturedErrors"]:
            parser.error("browser validation failed")


if __name__ == "__main__":
    main()
