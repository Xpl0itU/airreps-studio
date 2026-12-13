#!/usr/bin/env bash
# Verify the SOURCE firmware build (Task AD). This is a checking job,
# not a build path for shipped packages: under the maintainer's
# source-only rule, no CI step may write patch bytes into a firmware
# image. This script therefore
#   1. stages a firmware corpus (locally: the existing corpus in
#      ~/workspace/airreps/firmware; in CI: raws unpacked from the
#      committed public/firmware packages with the ULTRA oracle's
#      unpacker — oracles act in their checking role here),
#   2. runs the source build of record (decomp/tools/build_segment.py)
#      for every model/baseline available: stock and ULTRA v1.4.x
#      must come out byte-identical, ULTRA v1.5.0 (Gate 2) must pass
#      its envelope check,
#   3. runs the native-form oracle check
#      (decomp/tools/verify_ultra_native.py, basic set).
# It produces NO packages. The Pages deploy serves the committed
# public/firmware packages; wiring the source-built packages into
# the deploy is distribution work and lands separately.
#
# Contract:
#   - FOTA_KEY_HEX / FOTA_IV_HEX in the environment (CI: Actions
#     secrets; locally: source the gitignored fota-keys.env). Values
#     are never printed.
#   - MP_GCC or arm-none-eabi-gcc on PATH (Arm GCC 15.2.x is the
#     characterised MagicPairing toolchain), plus the decomp
#     toolchain (arm-gnu 13.2) used by the segment build.
# Exit codes: 0 = all gates that could run passed; 3 = secrets
# missing (the Pages workflow treats any failure of this job as
# "committed packages", never as a failed deploy); 4 = a pinned
# toolchain is missing or is the wrong version — the gates were NOT
# run, because byte-exact results under a substitute compiler are
# meaningless (they would report environmental noise as failures).
set -euo pipefail

if [ -z "${FOTA_KEY_HEX:-}" ] || [ -z "${FOTA_IV_HEX:-}" ]; then
  echo "FOTA_KEY_HEX / FOTA_IV_HEX are not set — cannot verify firmware." >&2
  exit 3
fi

# Toolchain preflight: refuse to run the byte-exact gates under
# anything but the characterised toolchains — MP_GCC must be Arm
# GCC 15.2.x (the MagicPairing module's pinned compiler), and the
# 13.2.Rel1 binutils must be resolvable the same way pipeline.py
# resolves them (AIRREPS_TC13_BIN -> local decomp-tools -> PATH).
MP_GCC_BIN="${MP_GCC:-arm-none-eabi-gcc}"
MP_VER="$("$MP_GCC_BIN" -dumpversion 2>/dev/null || true)"
case "$MP_VER" in
  15.2*) ;;
  *)
    echo "MP_GCC ($MP_GCC_BIN) reports GCC '${MP_VER:-unknown}', not the pinned 15.2.x — refusing to run byte-exact gates under a substitute compiler." >&2
    exit 4
    ;;
esac
TC13_BIN="${AIRREPS_TC13_BIN:-$HOME/workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin}"
if [ ! -x "$TC13_BIN/arm-none-eabi-objdump" ] && ! command -v arm-none-eabi-objdump >/dev/null 2>&1; then
  echo "Arm GNU Toolchain 13.2.Rel1 binutils not found (looked in $TC13_BIN and on PATH) — cannot run the segment gates." >&2
  exit 4
fi

REPO_ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$REPO_ROOT"

LOCAL_CORPUS="$HOME/workspace/airreps/firmware"
if [ -f "$LOCAL_CORPUS/unpacked_V310.1.865.10_fota.bin.raw" ]; then
  export AIRREPS_FIRMWARE_DIR="$LOCAL_CORPUS"
  echo "Using local firmware corpus: $LOCAL_CORPUS"
else
  CORPUS="$(mktemp -d)/firmware"
  mkdir -p "$CORPUS"
  export AIRREPS_FIRMWARE_DIR="$CORPUS"
  echo "Staging corpus from committed packages into $CORPUS"
  python3 - "$CORPUS" <<'PY'
import sys
from pathlib import Path
sys.path.insert(0, "decomp/tools")
import verify_ultra_oracle as bu

corpus = Path(sys.argv[1])
kv = bu.key_iv()
jobs = [
    ("865", "public/firmware/V310.1.865.10_fota.bin",
     "unpacked_V310.1.865.10_fota.bin.raw"),
    ("705", "public/firmware/V310.1.705.59_fota.bin",
     "unpacked_V310.1.705.59_fota.bin.raw"),
    # The committed *_ultra_fota.bin packages are the shipped
    # v1.5.0 ULTRA builds (see decomp/tools/verify_ultra_native.py).
    ("865", "public/firmware/V310.1.865.10_ultra_fota.bin",
     "unpacked_V310.1.865.10_ultra_v150_fota.bin.raw"),
    ("705", "public/firmware/V310.1.705.59_ultra_fota.bin",
     "unpacked_V310.1.705.59_ultra_v150_fota.bin.raw"),
]
for model, pkg, raw_name in jobs:
    cfg = bu.MODELS[model]
    raw = bu.unpack(Path(pkg).read_bytes(), kv, cfg["bounds"])
    (corpus / raw_name).write_bytes(raw)
    print(f"staged {raw_name} from {pkg}")
PY
  echo "note: v1.4.x ULTRA raws are not derivable from committed packages;" >&2
  echo "      the 'ultra' baseline gate is skipped in this environment." >&2
fi

# Source build gates.
for model in 865 705; do
  for baseline in stock ultra ultra150; do
    if [ "$baseline" = ultra ] && [ ! -f "$AIRREPS_FIRMWARE_DIR/unpacked_V310.1.${model}.$([ "$model" = 865 ] && echo 10 || echo 59)_ultra_fota.bin.raw" ]; then
      echo "== build_segment $model ultra — SKIPPED (no v1.4.x raw) =="
      continue
    fi
    echo "== build_segment $model $baseline =="
    python3 decomp/tools/build_segment.py --model "$model" --baseline "$baseline" > /dev/null
    echo "   PASS"
  done
done

# Native-form oracle check (basic set).
python3 decomp/tools/verify_ultra_native.py

echo "Source firmware build verified."
