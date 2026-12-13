#!/usr/bin/env bash
# Reproducibility witness for OUR custom firmware packages
# (public/firmware/custom/, built by scripts/build_custom_firmware.py
# from the Gate-2 whole-segment source build).
#
# This script does NOT produce the deployed packages — the deploy
# serves the committed ones, exactly like the rest of the catalog.
# It rebuilds both packages from source into a temp dir and verifies
# they are byte-identical to the committed packages and that the
# committed manifest's hashes match the rebuild. If the source build
# ever drifts from the shipped artefacts, this check fails loudly
# while the deploy continues with the committed packages.
#
# Contract (mirrors the other firmware CI scripts):
#   - FOTA_KEY_HEX / FOTA_IV_HEX must be in the environment (CI:
#     repo Actions secrets; locally: source the gitignored
#     fota-keys.env). Values are never printed.
#   - arm-none-eabi-gcc 15.2.x must be on PATH or MP_GCC must point
#     at it (the MagicPairing module's characterised near-match is
#     toolchain-pinned).
#   - node >= 22 must be on PATH (the build's audit includes the
#     emulator boot-trace comparison via emulator/cli.ts).
#
# Exit codes: 0 = rebuild matches the committed packages + manifest;
# 3 = secrets missing; 4 = toolchain missing or not the pinned
# 15.2.x (the rebuild was NOT run — a byte comparison under a
# substitute compiler is meaningless); anything else = build/audit
# failure.
set -euo pipefail

if [ -z "${FOTA_KEY_HEX:-}" ] || [ -z "${FOTA_IV_HEX:-}" ]; then
  echo "FOTA_KEY_HEX / FOTA_IV_HEX are not set — cannot rebuild custom firmware." >&2
  exit 3
fi

if [ -z "${MP_GCC:-}" ] && ! command -v arm-none-eabi-gcc >/dev/null 2>&1; then
  echo "arm-none-eabi-gcc not found (set MP_GCC=/path/to/arm-none-eabi-gcc)." >&2
  exit 4
fi

# The MagicPairing module's byte output is toolchain-pinned: only
# Arm GCC 15.2.x reproduces the committed packages. Refuse any
# other compiler rather than reporting its codegen drift as a
# package mismatch.
MP_GCC_BIN="${MP_GCC:-arm-none-eabi-gcc}"
MP_VER="$("$MP_GCC_BIN" -dumpversion 2>/dev/null || true)"
case "$MP_VER" in
  15.2*) ;;
  *)
    echo "MP_GCC ($MP_GCC_BIN) reports GCC '${MP_VER:-unknown}', not the pinned 15.2.x — refusing to rebuild under a substitute compiler." >&2
    exit 4
    ;;
esac

if ! command -v node >/dev/null 2>&1; then
  echo "node not found — the boot-trace audit cannot run." >&2
  exit 4
fi

python3 scripts/build_custom_firmware.py --check
echo "Custom firmware rebuild matches the committed packages + manifest."
