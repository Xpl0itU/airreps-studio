#!/usr/bin/env bash
# Reproducibility witness for OUR custom firmware packages
# (public/firmware/custom/, built by scripts/build_custom_firmware.py
# from the independent whole-segment source build — stock firmware
# plus this repo's source; no ULTRA artifact is a build input, and
# the staged corpus below contains stock packages only).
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
#   - for a Rust-bearing generation (a rustPorts block in the
#     committed manifest), rustc 1.100.1 must be installed at
#     ~/.cargo/bin/rustc (the path the segment build pins), with
#     the thumbv7em-none-eabi / thumbv7em-none-eabihf targets.
#   - node >= 22 must be on PATH (the build's audit includes the
#     emulator boot-trace comparison via emulator/cli.ts).
#   - a firmware corpus with the STOCK packages + raws only:
#     locally the existing corpus in ~/workspace/airreps/firmware;
#     in CI, scripts/ci/stage_corpus.py rebuilds them from the
#     committed public/firmware stock packages (SHA-256 identity
#     checks first) into a temp dir, exported as
#     AIRREPS_FIRMWARE_DIR — both scripts/build_custom_firmware.py
#     and the segment build it drives honour that variable.
#   - a Python with the unicorn module for the build's harness
#     battery audit: MP_HARNESS_PYTHON if set, else a project venv
#     if one exists, else this script creates .venv-harness and
#     pip-installs the pinned unicorn into it.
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

REPO_ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$REPO_ROOT"

# Rust-bearing generations (a rustPorts block in the committed
# manifest — the v5 S865 package) place Rust ports compiled by
# the segment build with the rustc at ~/.cargo/bin/rustc (the
# path decomp/tools/build_segment.py pins); JV2's v5 build used
# rustc 1.100.1. Same rule as MP_GCC above: refuse any other
# rustc rather than reporting its codegen drift as a package
# mismatch. Generations without a rustPorts entry need no rustc.
if grep -q '"rustPorts"' public/firmware/custom/manifest.json; then
  RUSTC_BIN="$HOME/.cargo/bin/rustc"
  RUSTC_VER="$("$RUSTC_BIN" --version 2>/dev/null || true)"
  case "$RUSTC_VER" in
    "rustc 1.100.1 "*) ;;
    *)
      echo "rustc ($RUSTC_BIN) reports '${RUSTC_VER:-missing}', not the pinned 1.100.1 — refusing to rebuild a Rust-bearing generation under a substitute compiler." >&2
      exit 4
      ;;
  esac
fi

# Corpus staging (see header): the custom build reads the stock
# packages from the corpus, and the segment build it drives reads
# the stock raws from the same place. Nothing else is staged —
# the build has no other firmware inputs.
LOCAL_CORPUS="$HOME/workspace/airreps/firmware"
if [ -f "$LOCAL_CORPUS/V310.1.865.10_fota.bin" ] \
   && [ -f "$LOCAL_CORPUS/unpacked_V310.1.865.10_fota.bin.raw" ]; then
  export AIRREPS_FIRMWARE_DIR="$LOCAL_CORPUS"
  echo "Using local firmware corpus: $LOCAL_CORPUS"
else
  CORPUS="$(mktemp -d)/firmware"
  mkdir -p "$CORPUS"
  export AIRREPS_FIRMWARE_DIR="$CORPUS"
  echo "Staging corpus from committed packages into $CORPUS"
  if ! python3 scripts/ci/stage_corpus.py --dir "$CORPUS" --for custom; then
    echo "Corpus staging failed — the rebuild was NOT run (see STAGING FAILED above)." >&2
    exit 1
  fi
fi

# Harness-battery Python (see header): the build's audit runs the
# MagicPairing Unicorn harness and needs an interpreter that can
# import unicorn. Locally the project venvs provide it; in a clean
# CI checkout, create a pinned venv here.
if [ -z "${MP_HARNESS_PYTHON:-}" ] \
   && ! python3 -c "import unicorn" >/dev/null 2>&1 \
   && [ ! -x "$HOME/workspace/airreps/mp-build/venv/bin/python" ] \
   && [ ! -x "$HOME/workspace/airreps/decomp-tools/venv/bin/python" ]; then
  echo "Creating harness venv (.venv-harness) with pinned unicorn…"
  python3 -m venv .venv-harness
  .venv-harness/bin/pip install --quiet "unicorn==2.1.4"
  export MP_HARNESS_PYTHON="$PWD/.venv-harness/bin/python"
fi

# The boot-trace audit runs the emulator CLI through vite-node
# from the repo's node_modules. A CI checkout has none, and the
# npx fallback cannot resolve the CLI's imports — so install the
# locked dependencies here (inside this script, like the corpus
# staging) when they are absent. Locally node_modules exists and
# this is a no-op.
if [ ! -x node_modules/.bin/vite-node ]; then
  echo "Installing node dependencies for the boot-trace audit (npm ci)…"
  npm ci --no-audit --no-fund
fi

python3 scripts/build_custom_firmware.py --check
echo "Custom firmware rebuild matches the committed packages + manifest."
