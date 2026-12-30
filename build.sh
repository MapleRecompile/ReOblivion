#!/bin/sh
set -eu
if [ "${1:-}" = wasm ]; then
    shift
    if [ "$#" -eq 0 ]; then
        cd "$(dirname "$0")"
        exec python3 -B -m tools.build_release
    fi
fi
exec python3 "$(dirname "$0")/tools/build_client.py" "$@"
