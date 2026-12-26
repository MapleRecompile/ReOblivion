#!/bin/sh
set -eu
if [ "${1:-}" = wasm ]; then shift; fi
exec python3 "$(dirname "$0")/tools/build_client.py" "$@"
