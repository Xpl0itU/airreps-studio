#!/bin/bash
# Build the ae2run daemon with the optimised libunicorn
# flags decided in Task GS phase 0 (RESULTS-GR matrix +
# gate battery): -march=native on the C core, optionally
# with C-side PGO on top (the (e) combination).
#
#   ./build.sh          native-flags build -> target/release/ae2run
#   ./build.sh --pgo    two-pass PGO build (instrument,
#                       train on the standard bench sample,
#                       rebuild) -> same output path
#
# A plain `cargo build --release` still works and yields
# the baseline-flags daemon (the sys crate's default
# -O3/-march=x86-64); only this script applies the winning
# flags, via the compiler wrappers in build-flags/ (the
# cc/cmake path silently drops bare -O* flags -- see
# RESULTS-GR section 1). The script verifies afterwards
# that the wrapper actually reached the sys build
# (CMakeCache evidence) and prints the binary hash.
#
# Portability note: -march=native ties the binary to this
# machine's CPU class (x86-64-v3+/AVX). Rebuild on the
# machine that will run the daemon.
set -e
export PATH="$HOME/.cargo/bin:$PATH"
cd "$(dirname "$0")"
MODE=${1:-native}

if [ "$MODE" = "--pgo" ]; then
  # GR's proven recipe (RESULTS-GR section 1, variant (e)):
  # both passes in the crate's own target dir (gcc keys
  # .gcda by object path -- a different target dir silently
  # finds no data), the -lgcov link flag only on pass 1,
  # via the target-specific RUSTFLAGS env (applies to the
  # host-triple build; keeps the flags out of build
  # scripts).
  echo "=== PGO pass 1: instrumented build ==="
  AE2RUN_PGO_PHASE=gen \
  CC="$PWD/build-flags/cc-pgo" CXX="$PWD/build-flags/cxx-pgo" \
  CARGO_TARGET_X86_64_UNKNOWN_LINUX_GNU_RUSTFLAGS="-C link-args=-lgcov" \
  cargo build --release
  echo "=== PGO training run (standard bench sample) ==="
  GL="$PWD/../gl"
  CRATE="$PWD"
  (cd "$GL" && PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages \
    python3 gr_bench.py "$CRATE/target/release/ae2run" pgo-train)
  echo "gcda files: $(find "$PWD/target/pgo-data" -name '*.gcda' | wc -l)"
  echo "=== PGO pass 2: optimised build (same target dir) ==="
  AE2RUN_PGO_PHASE=use \
  CC="$PWD/build-flags/cc-pgo" CXX="$PWD/build-flags/cxx-pgo" \
  cargo build --release
else
  CC="$PWD/build-flags/cc-native" CXX="$PWD/build-flags/cxx-native" \
  cargo build --release
fi

CACHE=$(find "$PWD/target" -name CMakeCache.txt -path '*unicorn*' | head -1)
echo "CMakeCache: $CACHE"
grep -m1 "CMAKE_C_COMPILER:" "$CACHE" || true
ls -la "$PWD/target/release/ae2run"
md5sum "$PWD/target/release/ae2run"
