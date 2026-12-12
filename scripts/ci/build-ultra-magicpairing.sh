#!/usr/bin/env bash
# Rebuild the two ULTRA FOTA packages with the fork's MagicPairing patch
# (scripts/magicpairing, including the F3/F5 source fixes) for the Pages
# deployment. Used by .github/workflows/pages.yml; can also be run locally
# from the repo root.
#
# Contract:
#   - FOTA_KEY_HEX / FOTA_IV_HEX must be in the environment (in CI they come
#     from repo Actions secrets; locally, source the gitignored
#     fota-keys.env). Values are never printed.
#   - arm-none-eabi-gcc must be on PATH or MP_GCC must point at it. The
#     shipped v1.5.0 binaries were built with Arm GCC 15.2.x;
#     build_magicpairing.py warns (but still builds) on other versions.
#   - Output: $OUT_DIR (default: rebuilt-firmware/) containing the two
#     packages under their committed filenames, so the Pages build job can
#     drop them over public/firmware/ unchanged. The packages' version tag
#     (…ULTRA.v1.5.0) is preserved by the repack step.
#   - Base images are the committed v1.5.0 ULTRA packages themselves: the
#     patch step overwrites the whole MagicPairing module region and every
#     hook site, and the repack step recomputes all segment/header hashes.
#     Every byte outside the module + hook sites stays exactly as shipped.
#
# Exit codes: 0 = both packages rebuilt + verified; 3 = secrets missing;
# anything else = build failure (the Pages workflow treats any failure of
# the firmware job as "fall back to the committed packages", never as a
# failed deploy).
set -euo pipefail

if [ -z "${FOTA_KEY_HEX:-}" ] || [ -z "${FOTA_IV_HEX:-}" ]; then
  echo "FOTA_KEY_HEX / FOTA_IV_HEX are not set — cannot rebuild firmware." >&2
  exit 3
fi

OUT_DIR="${OUT_DIR:-rebuilt-firmware}"
mkdir -p "$OUT_DIR"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

build_one() {
  local model="$1" pkg="$2"
  local name; name="$(basename "$pkg")"
  echo "== $name (model $model) =="
  # 1. Decrypt + split the committed package; seg1 is the CM4 app segment.
  python3 scripts/unpack_tb.py "$pkg" --out "$WORK/unpack-$model" > "$WORK/manifest-$model.json"
  local base; base="$(ls "$WORK/unpack-$model"/seg1_*.bin)"
  # 2. Compile the (fixed) MagicPairing module and apply the full patch set.
  python3 scripts/magicpairing/build_magicpairing.py patch \
    --model "$model" --base "$base" --out "$WORK/cm4-$model.bin"
  # 3. Splice the patched CM4 back into a copy of the package.
  python3 scripts/magicpairing/build_magicpairing.py repack \
    --package "$pkg" --patched-cm4 "$WORK/cm4-$model.bin" --out "$OUT_DIR/$name"
  # 4. Verify the result end-to-end: header SHA, per-segment SHAs, version.
  python3 scripts/unpack_tb.py "$OUT_DIR/$name" > "$WORK/verify-$model.json"
  python3 - "$WORK/verify-$model.json" <<'PY'
import json, sys
m = json.load(open(sys.argv[1]))
assert m["verdict"] == "unpacked" and m["allSegmentShasValid"], m.get("verdict")
print(f"verified: {m['file']} version={m['version']} segments OK")
PY
}

build_one 865 public/firmware/V310.1.865.10_ultra_fota.bin
build_one 705 public/firmware/V310.1.705.59_ultra_fota.bin
echo "Rebuilt ULTRA packages are in $OUT_DIR/"
