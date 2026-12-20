#!/usr/bin/env bash

set -euo pipefail

readonly LIBPROF_REVISION="c0d5b053d91aefd6f7854475cd56e4a1c6d07387"

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"

SOURCE_REPO="${1:-$HOME/.local/share/giteapc/Lephenixnoir/libprof}"
VENDOR_DIR="$ROOT_DIR/PerformanceProbe/vendor/libprof"

echo "=== Prepare libprof ==="
echo "Source:   $SOURCE_REPO"
echo "Revision: $LIBPROF_REVISION"
echo "Output:   $VENDOR_DIR"

command -v git >/dev/null
command -v fxsdk >/dev/null

if ! git -C "$SOURCE_REPO" cat-file -e "${LIBPROF_REVISION}^{commit}"; then
    echo "ERROR: Required libprof revision is unavailable." >&2
    exit 1
fi

WORK_DIR="$(mktemp -d "${TMPDIR:-/tmp}/fxcg50-libprof.XXXXXXXX")"

trap 'rm -rf -- "$WORK_DIR"' EXIT

echo
echo "=== Extract pinned source ==="

git -C "$SOURCE_REPO" archive --format=tar "$LIBPROF_REVISION" |
    tar -xf - -C "$WORK_DIR"

echo
echo "=== Build libprof for fx-CG50 ==="

(
    cd "$WORK_DIR"
    fxsdk build-cg
)

HEADER="$WORK_DIR/build-cg/libprof.h"
LIBRARY="$WORK_DIR/build-cg/libprof-cg.a"

if [[ ! -s "$HEADER" || ! -s "$LIBRARY" ]]; then
    echo "ERROR: Required build artifacts were not generated." >&2
    exit 1
fi

echo
echo "=== Install project-local artifacts ==="

mkdir -p "$VENDOR_DIR"

install -m 0644 "$HEADER" "$VENDOR_DIR/libprof.h"
install -m 0644 "$LIBRARY" "$VENDOR_DIR/libprof-cg.a"

echo
echo "=== Artifact checksums ==="

sha256sum \
    "$VENDOR_DIR/libprof.h" \
    "$VENDOR_DIR/libprof-cg.a"

echo
echo "RESULT: PASS"
