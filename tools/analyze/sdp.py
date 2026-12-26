"""Run the G0 offline regression with python3 -m tools.analyze.sdp."""

import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.image.resources import sdp_ranges
from tools.image.source import open_source


def extract(source, output):
    packages = []
    tokens = {}
    for path in sorted(source.files, key=str.casefold):
        match = re.fullmatch(r"data/shaders/shaderpackage([0-9]+)\.sdp", path, re.I)
        if not match:
            continue
        records = []
        for index, (offset, length) in enumerate(sdp_ranges(source, path)):
            name = source.read_at(path, offset - 260, 256).split(b"\0", 1)[0]
            digest = sha256()
            for pos in range(offset, offset + length, 65536):
                digest.update(source.read_at(path, pos, min(offset + length - pos, 65536)))
            key = digest.hexdigest()
            token = source.read_at(path, offset, 4)[::-1].hex().upper()
            if key not in tokens:
                tokens[key] = token
                with (output / f"{key}.bin").open("wb") as stream:
                    for pos in range(offset, offset + length, 65536):
                        stream.write(source.read_at(path, pos, min(offset + length - pos, 65536)))
            records.append(dict(index=index, name=name.decode("latin1"), token=token, sha256=key))
        packages.append(dict(number=int(match[1]), path=path, records=records))
    if not tokens:
        raise ValueError("no shader bytecode found in Data/Shaders/shaderpackage*.sdp")
    return packages, tokens


def run(source, output, pipeline, naga):
    output.mkdir(parents=True, exist_ok=True)
    packages, tokens = extract(source, output)
    keys = sorted(tokens)
    process = subprocess.run(
        ["node", Path(__file__).with_name("shaders.mjs"), pipeline.resolve(), naga, output],
        input=json.dumps(keys), stdout=subprocess.PIPE, text=True, check=True,
    )
    data = json.loads(process.stdout)
    shaders = data.pop("shaders")
    if sorted(shaders) != keys:
        raise ValueError("incomplete translator results")
    results = list(shaders.values())
    summary = dict(
        **data, packages=len(packages), entries=sum(len(p["records"]) for p in packages),
        uniqueShaders=len(keys), versions=Counter(tokens.values()),
        referencesSha256=sha256(json.dumps(packages, sort_keys=True).encode()).hexdigest(),
        outputsSha256=sha256(json.dumps(shaders, sort_keys=True).encode()).hexdigest(),
        compiled=sum(r["ok"] for r in results),
        nonemptyWGSL=sum(r["nonemptyWGSL"] for r in results),
        nagaPassed=sum(r["validated"] for r in results),
        withNotes=sum(bool(r["notes"]) for r in results),
        browserModules=None, linkedPipelines=None, draws=None,
    )
    corpus = dict(summary=summary, packages=packages, shaders=shaders)
    (output / "shader-corpus.json").write_text(json.dumps(corpus, sort_keys=True) + "\n")
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group(required=True)
    inputs.add_argument("--image", type=Path)
    inputs.add_argument("--game-dir", type=Path)
    parser.add_argument("--pipeline", type=Path, required=True, help="trusted local d3d9_shader_pipeline.js")
    parser.add_argument("--naga", default="naga")
    parser.add_argument("--keep", action="store_true", help="keep local diagnostics in build/shaders")
    parser.add_argument("--check", type=Path, help="expected offline summary")
    args = parser.parse_args()
    with open_source(args.image or args.game_dir, image=args.image is not None) as source:
        with TemporaryDirectory() as temp:
            output = Path("build/shaders") if args.keep else Path(temp)
            summary = run(source, output, args.pipeline, args.naga)
    print(json.dumps(summary, sort_keys=True, indent=2))
    if summary["nagaPassed"] != summary["uniqueShaders"]:
        parser.error("offline shader failures, use --keep for build/shaders/shader-corpus.json")
    if args.check and json.loads(args.check.read_text()) != summary:
        parser.error(f"offline results differ from {args.check}")


if __name__ == "__main__":
    main()
