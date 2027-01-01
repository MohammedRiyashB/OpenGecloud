#!/usr/bin/env sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if ! command -v emcmake >/dev/null 2>&1; then
    echo "ERROR: emcmake not found. Install the Emscripten toolchain used for your Tizen target." >&2
    exit 1
fi

BUILD_DIR="$ROOT_DIR/build/tizen-wasm"
emcmake cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release -DOPENGECLOUD_BUILD_TESTS=OFF
cmake --build "$BUILD_DIR" --target opengecloud_wasm --parallel

WASM_DIR="$ROOT_DIR/tizen/app/wasm"
mkdir -p "$WASM_DIR"
cp "$BUILD_DIR/opengecloud_wasm.js" "$WASM_DIR/opengecloud_wasm.js"
cp "$BUILD_DIR/opengecloud_wasm.wasm" "$WASM_DIR/opengecloud_wasm.wasm"
echo "WASM runtime staged in tizen/app/wasm. Build and sign the WGT separately."
