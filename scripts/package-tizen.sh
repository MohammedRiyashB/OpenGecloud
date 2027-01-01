#!/usr/bin/env sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
TIZEN_CLI=$(printenv TIZEN_CLI || printf '%s' 'tizen')
TIZEN_PROFILE=$(printenv TIZEN_PROFILE || true)

if ! command -v "$TIZEN_CLI" >/dev/null 2>&1; then
    echo "ERROR: Tizen CLI not found. Install Samsung/Tizen Studio and add its CLI to PATH." >&2
    exit 1
fi

if [ -z "$TIZEN_PROFILE" ]; then
    echo "ERROR: Set TIZEN_PROFILE to an existing Samsung/Tizen signing profile." >&2
    exit 1
fi

BUILD_DIR="$ROOT_DIR/build/tizen-package"
rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR"
cp -R "$ROOT_DIR/tizen/app/." "$BUILD_DIR/"

cd "$ROOT_DIR/build"
"$TIZEN_CLI" package -t wgt -s "$TIZEN_PROFILE" -- "$BUILD_DIR"

echo "WGT packaging command completed. Check build/ for the signed .wgt output."
