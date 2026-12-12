#!/usr/bin/env bash
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="${1:-$HERE/airreps-macos-bridge}"

echo "Building arm64 slice..."
swiftc -O -target arm64-apple-macos13.0 \
  "$HERE/AirRepsBridge.swift" \
  -framework Foundation -framework Network -framework IOBluetooth -framework CoreBluetooth \
  -o "$HERE/.bridge-arm64"

echo "Building x86_64 slice..."
swiftc -O -target x86_64-apple-macos13.0 \
  "$HERE/AirRepsBridge.swift" \
  -framework Foundation -framework Network -framework IOBluetooth -framework CoreBluetooth \
  -o "$HERE/.bridge-x86_64"

lipo -create "$HERE/.bridge-arm64" "$HERE/.bridge-x86_64" -output "$OUT"
rm -f "$HERE/.bridge-arm64" "$HERE/.bridge-x86_64"
chmod +x "$OUT"

file "$OUT"
shasum -a 256 "$OUT"
