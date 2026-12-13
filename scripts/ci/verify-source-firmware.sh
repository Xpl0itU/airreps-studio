#!/usr/bin/env bash
# Verify the SOURCE firmware build. This is a checking job, not a
# build path for shipped packages: under the maintainer's
# source-only rule, no CI step may write patch bytes into a firmware
# image. Since Task AK the custom firmware is INDEPENDENT of the
# ULTRA firmware, and this script's structure reflects that:
#   GATING checks (their failure fails this script):
#     - the stock baseline of the segment build
#       (decomp/tools/build_segment.py) reproduces the stock CM4
#       byte-for-byte on both models (the build's no-op gate);
#     - the custom baseline — stock image in, our source changes
#       placed by the link — passes stock-confinement on both
#       models (every diff vs stock inside the declared change
#       set). The custom baseline never opens a ULTRA image.
#   REFERENCE report (non-gating; failures are reported as
#   REFERENCE DIVERGENCE and never change the exit code):
#     - the ULTRA baselines (v1.4.x byte-identity, v1.5.0 Gate 2
#       envelope) and the native-form oracle check
#       (decomp/tools/verify_ultra_native.py). ULTRA is a
#       behavioural reference: parity with it is useful signal
#       about our native forms, but our firmware does not depend
#       on it, so a divergence is a report, not a gate.
# Corpus staging (locally: the existing corpus in
# ~/workspace/airreps/firmware; in CI: scripts/ci/stage_corpus.py
# rebuilds it from the committed public/firmware packages — stock
# and ULTRA v1.5.0 unpacked after SHA-256 identity checks, the
# v1.4.x ULTRA images reproduced by the ULTRA oracle and
# segment-verified against the shipped values recorded in
# decomp/segment-build.md; the ULTRA raws feed only the reference
# report).
# It produces NO packages. The Pages deploy serves the committed
# public/firmware packages.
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
  if ! python3 scripts/ci/stage_corpus.py --dir "$CORPUS" --for verify; then
    echo "Corpus staging failed — the segment gates were NOT run (see STAGING FAILED above)." >&2
    exit 1
  fi
fi

# Gating checks: the stock no-op gate and the independent custom
# build's stock-confinement. A failure in either fails this script.
for model in 865 705; do
  for baseline in stock custom; do
    echo "== build_segment $model $baseline (GATING) =="
    python3 decomp/tools/build_segment.py --model "$model" --baseline "$baseline" > /dev/null
    echo "   PASS"
  done
done

# Reference report (NON-GATING): ULTRA parity of the native forms.
# ULTRA is a behavioural reference only — nothing our firmware
# ships depends on these checks, so a divergence is reported and
# the script still succeeds.
reference_diverged=0
for model in 865 705; do
  for baseline in ultra ultra150; do
    if [ "$baseline" = ultra ] && [ ! -f "$AIRREPS_FIRMWARE_DIR/unpacked_V310.1.${model}.$([ "$model" = 865 ] && echo 10 || echo 59)_ultra_fota.bin.raw" ]; then
      echo "== build_segment $model ultra (REFERENCE) — SKIPPED (no v1.4.x raw) =="
      continue
    fi
    echo "== build_segment $model $baseline (REFERENCE) =="
    if python3 decomp/tools/build_segment.py --model "$model" --baseline "$baseline" > /dev/null; then
      echo "   reference: parity holds"
    else
      echo "   REFERENCE DIVERGENCE: build_segment $model $baseline no longer matches the shipped ULTRA reference (non-gating — the custom firmware does not depend on ULTRA)"
      reference_diverged=1
    fi
  done
done
echo "== verify_ultra_native (REFERENCE) =="
if python3 decomp/tools/verify_ultra_native.py; then
  echo "   reference: native forms match the reference builds"
else
  echo "   REFERENCE DIVERGENCE: verify_ultra_native reports a mismatch against the ULTRA reference (non-gating)"
  reference_diverged=1
fi
if [ "$reference_diverged" = 1 ]; then
  echo "Reference report: one or more ULTRA-parity checks diverged (see above). This is reported for information; the gating checks above are what this job stands on."
fi

echo "Source firmware build verified."
